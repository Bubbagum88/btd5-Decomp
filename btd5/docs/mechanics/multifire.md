# MultiFire tasks (Android 4.8)

Build: Android 4.8. Addresses are image offsets. Ported in BTD5-bot `btd5/sim/src/multifire.rs`.

`CMultiFireTask` (ctor 0x5756e0) fires its subtasks several times, turning between shots. Triple
Darts uses it: `InitialOffset −15`, `AngleIncrement 30`, `FireCount 2` around one dart subtask.

## Fields (task factory 0x3ef814, case 0x3efd80; create and upgrade mode)

| Key | Offset | Reader | Constructor default |
|---|---|---|---|
| `AngleIncrement` | +0x1a0 | float | 0 |
| `InitialOffset` | +0x19c | float (also the running angle) | 0 |
| `FireCount` | +0x1a4 | int | 0 |
| `ShotDelay` | +0x1a8 | guarded float | −1 |
| `AcquireTarget` | +0x1ad | bool | false |
| `AimAtTarget` | +0x1ac | bool | **true** |
| `MarkIDForProjectiles` | +0x1ae | bool | false |
| `Offsets` | +0x1c8 (x, y pairs), angles at +0x1e0 | list; a `Replace` step clears it first | empty |
| `AimOffsetsAtTarget` | +0x1f8 | bool | false |

## `Fire` (0x575ab8)

```
target = param (+0x1b8); dir = (dx, dy) (+0x1c0, +0x1c4)
n = FireCount through the modifier stack (+0x170, vf 0xa0)
if n != FireCount:
    if n > 1: AngleIncrement = AngleIncrement · FireCount / (n − 1)
    FireCount = n
movement fire (+0x168, vf 0x28) if any
subtasks = GetSubtasks(info, task, +0x218)                  // 0x3eebdc
if MarkIDForProjectiles: own ID = new ID (0x578b18); if the target is not MOAB-class, put it in its hit ring
if target popped (+0x298): target = null
shots(x, y, dx, dy, target, ShotDelay > 0 ? 1 : FireCount)  // 0x575c30
```

## Shot loop (0x575c30)

```
aim = 0
if AimAtTarget: aim = (float)atan2((double)dy, (double)dx); if aim < 0: aim += 6.2831855
angle(+0x19c) = deg(aim) + angle                     // deg 0x821f10: (x · 180) / 3.1415927
for shot in 0..count:
    if FireCount == 0: return
    if Offsets: launch point and angle from Offsets[shot % len]      (not ported)
    if AcquireTarget: new target (0x576188); none → FireCount = 0, return   (not ported)
    for each subtask:
        t = clone; add to the weapon-task manager (systems +0xe8)
        if MarkIDForProjectiles and t is a projectile: t.ID = own ID
        (cx, cy) = DirFromDegrees(angle, 1)          // 0x879e34: r = (angle / 180) · 3.1415927;
                                                     //   sincosf(r); (cos · 1, sin · 1)
        t.FireAt(x, y, cx, cy, target)
        angle = AngleIncrement + angle
    FireCount -= 1
```

With `ShotDelay > 0`, the remaining shots come from the task's update (vf3 0x5760bc). A timer
`+0x1b4 += dt`, and when it reaches `ShotDelay` one more shot fires from the task's current
position, and the timer drops by `ShotDelay`. Once `FireCount` is 0, update calls vf 0x1a8 (probably ends the task; not traced).
