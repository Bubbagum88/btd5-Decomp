# How the JSON files become towers, bloons and maps (Android 1.13)

Read from byte-matched functions unless a line says otherwise. Key names are the game's, field names are ours. Not checked in game.

## Reading values (`JSON_PropertyReader`)
- A value is `property * propertyScale`, plus `adjustment * adjustmentScale` if there is a second object with adjustments.
- `Read` throws when the value is missing or has the wrong type. `TryRead` leaves the variable as it was.
- The three loaders below catch `JSON_PropertyException` around everything. A missing required value ends the loading there
  without a message, and the object keeps its defaults for all that comes later in the file.
- Names (types, flags) are looked up in the factory's own tables (`tools/match/mc/factories.h`). A list of names is a set of flags.

## Bloons (`CBloonFactory::Create` 0x6c0704)
- Required: `Type`, `StatusImmunity`, `DamageImmunity`, `RBE`, `InitialHealth`, `BaseSpeed`, `SpeedMultiplier`, `ChildBloons`.
- Speed is `BaseSpeed` × 0.64285713. `HitAddon`, which widens the range of what aims at the bloon, is × 0.625.
- `Radius` is used as written. Without it the radius is 13 × `Scale` (`Scale` is 1 if absent).
- A boss takes its health from the profile if a fight is going on, else from its round. With `SpriteFilesAtDamageLevels` its
  pictures are spread evenly: picture i of n shows from `health / (n + 1) * (n - i)`.

## Boss abilities (`CBloonAbilityFactory::Create` 0x6bf674, 27 words from exact)
`NumSections`, then lists by boss level: `BloonSpawns`, `SlowModifer` (spelled so), `RadiusIncrease`, `Cooldown`, `RegenPercentages`.

## Towers (`CTowerFactory::Create` 0x6e2a04)
| Key | Notes |
|---|---|
| `IsAircraft` | makes a `CAircraft`: `InitialFlightMode` (without it: follows a path), `TerminateAtEndOfPath`, `AircraftRadius`, `AircraftSpeed`, `DefaultFlightPath`, `AvailableFlightModes`. Costs, upgrades and placement keys are not read for aircraft |
| `IsAgent` | no prices, ranks or upgrades are read |
| `TypeName`, `TargetingMode`, `TargetIsWeaponOrigin`, `DefaultWeapons` | required |
| `BaseCost`, `RankToUnlock`, `Upgrades`, `UpgradePrices` | required for towers with upgrades; the last two hold one list per path |
| `UpgradeGateway` | per path and level: `Rank` and `XP` |
| `CanBePlacedInWater`, `CanBePlacedOnLand`, `CanBePlacedOnPath` | required |
| `UseRadiusPlacement` | true (the default): `PlacementRadius`; false: `PlacementW` and `PlacementH` |
| `CanTargetCamo`, `RotatesToTarget` | required |
| `WeaponOffsets`, `ActiveWeaponSlots` | per weapon; a weapon beyond the end of `ActiveWeaponSlots` is on |
| `FiresWeaponsInSequence`, `FiringSequence` | groups of weapon slots, one slot of each group at a time |
| `PlacementFiringSequence` | slots that fire when the tower is placed or its target mode changes |
| `SlotsToFireEveryNShots`, `NumberOfShotsToFire`, `SlotsToFireOnBloonEscape`, `SlotsToFireOnDestroyAfterPops`, `DestroyAfterPops` | extra shots |
| `KillOnBloonContact`, `BloonKillRadius` | the first bloon that touches the tower removes it |
| `SpriteUpgradeDefinition` | a file with up to 30 `Sprites` and, in `UpgradeLevels`, which one shows at each pair of upgrade levels (key "left right", such as `21`). Pairs with 3 or more on both paths don't exist |

## Maps (`CMap::LoadTowers` 0x7bc07c, `LoadEffects` 0x7bbcc4)
- `OnNewGame.Towers`: towers that stand on the track in a new battle, not in a resumed one. Each has `Type`, `Position` (from the
  origin of the mask), `Upgrades` (levels of the two paths, bought for free), and maybe `Rotation`, `RoundToUnlock` and `ChildText`.
- `Effects` knows one name, `Fireworks`.
