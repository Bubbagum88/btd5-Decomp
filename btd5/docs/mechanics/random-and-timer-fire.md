# RandomFire and TimerFire tasks (Android 4.8)

Build: Android 4.8. Addresses are image offsets. Both tasks are built by the weapon task factory
(0x3ef814): `RandomFire` at 0x3f0b40, `TimerFire` at 0x3f03a4.

## RandomFire (`CRandomFireTask`, ctor 0x57c2f0)

Used by Spike Factory (all spike weapons), Banana Farm, Mortar, Engineer sentries and traps,
Bloonberry creepers, Shadow Double, Swarm, Supply Drop and Whirlwind.

### Fields

| Key | Offset | Reader | Default |
|---|---|---|---|
| `OnlyTargetPathLocations` | +0x1a8 | bool | false |
| `OnlyTargetPlacementLocations` | +0x1a9 | bool | false |
| `PlacementTowerType` | +0x1b0 | tower-type bit mask, read only if the key above is present | 0 |
| `Range` | +0x1bc | float, scale 0.625 (towers-and-timing §0) | 10 (unscaled) |
| `FireFullRange` | +0x1aa | bool | false |
| `TargetIsWeaponTaskOrigin` | +0x1b8 | bool | false |
| `MinimumRange` | +0x1c0 | float | 0 |
| `WaitTimeRange` | +0x1c4 min, +0x1c8 max | 2 doubles, stored only if present | 0, 0 |

Runtime: +0x1cc delay left, +0x1d0/+0x1d4 tower position, +0x1d8 minstd seed, +0x1a0 target.

### Start (vf51, 0x57c468)

```
u    = tower.NextRandom()                       // 0x4b98c4, one tower RNG draw
seed = u mod 0x7fffffff; if seed == 0: seed = 1
seed = seed · 16807 mod 0x7fffffff              // minstd, stored at +0x1d8
delay = Lerp(WaitMin, WaitMax, seed · 2^-31)    // 0x821f4c → +0x1cc
target = param
if FireFullRange and OnlyTargetPathLocations: FireFullRange = false
if delay <= 0: pos = (x, y) param; Fire()       // same frame
```

So Spike Factory (`FireFullRange: true` + path only) really uses a random radius.

### Update (vf3, 0x57cadc)

Skipped while +0xd8 is set. If `delay <= 0`, it fires. Otherwise `delay -= dt`, and when that
reaches `<= 0` it only stores the tower's position (tower vf 0x108). The shot goes out on the
**next** update, one frame late.

### Random offset (0x57c33c)

Each call takes the next minstd values from +0x1d8 (`s = s · 16807 mod 0x7fffffff`):

```
R     = Range − 15                            // Range is already × 0.625
θ°    = Lerp(0, 359, next · 2^-31)
r     = FireFullRange ? R : next mod (int)R      // fcvtzs, then unsigned mod
r     = r + MinimumRange
off   = sqrt(r² + 0) · (cos θ, sin θ)            // θ in radians: θ° · π / 180
```

Spike Factory (JSON Range 100 → 62.5, R = 47.5, (int)R = 47): r is an integer in [0, 46]. Banana
Farm (JSON Range 120 → 75, full range): r is always 60.

### Fire (0x57c544)

```
off = RandomOffset()
if OnlyTargetPathLocations:
    try: (path, d) = CPathManager::FindNearestPathPoint(15, pos + off)   // 0x559758
    up to 101 retries with a new RandomOffset each
    if found: off = CPath::SampleAtDistance(path, d) − pos
              unless the owner flag +0xef is set, tower.lastPathOffset = off   // 0x4b7c4c → +0x224/+0x228
    else if tower.lastPathOffset.x != −1:
              off = lastPathOffset + (rand() % 10 − 5, rand() % 10 − 5)       // libc rand(), not the game RNG
    else: keep the last off
elif OnlyTargetPlacementLocations:
    make a temporary tower of PlacementTowerType's first set bit (".tower", 0x3e2730)
    area = 0x5c4968(player): map +0x48 min x, +0x4c max x, +0x50 min y, +0x54 max y
           (co-op +0x6e4: player 0 gets x in [min, mid], the other [mid, max], mid = (min+max)·0.5)
    spot.x = (float)clamp((double)(off.x + pos.x), min x, max x)   // 0x821ea4: v<=lo→lo, then hi<=v→hi
    spot.y = (float)clamp((double)(off.y + pos.y), min y, max y)
    place the temp tower there (vf 0x58)
    if !CMap::CanPlace (0x4563b4): up to 30 retries, each a new RandomOffset and a new clamp
    off = spot − pos; destroy the temp tower (CanPlace failing on all 31 still fires at the last spot)
for each subtask (CWeaponFactory::GetSubtasks 0x3eebdc):
    setup (task vf 0x1c8), add to the projectile manager
    if TargetIsWeaponTaskOrigin: projectile.Fire(pos + off, dir 0)
    else:                        projectile.Fire(pos, dir off, target)   // travels out to the spot
task finish (vf 0x1a8)
```

The path search keeps the nearest path within distance 15 of the point, across all paths. The
path-mode fallback uses libc `rand()`, so a replay that hits it can't be reproduced from the game
seed.

### Spike projectiles

The Spike Factory's spikes (and similar) use three `Projectile` keys read by the task factory
(0x3ef814; string refs 0x3f3764, 0x3f3d14, 0x3f3dac):

* `OnlyCollidePastCutOff` (+0x28a): `OnHitBloon` returns until +0x28b is set. `OnCutoff` (vf 0x1b0,
  0x57a49c) sets it. Forward movement calls it every frame once `travelled >= cutoff` (0x58e8fc);
  MotionCurve calls `OnMovementEnd` every frame after the last curve. So a spike only pops after it lands.
* `HasLimitedDuration` (+0x254) / `LimitedDuration` (+0x258, `ReadFloat`, scale 1): at the end of
  `CProjectile::Update` (0x579f74, after the movement) `age(+0x25c) = dt + age`; when
  `age > stack(+0x170).ProjectileLifetime(LimitedDuration)` (0x4bc714) the projectile is destroyed (vf 0x1a8).
* `HasRandomOrientation` (+0x255): at the end of `FireAt` (0x579a2c, after the movement start) one
  tower RNG draw sets the sprite angle to `u · 2^-31 · 360`. This is a graphic, but the draw
  advances the tower RNG.

Port: BTD5-bot `btd5/sim/src/random_fire.rs` (bot #62; placement spots bot #104).

## TimerFire (`CTimerFireTask`, ctor 0x583b54)

Used by Bloonchipper Supa-Vac, MOAB Assassin, Super Monkey Storm, Bloonsday Device, Radadactyl,
Exploding Pineapple and the Pineapple Present.

### Fields

| Key | Offset | Reader | Default |
|---|---|---|---|
| `TimeDelay` | +0x1b8 | float | 1 |
| `InitialTime` | +0x1bc (timer) | float; if absent, = `TimeDelay` | `TimeDelay` |
| `SpriteList` | +0x1a0 | list (countdown frames) | empty |
| `CompoundSprite` | +0x1d0 (vf58) | sprite | none |
| `Loops` | +0x1e0 | bool | false |
| `NumLoops` | +0x1e4, copied to +0x1e8 on clone (vf48) | int | 0 |

### Update (vf3, 0x583f10)

```
timer = timer − dt                      // fsub
if timer <= 0:                          // b.ls: NaN does not fire
    timer = 0
    for each enabled subtask (0x3eebdc): setup (vf 0x1c8), add to the task manager (+0xe8 vf 0x10),
        subtask.vf198(task position (vf 0x108), target +0x1c8, dir (+0x1c0, +0x1c4))
    if Loops and loopsLeft − 1 >= 0 (subs, b.lt): loopsLeft −= 1; timer = TimeDelay   // overshoot dropped
    else: finish (vf 0x1a8)
```

It fires `NumLoops + 1` times with `Loops`, or once without. The first shot comes after
`InitialTime`. The overshoot past 0 is dropped on each reload, so over a whole run the gaps drift
late by up to one frame each. The sprite countdown (vf55, 0x5840a0) shows frame
`clamp(int(f(timer / TimeDelay · n)), 0, n − 1)` of `SpriteList`, where f is 0x821dc0 (a rounding
helper, not traced).

The factory (0x3f03a4) reads `InitialTime` with a found/not-found reader (0x37b370) and copies `TimeDelay`
into the timer when it is absent. vf 0x198 on an AreaOfEffect subtask searches at the timer's position
right away; a Projectile subtask is fired from there.

Port: BTD5-bot `btd5/sim/src/timer_fire.rs` (bot #76).

## TimerFire fired on a hit (MOAB Assassin)
MOAB Assassin's bomb (Bomb Tower ability) has a `TimerFire` child (`TimeDelay` 0.1) with an
AreaOfEffect (range 60, 40 targets, 3 explosive + MultiLayerDamage). `CProjectile::OnHitBloon`
(0x57a07c) treats it like any collision task: clone, `parent.vf57(clone)` (0x586934: stack, camo,
weapon, tower), add to the task manager, `FireAt(hitBloon, parent.pos, parent.fireDir)` (vf 0x198).
From there it behaves like a weapon-fired TimerFire: it stays at the hit position and its AoE
searches there when the timer runs out. A TimerFire in `TasksToProcessOnTerminate` is fired the same
way from `Destroy` (0x57a5a8). Ported in BTD5-bot (`CollisionTask::TimerFire`).
