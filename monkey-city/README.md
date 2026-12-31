# Bloons Monkey City (Android 1.13)

Part of [btd5-Decomp](../README.md). Same engine as [BTD5](../btd5/README.md), so the shared `tools/` and
`ghidra_scripts/` apply. Scope: the city layer and single-player battles (no player-vs-player modes).

## Reference binary

| | |
|---|---|
| Package | `com.ninjakiwi.monkeycity`, version 1.13 (versionCode 1022447), single `base.apk` (no splits, no OBB) |
| Library | `lib/arm64-v8a/libnative.so`, 22,412,664 bytes (armv7 build also shipped) |
| Build ID | `8f0c6c5d2277c728d8b11c73bcf85e07bd7ae09b` |
| SHA-256 | `e2eae79330c5627b03b1dbf710eb5db8b73c8fe2f972bfbb2679360480d66b10` |

Always check the hash before applying offsets or labels from this folder.

## Layout (filled as work lands)

| Folder | Purpose |
|---|---|
| `docs/` | Findings: engine comparison with BTD5, data formats, city mechanics, battle differences |
| `symbols/android-1.13/` | Recovered names (analyzer output + `manual.csv`) |
| `structs/` | Game structure layouts |

## Status
See [`docs/engine.md`](docs/engine.md) for the first look at the binary and [`docs/city-generation.md`](docs/city-generation.md) for how city maps are generated from their seed. Tile capture rewards: [`docs/rewards.md`](docs/rewards.md). Battles: [`docs/battle.md`](docs/battle.md) (differences from BTD5) and [`docs/flag-tables.md`](docs/flag-tables.md). Hacker flag (`HackCheck`, server sync, Contested Territory pool): [`docs/hacker-flag.md`](docs/hacker-flag.md).
Tower, weapon and mode changes from BTD5: [`docs/tower-changes.md`](docs/tower-changes.md) (full value diff: [`docs/data-diff-android-1.13.md`](docs/data-diff-android-1.13.md)).
City research definitions (tower upgrades bought in buildings, resource upgrades): [`docs/buildings.md`](docs/buildings.md).
City economy (building costs, limits, power, storage, farm and factory income, refunds): [`docs/city-economy.md`](docs/city-economy.md).
Which tiles can be attacked, and skipping easy battles: [`docs/tile-attacks.md`](docs/tile-attacks.md).
How a tile battle starts (track, lives, cash, rules, pop cash): [`docs/battle-setup.md`](docs/battle-setup.md).
Saved profile and city, every field: [`docs/save-files.md`](docs/save-files.md).

Store (StoreItems.json load, tab filter, sale offers, purchase grants): [`docs/store.md`](docs/store.md).
Tower research rules (check, timers, Bloonstone finish price, rewarded-ad speedup): [`docs/research.md`](docs/research.md).
Where towers fit (mask of a track): [`docs/placement.md`](docs/placement.md). What every tower does each tick, targets, buffs from other towers: [`docs/base-tower.md`](docs/base-tower.md). Planes, helicopters and the Chinook: [`docs/aircraft.md`](docs/aircraft.md). Boxes, circles and rays: [`docs/hit-shapes.md`](docs/hit-shapes.md).
JSON files of towers, bloons and maps: [`docs/loaders.md`](docs/loaders.md). Making and upgrading towers: [`docs/upgrades.md`](docs/upgrades.md). Weapons and their tasks: [`docs/weapon-files.md`](docs/weapon-files.md).
Byte matching (NDK r13b compiler, matched functions, library identification): [`docs/matching.md`](docs/matching.md).
