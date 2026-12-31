# City research definitions (Monkey City Android 1.13)

Tower upgrades are researched in city buildings (`BuildingDefinitions/TowerUpgrades.json`) and resource
buildings have their own upgrade tiers (`BuildingDefinitions/ResourceUpgrades.json`). This page covers how the
two files are loaded. Building definitions themselves (`BuildingData*.json`) are in
[tower-caps.md](tower-caps.md) for the fields the battle reads.

Rust: `monkey-city/sim/src/upgrade_defs.rs` in the bot repo.

Status: the loaders are traced. The rules that use these values (which tier can be researched, when the
timer finishes, how `requiresTerrain` is matched) are **not traced yet**.

## Stored values are obfuscated

Every number is stored as an obfuscated int: `rand() % 16` picks a 4-byte key from the table at **0x1572d93**,
the value is XORed with it, and the key index is kept in the byte after the value. Each value is stored twice
with two independent keys (e.g. +0x18 and +0x20). Values read back are the plain file values, so a simulator
can ignore this. The loaders call `rand()` twice per value, which moves libc's `rand` state; the battle uses its
own `minstd_rand` per tower ([battle.md](battle.md)), so this does not affect battles.

## `TowerUpgrades.json`: `CTowerBuildingUpgradeDefinitionFactory::Load` (0x6dff84)

For each object in `Upgrades`:

1. `_ID` (string) and `mob_TowerType` (tower-type flag, reader 0x6c2ea4 on the tower factory's table).
2. For path 1..2, then tier 1..4, the key prefix `path%dTier%d_` (format helper 0x6e147c) and:

| Key | Reader | Tier offset |
|---|---|---|
| `id` | string 0x66bb8c | +0x00 |
| `cost` | int 0x66ba70 | +0x18 (copy +0x20) |
| `bloonstoneCost` | int | +0x28 / +0x30 |
| `time` | int | +0x38 / +0x40 |
| `xpGiven` | int | +0x48 / +0x50 |
| `minTownLevel` | int | +0x58 / +0x60 |
| `requiresBuilding` | string list | +0x68 |
| `requiresTerrain` | string list | +0x80 |
| `requiresTerrainProperty` | string list | +0x98 |
| `requiresUpgrade` | string list | +0xb0 |

3. Each tier is a 200-byte object built by **0x6e1700**, pushed in order (path 1 tiers 1–4, then path 2);
   the definition (`_ID`, tiers, tower type) is built by 0x7a3908 and stored under `_ID` (0x6e21b4).

The id string and the five ints are locals zeroed **once per record**, before the path/tier loops. That never shows,
because a missing key ends the load (below). The four lists are fresh for every tier.

Not read: `building` and `pathNTierM_iconClassName` (no string in the binary for `iconClassName`; `building` is
not referenced by this loader). Which building researches a tower's upgrades comes from the building
definition's `upgrades` list ([city-economy.md](city-economy.md)).

A missing key throws: the reader's optional flag (+0x20) is false here, and 0x66ba70 throws then. The loader catches it
outside of its loops and writes a log line, so that record and **everything after it in the file** is not loaded. All the
loaders of definitions work like this. The shipped files have every key.

## `ResourceUpgrades.json`: `CResourceBuildingUpgradeDefinitionFactory::Load` (0x6d9518)

For each object in `ResourceUpgrades`: `_ID`, `building`, then `_tierCount` (int; the leading underscore is
**not** a comment here, the loader reads it). For tier 1..`_tierCount`, prefix `tier%d_` (0x697650) and the ints
`Cost`, `RequiredLevel`, `Value`, `TimeToUpgrade`, `XP`. Each tier is a 0x60-byte object.

The `building` string is stored as its 32-bit **FNV-1a** hash (0x788180 → 0xc7bdbc: `h = 0x811c9dc5`, then for
each byte up to the NUL `h = (h ^ b) * 0x01000193`). A missing key ends the load here too.

Shipped data: 5 records. BiggerPlantation (Banana Farm), BiggerWindmill and BiggerWatermill have 2 tiers,
BloontoniumGeneration (Bloon Inflation Factory) has 1 and BiggerVault (Monkey Bank) has 4.

## `BloonResearch.json`: `CBloonResearchDataFactory::Load` (0x6c3bb4)

For each object in `Data`: `_ID` (one of the ten names below), then `cashCost`, `bloonstoneCost`, `requiresMTL` (city level),
`mustHaveBy`, `time`, `xpGiven` and `requiresBuilding` (stored as its hash). Every key is needed.

| # | Name | Bloon flag (0x77c610) |
|---|---|---|
| 0 | FastBloons | 0x20 |
| 1 | ThermalBloons | 0x100 |
| 2, 3, 4 | HeavyBloonArmour, RubberRepair, CamoModTech | 0x200 |
| 5 | MultilayerTech | 0x400 |
| 6 | CeramicBloonConstruction | 0x800 |
| 7, 8, 9 | MOAB, BFB, ZOMG | 0x1000, 0x2000, 0x4000 |

Any other value gives 8. Source: `tools/match/mc/BloonResearch.cpp`, `BloonResearchFactory.cpp`.
