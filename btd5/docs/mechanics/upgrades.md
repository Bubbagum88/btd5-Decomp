# Tower upgrades (Android 4.8)

Build: Android 4.8 `libnative.so`. Addresses are image offsets (Ghidra − 0x100000). Ported in
BTD5-bot `btd5/sim/src/{upgrades,task,reader}.rs`.

## 1. Buying an upgrade

`CTowerManager::UpgradeTower(mgr, tower, path, paid)` (0x441010):

```
level = tower.upgrades[path]                 // +0x190 / +0x194, before the buy
CTowerFactory::ApplyUpgradeLevel(factory, info, tower, {path, level}, &path)   // 0x3de144
CBaseTower::IncrementPathLevel(tower, path)     // 0x4b9418: upgrades[path] += 1 (path < 2), also for sub-towers
if paid: tower.spent += GetUpgradePrice(UpgradePrices[path][level])       // 0x4b1b84, see economy §8
dispatch CTowerUpgradedEvent
```

The cash check and `SpendCash` are the upgrade screen's. `UpgradeTower` itself does not check the
3/3 path limit or the XP/rank gateways.

## 2. `CTowerFactory::ApplyUpgradeLevel` (0x3de144)

```
if path > 1 or level >= max(len(Upgrades[0]), len(Upgrades[1])): return false
name = Upgrades[path][level]                         // tower info +0xf0 + path·0x18
up   = "<TypeName>.upgrades"[name]                   // CUpgradeFactory map (vf5 0x3e850c)
if up.IsAircraftUpgrade:                              // +0x9b
    for each aircraft (tower +0x118): the three steps below on the aircraft
else:
    if up has TowerUpgrade:   ApplyTowerUpgrade(tower, TowerUpgrade)         // 0x3e08c0
    if up has WeaponUpgrade:  ApplyWeaponUpgrade(tower, WeaponUpgrade, path, all slots)   // 0x3e2234
    for w in WeaponUpgrades:  ApplyWeaponUpgrade(tower, w, path, all slots)
```

Note the level check uses the longer path's length, not `path`'s own.

`CUpgradeFactory::vf5` keeps each upgrade's `TowerUpgrade`, `WeaponUpgrade` and `WeaponUpgrades`
as raw JSON objects with presence flags at +0x98..+0x9a and `IsAircraftUpgrade` at +0x9b.

## 3. `ApplyTowerUpgrade` (0x3e08c0)

The reader's base is the `TowerUpgrade` object.

1. **`Weapons`**: for slot `i` in 0..35, key `"i"`. A non-empty file name builds a new weapon in the
   slot (0x3dac44; active = `ActiveWeaponSlots[i]`, true past its end). Then every upgrade the tower
   already has is re-applied **to that slot only**: path 0 levels `0..upgrades[0]`, then path 1
   levels `0..upgrades[1]`, each upgrade's `WeaponUpgrade` and `WeaponUpgrades` (the levels passed
   along are the current ones, which do not include the upgrade being bought). An empty name calls
   0x4bef08 on the slot's weapon (not traced).
2. **`EnableSlot`** (int, −1 = none) and **`EnableSlots`** (list): those slots' weapons become active.
3. **`Replace` / `Adjust`** (reader base / adjustment): `Aircraft`, `TargetingMode` (also sets the
   available modes), `AvailableTargetModes`, `SkipFirstFrameWhenFiring`, `UseDefaultRangeCircle`,
   `DrawWeaponOnTop`, `InitialAngle`, `CanTargetCamo` (+0x218), `RotatesToTarget`,
   `FiresWeaponsInSequence`, `DontResetAnimation`, `PlacementFiringSequence`, `FiringSequence`,
   `AircraftSpeed`, `AvailableFlightModes`.

So a weapon swapped in by a later upgrade (Triple Darts, Spike-O-Pult, …) keeps every earlier
upgrade, whatever order the paths were bought in.

## 4. `ApplyWeaponUpgrade` (0x3e2234): which slots

Slots = `SlotIndex` (one), else `SlotIndices`, else `[0]`. With no filter (a normal buy) the upgrade
is applied to each listed slot that exists; with a filter (the re-apply in §3) only entries equal to
the filter count. A slot listed twice is upgraded twice. Each application is
`CWeaponFactory::ApplyUpgrade(weapon, WeaponUpgrade, path)`.

## 5. `CWeaponFactory::ApplyUpgrade` (0x3f8960)

```
if WeaponUpgrade has TaskUpgrade (array):
    weapon.taskCounter[path] += 1                    // +0xd8 (path 0), +0xdc (path 1); logs "Too many upgrades" at 4
    info = GetWeaponInfo(towerType, weapon.id)        // 0x3eed8c, per (tower type, weapon +0x5c)
    if len(info.taskUpgrades[path]) < taskCounter[path]:   // +0x110 / +0x128
        info.taskUpgrades[path].push(TaskUpgrade)
reader: base = Replace, adjustment = Adjust; stop if neither
if RequiresMinUpgradeCounters [a, b] and (tower.upgrades[0] < a or tower.upgrades[1] < b): stop
adjScale = 0.625: TargetRange (+0x170)      // value scale stays 1 (Create left it there):
adjScale = 1:                                //   a Replace TargetRange is NOT scaled by 0.625
CooldownTime (+0x178); m = 1; if CooldownTimeMultiplier: cooldown = m · cooldown
FireDelayTime (+0x174); m = 1; if FireDelayTimeMultiplier: fireDelay = m · fireDelay
ManuallyFired, TotalAmmo (+0xf4, int), MaxMoney, InterestMultiplier, CanSpotFromOtherTowers,
CostToFire, DefaultSprite (new sprite), BloonStoreCap (bank only)
```

The multipliers go through the reader too, so an `Adjust` multiplier would give `1 + m`. The
shipped data only uses them in `Replace`. The task-list append happens before the
`RequiresMinUpgradeCounters` check, so that check never blocks task upgrades.

## 6. Task trees and `TaskUpgrade`

A weapon info holds the weapon's task tree (+0x08): the root has no task; its children are the
weapon file's `Tasks`; each task's children are its own `Tasks`, in file order.

When a weapon fires, its tasks come from `GetUpgradedTaskTree(counters, type, id)` (0x3ee7b0,
called from `GetWeaponTasks` 0x3ee644 with the weapon's +0xd8 pair). The result is cached at
`info + 0x48 + 8·(5·c0 + c1)`:

```
tree = Clone(info.tree)                          // 0x3fbae0
for i in 0..c0: ApplyTaskUpgrade(info.taskUpgrades[0][i], tree, counters)   // 0x3ef190
for i in 0..c1: ApplyTaskUpgrade(info.taskUpgrades[1][i], tree, counters)
```

Path 0 steps always run before path 1 steps.

`ApplyTaskUpgrade` (0x3ef190) walks the step list. `Operation` is weapon factory category 4 (flags):

| Op | Value | Effect |
|---|---|---|
| `SelectByLocation` | 1 | selection = `Location`, a path of child indices from the root (0x3fb990 walks it with no bounds check) |
| `SelectByType` | 2 | selection = the **first** task of that `Type` in pre-order (0x3fba7c), or none |
| `Adjust` | 4 | if a selection: `CreateTask(step, node, upgrade, 4)`: the step is the reader's adjustment |
| `Replace` | 8 | if a selection: `CreateTask(step, node, upgrade, 8)`: the step is the reader's base |

A step with `RequiresMinUpgradeCounters [a, b]` is skipped unless `a <= c0 && b <= c1`, the
weapon's **task counters** (§5), not the tower's upgrade levels. A selection that finds nothing
leaves no selection, so later edits do nothing.

`SelectByType` picks one task. It is not "every task of that type". The data relies on this: Triple
Darts' side darts (`Location [1, 0]`) don't get Sharp/Razor Shots' `NumPersists` adjustments
(those select the first `Projectile`, the main dart), so Triple Darts replaces their `NumPersists`
with 4 and re-adds the Long Range / Enhanced Eyesight cut-off for counters `[1, 0]` and `[2, 0]`.

### `CreateTask` in upgrade mode (0x3ef814)

The same function builds tasks. In upgrade mode it keeps the existing task, sets the reader's
"missing keys allowed" flag, and re-reads that type's keys over the current values. Some of the
keys per type:

* `Projectile` (+0x228 `NumPersists` int; `CollisionType` enum category 3; `TerminateOnZeroPersists`
  bool; `Radius` float, where upgrade mode never falls back to the graphic size;
  `TasksToProcessOnCollision`; …)
* `Damage` (`DamageType` enum category 1: the named flags replace the old ones; `Amount` int)
* every type, at the end: `Movement`. In an `Adjust` step the movement block becomes the reader's
  adjustment; otherwise its base. Then `CreateMovement` (0x3f7328) reads `Type` (category 5). If it
  is missing, the enum stays 0, no case matches, and nothing changes. If it is a different type than
  the current movement, a new movement object with defaults replaces it. `Forward` (case at
  0x3f73e4): `Speed` (+0x14) and `CutOffDistance` (+0x1c) at value and adjustment scale 0.625, then
  scale 1 for `SpeedDecay` (+0x18), `KeepOnScreen`, `KeepOnScreenBuffer`, `TerminateOnCutOffEnd`
  (+0x32), `Direction`.

## 7. Warm-up

`CTowerFactory::WarmUpgradeCaches` (0x3ddd68) builds a throw-away tower for every `(x, y)` with
`x < 3 || y < 3`. It upgrades path 0 to `x`, then path 1 to `y`. That fills every weapon info's task
lists in a fixed order. Each path's list is the same sequence for every tower of the type, so a
port can keep the lists per weapon instance.

## 8. JSON reader rules used here

See `../json-property-reader.md`. Float: `d = base · scale`, then `fma(adj, adjScale, d)`. Int:
replace, then add. Bool (0x381968): replace, then `|= adj`, so an adjustment can only set a flag.
Enum and flags (0x3ba95c): the names from the base, else from the adjustment, replace the value.
