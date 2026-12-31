# JSON loaders (Android 4.8)

Sources: `tools/match/src/loaders/`. Run `python3 tools/match/match.py tools/match/src/loaders/*.cpp`.

## Reading values: `JSON_PropertyReader` (0x7b3a60-0x7b4d54, templates in most loader files)
- Holds an object, a second object whose values are *added* on top (used by events), the same two for arrays, and a flag
  "optional" (+0x20). A missing value throws `JSON_PropertyException`, a wrong type `JSON_IncompatibleTypeException`.
- `TryRead` (for example 0x376450 int, 0x37b370 float) leaves the variable alone when the name is missing **or the type is
  wrong**: a float in place of an int counts as missing.
- Flags (0x3ba95c): the value is one name or a list of names, `CFlagStringConvertor` turns each into a number or bit.

## Factories: `CBaseFactory<Info, Product>`
Each reads the files of one folder and keeps what it read by file name (`GetInfo`, vf3): a file is read once. `ReadAll` (vf4)
clears that store and reads every file that `CacheList.json` names. `Create` (vf5) makes the info from JSON, `Instantiate`
(vf6) makes the game object.

## Game rules: `CGameRuleFactory::Create` 0x3bc1d4 (NEAR: one instruction of clean-up code), `CGameRules` 0x4b1174
- A mode's file changes the rules of the mode before it: with a base set, `Create` starts from a copy of it.
- **Not initialised** in `SGameRulesInfo` (0x3be7d4): `CanEarnMoney`, `CanSave`, `PauseBetweenRounds`, `TargetRound`,
  `CashPerPopModifier` and `SpeedModifier`. The files have to set them.
- Defaults: `SellPriceModifier` 0.8, `RoundStep` and `PriceModifier` 1, `CrucibleLimit` 1, `CrucibleRangeCheck` 100,
  `BloonHuntBloonStartHealth` 100, "any number" limits -1, retry and continue allowed.
- An error in a file is logged and the rules read up to that point are used.
- `CGameRules` target round = `TargetRound` + `StartRoundOffset`.

| Function | Rule |
|---|---|
| `GetUpgradePrice` 0x4b1b84 | `p = Round(PriceModifier * (1-d1) * (1-d2) * base)` as an integer, then the tower's price modifiers, then `Round(p/5)*5` |
| `GetTowerPrice` 0x4b1c30 | the same, without the first rounding |
| `GetSellPrice` 0x4b1cc8 | `(int)(SellPriceModifier * worth)` |
| `GetBloonHealthMultiplier` 0x4b1894 | MOAB types (>= 0x2000), rounds 86-115: `(round-85)*0.02 + 1.5`; later: `(round-115)*0.05 + 1.5 + 0.6`; times the mode's `BloonInitialHealthModifier` |
| `RoundSpeedBonus` 0x4b19cc | `max(1, (round-85)/115*6.6) * SpeedModifier` |
| `GetCashRoundModifier` 0x4b1948 | last entry of `CashRoundModifiers` with `Round <= round`, else 1 |
| `GetMonkeyMoney` 0x3bf120 | `(int)(event multiplier * (unsigned)(MonkeyMoneyMultiplier * scale * ModeMonkeyMoneyMultiplier * MonkeyMoney))`; scale is 2 when settings+0x2c is 0 |

d1, d2 are two discounts for tower types (rules +0x158 and +0x168); who sets them is not traced yet.

## Setup: `CGameSetupFactory::Create` 0x3c1e2c (NEAR: one jump of clean-up code)
- Reads the `Setup` part: `Health`, `Money`, `StartRound`, `Inventory`, `Towers` and `RoundFiles`.
- Inventory: a tower whose Pro version is unlocked is replaced by the Pro tower. Negative amounts become 0.
- Inventory entries and round files of a mode go **in front of** those of the mode it is based on, towers after them.

## Monkey Lab: `CLabFactory::Create` 0x3c5b38
- `Upgrades` lists the levels. Each has `FactoryData` (JSON that is added to the files the factories read) and/or
  `TowerModifier` (read by `CTowerFactory::ReadModifier` 0x3dbe94).

## Tower upgrades: `CUpgradeFactory::Create` 0x3e850c
- Upgrades are kept by name as JSON (`TowerUpgrade`, `WeaponUpgrade`, `WeaponUpgrades`) and applied later. This loader
  has no `try`: a missing `Name` throws out of it.

## Specialty buildings: `CSpecialtyFactory::Create` 0x3cec7c (NEAR: registers around `RelatedTower`)
- Tiers I to IV and X, each with `TowerModifiers` and `InventoryBonuses` (`GameStart` or `EveryNthRound`).
- A tower modifier may name one weapon slot (`WeaponSlotIndex`) and a `Period`. For a modifier of the whole tower
  `ReadModifier` runs twice in a row on the same data.

## Maps: `CMap` 0x456194-0x458aac, `CMapMask` 0x554c00-0x5563f0 (sources in `tools/match/src/map/`)
Rules are in `mechanics/placement.md` and `mechanics/terrain.md`; the matched sources confirm them. More details:
- Placement test order: track towers only look at the track. Towers for both land and water skip the bounds and water
  tests. Every other tower: bounds, then water, and last the blocked cells.
- With `WaterToCrucible` a tower that isn't a land tower can never be placed. A land tower fully on water counts the
  crucible users in `CrucibleRangeCheck` and is refused at `CrucibleLimit`. Partly on water is refused.
- `LoadDefinition` 0x457020 catches a wrong path name and falls back to the first path.
- NEAR: `IsOutside` 0x4569b4 and two circle tests of `CCircleMapMaskModifier` (0x555ad0, 0x555b3c), registers only.
