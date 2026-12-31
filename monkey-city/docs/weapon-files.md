# How the JSON files become weapons and their tasks (Android 1.13)

Read from byte-matched functions in `tools/match/mc/WeaponFactory.cpp`, `WeaponTaskNode.cpp` and `UpgradeFactory.cpp`. Only
`ApplyUpgrade` 0x7018a4 isn't exact: one instruction is in another place. Key names are the game's. Not checked in game.
What the tasks do is in [weapon-tasks.md](weapon-tasks.md), how values are read in [loaders.md](loaders.md).

## Scale
Only these lengths are multiplied by 0.625:
- weapon `TargetRange`
- `Range` of area of effect, damage spread, random fire and tower buffs
- `RangeFromTower` and `TargetSpeed` of a status effect, `CutOffDistance` of lightning
- in movements: `Speed`, `ReturnSpeed`, `CutOffDistance`, `NextTargetRange`, `TargetRange`, `TurnSpeed` (of the homing movement)

Used as written: `Radius` of projectiles and of terrain changes, `MinimumRange`, `Area`, `Range` and `Speed` of the task that
collects, `Offset` and `Speed` of the movement around a tower, all offsets.

## Weapons (`Create` 0x6f5494)
- Required: `Type`, `TargetRange`, `CooldownTime`, `FireDelayTime`, `Tasks`. Without one of them there is no weapon.
- `UseBloonStore` makes a `CBloonStore`, the only other class of weapon.
- `LaunchOffset` also gives the angle of the muzzle.
- `TargetingArc` counts only together with `SelfTargetMode`; half of it goes to each side.
- `TargetingFilter` has `Include` and `Exclude`, each with `TowerType`, `BloonType`, `StatusEffect`, `StatusImmunity` and
  `DamageImmunity`. Without `CanTargetUnderground` the filter also leaves out hidden bloons.
- `DisabledTasks` lists the top tasks that are off at first.

## Tasks (`ReadTask` 0x6f8854, 30.5 KB)
The tasks of a weapon are a tree: `Tasks` inside a task are fired by that task. A place in the tree is a list of positions.
- **Projectile, harpoon, projectile with an RBE limit:** without `Radius` the radius is half the *height* of `GraphicName`'s
  picture, or 5 with a `SpriteFile`. `SpreadAngle` turns the spread on. `GraphicsAtPierceLevels` has pairs of animation time and pierce left.
- **Several shots:** `AngleSpread` gives the whole fan. Without it `AngleIncrement` and `InitialOffset` are required.
- **Random fire:** `OnlyTargetPathLocations` wins over `OnlyTargetPlacementLocations`, which is then not read.
- **Timer:** `InitialTime` is `TimeDelay` if absent.
- **Effect:** `Explosion.json` always has the explosion sound; `Audio` is ignored there.
- **Tower buff:** a `Range` (circle) wins over an `Area` (rectangle).
- **Text:** `Colour` goes from 0 to 1 per part, cut to a whole number out of 255.

## Movements (`ReadMovement` 0x700110)
| Kind | Keys |
|---|---|
| 1 straight on | `Speed`, `CutOffDistance`, `SpeedDecay`, `KeepOnScreen`, `TerminateOnCutOffEnd`, `Direction` |
| 2 around the tower | `Offset`, `InitialAngle`, `Speed`, `TerminateOnCompletedRevolution` |
| 4 to a target, then the next | `Speed`, `NextTargetRange`, `DestroyWhenNoTarget` |
| 8 homing | `Speed`, `CutOffDistance`, `TurnSpeed`, `TargetRange`, `SeekNewTarget`, `TargetMode`, `SeekAngle`, `TerminateOnNoTarget`, `ActivateCutOffFromSpotter` |
| 0x10 along curves | `Speed`, `TerminateAtEndOfCurve`, `ScaleCurvesByDirection`, `RandomDelay`, `AngleOffset`, `Curves` (four points each) |
| 0x20 pulls a bloon back | `Speed`, `ReturnSpeed`, `TargetShouldFaceWeapon`, `TargetSize`, `StartOnTarget` |
| 0x40 to the touched point | `Speed` |
| 0x80 bee | `Speed`, `ReturnSpeed` |
| 0x100 bee swarm | `Speed`, `TargetRange` |

An upgrade that names another kind makes a new movement with default values. The same kind keeps what the upgrade doesn't name.

## Upgrades
A file of upgrades is a list with a `Name` and any of `TowerUpgrade`, `WeaponUpgrade`, `WeaponUpgrades`, `IsAircraftUpgrade`
(`CUpgradeFactory::Create`).

**The weapon itself** (`ApplyUpgrade`): `Replace` gives new values, `Adjust` amounts to add. They can change `TargetRange`,
`CooldownTime`, `CooldownTimeMultiplier`, `FireDelayTime`, `FireDelayTimeMultiplier`, `ManuallyFired`, `TotalAmmo`, `MaxMoney`,
`InterestMultiplier`, `CanSpotFromOtherTowers`, `CostToFire`, `DefaultSprite` and, for a bloon store, `BloonStoreCap`.
- **A `TargetRange` in `Replace` is not multiplied by 0.625**, one in `Adjust` is. BTD5 does the same.
- `RequiresMinUpgradeCounters` [left, right]: nothing in `Replace` and `Adjust` happens below these levels of the *tower*.
- More than 4 upgrades on a path only write "Too many upgrades" to the log.

**Its tasks** (`UpgradeTasks` 0x6f815c): `TaskUpgrade` is a list of steps. Steps 1 and 2 choose a task, 4 and 8 change the chosen one.
| `Operation` | Does |
|---|---|
| 1 | chooses the task at `Location` |
| 2 | chooses the first task of `Type`, parents before children; none if there is none, and later changes are skipped |
| 4 | adds the values to the task's |
| 8 | replaces the values that are named; muzzle `Offsets`, `DisabledTasks` and a buff's modifiers start from empty |

- `RequiresMinUpgradeCounters` works per step here, with the levels of the *weapon*. A weapon counts only upgrades that have a
  `TaskUpgrade`, so these can be lower than the tower's.
- The tree for each pair of levels is made once, all of the left path first, then the right, and kept in the weapon's definition
  (`GetTasks` 0x6f7a24). Every shot clones its tasks from there.
