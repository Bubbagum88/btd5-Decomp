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
if MarkIDForProjectiles: own ID (+0x1b0) = new ID (0x578b18)
    if target and GetTypeFlag(target) >> 13 == 0:              // not MOAB-class
        target.hitRing[target.index(+0x268)] (+0x214) = own ID   // ring of 20
        target.index = (index + 1) % 20; target.count(+0x264) = min(count + 1, 20)
if target popped (+0x298): target = null
shots(x, y, dx, dy, target, ShotDelay > 0 ? 1 : FireCount)  // 0x575c30
```
The FireCount fold is the only call of stack vf 0xa0 found (every `blr` through slot 0xa0 on a +0x170
stack). Its only shipped source is the Sub Construction Yard specialty, `FireCount [1, 1]`. Adding one
shot leaves the spread unchanged, since `inc · c / c = inc`. Only a multiplier changes it.

## Shot loop (0x575c30)

```
aim = 0
if AimAtTarget: aim = (float)atan2((double)dy, (double)dx); if aim < 0: aim += 6.2831855
angle(+0x19c) = deg(aim) + angle                     // deg 0x821f10: (x · 180) / 3.1415927
for shot in 0..count:
    if FireCount == 0: return
    if Offsets: launch point and angle from Offsets[shot % len]      (not ported)
    if AcquireTarget: target = AcquireTarget() (0x576188, below); none → FireCount = 0, return
                      acquired.insert(target); angle = deg(wrap(atan2(normalized target − task pos)))
    for each subtask:
        t = clone; add to the weapon-task manager (systems +0xe8)
        if MarkIDForProjectiles and t is a projectile: t.ID = own ID
        (cx, cy) = DirFromDegrees(angle, 1)          // 0x879e34: r = (angle / 180) · 3.1415927;
                                                     //   sincosf(r); (cos · 1, sin · 1)
        t.FireAt(x, y, cx, cy, target)
        angle = AngleIncrement + angle
    FireCount -= 1
```

### Update with `ShotDelay > 0` (vf3 0x5760bc)
```
if target and target.popped (+0x298): target = null
if FireCount != 0:
    movement.Update(dt) (+0x168, vf 0x30) if any
    if ShotDelay > 0:
        timer (+0x1b4) = dt + timer
        if ShotDelay <= timer:
            shots(task pos, dir (+0x1c0, +0x1c4), target, 1)   // 0x575c30, one shot
            timer = timer − ShotDelay
else: vf 0x1a8                                                  // task end
```
At most one delayed shot fires per tick. The leftover time carries over (`timer −= ShotDelay`,
not reset). Shots fire from the task's position at that moment, so a moving multi-fire spreads
them along its path.

### `AcquireTarget` (0x576188)
Each shot gets its own target: the **closest** bloon to the multi-fire task's position (vf 0x108),
not to the tower. It uses `FindClose` (0x4008a4) with the weapon's `TargetRange` (modifier stack
getter +0x28, so × 0.625 and modified), and a temporary `CBloonTargetingFilter`. That filter copies
the weapon's filter (`weapon+0x190 → +0x10`) and excludes every bloon already in the task's
`acquired` set (`std::set<CBloon*>` at +0x200; filter entry type 0x10). The filter is installed as
the bloon manager's current filter (+0x30) and put back afterwards.
**No camo rule** is added (the code between 0x576188 and the `FindClose` call 0x5762b0 never
calls `CanSeeCamo`), and the weapon filter copy has none either (`UpdateWeapon` only adds camo to
its own copy). So `AcquireTarget` picks camo bloons even when the tower can't see camo; whether
the projectiles then hit them is up to their own camo check.

* No bloon found: `FireCount = 0`, and all remaining shots are cancelled.
* Found: it is inserted into `acquired`. The running angle (+0x19c) is set to
  `deg(atan2(dy/len, dx/len))` (double atan2, `+ 6.2831855` if negative, deg 0x821f10), with
  `(dx, dy) = target − task pos` and `len = sqrtf(dx² + dy²)` (skipped when 0). The subtasks fire
  at that target. `AngleIncrement` still advances between subtasks of the same shot, but the next
  shot sets the angle again.

So with `AcquireTarget` (Rocket Storm rockets), a burst never hits the same bloon twice, and it
stops early when it runs out of unhit bloons in range.

## MultiFire fired on a hit (bomb frags)
A `MultiFire` child of a projectile (Bomb Tower `FireCount` 0 until Frag Bombs sets 8, Cluster
Bombs, MOAB Mauler, Monkey Sub, Whirlwind) runs from `CProjectile::OnHitBloon` (0x57a07c) like any
collision task: clone, `parent.vf57(clone)` (0x586934: stack, camo, weapon, tower), add to the task
manager, then `Fire` (vf51 0x575ab8) with the hit bloon as target, the parent's position and the
parent's fire direction (+0x26c). With `MarkIDForProjectiles` the hit bloon (unless MOAB-class)
gets the frag ID in its hit ring, so the frags pass through it and hit the bloons around it.
Ported in BTD5-bot (`Sim::start_multi`).

## Subtasks that are not projectiles
The shot loop clones and fires **every** enabled subtask, whatever its type. A `RandomFire` child is
started by its own `FireAt` (vf51 0x57c468, `random-and-timer-fire.md`), a `TimerFire` starts
counting, and an `Effect` starts its sprite (`projectiles.md`, Effect). Each one turns the angle by
`AngleIncrement`, drawing-only Effects included. Shipped MultiFires with non-projectile children:
Spike Storm (`RandomFire`), Bee Keeper Pro Swarm (`RandomFire` → bees), Bloonberry Bush Pro creepers
(`RandomFire` → Effect → tendril) and Super Monkey Storm Pro (`Effect`, `TimerFire`). Ported in
BTD5-bot (`multifire::MultiChild`). Before this the sim kept only projectile children, so these
fired nothing.

