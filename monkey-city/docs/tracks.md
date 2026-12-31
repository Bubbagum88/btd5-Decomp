# Battle tracks (Monkey City)

The Android build downloads its tracks after install (`NKDLCManagerImpl`, bundle list from a remote
`ab_config` → `dlc_links` / `rootURL`), into app-private storage that adb cannot read without root
(`adb backup` returns an empty archive: the app targets SDK 34). The **Steam build ships the same
bundles** in its install folder: `AssetBundles/*.jet` (17 bundles, listed in `AssetBundles/packages.json`),
the same ZipCrypto archives as `data.jet`, opened with the same password (`secrets/bmc/bmc.env`).

Track bundles: one per terrain (Grass 9, Desert 7, Forest 7, HeavyForest 7, Mountain 7, Jungle 6, Snow 6,
Hills 5, Lake 5, River 5, Volcano 4), `Bosses` (4) and `Special` (12 special-tile tracks); `city`,
`buildings`, `in_game` and `Easter` hold no tracks. **84 tracks** in all.

Format: identical to BTD5 (480 × 320 `.mask`, JSON `.path` graph, `.map`), but stored flat
(`LevelDefinitions/level_Grass1Def.mask`) rather than one folder per map. `tools/maps.py` reads both
layouts and takes several roots:

```
python3 -I tools/maps.py <bundle>/Assets/JSON [<bundle>/Assets/JSON ...] <out dir> --png
```

Difficulty is the `TrackDifficulty.json` multiplier for the track; terrain is the terrain type it is used on.

| Track | Bundle | Terrain | Difficulty × | Entrances/exits | Shortest route | Land % | Water % |
|---|---|---|---|---|---|---|---|
| `level_Blastapopoulos_Def` | Bosses | — | — | 1/1 | 1582.7 | 56.1 | 0.0 |
| `level_Bloonarius_Def` | Bosses | — | — | 1/1 | 1638.1 | 11.9 | 67.5 |
| `level_Dreadbloon_Def` | Bosses | — | — | 1/1 | 1928.5 | 55.0 | 0.0 |
| `level_Vortex_Def` | Bosses | — | — | 1/2 | 1407.0 | 64.0 | 0.0 |
| `level_Desert1Def` | Desert | DesertTerrain | 1.0 | 1/1 | 1605.7 | 80.3 | 0.0 |
| `level_Desert2Def` | Desert | DesertTerrain | 1.0 | 1/1 | 1736.3 | 78.2 | 0.0 |
| `level_Desert3Def` | Desert | DesertTerrain | 1.0 | 1/1 | 2154.2 | 73.2 | 0.0 |
| `level_Desert4Def` | Desert | DesertTerrain | 1.15 | 1/1 | 1267.0 | 84.5 | 0.0 |
| `level_Desert5Def` | Desert | DesertTerrain | 1.0 | 2/2 | 1000.7 | 78.6 | 0.0 |
| `level_Desert6Def` | Desert | DesertTerrain | 1.0 | 1/1 | 1742.2 | 72.7 | 5.7 |
| `level_Desert7Def` | Desert | DesertTerrain | 1.0 | 1/1 | 1910.6 | 70.8 | 4.3 |
| `level_Forest1Def` | Forest | ForestTerrain | 1.0 | 1/1 | 1570.2 | 66.5 | 0.0 |
| `level_Forest2Def` | Forest | ForestTerrain | 1.0 | 1/1 | 1468.3 | 67.8 | 0.0 |
| `level_Forest3Def` | Forest | ForestTerrain | 1.0 | 1/1 | 1381.9 | 67.7 | 0.0 |
| `level_Forest4Def` | Forest | ForestTerrain | 1.0 | 1/1 | 1480.5 | 62.4 | 0.0 |
| `level_Forest5Def` | Forest | ForestTerrain | 1.25 | 2/2 | 1170.6 | 66.8 | 0.0 |
| `level_Forest6Def` | Forest | ForestTerrain | 1.25 | 1/1 | 1694.5 | 70.2 | 4.4 |
| `level_Forest7Def` | Forest | ForestTerrain | 1.25 | 1/1 | 1842.9 | 66.4 | 5.7 |
| `level_Grass1Def` | Grass | GrassTerrain | 1.1 | 1/1 | 1152.1 | 77.0 | 0.0 |
| `level_Grass2Def` | Grass | GrassTerrain | 1.05 | 1/1 | 1401.9 | 71.3 | 0.0 |
| `level_Grass3Def` | Grass | GrassTerrain | 1.18 | 1/1 | 1273.6 | 79.6 | 0.0 |
| `level_Grass4Def` | Grass | GrassTerrain | 1.0 | 1/1 | 2103.0 | 67.9 | 0.0 |
| `level_Grass5Def` | Grass | GrassTerrain | 1.0 | 1/1 | 1601.6 | 74.6 | 0.0 |
| `level_Grass6Def` | Grass | GrassTerrain | 1.0 | 2/2 | 1836.4 | 65.3 | 0.0 |
| `level_Grass7Def` | Grass | GrassTerrain | 1.0 | 1/1 | 1523.3 | 74.5 | 2.3 |
| `level_Grass8Def` | Grass | GrassTerrain | 1.0 | 1/1 | 1348.0 | 66.9 | 13.0 |
| `level_Grass9Def` | Grass | GrassTerrain | 1.0 | 1/1 | 1471.1 | 75.0 | 1.9 |
| `level_HeavyForest1Def` | HeavyForest | HeavyForestTerrain | 1.0 | 1/1 | 1274.4 | 70.7 | 0.0 |
| `level_HeavyForest2Def` | HeavyForest | HeavyForestTerrain | 1.0 | 2/2 | 1184.5 | 69.2 | 0.0 |
| `level_HeavyForest3Def` | HeavyForest | HeavyForestTerrain | 1.0 | 1/1 | 1681.2 | 64.8 | 0.0 |
| `level_HeavyForest4Def` | HeavyForest | HeavyForestTerrain | 1.1 | 1/1 | 1147.6 | 72.7 | 0.0 |
| `level_HeavyForest5Def` | HeavyForest | HeavyForestTerrain | 1.3 | 2/2 | 1044.3 | 75.5 | 0.0 |
| `level_HeavyForest6Def` | HeavyForest | HeavyForestTerrain | 1.3 | 1/1 | 1335.2 | 76.3 | 0.0 |
| `level_HeavyForest7Def` | HeavyForest | HeavyForestTerrain | 1.3 | 1/1 | 1262.8 | 65.6 | 1.8 |
| `level_Hills1Def` | Hills | HillsTerrain | 1.2 | 2/2 | 924.9 | 82.2 | 0.0 |
| `level_Hills2Def` | Hills | HillsTerrain | 1.15 | 1/1 | 1331.0 | 80.8 | 0.0 |
| `level_Hills3Def` | Hills | HillsTerrain | 1.1 | 1/1 | 1375.5 | 81.2 | 0.0 |
| `level_Hills4Def` | Hills | HillsTerrain | 1.0 | 1/1 | 1691.9 | 71.3 | 0.0 |
| `level_Hills5Def` | Hills | HillsTerrain | 1.2 | 2/2 | 1172.6 | 79.9 | 0.0 |
| `level_Jungle1Def` | Jungle | JungleTerrain | 1.0 | 1/1 | 1712.7 | 77.0 | 0.0 |
| `level_Jungle2Def` | Jungle | JungleTerrain | 1.0 | 1/1 | 1861.4 | 74.8 | 0.0 |
| `level_Jungle3Def` | Jungle | JungleTerrain | 1.15 | 1/1 | 1044.8 | 81.3 | 0.0 |
| `level_Jungle4Def` | Jungle | JungleTerrain | 1.2 | 1/1 | 1290.4 | 78.5 | 0.0 |
| `level_Jungle5Def` | Jungle | JungleTerrain | 1.35 | 2/2 | 1353.2 | 63.3 | 0.0 |
| `level_StickySapDef` | Jungle |  | 1.0 | 1/1 | 1247.1 | 79.4 | 0.0 |
| `level_Lake1Def` | Lake | LakeTerrain | 1.1 | 1/1 | 947.3 | 48.9 | 35.2 |
| `level_Lake2Def` | Lake | LakeTerrain | 1.0 | 1/1 | 1476.7 | 9.7 | 90.3 |
| `level_Lake3Def` | Lake | LakeTerrain | 1.3 | 1/1 | 1094.8 | 30.7 | 60.2 |
| `level_Lake4Def` | Lake | LakeTerrain | 1.0 | 1/1 | 1507.2 | 31.4 | 50.5 |
| `level_Lake5Def` | Lake | LakeTerrain | 1.0 | 1/1 | 1543.9 | 22.2 | 71.9 |
| `level_Mountain1Def` | Mountain | MountainTerrain | 1.0 | 1/1 | 1139.6 | 71.3 | 0.0 |
| `level_Mountain2Def` | Mountain | MountainTerrain | 1.0 | 1/1 | 2047.7 | 56.4 | 0.0 |
| `level_Mountain3Def` | Mountain | MountainTerrain | 1.0 | 1/1 | 1642.6 | 63.9 | 0.0 |
| `level_Mountain4Def` | Mountain | MountainTerrain | 1.1 | 1/1 | 1003.0 | 66.1 | 0.0 |
| `level_Mountain5Def` | Mountain | MountainTerrain | 1.0 | 1/1 | 1755.4 | 60.2 | 0.0 |
| `level_Mountain6Def` | Mountain | MountainTerrain | 1.0 | 1/1 | 1119.5 | 68.2 | 2.4 |
| `level_Mountain7Def` | Mountain | MountainTerrain | 1.0 | 1/1 | 1739.4 | 52.8 | 10.8 |
| `level_River1Def` | River | RiverTerrain | 1.0 | 1/1 | 1631.8 | 63.3 | 32.0 |
| `level_River2Def` | River | RiverTerrain | 1.1 | 1/1 | 1561.3 | 55.5 | 36.4 |
| `level_River3Def` | River | RiverTerrain | 1.05 | 1/1 | 1231.5 | 53.1 | 43.3 |
| `level_River4Def` | River | RiverTerrain | 1.0 | 1/1 | 1380.1 | 39.2 | 57.3 |
| `level_River5Def` | River | RiverTerrain | 1.0 | 1/1 | 1610.6 | 42.8 | 54.3 |
| `level_GlacierDef` | Snow |  | 1.05 | 1/1 | 1441.7 | 71.5 | 0.0 |
| `level_Snow1Def` | Snow | SnowTerrain | 1.0 | 1/1 | 1628.5 | 72.4 | 0.0 |
| `level_Snow2Def` | Snow | SnowTerrain | 1.0 | 1/1 | 2240.2 | 66.5 | 0.0 |
| `level_Snow3Def` | Snow | SnowTerrain | 1.0 | 1/1 | 1698.5 | 70.9 | 0.0 |
| `level_Snow4Def` | Snow | SnowTerrain | 1.3 | 2/2 | 834.8 | 76.2 | 0.0 |
| `level_Snow5Def` | Snow | SnowTerrain | 1.15 | 2/2 | 931.0 | 73.4 | 0.0 |
| `level_Blueprints_Def` | Special |  | 1.0 | 2/2 | 992.0 | 51.5 | 0.0 |
| `level_CaveDef` | Special |  | 1.2 | 3/3 | 772.5 | 61.5 | 0.0 |
| `level_EngineerRescue_Def` | Special |  | 1.0 | 1/1 | 1136.0 | 76.0 | 3.0 |
| `level_ForgottenGarden_Def` | Special |  | 1.0 | 1/1 | 2184.8 | 45.3 | 3.6 |
| `level_HeliCrash_Def` | Special |  | 1.0 | 2/0 | 882.7 | 63.5 | 0.0 |
| `level_MoabGraveyardDef` | Special |  | 1.0 | 1/1 | 939.5 | 85.8 | 0.0 |
| `level_PhaseCrystal1Def` | Special |  | 1.2 | 4/4 | 683.0 | 69.1 | 0.0 |
| `level_Ruins1Def` | Special |  | 1.2 | 2/2 | 415.0 | 79.9 | 0.0 |
| `level_ShipwreckDef` | Special |  | 1.0 | 1/1 | 2244.1 | 8.0 | 89.8 |
| `level_SubmarineAlliance_Def` | Special |  | 1.0 | 2/2 | 498.3 | 21.3 | 78.7 |
| `level_TranquilGladeDef` | Special |  | 1.0 | 1/1 | 1994.4 | 57.8 | 0.0 |
| `level_WattleTreesDef` | Special |  | 1.0 | 1/1 | 1667.5 | 53.4 | 8.3 |
| `level_Volcano1Def` | Volcano | VolcanoTerrain | 1.25 | 1/1 | 879.0 | 67.3 | 0.0 |
| `level_Volcano2Def` | Volcano | VolcanoTerrain | 1.0 | 1/1 | 1019.4 | 53.9 | 0.0 |
| `level_Volcano3Def` | Volcano | VolcanoTerrain | 1.0 | 1/1 | 1505.7 | 45.3 | 0.0 |
| `level_Volcano4Def` | Volcano | VolcanoTerrain | 1.0 | 1/1 | 1817.4 | 24.7 | 0.0 |

## Entrances (`CPathManager`, `CPathModifierFactory`)
Matched code: `PathManager.cpp`, `PathModifierFactory.cpp`, `DepthFirstPathFinder.cpp`, `SparseGraphHelper.cpp`.

- Entrances are the nodes with flag 1, in the order of the `.path` file. All bloons use entrance 0 unless the track has
  a modifier. Each entrance has one path: a depth-first search along the first links until a node without links, or
  whose first link leads to itself.
- A **reversed** track (0xa434fc) turns every line and link around and swaps flags 1 and 2. Its entrances are listed in the
  order of the original exits (0x90c6c0).
- `Modifiers` of type `pattern` in the `.map` file change the entrance. `pattern` is a list of rows of entrance indices;
  a reversed track uses `reversePattern` if there is one. With rounds counted from 0:
  - when round `r` ends or the round is set: row `(r + 1) % rows`, first entry;
  - after each bloon of round `r`: the next entry of row `r % rows`, in a circle. Rows with one entry don't change.
