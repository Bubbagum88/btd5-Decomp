# Projectiles and collision (Android 4.8) — from decompiled code

Source: Ghidra decompile, 2026-12-06. Image offsets as in `symbols/android-4.8/*.csv`.

## Per-frame order (projectile)
`CProjectile::Update` (0x579dc4):
1. `CBloonManager::CollideProjectile` (broad phase + hits, below).
2. Movement object update (`CForwardMovement`, `CGoToTargetMovement`, …).
3. Facing/rotation, attached sprite.
4. Lifespan: `age += dt`; when `age > lifespan` (from its modifier stack) → terminate.

## Forward movement — `CForwardMovement::Update` (0x58e768)
```
speed  = modifierStack.Evaluate(baseSpeed)          // upgrades/buffs
step   = ((speed*dir.x)*dt, dt*(speed*dir.y))      // dir is unit (normalised at Init)
pos   += step
if KeepOnScreen (+0x31):                            // bounds 0x5c4968, b = KeepOnScreenBuffer (+0x24)
    per axis, x then y: if v < min+b or v > max-b:
        v = min(max(v, min+b), max-b)               // as doubles, 0x821ea4
        dir component = -dir component              // bounce
travelled += sqrt(fma(sx, sx, sy*sy))
if cutoff > 0 and travelled >= cutoff: OnCutoff(); if terminateAtCutoff: destroy
baseSpeed *= speedDecay                             // PER UPDATE, not per second
```
Defaults: speed 0, speedDecay 1.0, cutoff −1 (none), terminateAtCutoff true.
JSON (`CreateMovement` 0x3f7328, `Forward` case 0x3f73e4): `Movement { Type: "Forward", Speed (+0x14),
CutOffDistance (+0x1c), SpeedDecay (+0x18), KeepOnScreen, KeepOnScreenBuffer, TerminateOnCutOffEnd
(+0x32), Direction }`. `Speed` and `CutOffDistance` are read at scale 0.625 (towers-and-timing §0).
The field called acceleration above is `SpeedDecay`; no file uses an `Acceleration` key.
**Sim note:** acceleration is frame-based, so the simulator must use the game's tick.

**Init** (vf 0x28, `CForwardMovement::Init` 0x58e5e8, args task, ?, &pos, &dir): with `KeepOnScreen`
the start position is clamped the same way **without** flipping the direction; then the direction
(unless +0x30) is stored and divided by `sqrt(fma(dx, dx, dy·dy))` when that is non-zero; SetPosition;
cutoff `+0x1c = stack.ProjectileCutOff(cutoff)` (0x4bc7c4).

**KeepOnScreen bounds** (`GetPlayerPlayArea` 0x5c4968, for the task's tower player +0x2f4): the map's
play area (`CMap` +0x48 min x, +0x4c max x, +0x50 min y, +0x54 max y). In co-op (screen +0x6e4) the
x range is split at `(min_x + max_x) · 0.5`: player 0 keeps the low half, any other player the high
half, so each player's bananas and crates bounce inside their own side.
Every shipped `KeepOnScreen` movement is on a `Collectable` (BananaFarm 250/0.95, SupplyDropPlane
250/0.95, VitalSupplies 250/0.96, BloonTrap 0/0.95; Bloon Hunt drops with buffer 20).

## Broad phase — `CBloonManager::CollideProjectile` (0x402fb0)
- Uniform grid, **24 × 16 cells** (indices clamped to 0..23 / 0..15); cell size at
  manager `+0x3090` (x) / `+0x3094` (y); cell list heads at `manager + 0x70 + x*0x100 + y*0x10`.
- Cells scanned: `floor((pos − r)/cell) − 1 … floor((pos + r)/cell) + 1` on each axis (floor is `frintm`, 0x821dc0)
  (one extra cell of margin), `r` = projectile radius (`+0x244`).
- Then a second list of bloons kept outside the grid (`manager + 0x3070`).
- Stops early when the projectile is destroyed or its pierce reaches 0.

### Grid build — `CBloonManager::RebuildGrid` (0x402aac)
Rebuilt every tick at the end of `CBloonManager::Update`, after pop children are appended.
- Cell size = `(float)(screenW / 24)`, `(float)(screenH / 16)` (integer division; screen singleton
  0x7a4e2c, world 480 × 320 → 20 × 20).
- In bloon-list order: radius (0x448c4c) > min(cellW, cellH) → off-grid lists (+0x3070, +0x3080);
  else cell `clamp(floor(x / cellW), 0, 23)`, `clamp(floor(y / cellH), 0, 15)` (floor = `frintm`
  0x821dc0, clamp in double 0x821ea4), appended to both grids.
- Two parallel grids, each list then `std::list::sort`ed (stable):
  - A (+0x70): distance along path desc, ties RBE desc (0x401164) — First/collision order;
  - B (+0x1870): RBE desc, ties distance desc (0x401340) — Strong.
Ported: BTD5-bot `btd5/sim/src/grid.rs`.

### Exact geometry (ported: BTD5-bot `btd5/sim/src/projectile.rs`)
- Segment for the swept test: `d = prev − pos`, where `prev` (+0x264) is set in `CProjectile::Update`
  **after** colliding and **before** moving, and to the spawn point in `FireAt`. So each tick tests last
  tick's movement.
- Cells: same span rule as FindFirst with `r` = projectile radius; columns outer; grid A then off-grid.
- Circle (0x70c380): `fma(px−bx, px−bx, (py−by)²) <= (rp + rb)²`.
- Swept (0x70c3b4, bloon radius only): `f = p − b`, `a = fma(dx,dx,dy²)`, `b = 2·fma(dx,fx,fy·dy)`,
  `c = ff − r²` (fused), `D = fma(b, b, c·(a·−4))`; `D < 0` → miss; `s = (float)sqrt((double)D)`,
  `hi = (s − b)/(2a)`, `lo = (−b − s)/(2a)`; requires `hi >= 0` or `hi·lo < 0`, then
  `lo <= 1 && (hi <= 1 || lo >= 0)`.
- Order in `TestProjectileHit`: geometry, then `Once` history check, then `OnHitBloon` (vf 0x1e0), then
  the projectile ID goes into the bloon's 20-ring (+0x214, index +0x268, count +0x264) for type < 0x2000.

### `CForwardMovement` exactly
Init (0x58e5e8): `len = sqrt(fma(dx,dx,dy²))`, `dir /= len` if len != 0; then
`cutoff (+0x1c) = ProjectileCutOff fold(projectile stack +0x170, cutoff)` (0x4bc7c4, once per fire;
the only user of the `ProjectileCutOff` modifier).
Update (0x58e768): `s = stack(speed)`; `sx = (s·dirx)·dt`, `sy = dt·(s·diry)`; `pos += (sx, sy)`;
rebound (+0x31) clamps/negates; `travelled = sqrt(fma(sx,sx,sy²)) + travelled`; if `0 < cutoff <= travelled`:
`OnCutoff` (vf 0x1b0) and, if terminate (+0x32), destroy (vf 0x1a8); `speed *= accel` (+0x18).
The stored speed (+0x14) is never modified by the stack; `ProjectileSpeed` is applied to a copy each
frame, so acceleration compounds on the JSON speed. Shipped sources of these three stack stats are all
specialty buildings: Sub Construction Yard `ProjectileSpeed ×1.25`, Ninja Academy `ProjectileCutOff ×2`,
Boomerang Dojo `MotionCurveLoops ×2` (boomerangs fly their curve twice). Pontoon Pro's area
TowerModifier task also gives `ProjectileCutOff ×1.1`.

### Aim (`CWeapon::Fire` 0x53228c)
Launch point = tower weapon origin (0x4b7cec: tower pos + tower offset (+0x290/+0x294) rotated by facing
+0x298), plus the weapon `LaunchOffset` rotated by `+0x114 + facing·π/180` when nonzero. Direction =
target position − launch point; `ForwardFiring` uses `(cos, sin)` of `facing − 90°` instead.
`FireAt` (0x5796c8) may add random spread (+0x248, width +0x24c) from the tower RNG; see "Random spread".

## Hit test — `CBloonManager::TestProjectileHit` (0x403268)
Skip the bloon unless **all** hold:
- projectile collision type ≠ 4 (none)
- bloon not popped (`+0x298`), not paused (`+0x294`), active (`+0x295`), not hidden
  (`CBloon::IsHidden` 0x4496e8, e.g. underground)
- bloon not camo (status `0x400`) **or** projectile can see camo (`CProjectile::CanSeeCamo` 0x5869c8)
- projectile not `CollidesOnlyWithTarget` (+0x289), or it has no `FireAt` target (+0x280 null),
  or this bloon is that target (IDs at +0x1c8 equal). Users: MOAB Assassin, Bee Keeper (+Pro, Swarm),
  Bloonchipper. Ported (BTD5-bot `Projectile::target`).
- `projectile.IgnoreStatusEffect (+0x230) & bloon.statusFlags (+0x27C) == 0`. The mask is the JSON
  `IgnoreStatusEffect` list (task factory 0x3f390c, bloon status table category 1). Glue Gunner,
  Glue On Track and the temple glue set `["Glue"]`, so glue flies through glued bloons. Ported.

Geometry: **circle–circle overlap** (`0x70c380`: projectile pos + radius vs bloon pos +
`CBloon::GetRadius` 0x448c4c) **or swept test** (`0x70c3b4`: the segment the projectile moved
since last frame vs the bloon circle). The swept test is continuous collision — fast
projectiles cannot tunnel through bloons.

Collision type `ONCE` (1): skip if the bloon's 20-entry hit history already has this
projectile's ID, or the projectile's MOAB list has the bloon's ID or one of its MOAB-class
ancestors (`CBloon::WasHitBy` 0x449af4 → 0x57a428); after the hit, non-MOAB bloons (type
< 0x2000) record the ID. MOAB-class bloons are tracked in a list on the projectile instead
(see [damage.md](damage.md)).

## On hit — `CProjectile::OnHitBloon` (0x57a07c)
Exact pseudo-code, the immunity rules and the `Once` bookkeeping for MOAB-class bloons are in
[damage.md](damage.md). In short: every collision task runs at once (Damage → `CBloon::TakeDamage`);
then, only if pierce > 0, pierce − 1, set to 0 when a Damage task hit an immune Lead/Golden/Dreadbloon
or frozen bloon with a type other than Juggernaut; destroy at pierce < 1 when `TerminateOnZeroPersists`.
JSON mapping: `NumPersists` = pierce, `CollisionType` = Once/Continual/None,
`TerminateOnZeroPersists`, `TasksToProcessOnCollision`.

## Projectile task defaults — `CWeaponFactory::CreateTask` (0x3ef814), `Projectile` branch
- Object built by 0x578b2c (`CProjectile` ctor): pierce +0x228 = 0, +0x230 = 0, +0x234 = 1, +0x23c/+0x240 = 0.
- `Radius` → +0x244 (number reader 0x37b370, not scaled). If absent: `frame+0x2c × 0.5` of the
  `GraphicName` sprite frame when there is one, else **5.0** (0x3f3bcc). Which frame field +0x2c is
  = `|scaleY · h|` (trimmed cell height × sprite scale; frame ctor 0x837870 stores +0x28 = `|sx·w|`, +0x2c = `|sy·h|`). Dart: 20/2 = 10.
- `NumPersists` → +0x228 (read at 0x3f3748 via 0x7b3e84 into a local, stored at 0x3f3c04).
- Inline key strings in this function can be listed by rebuilding `mov/movk` immediates
  (Type, Name, Range, Amount, Duration, NumLoops, FireMode, NumJumps, SpinRate, Radius, Movement, …).

## Pierce through the tower stack — `CProjectile::FireAt` (0x5796c8), start
Before anything else `FireAt` stores the target (+0x280) and folds pierce (`NumPersists`, +0x228)
through the projectile's modifier stack (+0x170, a copy of the firing tower's stack):
```
if pierce != -1 && !ForcePersists(+0x288):
    pierce = stack.PoppingPower((float)pierce)            // 0x4bcc94, int result
    pierce = stack.PierceWithDoubleChance((float)pierce)  // 0x4bcd50 (double chance draw)
```
`ForcePersists` is a bool read by the projectile factory branch. Bomb Tower, Cluster Bombs, MOAB Mauler and the Sub missiles (Ballistic, First Strike) set it, so their explosion projectile keeps its JSON pierce.
Infinite pierce (-1) is never scaled. So a Monkey Village / Monkey Fort popping-power buff adds
pierce to every projectile, and Damage / CashPerPop / CanPopAllBloons come from the same stack in
the damage task (damage.md), StatusDuration / StatusSpeedScale in the status task (status-effects.md).
Child tasks fired later (MultiFire, TimerFire, RandomFire) carry the parent task's stack; that it is
copied at fire time and not re-read from the tower is assumed.

## Random spread — `SpreadAngle` (`CProjectile::FireAt` 0x579814..0x5798c8)
When the projectile has a spread (+0x248 set, width `SpreadAngle` +0x24c, read by the plain float
reader 0x47b370), `FireAt` turns the fire direction by one draw from the **firing tower's** RNG:
```
a   = (atan2f(dir.y, dir.x) * 180) / 3.1415927     // DegreesFromDir 0x879dfc
u   = (float)tower.NextRandom() / (2^31 / spread)   // CBaseTower::NextRandom 0x4b98c4, MinStd 48271
ang = a + fma(spread, -0.5, u)                      // fmadd: uniform in [-spread/2, +spread/2)
dir = DirFromDegrees(ang)
```
The turned direction is what `FireAt` stores as fireDir (+0x26c) and what the movement `Init` gets,
so a MotionCurve restarts along it. Dartling Gun is the main user. Ported in BTD5-bot (#96).
Assumed: scale 1 on the JSON value, and an upgrade's `SpreadAngle` replaces the base value.

## Collision task list — `CProjectile::FireAt` (0x5796c8)
At fire time the projectile builds its collision list (+0x290), the tasks `OnHitBloon` runs:
```
if TasksToProcessOnCollision (+0x1e0) is empty:
    list = GetSubtasks(weaponFactory, projectile)          // 0x3eebdc: every enabled child
else:
    list = 0x579aa4(projectile, +0x1e0)                     // the listed child indices
```
**Most weapons have no `TasksToProcessOnCollision`** (191 of 209 shipped files), so every child
task of their projectile runs on each hit: Damage, AreaOfEffect, MultiFire (bomb frags), Effect…
`GetSubtasks` gathers children through a `CEnabledSubtaskFilter` built from the task's
`DisabledTasks` (child indices) and the tower modifier stack's `EnabledSubtasks` (0x3ee370), so
disabled children are left out (Mortar/Ice AoE child 4, Glue child 2, Dart children 1–2).
0x579aa4 builds the same filter; that it is applied to the indexed list is assumed (loop not traced).

`TasksToProcessOnTerminate` (+0x1f8) runs in `Destroy` (vf 0x1a8, 0x57a5a8) unless already dead,
when `OnlyFireTerminateTasksOnZeroPersists` (+0x238) is false or pierce is 0. Damage, Status and RemoveStatus terminate
tasks fire at the projectile's FireAt target (+0x280), if it is still alive (Bloonchipper suction
projectiles apply Suck/Shred this way). Ported: BTD5-bot #127 (`fire_terminate`). `OnCutoff`
(vf 0x1b0, 0x57a49c) fires every enabled child when bit 2 of +0x22c is set, then sets +0x28b.

In `OnHitBloon` each collision task is cloned and fired at the hit bloon from the projectile's
position (task vf 0x198). Only `Damage` tasks (type 2) feed the lead/frozen "blocked" test.

## AreaOfEffect — `CAreaOfEffectTask` (ctor 0x5650d0, factory case 0x3efb58, `Fire` 0x565110)
| JSON | field | reader | default |
|---|---|---|---|
| `Range` | +0x19c | float, scale 0.625 | 0 |
| `MaxTargets` | +0x1a8 | int | not set by the ctor (every shipped task has it) |
| `UseRangeModifier` | +0x1ac | bool | false |
| `CanHitLead` | +0x1ad | bool | true |

+0x1a0 and the lifetime +0x1a4 start at 1.5 (vf3 0x565448 counts +0x1a4 down, then destroys).
```
Fire(at, ..., task):
    filter = copy of the weapon filter
    if !CProjectile::CanSeeCamo(task) (+0x198): exclude status 0x400 (camo)
    if !CanHitLead: exclude bloon type 0x100 (Lead) and 0x1000 (Golden)
    range = UseRangeModifier ? task.modifiers.TargetRange(Range) (stack +0x28) : Range
    found = CBloonManager::FindAllInRange(at, range)          // 0x400bf4, built once
    for sub in GetSubtasks(task):                            // enabled children, in order
        if found is empty or MaxTargets == 0: delete sub; continue
        for i in 0..: fire sub clone at found[i] (vf 0x198)
                      stop after min(len(found), MaxTargets) shots; negative MaxTargets = all
```
The direct-hit bloon is in `found` when in range, so a bomb damages it through its AoE.
`MaxTargets` keeps the **first N in `FindAllInRange` order, not the nearest N**. That order is
grid A cells (columns outer, rows inner), each cell's list sorted by path distance descending,
then the off-grid list.

## MotionCurve movement (`CMotionCurveMovement`, ctor 0x590298)

Boomerangs (Boomerang Thrower, Glaive Ricochet), all Spike Factory spikes, MOAB Mauler, Banana Skin
Cannon, Cleansing Foam and aircraft use it. JSON (`CreateMovement`, case 0x3f7ee0):

| Key | Offset | Reader | Default |
|---|---|---|---|
| `Speed` | +0x44 | float, scale 0.625 | 0 |
| `TerminateAtEndOfCurve` | +0x4c | bool | false |
| `ScaleCurvesByDirection` | +0x4e | bool | true |
| `RandomDelay` | +0x50 | float | 0 |
| `AngleOffset` | +0x38 | float (radians) | 0 |
| `Curves` | +0x18 vector, 0x40 bytes each | list of `[P0, P1, P2, P3]` cubic Béziers (0x704f3c) | empty |

+0x4d (rotate curves by direction) is set true by the constructor and has no key. Runtime: +0x3c/+0x40
start position, +0x48 distance along the current curve, +0x30 curve index, +0x34 loops done,
+0x54 delay, +0x58 time waited.

### Curve object (0x40 bytes)

`P0` +0x0, `P3` +0x8, `P1` +0x10, `P2` +0x18, sample table +0x20 (x, y, cumLen: 12 bytes each),
dirty flag +0x38 (starts true). The table is built on first use (0x704ff0), with 300 samples:

```
for i in 0..299:                       // t never reaches 1
    t = i / 300; u = 1 − t
    t2 = t·t; u2 = u·u; t3 = t·t2; u3 = u·u2
    B = ((P1·3)·t)·u2                  // per component
    B = fma(P0, u3, B)
    B = fma((P2·3)·t2, u, B)
    B = fma(P3, t3, B)
    m  = sqrt(fma(B.x, B.x, B.y·B.y))
    mp = sqrt(fma(prev.x, prev.x, prev.y·prev.y))      // prev starts at (0, 0)
    cum += fabs(m − mp)                // change in DISTANCE FROM THE ORIGIN, not the chord length
    table[i] = (B, cum); prev = B
```

* `Length` (0x705234) = `table[299].cum − table[0].cum`. A curve that circles the origin
  (a boomerang's return arc) has a "length" much shorter than its real arc.
* `Eval(t)` (0x704f6c): `t = max(min(t, 1), 0)`, then `table[(u64)(t · 299.0f)].B`. It is a nearest-lower
  lookup with no interpolation.
* `Rotate(a)` (0x7052b4): each control point, in the order P0, P1, P2, P3, goes through polar form:
  `θ = atan2(y, x)`, plus 2π if negative, then `r = sqrt(fma(x, x, y·y))` and `(x, y) = (r·cos(θ + a), r·sin(θ + a))`.
* `Scale(s)` (0x7054c8): multiplies every control point by s.

### Start (vf5, 0x59061c)

```
base start; start = pos; projectile.SetPosition(pos)
for each curve:
    if +0x4d: Rotate(wrap(atan2(dir.y, dir.x)) + AngleOffset)
    if ScaleCurvesByDirection: Scale(sqrt(fma(dir.x, dir.x, dir.y·dir.y)))
if RandomDelay != 0: delay = RandomDelay · tower.NextRandom() · 2^-31      // one tower RNG draw
```

`dir` is not normalised, so with `ScaleCurvesByDirection` the curve's unit (1, 0) maps to `pos + dir`.
RandomFire passes its offset as `dir` (`random-and-timer-fire.md`), so a spike's curve
`[0,0] [0.9,0] [1,0] [1,0]` ends exactly on the chosen spot.

### Update (vf6, 0x590744)

```
if no projectile or projectile+0xd8: return
if waited < delay: waited += dt; return
d = fma(Speed, dt, d)                                  // +0x48
if curve < count:
    L = Length(curve)
    if d / L < 1:
        p = Eval(d / L)
        projectile.SetPosition(start.x + p.x, p.y + start.y)
        q = Eval(fma(Speed, dt, d) / L)                // one step ahead
        v = q − p; n = sqrt(fma(v.x, v.x, v.y·v.y)); if n != 0: v /= n
        projectile.SetDirection(v)                     // vf 0x188
    else: d = 0; curve += 1                            // no move this frame; overshoot dropped
else:
    loops += 1
    if loops < stack.MotionCurveLoops(1):              // 0x4bcf1c, uint
        if projectile+0x118 == 0: projectile ID (+0x1c0) = NewID()   // 0x578b18: can hit the same bloons again
        d = 0; curve = 0
    else:
        projectile.OnMovementEnd()                     // vf 0x1b0
        if TerminateAtEndOfCurve: projectile.Destroy() // vf 0x1a8
```

Each curve switch and loop restart costs one frame with no movement. Positions are absolute: start
plus the curve point, so the tower moving later does not move the projectile.

## `CTargetMovement` — homing (`"Type": "Target"`, movement type 8)
Used by the Monkey Sub, Seeking Bolt, heli rocket arrays, MOAB Assassin and the Ninja seeking shuriken.
Ported: BTD5-bot `btd5/sim/src/homing.rs`.

Fields. The factory is `CreateMovement` 0x3f7328, case at 0x3f7744. The ctor 0x5942a8 sets the defaults:
| JSON | field | read | default |
|---|---|---|---|
| `Speed` | +0x5c | float, scale 0.625 | 0 |
| `CutOffDistance` | +0x70 | float, scale 0.625 | −1 |
| `TurnSpeed` | +0x58 | float, **scale 0.625** (deg/s) | 0 |
| `TargetRange` | +0x50 | float, scale 0.625 | 0 |
| `SeekNewTarget` | +0x75 | bool | false |
| `TargetMode` | +0x68 | flag convertor (First 1, Last 2, Close 4, Strong 8) | 1 |
| `SeekAngle` | +0x54 | float, scale 1 (deg) | 0 |
| `TerminateOnNoTarget` | +0x74 | bool | false |
| `ActivateCutOffFromSpotter` | +0x76 | bool | false |
Other state: kept target +0x48, travelled +0x6c (0), spotter position +0x78/+0x7c, spotter range² +0x80.

Init (vf5 0x5945b4, from `FireAt`): `dir = d / sqrt(fma(dx,dx,dy·dy))` (if not 0). With
`ActivateCutOffFromSpotter` and an owner tower spotter (+0xd0 → +0x140): travelled = −1, spot = spotter
position, r² = `GetMaxWeaponRange(spotter)²`. It subscribes to the bloon Popped/Escaped/Upgraded events.
If `FireAt` had a target and **not** `SeekNewTarget`: the target is kept when
`fabs((double)AngleBetweenDeg(dir, target − pos)) <= (double)SeekAngle`.
`AngleBetweenDeg` 0x879e88: normalise both (when the length is not 0), `acosf(clamp(fma(ax,bx,ay·by), −1, 1)) · 180 / π`.

Update (vf6 0x5947c8):
```
if kept && (kept.popped || WasHitBy(kept, projectile)): kept = null
t = kept ?: AcquireTarget()                          // 0x594b88; the result is NOT stored in +0x48
if !t:
    if TerminateOnNoTarget: Destroy(); return        // no move
else:
    max = DegToRad(TurnSpeed · dt)                   // (x·π)/180
    want = atan2f(t.y − p.y, t.x − p.x)
    h = (float)atan2((double)dy, (double)dx); if h < 0: h += 6.2831855
    d = want − h; while d < −π: d += 2π; while d > π: d −= 2π
    c = d < −max ? −max : d; c = d > max ? max : c
    a = c + h (h computed again); wrap the same way
    len = sqrt(fma(dx,dx,dy·dy)); dir = (len·cosf(a), len·sinf(a))
s = stack.ProjectileSpeed(Speed) · dt               // stack +0x70
if travelled >= 0: travelled = s + travelled
elif ActivateCutOffFromSpotter && fma(sx−px, sx−px, (sy−py)²) <= r²: travelled = 0
pos = dir·s + pos; SetDirection(dir)
if 0 < cutoff && cutoff <= travelled: OnCutoff (vf 0x1b0); Destroy (vf 0x1a8)
```
AcquireTarget 0x594b88: `FindAllInRange(pos, TargetRange)` with the **weapon's** `TargetingFilter`
(`GetWeaponInfo` 0x3eed8c, info+0x10), plus an Exclude on status 0x400 (camo) when the projectile cannot see camo.
Each candidate must be not popped, not paused (+0x294), active (+0x295), not hidden, not `WasHitBy`, and
`fabs(AngleBetweenDeg(dir, b − pos)) <= SeekAngle`. The best by mode:
- First: max distance +0x320 (`best <= d`, start −1).
- Last: min distance (`d <= best`, start 1e37).
- Close: min `fma(dx,dx,dy·dy)`.
- Strong: max `GetRBE` (unsigned, start 0).
Ties go to the later bloon. Modes 3, 5, 6 and 7 return null.

Events and hits:
- `OnHit` (vf3 0x594574), called at the end of `OnHitBloon`: kept = null. With `ActivateCutOffFromSpotter`, travelled = 0.
- Popped (0x594460): if the bloon is the kept one, kept = the event's first child (null for none).
- Upgraded (0x5944a0, from regrow): kept = the new bloon.
- Escaped (0x5944e0 → vf4 0x594588): kept = null, travelled = 0 with `ActivateCutOffFromSpotter`, and
  Destroy with `TerminateOnNoTarget`.

## Projectiles fired on a hit (child `Projectile` collision tasks)
In `OnHitBloon` (0x57a07c) a child `Projectile` task is handled like any collision task: clone
(vf 0x180), `parent.vf57(child)` (0x586934), add to the task manager, then
`child.FireAt(hitBloon, parent.pos, parent.fireDir)` (vf 0x198). `fireDir` is +0x26c/+0x270, the
direction `FireAt` stored when the parent was fired (as passed, not normalised; random spread
rewrites it). vf57 copies the modifier stack (+0x170), +0x190, the weapon (+0xc8) and tower (+0xd0),
sets camo (+0x198) = `CanTargetCamo(child stack, parent camo)` (0x4bd13c) and the manager (+0x160).
The hit bloon is the child's `FireAt` target, so its movement `Init` gets it.

## GoToTarget — `CGoToTargetMovement` (movement type 4)
Glaive Ricochet's glaive (Boomerang 3/x). Object 0x68 bytes: +0x14 `Speed`, +0x18 `NextTargetRange`,
+0x1c/+0x20 target point, +0x24 `DestroyWhenNoTarget`, +0x28 a `CBloonTargetingFilter`, +0x60 bloon
manager. Ctor 0x58f360 zeroes all; clone vf2 0x58f470.
Factory (`CreateMovement` 0x3f79fc): `Speed` and `NextTargetRange` at scale 0.625, then
`DestroyWhenNoTarget`. **No filter rules are added**, so retargeting ignores camo.

- Init (vf5 0x58f6f8): with a target bloon: manager = proj+0x158 → +0xe0; point = the bloon's position.
- OnHit (vf3 0x58f4fc, from `OnHitBloon` with the hit bloon; skipped when the projectile is dead +0xd8):
  ```
  FindAllInRange(proj.pos, NextTargetRange) with the movement's (empty) filter
  best = 1e37 (0x7cf0bdc2)
  for b in found, in order:
      skip popped (+0x298), paused (+0x294), inactive (!+0x295), IsHidden, WasHitBy(b, proj)
      d = fma(bx − px, bx − px, (by − py)·(by − py))
      if d < best: best = d; pick = b                 // strict: ties keep the earlier bloon
  pick → point = pick.pos;  none → if DestroyWhenNoTarget: proj.Destroy() (vf 0x1a8)
  ```
  The point is fixed: the glaive flies to where the bloon was, not after it.
- Update (vf6 0x58f750):
  ```
  dx = point.x − px; dy = point.y − py; d = fma(dx, dx, dy·dy)
  if d <= 0.001: proj.OnCutoff() (vf 0x1b0); proj.Destroy() (vf 0x1a8); return
  len = sqrtf(d); if len != 0: dx /= len; dy /= len
  nx = px + (dx·Speed)·dt;  ny = dt·(dy·Speed) + py
  if fma(point.x − nx, dx, dy·(point.y − ny)) < 0: (nx, ny) = point    // overshoot
  proj.SetPosition(nx, ny) (vf 0x58)
  ```
  `Speed` is not folded through the modifier stack.

Ported in BTD5-bot `btd5/sim/src/go_to_target.rs`.

## RotateAroundTower — `CRotateAroundTowerMovement` (movement type 2)
Glaive Lord's glaives (Boomerang 4/x, weapon slot 1, `TotalAmmo` 1, cooldown 0). Object 0x28 bytes:
+0x14 angle, +0x18 `Offset`, +0x1c `Speed` (deg/s), +0x20 `InitialAngle`, +0x24
`TerminateOnCompletedRevolution`. Ctor 0x59369c, clone vf2 0x5936f8. Factory (`CreateMovement`
0x3f7b34) reads `Offset`, `InitialAngle`, `Speed` (all at scale 1, no 0.625), then the bool.
```
DirFromDegrees(a) (0x879e34) = (cos r · 1, sin r · 1), r = (a / 180) · 3.1415927
Init (vf5 0x593738):  angle = InitialAngle
                      pos = (Offset·cos + tower.x, Offset·sin + tower.y)       // fmul, then fadd
Update (vf6 0x5937a4):
    if proj dead (+0xd8): forget proj; return
    if proj.weapon (+0xc8) is null: OnCutoff (vf 0x1b0); Destroy (vf 0x1a8); return
    angle = fma(Speed, dt, angle)
    SetPosition(Offset·cos + tower.x, Offset·sin + tower.y)
    if TerminateOnCompletedRevolution and !(angle < InitialAngle + 360): Destroy   // no OnCutoff
```

## MoveToTouch — `CMoveToTouchMovement` (movement type 0x40)

Bloonsday Device / Pro laser. Ctor 0x591684 (target +0x18/+0x1c = screen size / 2, integer halves),
Clone 0x591780, factory 0x3f7cb0: `Speed` × 0.625 → +0x14. Init (vf5 0x5917c0): with a live
projectile, finds the "GameHudScreen" and increments its +0x24c (touch capture; the dtors decrement it).

Update (vf6 0x591884), when the projectile is not dead:
```
target(+0x18) = tower(+0xd0).touch(+0x21c)               // 8 bytes, every update
dx = tx - x; dy = ty - y
len = sqrtf(fmadd(dx, dx, dy*dy))                         // 0x821d80
if len != 0: dx /= len; dy /= len
nx = (dx*speed)*dt + x;  ny = dt*(dy*speed) + y
if fmadd(tx - nx, dx, dy*(ty - ny)) < 0: SetPos(tx, ty)   // overshot: fcsel mi
else:                                     SetPos(nx, ny)
```
Tower +0x21c is the touch point: `CBaseTower` ctor (0x4b67e8) stores `(screen w · 0.5, screen h · 0.5)`;
the HUD writes the player's touch there and sets +0x2ec, which the co-op sync sends as
`touch − tower position`.

Port: BTD5-bot #107 (`move_to_touch.rs`, `Tower::touch`, `Sim::set_touch`).

## ReturnToSender — `CReturnToSenderMovement` (movement type 0x20) and `CHarpoon` (task 16)

MOAB Takedown's harpoon (`"Type": "Harpoon"`) and the Bloonchipper's suction projectiles. Ctor 0x5923ac
(+0x78 = 10.0, +0x74 = 1.0), Clone vf2 0x592534. Factory: `CWeaponFactory::CreateMovement` (0x3f7328), the case at 0x3f7d30:

| Key | Field | Read |
|---|---|---|
| `Speed` | +0x48 | float × 0.625 |
| `ReturnSpeed` | +0x4c | float × 0.625 |
| `TargetShouldFaceWeapon` | +0x70 | bool |
| `TargetSize` | +0x74 | float × 1; present also sets +0x78 = 1.0 and +0x71 = 1 |
| `StartOnTarget` | +0x72 | bool |

State: +0x50 direction, +0x58 origin, +0x60 returning, +0x68 target bloon.

Init (vf5 0x592694): subscribes to `CBloonPoppedEvent`, `CBloonUpgradedEvent`, `CBloonEscapedEvent`;
origin = the projectile position; target = the `FireAt` target; the target's paused flag (+0x294) = 1
(the only write of +0x294 in this class; nothing here clears it). With `StartOnTarget`: projectile SetPos
to the bloon, projectile OnHitBloon (vf60) on it, then hook.

Hook (0x5928bc):
```
dir = origin - pos; len = sqrtf(fmadd(dx, dx, dy*dy)); if len != 0: dir /= len
returning = 1; bloon.drawLayer(+0x28c) = 4
if TargetShouldFaceWeapon and bloon type flag >= 0x2000: bloon rotation = deg(atan2(dir)) (+2π if < 0) + 90   // visual
```

Update (vf6 0x5929b8), skipped when the projectile (+8) is null or dead (+0xd8):
```
if target == null: projectile.Destroy (vf 0x1a8); return
if !returning: dir = unit(target - pos)                      // same fmadd/sqrtf as the hook
v = returning ? ReturnSpeed : Speed
s8 = (dir.x*v)*dt; s9 = dt*(v*dir.y)
projectile.SetPos(s8 + x, s9 + y)
if !returning:
    d = target - newpos
    if fmadd(dx, dx, dy*dy) <= r78^2: hook                   // b.ls
    elif fmadd(dir.x, dx, dy*dir.y) <= 0: hook               // passed it (b.hi returns)
    return
bloon.SetPos(bloon + (s8, s9))
if fmadd(ox - px, s8, s9*(oy - py)) <= 0: bloon.SetPos(origin)
d = origin - newpos
end = +0x71 ? fmadd(dx, dx, dy*dy) <= r74^2 : fmadd(dir.x, dx, dy*dir.y) <= 0
if end:
    if !StartOnTarget: projectile vf54 (0x1b0)
    projectile.Destroy
```
All tests are `fcmp` + `b.hi`/`b.ls`, so NaN never hooks or ends.

Observers (Popped 0x5925d0, Upgraded 0x592610, Escaped 0x592650 and their thunks vf7/vf8/vf9): when the
event's bloon is the target, vf4 (0x592674) clears +0x68 and Destroys the projectile.

`CHarpoon` (ctor 0x572b34, a `CProjectile`; task factory case 0x10 in 0x3ef814):
- FireAt (vf51 0x573094): stores origin (+0x2a8) and target (+0x2b0); no target → Destroy.
- OnHitBloon (vf60 0x57328c): pierce bookkeeping and the MOAB hit list only; no collision tasks.
- Its update does not run collisions; the subtasks fire through vf54 (0x573420): every enabled subtask
  is fired at the bloon's position with the bloon as target (MOAB Takedown: Plasma 20000, MultiLayerDamage
  Kill, Effect).
- vf3 0x573540: visuals.

Paused bloons: `CBloon::Update` (0x449144) does nothing (no time alive, effects or movement); every target
search, `TestProjectileHit` and DamageSpread skip them.

Port: BTD5-bot #109 (`harpoon.rs`, `Bloon::paused`). Assumed: a non-harpoon `StartOnTarget` projectile
(Bloonchipper) runs the plain `OnHitBloon` at Init; its suction statuses are not simulated.

## BeeMovement — `CBeeMovement` (movement type 0x80)

Bee Keeper bees. Ctor 0x58b830, Clone 0x58b9ac. In `CreateMovement` (0x3f7328): `Speed` × 0.625 → +0x48,
`ReturnSpeed` × 0.625 → +0x4c. State: +0x50 direction, +0x58 origin, +0x60 target, +0x68 initialised,
+0x6c state (0 seek, 1 attached, 2 return).

Init (vf5 0x58be24, from `FireAt`): the first time only, subscribe to Popped/Escaped/Upgraded and
origin = position; every time, target = the `FireAt` target, `dir = unit(fire dir)`
(`sqrtf(fmadd(dx, dx, dy*dy))`, left as is when 0).

Update (vf6 0x58bfc4), skipped when the projectile is null or dead:
```
s = (0, 0)
if target == null: state = 2
else:
    if state == 0: dir = unit(target - pos); s = (dir * Speed) * dt        // vector fmul, then fmul by dt
    if state == 1: projectile.SetPos(target)
if state == 2:
    s = ((dir.x * ReturnSpeed) * dt, (ReturnSpeed * dir.y) * dt)
    if fmadd(dir.x, ox - px, (oy - py) * dir.y) <= 0:                  // before this move; b.hi skips
        weapon(+0xc8).shotCount(+0x120) -= 1; projectile.Destroy
projectile.SetPos(s + pos)
```
OnHit (vf3 0x58bcc8), on the target while alive: state 1, `dir = (0, 1) / sqrtf(1)`, projectile vf 0x1b0.
vf4 (0x58bd74): target = null, `dir = unit(origin - pos)`, state 2, projectile `FireAt` target (vf 0x1c0) = null.

Events: Popped (vf7 0x58ba18) / Upgraded (vf9 0x58bb50) of the target:
```
new = event first child / new bloon
if new:
    target = new
    if projectile type (+0x118) == 0 and !(new.status & 0x20000):          // not BeeSting'd
        projectile pierce (+0x228) = 1; SetPos(old bloon pos)
        FireAt(old pos, dir (0,0), target new)                             // vf 0x198
        OnHitBloon(new)                                                    // vf 0x1e0: stings it, attaches
        ApplyStatus(new, CBeeTarget, force 0)
        return
vf4
```
Escaped (vf8 0x58bc88): vf4. A popped bloon's children inherit its BeeSting (`PopBloon` clones every
status), so after a pop the bee normally flies home; it moves on after a regrow.

`CWeapon::Fire` (0x53228c) returns at once when `MaxShots` (+0x11c) is not 0 and the shot count (+0x120) is
at or above it, else counts the shot. The bee's return (0x58c170) is the only decrement of +0x120 in the
binary, so the Bee Keeper keeps at most `MaxShots` bees out.

Port: BTD5-bot #112 (`bee.rs`).

## BeeSwarmMovement — `CBeeSwarmMovement` (movement type 0x100)

Bee Keeper Pro's Swarm ability (`BeeKeeperPro/Swarm.weapon`: MultiFire 100 × RandomFire Range 100 ×
`Projectile` with `CollidesOnlyWithTarget`, NumPersists 1, TerminateOnZeroPersists false, a BeeSting
subtask). Ctor 0x58cbec. In `CreateMovement` (0x3f7654): `Speed` × 0.625 → +0x48 (ctor 0), `TargetRange`
× 0.625 → +0x60 (ctor 10). State: +0x4c/+0x50 direction, +0x58 target, +0x64 subscribed, +0x68 state
(0 wander, 1 seek, 2 attached), +0x6c lifetime, +0x70 elapsed, +0x74 wander timer.
Vtable (0xb18738): +0x10 Clone 0x58cd70, +0x18 OnHit 0x58d1dc, +0x20 Reset 0x58d278, +0x28 Init 0x58d284,
+0x30 Update 0x58d394; vf10 0x58da20 returns &target.

Clone (vf2, called by `CProjectile` vf48 0x579300 when the projectile is cloned to be fired): with the
source projectile's weapon (+0xc8) and tower (+0xd0), four tower-RNG draws (0x4b98c4), `u = (float)r · 2^-31`:
```
lifetime = (float)((r & 3) + 7)                        // 7..10 s
timer    = (float)((double)(u * 0.8f) + 0.2)            // 0.2 is a double (0x249b50)
dir.x    = fmadd(u, 2, -1);  dir.y = fmadd(u, 2, -1)    // not normalised
```
Without them: lifetime 8, timer 0.2f, dir (0, 0). Init (vf5) only subscribes to Popped/Escaped/Upgraded once.

Update (vf6 0x58d394):
```
elapsed = dt + elapsed; timer = timer - dt
if !(elapsed < lifetime): projectile vf 0x1b0, Destroy (vf 0x1a8)
if projectile null or dead: return
step = ((dir.x * Speed) * dt, dt * (Speed * dir.y))
if target == null:
    if !(timer > 0): dir.x, dir.y, timer re-rolled as in Clone (tower +0xd0 RNG)
    SetPos(step + pos); rotation; FindNearestTarget
elif state == 2: SetPos(target pos)
elif state == 1:
    d = target - pos; len = sqrtf(fmadd(dx, dx, dy*dy)); dir = len == 0 ? d : d / len
    SetPos(step + pos)
    if fmadd(dir.x, tx - nx, (ty - ny) * dir.y) < 0: SetPos(target pos)      // overshoot
```
FindNearestTarget (0x58d724): `FindAllInRange(pos, TargetRange)` (0x500bf4) with a `CBloonTargetingFilter`
of exclude rules: status 0x400 (camo) unless `CanSeeCamo`, status 0x10000 (BeeTarget), status 0x20000
(BeeSting), type 0x100 (Lead). Skip `WasHitBy(projectile)` (projectile passed only when type +0x118 == 0),
hidden, popped (+0x298), paused (+0x294), inactive (+0x295); closest `fmadd(dx, dx, dy*dy)`, strictly less,
from 1e37. Found: target = it, `ApplyStatus(CBeeTarget, force 0)`, state 1, and for a type-0 projectile
pierce (+0x228) = 1 and `FireAt` target (+0x280) = it.

OnHit (vf3 0x58d1dc), on the target while alive: state 2, `dir = (0, 1) / sqrtf(1)`. No vf 0x1b0 (unlike
BeeMovement). Reset (vf4 0x58d278): target = null, state 0; the projectile's +0x280 stays, so with
`CollidesOnlyWithTarget` it hits nothing until the next search.

Events: Popped (vf7 0x58cec4) / Upgraded (vf9 0x58d030) of the target:
```
new = event first child / new bloon
if new:
    target = new
    if projectile type == 0 and !(new.status & 0x20000):
        pierce = 1; SetPos(new pos); FireAt(new pos, (0,0), new)      // vf 0x198
        OnHitBloon(new); ApplyStatus(new, CBeeTarget, force 0); return  // state kept
elif state == 2: projectile vf 0x1b0, Destroy                         // its bloon is gone
Reset
```
Escaped (vf8 0x58d19c): Reset. A wandering bee still hits any bloon it touches while it has pierce (its
`FireAt` target is null at first), stinging it without attaching.

Port: BTD5-bot `swarm.rs`. Assumed there: the template projectile has weapon and tower set, and subtask
templates are shared between task clones (copy ctor 0x586600 copies the list pointer +0x190), so the four
Clone draws happen once per bee, right before `FireAt`.

## RayIntersect — `CRayIntersectionTask` (Ray of Doom; task type 11, ctor 0x57d5f4)

`DartlingGun/RayOfDoom.weapon`: `TargetRange 1000`, `CooldownTime 1/30`,
`CanFireWithNoTargetsAndRoundInProgress`, one `RayIntersect` task with a `Damage` subtask (Plasma, 1).
No JSON fields of its own. Fire (vf51 0x57d614), args `(x0, y0, dx, dy)` from `CWeapon::Fire`'s aim:
```
R = tower.ModifierStack.TargetRange(weapon.TargetRange +0x170)        // stack vf 0x28
cand = CBloonManager::FindAllInRange(x0, y0, R, bloonManager, out)    // 0x400bf4, grid order
hits = []
for b in cand:
    lo = b.vf 0x1a0() ; hi = b.vf 0x1a8()     // min / max corner (vec2); only .y is used
    adj = TypeFlag(b) >= 0x2000 ? -20.0 : -3.0                         // MOAB class
    if CBloon::IsHidden(b): continue                                    // 0x4496e8
    R  = TargetRange again (same getter)
    ex = x0 + dx*R ; ey = y0 + dy*R                                      // fmul, fadd
    r  = (hi.y - lo.y) + adj                                             // the full height, used as a radius
    fx = x0 - b.x ; fy = y0 - b.y
    Dx = ex - x0 ; Dy = ey - y0
    a  = fmadd(Dx, Dx, Dy*Dy)
    c  = fmadd(fx, fx, fy*fy) ; c = fmsub(r, r, c)    // c - r*r, fused
    h  = fmadd(fx, Dx, Dy*fy) ; bq = h + h
    disc = fmadd(bq, bq, (a * -4.0) * c)
    if disc < 0: continue                                                // b.mi
    sq = (float)sqrt((double)disc)                                       // 0x821e44
    t1 = (sq - bq) / (a + a) ; t2 = (-bq - sq) / (a + a)
    if t1*t2 < 0 or 0 <= t1 <= 1 or 0 <= t2 <= 1: hits.push(b)
for sub in GetSubtasks(task):                    // 0x3eebdc
    for b in hits:                               // a fresh clone (vf 0x180) per bloon, registered with the
        clone.Fire(x0, y0, dx, dy, b)            // task manager (systems+0xe8 vf 0x10), then fired at b
    delete sub
Terminate
```
* The ray is the segment from the tower to `R` along the aim, and it hits **every** bloon it touches, with no
  pierce limit and no camo test of its own (eligibility is `FindAllInRange`'s: not popped, not paused, active,
  within `R + HitAddon` of the origin, and the bloon manager's filter).
* The "radius" is the bloon's whole on-screen height (`scale² · raw height`, the y counterpart of the width in
  `bloons.md`) minus 3, or minus 20 for MOAB-class bloons. `t1*t2 < 0` means the origin is inside the circle.
* Update (vf3 0x57db28) and vf55 (0x57db2c) are empty: the task ends inside `Fire`.
* Rate: one ray every 3 ticks (`towers-and-timing.md` §3).

## Destroy and terminate tasks — `CProjectile::Destroy` (vf 0x1a8, 0x57a5a8)
```
if dead (+0xd8): return
if TasksToProcessOnTerminate (+0x1f8) not empty and
   (!OnlyFireTerminateTasksOnZeroPersists (+0x238) or pierce (+0x228) == 0):
    for t in GetIndexedSubtasks(+0x1f8) (0x579aa4):
        vf57(t) (0x586934 setup); add to the task manager
        t.FireAt(target (+0x280), pos, fireDir (+0x26c))     // vf 0x198
dead = 1
```
Shipped terminate tasks: AreaOfEffect (Spike Mines, darts), RestoreAmmo (Glaive Lord), MultiFire
(Whirlwind), StatusEffect (Bloonchipper), Collectable (Bloon Trap), Effect.

## OnCutoff — `CProjectile::OnCutoff` (vf54, slot 0x1b0, 0x57a49c)
Called by the movements when they end: `CForwardMovement::Update` at `0 < cutoff <= travelled`
(then Destroy when `TerminateOnCutOffEnd`), the MotionCurve end (then Destroy with
`TerminateAtEndOfCurve`), GoToTarget arrival, the homing (`Target`) cutoff, RotateAroundTower with
no weapon, BeeMovement on its hit, BeeSwarm expiry, and ReturnToSender's return (unless
`StartOnTarget` +0x72; `CHarpoon` overrides the slot with 0x573420).
```
if CollisionType (+0x22c) & 4:            // "None" (CWeaponFactory category 3: Once 1, Continual 2, None 4)
    for t in GetSubtasks(+0x160) (0x3eebdc):   // enabled children
        vf 0x1c8(t)  (setup from the projectile); add to the task manager (+0x158 -> +0xe8, vf 0x10)
        t.FireAt(target (+0x280), pos (vf 0x108), fireDir (+0x26c))     // vf 0x198
+0x28b = 1                                  // "past cutoff": OnlyCollidePastCutOff projectiles may now hit
```
A projectile with no collisions does its work here: **Cluster Bombs' bomblets** (Forward, cutoff
100, child AoE range 60 + a visual Effect) and **Cleansing Foam's shot** (MotionCurve, child
Effect that lays the puddle). Ported: BTD5-bot `fire_cutoff` (before this the sim set +0x28b only,
so neither worked). Assumed in the port: it fires once per projectile, which holds for every
shipped None projectile (all are destroyed right after it).

## Effect — `CEffectTask` (task type 8; ctor 0x570a84 compound sprite / 0x570b44 sprite)
A sprite task; only its subtasks matter to the game. Fields (factory case in 0x3ef814):

| JSON | field | reader | default |
|---|---|---|---|
| `Duration` | +0x1b8 | `TryReadFloat` 0x37b370 at 0x3f4794 (scale 1 assumed; no scale change found in the case) | −1 |
| `Position` | +0x1bc/+0x1c0, flag +0x1d2 | | |
| `Scale` | +0x1c4 | | 1.0 |
| `LoopCount` | +0x1cc | | 1 |
| `LoopForever` | +0x1d0 | bool | false |
| `UseDirection` | +0x1d1 | bool (0x3f462c) | false |
| `AppliedToTower` | +0x1d3 | bool | false |

- Clone vf48 0x570de8; vf55 0x570fa4; vf58 0x57151c; vf4 0x57153c (not traced).
- **Fire** vf51 0x570fe8: `SetPos(pos)` (or `Position` when +0x1d2). With `UseDirection` the sprite
  angle (+0xbc) is `deg(a) + 90`, `a = (float)atan2((double)dy, (double)dx)` (0x821e80),
  `+ 6.2831855` when negative, `deg(x) = (x * 180) / π` (0x821f10).
- **Update** vf3 0x571408: the sprite update first; a compound sprite whose timeline ends counts
  `LoopCount` down and at 0 calls vf53. Then `if 0 < duration && !dead: duration -= dt; if
  duration < 0: duration = −1; vf53()`.
- **FireSubtasksAndDestroy** vf53 (slot 0x1a8) 0x5712dc: for each enabled subtask (0x3eebdc from
  +0x160): vf 0x1c8(effect, t), add to the task manager, `t.FireAt(pos, DirFromDegrees(angle +
  −90.0, 1.0) (0x879e34), target null)`; then dead.

Shipped effects with subtasks: Cleansing Foam (`OnCutoff` child, Duration 0.3, UseDirection → the
puddle projectile), Bloon Trap (RandomFire child, Duration 0.2 → `RBEProjectile`), Bloonberry Bush
Pro creepers (RandomFire child, Duration 0.15 → projectile). Every other Effect only draws.
Ported: BTD5-bot `effect.rs` (Duration path only; the timeline/LoopCount end is not modelled; for
Bloon Trap and Cleansing Foam the timeline `StageLength` equals `Duration`, so the game may end
them up to a tick earlier). Not ported: `RBEProjectile` (Bloon Trap), MultiFire → RandomFire
children (Bloonberry), `Position`, `AppliedToTower`.

## Round end and tower removal — `CProjectile`'s observers
`CProjectile` derives from `CWeaponTask`, `CObserver<CRoundEndedEvent>` (+0x1a0) and
`CObserver<CTowerRemovedEvent>` (+0x1b0) (typeinfo 0xb16818).

Factory fields (common projectile part of 0x3ef814): `RemoveOnRoundEnd` +0x235 (bool, 0x3f3bfc),
`GrowsOnRoundEnd` +0x236 (bool), `TerminateOnTowerRemoved` +0x237 (bool), `AmountToGrow` +0x23c and
`MaxGrowth` +0x240 (int reader 0x3799ac). The ctor zeroes all of them.

**OnRoundEnded** (thunk 0x579644 → vf58 0x5795c4):
```
if GrowsOnRoundEnd: pierce(+0x228) = (u32)(pierce + AmountToGrow) > (u32)MaxGrowth ? MaxGrowth : pierce + AmountToGrow
if (TerminateOnZeroPersists(+0x234) and pierce <= 0) or RemoveOnRoundEnd:
    if systems(+0x158)->+0x188->+0x80 != 1: Destroy()        // vf 0x1a8
```
Unlimited pierce (−1) with `TerminateOnZeroPersists` is destroyed too. Shipped `RemoveOnRoundEnd`:
Spike Factory piles, MOAB-SHREDR, Cleansing Foam, the Bloon Trap. `GrowsOnRoundEnd`: Bloonberry Bush
tendrils. The `+0x80 == 1` state was not identified (it sits on the co-op object).

**OnTowerRemoved** (thunk 0x579598 → vf59 0x579570): with `TerminateOnTowerRemoved` and the event's tower
equal to +0xd0, Destroy. Shipped: Glaive Lord, Bloonberry Bush.

Ported: BTD5-bot `round_end_projectiles`, `tower_removed`. Before this, the sim kept these
projectiles across rounds.

## Bloon Trap — `CRBELimitedProjectile` (task `RBEProjectile`, 31) and `CTrapBloonTask` (32)
`CRBELimitedProjectile` (ctor 0x57b0fc / 0x57b13c; factory case 0x3f3670) reads the projectile
fields plus `MaxRBE` (int, +0x2a8, default 0). The captured count +0x2ac (uint) starts at 0. It
overrides two slots:

- **OnHitBloon** vf60 0x57b428 (`CProjectile`'s is 0x57a07c). It has no pierce, cutoff or block logic:
```
if count != MaxRBE and typeFlag(b) < 0x2000 and typeFlag(b) != 0x1000 (Golden):
    if count <= MaxRBE (unsigned):
        count += GetRBE(b)                        // 0x448c40: definition +0x3c
        for t in collision tasks (+0x290):
            clone (vf 0x180), setup (vf 0x1c8), add to manager, t.FireAt(pos, fireDir, b)
            0x57a380(t, b, &lead, &frozen)        // block test, result unused
        if MaxRBE <= count: Destroy(); return
    if CollisionType == Once and typeFlag >= 0x2000: record b (unreachable after the filter)
    movement(+0x168).vf 0x18(b)
```
- **Destroy** vf53 0x57b69c: always fires the terminate tasks (no dead or zero-pierce test), with a
  null target. A `CCollectableTask` among them first gets `MoneyRange` (+0x1b4/+0x1b8) = `(float)count`
  (`ucvtf`). Then dead = 1.

`CTrapBloonTask` (ctor 0x5859ec: `RemovesBloon` +0x199 = 0; Clone vf48 0x585ab8), **Fire** vf51
0x585a10:
```
if target and tower(+0xd0) and RemovesBloon:
    tower.vf 0x198(GetRBE(b), b)                  // pop credit
    b.givesCash(+0x299) = 0 ; b.paused(+0x294) = 1
    b.TakeDamage((float)(u32)GetRBE(b) * 2000.0, 8 (Plasma), ignoreImmunity 1)
Destroy()
```
The trap's collision tasks are `[MultiLayerDamage Kill, TrapBloon, 2 Effects]`, so the overkill
leaves no children. Its terminate tasks are `[Effect, Effect, Collectable]`. The collectable
(ClickOnly, 15 s, GivesCashWhenExpired) pays the captured RBE. When it is collected,
`CCollectableTask::FireSubtasks` (0x56bfc8) fires **every** enabled subtask (it formats the
TextEffect's text from the cash), including `RestoreAmmo {SlotIndex 3, Amount 1}`, which re-arms
the trap weapon (TotalAmmo 1). Chain: weapon → RandomFire → Effect (0.2 s) → RBEProjectile.

Ported: BTD5-bot `on_hit_rbe`, `CollisionTask::TrapBloon`, collectable `restore`. Not simulated:
tower pop counts, and the visual subtasks.

## RestoreAmmo — `CRestoreAmmoTask` (task type 28)
Ctor 0x5804f8 (`SlotIndex` default 2), clone vf48 0x580548. Factory 0x3f0e24: `Proxied` → +0x199,
`Amount` → +0x19c (int), `RoundRobin` → +0x1a0, `SlotIndex` → +0x1a4 (+0x1a1 = it was present).
`Fire` (vf51 0x5805b0): if the task has a tower (+0xd0) and `Amount != 0`: with `Proxied` and the
unit is a `CAircraft`, use its owner (+0x3d0); apply (0x580624); then Destroy itself.
```
apply(tower):                                      // slots: tower+0x1e0, weapon = 0x4befc4(slot)
  if !SlotIndexSet:
      k = first slot with a weapon whose active flag (+0x40) is set, else 0
      if RoundRobin:
          full = bitset(nslots, 0)
          loop:
              if Amount < 1: break
              w = weapon(k)
              if w.Remaining (+0xf8) < w.Total (+0xf4): w.Remaining += 1; Amount -= 1
              else: full[k] = 1
              if no zero bit in full (0x5808b0 find-first-zero): break
              k = (k + 1) % nslots
      else: weapon(k).Remaining += Amount           // no cap
  else:
      if nslots <= SlotIndex: return
      w = weapon(SlotIndex); if w.Total <= w.Remaining: return
      w.Remaining += Amount
```
So each Glaive Lord glaive, after one revolution, gives one ammo back to the glaive weapon (the
boomerang slot has `TotalAmmo` −1, so it counts as full), and the weapon throws a new pair.
Ported in BTD5-bot (`rotate.rs`, `projectile::fire_terminate`, `Sim::restore_ammo`).

## Not yet decompiled
targeting filters (First/Last/Strong/Close), weapon firing cadence.
