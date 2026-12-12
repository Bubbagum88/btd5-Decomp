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

Quirk: the id string and the five ints are locals zeroed **once per record**, before the path/tier loops. A key
missing from one tier keeps the previous tier's value (even across paths). The four lists are fresh for every
tier. The shipped data has every key, so this only matters for edited data.

Not read: `building` and `pathNTierM_iconClassName` (no string in the binary for `iconClassName`; `building` is
not referenced by this loader). Which building researches a tower's upgrades must therefore come from somewhere
else (not traced; likely the building definition's `upgrades` list in `BuildingData.json`).

Assumed: a missing key does not throw. The int reader (0x66ba70 → 0x673338) throws on a missing key unless the
reader's optional flag (+0x20) is set; which mode this loader uses was not traced.

## `ResourceUpgrades.json`: `CResourceBuildingUpgradeDefinitionFactory::Load` (0x6d9518)

For each object in `ResourceUpgrades`: `_ID`, `building`, then `_tierCount` (int; the leading underscore is
**not** a comment here, the loader reads it). For tier 1..`_tierCount`, prefix `tier%d_` (0x697650) and the ints
`Cost`, `RequiredLevel`, `Value`, `TimeToUpgrade`, `XP`. Each tier is a 0x60-byte object.

The `building` string is stored as its 32-bit **FNV-1a** hash (0x788180 → 0xc7bdbc: `h = 0x811c9dc5`, then for
each byte up to the NUL `h = (h ^ b) * 0x01000193`). The same per-record carry applies: the five ints are
zeroed once per record, before the tier loop.

Shipped data: 5 records. BiggerPlantation (Banana Farm), BiggerWindmill and BiggerWatermill have 2 tiers,
BloontoniumGeneration (Bloon Inflation Factory) has 1 and BiggerVault (Monkey Bank) has 4.
