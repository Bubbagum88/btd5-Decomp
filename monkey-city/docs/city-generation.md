# City map generation (Monkey City Android 1.13)

A city's whole map is generated from one number, `TerrainSeed`, stored in the city save
(`Assets/JSON/City/Default_City.save` shows the format: `{"TerrainSeed": …, "CityState": {…}}`).
Given the seed and the generator below, the bot can rebuild every tile of any city.

## Grid

`CCityManager` setup (0x8f1aa0): **60 × 52 tiles** (`0x3c × 0x34`, 3,120 tiles), each split 4 × 4 into a
**240 × 208 sub-cell** grid. Saved building positions (`OwnedTileData[].Position`) index the sub-cell grid.

## Seeding (0x875690)

`seeds[0] = TerrainSeed` (if it is 0: `rand()` until non-zero). Then a Park–Miller chain gives 17 sub-seeds:

```
s = seeds[0]
for k in 1..17:  s = s * 16807 mod (2^31 - 1);  seeds[k] = s + 1
```

## Retries (0x8f1aa0)

```
srand(<fixed global>)                     # makes the retry path reproducible
seed = save.TerrainSeed ; extra = save.(+0x14)
while not Generate(seed, extra):          # any step may reject the map
    reset the grid ; seed = 0             # next try draws a seed from rand()
apply save.(+0x18): list of (tileA, tileB) pairs, swapped after generation
```

## Pipeline (`Generate`, 0x862130)

1. **Perlin heightmap**: `Perlin(octaves 3, persistence 0.5, seed = seeds[1])`, frequency 7.0 × 7.0.
   Octave i has frequency 2^i and amplitude 0.5^i, normalised so the amplitudes sum to 1
   (`Perlin` ctor 0x85ad30). Permutation table: 512 ints; seed 0 uses the built-in table, any other seed
   shuffles it.
2. The steps run in this order; each returns false to reject the map (→ retry above):

| # | Step | Inputs |
|---|---|---|
| 1 | `CTerrainGenStep_Grass` | — (fills the map) |
| 2 | `CTerrainGenStep_River` | seeds[3] |
| 3 | `CTerrainGenStep_Forest` | seeds[4] |
| 4 | `CTerrainGenStep_Hills` | Perlin |
| 5 | `CTerrainGenStep_Jungle` | seeds[7] |
| 6 | `CTerrainGenStep_Lakes` | Perlin, seeds[8] |
| 7 | `CTerrainGenStep_Desert` | Perlin, seeds[9] |
| 8 | `CTerrainGenStep_Snow` | seeds[6] |
| 9 | `CTerrainGenStep_Corrections` | seeds[14], terrain definitions |
| 10 | `CTerrainGenStep_GroundTypes` | terrain definitions |
| 11 | `CTerrainGenStep_Edges` | terrain definitions |
| 12 | `CTerrainGenStep_Difficulty` | seeds[15], terrain definitions |
| 13 | `CTerrainGenStep_VariantHints` | seeds[16] |
| 14 | `CTerrainGenStep_Specials` | seeds[12], terrain definitions |
| 15 | `CTerrainGenStep_Treasure` | seeds[11], special-terrain definitions |
| 16 | `CTerrainGenStep_Beautify` | seeds[10], terrain definitions |

Sub-seeds 2, 5, 13 and 17 are not passed to any step here.

## Terrain data (`Assets/JSON/Terrain/`)

* `TerrainDefinitions.json`: 12 terrains (Grass, Forest, HeavyForest, Hills, Mountain, Volcano, Snow, Lake,
  Desert, River, Jungle, Edge) with ground type, `levelModifier` (Volcano +5, Jungle +3, Snow +1),
  `minimumOnMap` / `maximumOnMap` (e.g. Volcano 5–15, Mountain and Lake at most 100), rewards
  (`mob_cashFixed` 100 + `mob_cashDiff` 10 per difficulty, `mob_xpDiff` 10) and track variations.
* `TerrainDefinitionsSpecial.json`: 15 special tiles (Wattle Trees, Tranquil Glade, Glacier, Shipwreck,
  Phase Crystal, Sticky Sap Plant, Consecrated Ground, MOAB Graveyard, Caves (+2 level), Crash Site,
  Bloonchipper Blueprint, Submarine Alliance, Engineer Rescue, Dragon Slayer event, Forgotten Garden).
* `TerrainDifficulty.json`: tile difficulty by distance from the village:
  1→1, 2→3, 3→6, 4→9, 5→11, 6→14, 7→16, 8→19, 9→23, 10→28, 11→36, 12→44, 13→50, 14→53, 15→55, 16→57,
  17→59, 18+→60.
* `TerrainTowers.json`: per terrain, towers that are **disallowed** (e.g. Mountain: Monkey Ace, Heli,
  Banana Farm, Dartling) and **favoured** (cost ×0.85, e.g. Mountain: Ice Tower).
* `TrackDifficulty.json`: 94 tracks with a difficulty multiplier and the terrain they belong to.

## Next

Port each step exactly (they are 45–572 lines of decompiled C each), the Perlin permutation shuffle and
Android `rand()`, then check the port against a real city save's `TerrainSeed` and its tiles.
