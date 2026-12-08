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
step   = normalize(direction) * speed * dt
pos   += step
if rebound:                                         // off the play-area edges
    clamp pos to playArea inset by radius; negate the matching direction component
travelled += |step|
if cutoff > 0 and travelled >= cutoff: OnCutoff(); if terminateAtCutoff: destroy
baseSpeed *= speedDecay                             // PER UPDATE, not per second
```
Defaults: speed 0, speedDecay 1.0, cutoff −1 (none), terminateAtCutoff true.
JSON (`CreateMovement` 0x3f7328, `Forward` case 0x3f73e4): `Movement { Type: "Forward", Speed (+0x14),
CutOffDistance (+0x1c), SpeedDecay (+0x18), KeepOnScreen, KeepOnScreenBuffer, TerminateOnCutOffEnd
(+0x32), Direction }`. `Speed` and `CutOffDistance` are read at scale 0.625 (towers-and-timing §0).
The field called acceleration above is `SpeedDecay`; no file uses an `Acceleration` key.
**Sim note:** acceleration is frame-based, so the simulator must use the game's tick.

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

### Aim (`CWeapon::Fire` 0x53228c)
Launch point = tower weapon origin (0x4b7cec: tower pos + tower offset (+0x290/+0x294) rotated by facing
+0x298), plus the weapon `LaunchOffset` rotated by `+0x114 + facing·π/180` when nonzero. Direction =
target position − launch point; `ForwardFiring` uses `(cos, sin)` of `facing − 90°` instead.
`FireAt` (0x5796c8) may add random spread (+0x248, width +0x24c) from the tower RNG.

## Hit test — `CBloonManager::TestProjectileHit` (0x403268)
Skip the bloon unless **all** hold:
- projectile collision type ≠ 4 (none)
- bloon not popped (`+0x298`), not paused (`+0x294`), active (`+0x295`), not hidden
  (`CBloon::IsHidden` 0x4496e8, e.g. underground)
- bloon not camo (status `0x400`) **or** projectile can see camo (`CProjectile::CanSeeCamo` 0x5869c8)
- projectile not "collides only with target", or this bloon is its target (ID match)
- `projectile.excludedStatusMask (+0x230) & bloon.statusFlags (+0x27C) == 0`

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

## Area of effect — `CAreaOfEffectTask` (fire vf51 0x565110)

Used by 70 weapon tasks: bomb explosions, Ice Tower freezes, Monkey Village/Engineer pulses, and others.
JSON fields:

| key | field | default (ctor 0x5650d0) |
|---|---|---|
| `Range` | +0x19c (× 0.625, towers-and-timing §0) | 0 |
| (unnamed) | +0x1a0 | 1.5 |
| task lifetime | +0x1a4 | 1.5 s |
| `MaxTargets` | +0x1a8 (int) | not set by the ctor |
| `UseRangeModifier` | +0x1ac | false |
| `CanHitLead` | +0x1ad | true |

Fire `(x, y, dx, dy)`:
```
SetPosition(x, y)
filter = copy of the task's filter (GetWeaponInfo 0x3eed8c → +0x10), as a CBloonTargetingFilter
if !task.CanSeeCamo (+0x198, 0x5869c8):  filter.AddRule(kind 1, property 2 status, 0x400)   // no camo
if !CanHitLead:  filter.AddRule(kind 1, property 1 type, 0x100)     // no Lead
                 filter.AddRule(kind 1, property 1 type, 0x1000)    // and no Golden
bloonManager.filter = &filter
r = UseRangeModifier ? TargetRange(task stack +0x28, Range) : Range
list = FindAllInRange(x, y, r, manager)     // 0x400bf4: grid A cells (columns outer), then off-grid;
                                            //   in range = fmadd(dx,dx,dy²) <= (HitAddon + r)²
bloonManager.filter = default
subtasks = GetSubtasks(info, task)          // 0x3eebdc
for each subtask template:
    if MaxTargets == 0 or list is empty: delete the template, next
    for i in 0 .. : (stops at min(len(list), MaxTargets); MaxTargets −1 = no cap)
        t = clone(template); register; t.FireAt(x, y, dx, dy, list[i])   // vf 0x198
    delete the template
```
`Update` (vf3 0x565448): `lifetime −= dt`; at `<= 0` the task ends (vf 0x1a8). The AoE fires only
once, when it is created.

* **`MaxTargets` takes the first N in grid order, not the nearest N.** Grid order is grid A cells,
  columns then rows, each cell list sorted by distance along the path (descending). After that
  comes the off-grid list. Bloons in a lower-left cell are hit before closer bloons in a later cell.
* Each subtask template is applied separately, so with several subtasks (Damage, StatusEffect), the
  first subtask is applied to every chosen bloon, then the next subtask, and so on. Each one picks
  from the same list.
* `CanHitLead: false` also excludes **Golden** bloons.

## Not yet decompiled
Other movement types (GoToTarget, Target, ReturnToSender, MotionCurve, RotateAroundTower),
AreaOfEffect `Operation: SelectByType` (not read by the fire code above).
