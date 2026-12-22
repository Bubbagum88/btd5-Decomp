# Aircraft movement — Heli Pilot and Monkey Ace (Android 4.8)

Addresses are image offsets. Source: `CAircraft::Update` (vf3 0x4b3240), which runs
`CBaseTower::Update` (0x4b7da0, weapons) first and then the movement `CAircraft::Move`
(0x4b3268). Aircraft live in the aircraft manager (systems +0x108, game-loop.md).

The flight mode is at `+0x2f8` (tower factory category 3: FollowPath 0x1, Patrol 0x2,
FollowPlayer 0x4, LockInPlace 0x8, RedeployTower 0x10, Pursuit 0x20). The base speed is at `+0x3dc`.

## Steering target per mode

| mode | target point `T` |
|---|---|
| Patrol 0x2 | `+0x368` (index `+0x378` = 0) or `+0x370` (index 1). When `d² < 400` (within 20 units), the index flips 0 ↔ 1 |
| FollowPlayer 0x4, LockInPlace 0x8 | the point at `+0x338` |
| Pursuit 0x20 | the chosen bloon (`+0x3b0`), see below |
| RedeployTower 0x10 | the tower being carried (Chinook), see below |
| FollowPath 0x1 | its own path-following code (below); it skips the step |

`(dx, dy) = T − pos`, or (0, 0) when there's no target.

### Pursuit (0x20)
With no bloon chosen, the aircraft picks one once, and keeps it until it is cleared:
`FindFirstAnywhere-on-grid-B` (0x4011b4: the off-grid list of grid B, then all 24×16 grid-B
cells, furthest along the path, ties → higher RBE, no range). It uses a temporary filter that
rejects:
* property 0x40 (0x4496c8: non-MOAB and path state bit 0x08, i.e. underground),
* property 0x80 (`IsHidden` 0x4496e8),
* Camo status 0x400, unless the tower's stack `CanTargetCamo` (0x4bd13c) is set.

With a bloon:
```
dist = sqrtf(dx² + dy²)
c    = clamp((double)(40 − dist), 0.1, 0.5)      // 0x821ea4, in double
off  = (float)(1 / c) * 4.8
dx += off; dy += off                              // the same offset on both axes
```
So the heli aims slightly to the lower-right of the bloon, by 9.6 to 48 units, and the offset is
largest when it is far.

### Separation (FollowPlayer/LockInPlace, RedeployTower, Pursuit — not Patrol), 0x4b464c
If the aircraft manager holds more than one aircraft, each other aircraft `o` with
`d² = |pos − o.pos|² < 7000` (≈ 83.7 units) adds `(pos − o.pos)/|·| × 100 / |·|`. With `n` of them,
the aircraft is shifted by `((sum / n) × 35) × dt` (vf 0x88 = `MoveBy` 0x361150, `pos = shift + pos`)
**before** the step below. Exact: `d² = fma(vx, vx, vy·vy)`; per neighbour `u = v / sqrt(d²)` (kept
as `v` when the length is 0), `sum += (u · 100) / sqrt(d²)`.

**Patrol skips it**: its case (0x4b3478) jumps straight to the step at 0x4b35d8, past the call
at 0x4b35d0. The Patrol index flip is `(i + 1) mod 2` (signed); an index other than 0/1 steers
by (0, 0).

Jump tables (read from the binary): `Move` (0x4b32b4, mode − 1): 1 → 0x4b3390 FollowPath,
2 → 0x4b3478 Patrol, 4/8 → 0x4b32b8 point, 0x10 → 0x4b34a4 Redeploy, 0x20 → 0x4b32d8 Pursuit.
`TurnToTarget` (0x4b47f8, mode − 2): 2 → patrol point, 4/8 → +0x338, 0x20 → the bloon (no
offset), 0x10 → (0, 0).

Pursuit details: the pick tick steers by (0, 0) (separation still runs). `FindFirstAnywhere`
(0x4011b4) walks grid B: the off-grid list (+0x3080) keeps its first eligible bloon, then each
of the 24 × 16 cells (columns outer) the first bloon that is better (`dist > best.dist`, or equal
and `GetRBE` (0x448c40) higher, unsigned) and eligible; eligible = !popped (+0x298), !paused
(+0x294), active (+0x295), filter (0x43920c). The clamp 0x821ea4 is `x > lo ? x : lo`, then
`< hi ? : hi`, in double. The play-area clamp 0x456b70 uses the float version 0x821dcc per axis.

## Step (all modes except FollowPath)
```
speed = (mode == Pursuit) ? AircraftSpeed(stack vtable +0x68, +0x3dc) : +0x3dc
d2    = dx² + dy²
step  = d2 < speed ? d2 : speed          // min of the SQUARED distance and the speed
len   = sqrtf(d2); if len != 0: (dx, dy) /= len
new   = (dir * dt) * step + pos          // vector fmul, fmul, fadd
clamp new to the play area (0x456b70: x in [+0x48, +0x4c], y in [+0x50, +0x54] of the map)
SetPosition(new)
```
Because the step is capped by `d²` and not by `d`, the aircraft slows down only within 1 unit of
the target. Above that it keeps full speed and can overshoot by up to `speed × dt` each tick.

## Turning (0x4b47ac), when `RotatesToTarget` (+0x219)
```
a     = (float)atan2((double)dy, (double)dx), + 6.2831855 if < 0       // toward T, not the offset point
cur   = DegToRad(angle(+0xbc) + −90)
delta = wrap(a − cur) into [−π, π]                                     // repeated ±2π loops
max   = (dx² + dy² >= 7000) ? dt * 4.25 : 0                            // rad
delta = clamp(delta, −max, max)
angle = RadToDeg(wrap(delta + cur)) + 90
```
It turns at most 4.25 rad/s, and **only while farther than ≈ 83.7 units** from its target. Close
to the target it doesn't turn at all.

## RedeployTower (0x10)
It flies to the tower with handle `+0x340` (looked up by 0x440a60). Within 20 units it picks the tower up:
flags `+0x34c/+0x34d` are set, a pause of 0.3 s (`+0x350`) starts, and the tower is removed from
the map mask (a circle or area `CMapMaskModifier` at the drop point `+0x344`). The tower is then
inactive (`+0x114 = 0`). After the pause it flies to the drop point. Within 20 units of the drop
point it:
* restores the previous flight mode (`+0x2fc`),
* removes the mask modifier,
* moves the tower to `(+0x344, +0x348)` and reactivates it,
* moves any sub-towers too (0x4b3cb8),
* dispatches `CTowerMovedEvent`.

## FollowPath (0x1)
* With a drawn path (`+0x3e0`), it moves along the segments in `+0x3e8` (0x40 bytes each; length
  0x705234, point 0x704f6c). Progress is `+0x320 += dt × speed`. It faces the direction of travel.
  At the end it calls 0x4b2e7c for a target (stored at `+0x400`). If there is none, it
  expires (`+0x184`). Otherwise the progress resets and 0x4b2f34 builds the next path.
* Without one, it follows its parent (`+0x3d0`) and sits at the parent's position. Two attached
  parts are offset by `∓0.5 × +0x3d8` in y.

## Monkey Ace — flight path (FollowPath with a path)

The Ace flies a `CPath` (`+0x310`, the chosen flight-path shape), scaled by `+0x3d8` and centred on
`+0x32c`. Local path coordinates are `(world − centre) / scale`. `Move` picks the routine:

* `+0x310` set and joined (`+0x31c`): **on-path**, 0x4b3f38;
* `+0x310` set, not joined: **join**, 0x4b4140;
* no path: follow the parent (above).

### Shapes and placement

The shapes are the aircraft manager's graph (+0xf0), built once by 0x3fc7f0 in unit size. Each
arc is 201 points 1.8° apart. The angle `a` is stepped in f32 (`a += ±1.8f`) and sampled as
`sincos((double)(a / 180f) · π)`. Each coordinate is `(float)(v · k)` plus the arc's f32 offset:

| node | arcs | shape |
|---|---|---|
| 0 | 90°→ −1.8: `(c/2, s/2 − ½)`; then 270°→ +1.8: `(c/2, s/2 + ½)` | vertical figure eight (through 0,0) |
| 1 | 180°→ −1.8: `(c/2 + ½, s/2)`; then 0°→ +1.8: `(c/2 − ½, s/2)` | horizontal figure eight |
| 2 | 0°→ +1.8: `(0.75c, 0.75s)` | circle, radius 0.75 |

Each node is added with `AddNode` (0x587824). An `AddLink` with all-zero arguments is also made;
no one-node path uses it.

`DefaultFlightPath` (int → +0x318, `CTowerFactory::vf5` 0x3d4de4; the Ace's file has none → 0).
At placement, `CBaseTower::InitChildren` (0x4b93c0; from `CGameScreen::vf53` and from
`ApplyTowerUpgrade`) does this for each child:
- `InitParts` (0x4b2d4c; the carrier planes' attached parts);
- `SetPathCentre(pad.pos)` (0x4b3cb8): `+0x32c = pad.pos`, then `+0x310 = new CPath(manager
  graph)` built from `[+0x318]`.

The constructor leaves `+0x31c = 1` (joined) and `+0x320 = 0`, so a new Ace starts on its path at
distance 0. `SetFlightPath` (0x4b3d94, the shape buttons) sets `+0x31c` from its argument. The
upgrade screen passes 0, so the Ace joins the new shape (0x4b4140).

`SetCustomPath` (0x4b3bb4) builds +0x308/+0x310 from a point list (a one-node graph of its own).

`CAircraftPathScreen::OnTap` (0x5a1738) checks a tap; within 10 of something (0x4569b4) it is
ignored. Its state +0x1f0:
- 0 → first patrol point;
- 1 → second point, then `SetFlightMode(Patrol)`, `patrol = [p0, p1]`, `+0x378 = 0`;
- 2 → `SetFollowPoint`.

### On the path (0x4b3f38)
```
d (+0x320) = d + dt * (speed(+0x3dc) / scale)          // path distance in local units
s = CPath::SampleAtDistance(path, d)                   // 0x5578e0: direction, point
if d > TotalLength(path):
    if !+0x334: d = d − TotalLength; s = Sample(path, d) // loops
    else: expired (+0x184) = 1                         // one-shot path
dir (+0x324) = normalize(s.dir)
SetPosition(s.point * scale + centre)                  // fmul, fadd per axis
angle = RadToDeg(wrap(atan2(dir) [+2π if < 0])) + 90
```
Exact (bot #70): `d = fma(speed/scale, dt, d)`. `len = sqrtf(fma(x, x, y·y))` of the sample's raw
direction, and the divide is skipped at 0. `atan2((double)y, (double)x)` also uses the raw direction.
The wrap is `while < −π: += 2π; while > π: += −2π`. Then `facing = h·180/π + 90` (fmul, fdiv,
fadd). After FlyPath, `Move` returns for mode 1: no separation, step or turn.

### Joining the path (0x4b4140)
```
h      = heading = atan2(dir), + 2π if < 0             // current direction (+0x324)
(P, D) = CPath::ClosestPointFacing(h°, 45°, path, local(pos))   // 0x5575e0: the nearest path point whose
                                                       //   segment direction is within 45° of h
P = P * scale + centre;  D = normalize(D)
aD = atan2(D) (+2π if < 0), wrapped to within π of h
aP = atan2(P − pos), wrapped to within π of h; then aD wrapped to within π of aP
r  = |P − pos| / 75
blend = (r > 1 or 1 − r <= 0.6) ? 0.6 : 1 − min(r, 1)
want = aP + (aD − aP) * blend
h = h + clamp(want − h, −0.053333335, +0.053333335)    // per TICK (not × dt): ≈ 3.2 rad/s at 60 Hz
dir = |dir| * (cos h, sin h)
SetPosition(pos + dir * speed * dt);  angle = RadToDeg(h) + 90
if |P − pos|² < 1.5 and |h − want| < 0.05:
    joined (+0x31c) = 1; d = CPath::ClosestPoint(path, local(P)) (0x557328)
```
Exact (bot #98): `ClosestPointFacing` starts from the first route node's point 0, its raw
`points[1] − points[0]` and `best = |points[0] − p|²`. A point is tested only when `d² <= best`
(b.hi skips), and `best` changes only when its segment (to the next point; the node's last point
from the one before, normalised unless 0) passes `|a − h| < 45°` after the `+2π` and `h ± π`
wrap. So the result is not "the nearest point in the cone" when point 0 is nearer. The blend is
`fmadd(w, aD − aP, aP)`; the turn is `h + 0.053333335` then `fcsel mi` against `want` (and the
mirror with `fcsel gt`). `|dir|` and `|P − pos|²` are `fma(x, x, y·y)`; the step is
`pos + (dir · speed) · dt` (fmul, fmul, fadd). Every square length here is `fma(x, x, y·y)`.
The button wrap at 0x7319c4 (an unsigned divide-by-3 sequence) equals `rem_euclid(shape + dir, 3)`.

The Ace aims between the line of sight to the nearest matching path point and the path's own
direction at that point. The weight on the path's direction is 0.6 when the Ace is more than 30
units away, and it rises linearly to 1 at the point. The turn rate is fixed per tick, so the turning circle at
60 Hz is `speed / 3.2` units.

## Weapons

`CAircraft::Update` (vf3 0x4b3240) runs the tower weapon walk first, so an aircraft fires from
its position before it moves. The Heli's `HeliPilot.weapon` is `ForwardFiring` (+0xec): in
`CWeapon::Fire` (0x532450) the direction is `r = DegToRad(facing + −90)`, `(cos r · l, sin r · l)`
with `l = sqrt(1)`, not the target vector.

Port: BTD5-bot `btd5/sim/src/aircraft.rs` (bot #66): Patrol, FollowPlayer/LockInPlace, Pursuit,
separation, step, clamp and turn. FollowPath on-path (bot #70) and the shape buttons + JoinPath
(bot #98) are ported; RedeployTower isn't. Aircraft
upgrades (see `upgrades.md` §2): bot #67.

## Switching flight mode

`CTowerUpgradeScreen_Phone::CycleFlightMode` (0x731978, `dir` −1 for `PrevFlightMode`, +1 for
`NextFlightMode`) acts on the pad's **first** aircraft (tower +0x118[0]):

```
if mode == FollowPath:                       // Ace: shape buttons
    shape = wrap(+0x318 + dir, 3); SetFlightPath(a, shape, 0)        // 0x4b3d94; event 0x1c
    return
i = last index in AvailableFlightModes (+0x408) with entry == mode;  if none: return
m = list[(i + dir) mod n]                    // add/subtract n loops; n = list length
if m == Patrol: open CAircraftPathScreen (player draws the two points); mode unchanged here
else:           SetFlightMode(a, m)          // 0x4b3e60; HUD text 0x1f2/0x1f4/0x1f5
dispatch SOpponentFlightPathChanged {tower id, m} (co-op sync)
```

Because an upgrade appends to the list (see `upgrades.md` §3), the Heli's list after Pursuit is
`[FP, LIP, Patrol, FP, LIP, Pursuit, Patrol]`. "Last index" means the cycle runs over the tail.

`CAircraft::SetFlightMode` (0x4b3e60): `+0x2f8 = m`. Pursuit → `SPursuitInfo::Subscribe(+0x380,
events, a)` (0x4b58b8): `+0x3b0 = 0` (no pursued bloon), `+0x3b8 = a`, subscribes three events.
Any other mode → `SPursuitInfo::Unsubscribe` (0x4b5988). RedeployTower (0x10) → also looks up the
tower at +0x340 and moves its +0x137 flag into +0x360.

The co-op handlers show what a remote change does:
- `CGameScreen::vf56` (0x5d5038): FollowPath → `SetFlightPath(a, e+0x10, 0)`. Otherwise
  `patrol[0] = patrol[1] = a.pos`, `+0x378 = 0`, then `SetFlightMode(a, e+0x10)`.
- `vf60` (0x5d5594): `patrol[k] = pad.pos + e.offset[k]` (pad = +0x3d0), `+0x378 = 0`.

Port (bot #68): `Sim::cycle_flight_mode`, `set_patrol` (assumed: the vf56/vf60 effect, since the
local path screen isn't traced), `set_follow_point` (0x4b4ba8).

Not traced: how the Ace's shapes and scale are chosen (`AvailableFlightModes`, the path screen),
and 0x4b2e7c / 0x4b2f34 for the drawn-segment variant.

## LaunchAircraft (Supply Drop, Summon Phoenix)

`CLaunchAircraftTask` (ctor 0x5740b4). JSON keys read: `Aircraft` (tower name), `PathIndex`,
`MaxAircraft` (default −1 = no limit), `UseTargetPath`, `EvenlySpace`, `ResetToIdle`, `PathOrigin`,
`Path`. The shipped files write `ResetWeaponToIdle`, which is never read, so `ResetToIdle` is false
in 4.8 data.

`Fire` (0x574310), firing tower `t`:
```
if MaxAircraft != -1 and MaxAircraft <= (t's child units, +0x118 count): goto done   // 0x574384
a = new aircraft from the Aircraft template;  a.camo = t.camo;  a.parent = t;  a.pos = t.pos
seed = t.rng.NextRandom() mod (2^31-1);  if seed == 0: seed = 1
a.rng.seed = (seed * 16807) mod (2^31-1)
setup 0x574650:
  Path present: points = 0x574b1c(Path) -> SetCustomPath(a, points)    // 0x4b3bb4
  else:         path centre = PathOrigin, SetFlightPath(a, PathIndex, 0)
  follow target = a.pos - (0, 15)
add to the aircraft manager; placement fire, spawn events, refill on spawn
fire the task's subtasks (0x574a14 at 0x57458c), e.g. ResetCooldown
done:                                                  // 0x574590
if ResetToIdle (+0x1c9): EnterIdle (0x531730) on the firing weapon
task vf 0x1a8
```
A launch that `MaxAircraft` blocks still puts the weapon in idle (an earlier version of this
page said it returned), but fires **no** subtasks, so Radadactyl's ResetCooldown only watches
planes that really launched.
`0x574b1c` turns each `Path` entry (an x range and a y range) into a point:
`x = Lerp(rx, (float)t.rng.Next() * 2^-31)`, then `y` the same way, from the **tower** RNG.
`0x4b3ba0` returns the custom path's length.

## Tower lifetime (`Duration`)

`CBaseTower::Update` (0x4b7da0), after the weapons: if `Duration` (+0x17c) > 0,
`age (+0x180) = dt + age`; `age >= Duration` sets dead (+0x184). An aircraft with
`TerminateAtEndOfPath` (+0x334) sets dead when its custom path ends. `CTowerManager::Update`
(0x4403dc) removes a dead tower when the walk reaches it, dispatches `CTowerRemovedEvent`,
and removes the aircraft whose parent it was.

Port (bot #103): `Sim::launch_aircraft`, `LaunchAircraftDef`, `Tower::age_tick`, `Sim::remove_dead`.
Not ported: `UseTargetPath` (carrier), `EvenlySpace`, subtasks other than ResetCooldown, aircraft +0xe8 seed, tower +0x2e4 round timer and +0x185 flag. Assumed: a dead
aircraft is removed at its next manager turn.
