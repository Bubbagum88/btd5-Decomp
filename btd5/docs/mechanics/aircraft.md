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

### Separation (Patrol, FollowPlayer/LockInPlace, RedeployTower, Pursuit), 0x4b464c
If the aircraft manager holds more than one aircraft, each other aircraft `o` with
`d² = |pos − o.pos|² < 7000` (≈ 83.7 units) adds `(pos − o.pos)/|·| × 100 / |·|`. With `n` of them,
the aircraft is shifted by `(sum / n) × 35 × dt` (vf 0x88) **before** the step below.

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
The Ace aims between the line of sight to the nearest matching path point and the path's own
direction at that point. The weight on the path's direction is 0.6 when the Ace is more than 30
units away, and it rises linearly to 1 at the point. The turn rate is fixed per tick, so the turning circle at
60 Hz is `speed / 3.2` units.

Not traced: how the Ace's shapes and scale are chosen (`AvailableFlightModes`, the path screen),
and 0x4b2e7c / 0x4b2f34 for the drawn-segment variant.
