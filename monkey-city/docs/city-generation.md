# City map generation (Monkey City Android 1.13)

A city's whole map is generated from one number, `TerrainSeed`, stored in the city save
(`Assets/JSON/City/Default_City.save` shows the format: `{"TerrainSeed": …, "MonkeyCityWorld": {…}}`).
Given the seed and the generator below, the bot can rebuild every tile of any city.

## Grid

`CCityManager` setup (0x8f1aa0): **60 × 52 tiles** (`0x3c × 0x34`, 3,120 tiles), each split 4 × 4 into a
**240 × 208 sub-cell** grid. Saved building positions (`OwnedTileData[].Position`) index the sub-cell grid.

New grids (0x86cd74, our name `TerrainGrid`; the game has no RTTI for it) hold `width`, `height` and a
vector of 16-byte tiles. A new tile (0x86cf54) has word 0 = `0x1fb00` in its low 24 bits (the top byte is
left as allocated), word 1 left as allocated, words 2 and 3 zero. Word 0: river shape in bits 3–5, terrain
code in bits 9–12.

Terrain codes (bits 9–12) follow the game's name table (`TerrainTypeFromString`, Android 0x8618ac;
the names sit in that order in .rodata): 0 Grass, 1 Forest, 2 HeavyForest, 3 Hills, 4 Mountain,
5 Volcano, 6 Snow, 7 Desert, 8 River, 9 Jungle, 10 Ruins, 11 Lake, 12 Edge, 13 none. Bits 17–23
hold the tile's difficulty; words 2 and 3 two floats set by the Difficulty step. A new tile holds 13, and the game's terrain getter returns −1 for it, so it never
equals a real terrain. Every step writes a whole code (the compiler's mask-and-or pairs all assign
the full 4 bits).

Neighbour order (Windows 0x116c740, Android 0x15bc790), clockwise from north:
(0,−1) (1,−1) (1,0) (1,1) (0,1) (−1,1) (−1,0) (−1,−1).

The village is 3 × 3 tiles with its top-left at (width/2 − 1, height/2 − 1) = (29, 25).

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
| 15 | `CTerrainGenStep_Treasure` | seeds[11], built-in chest list |
| 16 | `CTerrainGenStep_Beautify` | seeds[10], terrain definitions |

Sub-seeds 2, 5, 13 and 17 are not passed to any step here.

## Steps ported so far

Rust: `monkey-city/sim/src/terrain/` in the bot repo. Each step owns a `CRndm` (`boost::make_shared<CRndm>`,
0x86afd8): initial seed, state = seed, draw counter, debug flag that prints every draw as `Rnd Num: %u`.

**Grass** (0x865bfc; Windows 0x5e9bf0): clears bits 9–12 of every tile.

**River** (0x865c80; Windows 0x5ea4c0), `margin` = 1 (set by its factory, 0x864228):

```
side = draw; off = draw & 3
column = side even ? village.x - 2 - off : village.x + village.w + 1 + off
Carve(down) then Carve(up)
```

`Carve` (0x865dc8; Windows 0x5ebce0, which decompiles far more cleanly) starts at the village's top row going
down, or one row above it going up, and stops when it reaches row 0 or row height−1. Per row:

1. Sideways step from the previous one: after −1 draw `(r & 1) − 1`, after 0 `(r % 3) − 1`, after +1 `r & 1`.
2. Straight on with the next row (`y + 1`, in both directions) inside the village grown by `margin`:
   turn the way it was already turning, else −1. A sideways move landing inside it: go straight.
   The village tests are unsigned, with right/bottom bound `x + w + 2·margin` (exclusive).
3. Landing on column 0 → column 1, or past width−2 → width−2; both count as going straight.
4. The tile left behind gets terrain 8 (bit 12 set, bits 9–11 cleared) and a shape code from
   (step, previous step): (−1,−1) 1/4, (−1,0) 3/5, (0,−1) 2/6, (0,+1) 5/3, (+1,0) 6/2, (+1,+1) 4/1
   (going down / going up); anything else 0.

### Perlin noise (Android 0x85ad30 ctor, 0x85b000 sampler, 0x85b0b8 one octave; Windows 0x5e05d0,
0x5e07c0, 0x5e0820, shuffle 0x5e0d30)

* Octave i: frequency 2^i (an int), amplitude persistence^i; then every amplitude is multiplied by
  `1/sum` (not divided by the sum).
* Permutation: Ken Perlin's reference table (Windows 0xf8dd38). Seed 0 copies entries 1 to 255 and leaves entry 0 unset (Android); otherwise an
  inside-out Fisher–Yates with a `CRndm` on the seed: `p[0]=ref[0]; for i in 1..255: j = draw % (i+1);
  p[i] = p[j]; p[j] = ref[i]`, then duplicated to 512 entries.
* One octave is Ken Perlin's improved noise at (f·x, f·y, f·z): fade `((t·6−15)·t+10)·t·t·t`,
  lerp `(b−a)·t+a`, the standard `grad` (h & 15).
* Sampler: `x/scale_x`, `y/scale_y`, z = 48454.5; sum of octaves × amplitude; returns
  `(int)((n·0.5+0.5)·255)`; 127 if there are no octaves.
* **No fused multiply-add on either build**: the Android noise code has no `fmadd`/`fmsub` (checked in
  the disassembly, 0x85b000–0x85b41c), and the Windows build uses plain SSE2 doubles, so both give
  identical maps.

Noises used: main (3 octaves, 0.5, sub-seed 1, scale 7), Forest (2, 0.5, sub-seed 4, scale 3.5),
Jungle (3, 0.5, sub-seed 7, scale 7), Desert (2, 0.5, sub-seed 9, scale 4.5). Factories:
`boost::make_shared<CTerrainGenStep_*>` at 0x864394 (Forest), 0x864528 (Hills), 0x8646c4 (Jungle),
0x864858 (Lakes), 0x864aa8 (Desert).

### Forest, Hills, Jungle, Desert

Each walks the map row by row (y outer), skipping the village and river tiles, and samples a noise at
the tile's (x, y):

| Step | Noise | Rule |
|---|---|---|
| Forest (Windows 0x5e9a20) | Forest | 161+ → heavy forest, 126–160 → forest |
| Hills (Windows 0x5e9d20) | main | 173+ → volcano, 155–172 → mountain, 148–154 → hills |
| Jungle (Windows 0x5e9f10) | Jungle | 159+ → jungle |
| Desert (Windows 0x5e9150) | main and Desert | also skips lakes; main < 115 **and** Desert > 149 → desert |

### Lakes (Windows 0x5ea0d0)

A `CRndm` on sub-seed 8 plus the main noise. Pass 1, row by row: a tile outside the village that is
neither river nor next to one (`TerrainGrid::IsOrNextTo`, Android 0x865b08, Windows 0x5eccc0) and
whose main sample is 69, 70, 150 or 151 starts a lake: `n = draw % 3 + 5`, then
`LakeShape` (Android 0x866e68, Windows 0x5eba00), a self-avoiding random walk of n steps: each step
draws `d = draw & 7` and turns clockwise through the neighbour order past visited tiles (if all 8 are
visited it steps onto the last one tried). Pass 2: every lake tile inside the map, outside the village
and not on or next to a river becomes lake (11).

### Snow (Windows 0x5ea590)

`CRndm` on sub-seed 6. Ghidra types the locals as floats; they are ints. Draws in order:

```
x0 = village.x + side() * (10 + r % (width/2 - 10))      # r % m only if m > 0
y0 = village.y + side() * (10 + r % (height/2 - 10))
3 times: x_i = x0 + side() * (r % 3 + 1) ; y_i = y0 + side() * (r % 3 + 1)   # draw order: x size, x side, y size, y side
side(): draw / 2147483646.0 < 0.5 ? +1 : -1
```

Every tile outside the village that is neither river nor next to one, with `sqrtf(dx² + dy²) <= 3`
to any of the 4 centres, becomes snow (6).

### Corrections (Windows 0x5e8f00)

Walks the ring around the village (the village grown by 1) from its top-left: right, down, left, up,
sides `w+2`, `h+2`, `w+2`, `h+2` tiles; the walk stops on each corner and starts the next side there,
so corners are visited twice. A tile whose definition has `levelModifier != 0` (volcano 5, snow 1,
jungle 3) or that is hills, river or lake is re-rolled with a `CRndm` on sub-seed 14:
`{grass, forest, heavy forest, mountain, grass}[draw % 5]`. Tiles with no definition (ruins) are skipped.

`CTerrainDefinition` layout (Android / Windows): type +0x8 / +0x4, special item +0xc / +0x8,
`levelModifier` +0x10 / +0xc, ground type – / +0xac. Definitions are indexed by type code
(`CTerrainDefinitionManager`, Android 0x85e2e8 loop).

### Difficulty (Windows 0x5e9380)

`CRndm` on sub-seed 15; two draws per tile, every tile row by row, village included:

```
d = Chebyshev distance to the village rectangle (0 inside)
difficulty = TerrainDifficulty.json[d - 1] (last entry past the end), 0 inside       -> bits 17-23
scale = max(1, (float)(difficulty * 0.1))
word2 = roundf((2u - 1) * scale), u = (float)draw / 2^31; 0 when d == 1           (f32 bits)
word3 = (difficulty <= 4 ? 0.5 : 1) * (float)draw / 2^31                         (f32 bits)
```

Then the **starting tile** (village.x + w, village.y), right of the village's top row: terrain grass,
ground type from the grass definition, word2 = 0.0, word3 = −1.0, and if the grass definition has a
`Grass1Def` variation, word3 = its index / variation count.

### GroundTypes (Windows 0x5e9c50)

Every tile with a terrain that has a definition gets the definition's ground type in bits 6–8
(−1 → 4). Ground codes, from the static name table the Android build builds in each translation
unit (e.g. image 0x1de6a4–0x1de750, slots 0x18 apart): 0 SnowGround, 1 GrassGround, 2 DesertGround,
3 WaterGround, 4 none.

Tile word 0 so far: bit 0 picture fixed, bits 3–5 picture (variant) index (the River step keeps its
piece shape there), bits 6–8 ground type, bits 9–12 terrain, bits 13–16 special (15 none), bits 17–23
difficulty.

### Edges (Windows 0x5e9800)

Top row (y = 0, from row 1) and bottom row (y = h−1, from row h−2): terrain 12 (edge), ground type of
the neighbouring tile, bit 0 set, and picture:

* top: 2 `topEdgeWater` if the tile below is river with picture 0, 3 or 6; 1 `topEdge2` if it is
  mountain or volcano; else 0 `topEdge1`;
* bottom: 4 `bottomEdgeWater` if the tile above is river with picture 0, 2 or 5; else 3 `bottomEdge`.

The indices are positions in EdgeTerrain's `mob_variations`.

### VariantHints (Windows 0x5eb930)

Word 1 of every tile = low byte of one draw from a `CRndm` on sub-seed 16.

### Specials (Windows 0x5eaa10)

`CRndm` on sub-seed 12. Returns false (map rejected, `Generate` tries again) if any special can't be
placed.

1. Tile lists by terrain code, row by row (0x5edef0).
2. Requests (0x18 bytes: special, list, min, max, block width, block height):

| # | Special | On | Distance | Block |
|---|---|---|---|---|
| 0 | WattleTrees | forest | 3–20 | 1×1 |
| 1 | TranquilGlade | heavy forest | 3–20 | 1×1 |
| 2 | Glacier | snow | 3–20 | 1×1 |
| 3 | Shipwreck | lake | 3–20 | 1×1 |
| 4 | PhaseCrystal | volcano | 7–20 | 1×2 |
| 5 | StickySapPlant | jungle | 3–20 | 1×1 |
| 6 | ConsecratedGround | jungle | 6–20 | 3×3 |
| 7 | MOABGraveyard | desert | 5–20 | 1×1 |
| 8 | Caves | mountain | 3–20 | 1×1 |
| 9 | HeliCrash | hills | 4–5 | 1×1 |
| 10 | BloonchipperBlueprint | mountain | 4–5 | 1×1 |
| 11 | SubmarineAlliance | lake | 4–5 | 1×1 |
| 12 | EngineerRescue | heavy forest | 4–5 | 1×1 |
| 13 | EventMission | grass | 3–4 | 1×1, only when `vf2`'s 3rd argument > 1 |

   The special index is the definition's position in `TerrainDefinitionsSpecial.json`.
3. Each request is pushed `quantityPerMap` times; the list is shuffled (`swap(i, draw % n)`).
4. Placement in that order (0x5e89e0), with start distance `(int)f`, f = 3.0 + 0.5 per request so
   far (3, 4, 4, 5, 5, …):
   * shuffle the terrain's tile list in place (the list is shared, so shuffles accumulate);
   * wrap the start into [min, max]; scan distances start … start+max−min−1, wrapping past max;
   * per distance, the first listed tile without a special at exactly that distance whose
     width × height block (anchored top-left) is inside the map and free (0x5ecdf0: not
     river/lake/edge, no special, bits 1–2 clear, not in the village) gets the special (bits 13–16);
   * otherwise the nearest listed tile seen with distance > min; if none, fail.

`FUN_00c4d640` in the Windows build is the float-to-int conversion (`_ftol`); the Android build shows
the start distance as `(int)(f += 0.5)`.

Checked: all 23 specials of the real city are where the game shows them.

### Treasure (Android 0x869248, Windows 0x5eb240)

`CRndm` on sub-seed 11. Reads a list of (distance, chest type) pairs; see **Chest list** below.

1. Extend the list with (d, 2) for d from its last distance up to village.y − 2 (the last distance
   appears twice).
2. Per entry (d, type), up to 500 tries: draw A picks top/bottom (≥ 0.5) or left/right, draw B the far
   or near side, draw C the position: `(vx − d) + (int)(C/2147483646 · (w + 2d))` along a top/bottom
   side at y = `vy + h − 1 + d` or `vy − d` (left/right sides likewise with x and h). Accepted when
   the tile is not river/lake/edge (mask 0x1900 on the code), `(bits & 0x1e006) == 0x1e000` (no
   special, no chest) and outside the village; the chest type goes in bits 1–2. 500 failures reject
   the map.
3. Columns beyond the last ring: `count = min(vx − last − 2, width − (last + vx + w + 1))`; for each
   i, one draw picks right (`x = last + vx + w + 1 + i`) or left (`x = vx − last − 1 − i`), then up
   to 500 draws of `y = draw % (height − 2)` until a tile passes the same test; type 2 (bits 1–2 = 2).

#### Chest list (traced)

The list is built into the game, the same in both builds. Its owner is a small object with no RTTI
(`CSpecialItemManager`, 0x38 bytes; earlier called `TreasureManager` here) that `CBloonsTD5Game` creates at start-up (Android 0x76a05c)
and passes to `CGameSystemPointers` as its 25th argument, which stores it at **+0x198** (Android
0x6a0a0c; destructor at 0x76a44c):

* +0x00: `std::vector<std::pair<int,int>>`, the chest list;
* +0x18: `std::vector<Item*>`, a weighted item table (`FindItem(id)` 0x76ba74;
  `PickRandomItem` 0x76bab8 draws from a fresh `CRndm` seeded with `rand()`; used by the city screen).

The constructor pushes 14 (distance, type) pairs:

```
(3,1) (4,2) (5,1) (6,2) (7,1) (8,2) (9,2) (10,2) (11,2) (13,2) (15,2) (17,2) (19,2) (21,2)
```

Windows: the same 14 pairs as `mov` immediates in its constructor at 0x52bea0.

Path to the step: `CCityManager::SetupMap` (0x8f1aa0) reads `*(systems + 0x198)` and the terrain
definitions `*(systems + 0x138)` and builds the generator (`CTerrainGenerator::CTerrainGenerator`,
0x862128: +0 definitions, +8 this object). `Generate` passes `gen + 8` to the Treasure factory
(`boost::make_shared<CTerrainGenStep_Treasure>`, 0x8656b8), which stores the pointer at step +0x18; the
step copies the vector at its +0.

With the extension in step 1 (village.y = 25 → distances 21, 22, 23 of type 2) and 4 columns in step
3, every map gets 21 chests if it isn't rejected. On the real city all 10 chests seen in screenshots
come out of this list, including the one at **(26, 22)**, distance 3 from the village: it is the first
entry's type-1 chest, not a tutorial chest. (An earlier fitted list, a single type-0 entry at
distance 4, also placed the 9 outer chests seen, but not (26, 22), and 24 chests in all.)

#### Chest rewards (traced)

The owner object is `CSpecialItemManager` (RTTI name from `CSpecialItemManager::LoadDefinitionData`
0x76a4d0, which fills the +0x18 table from `Assets/JSON/City/SpecialItems.json`). Each item: id at
+0x00 (`_ID` through `SpecialItemIdFromString` 0x861cd4: `1 << (index − 1)` in a start-up string table at
0x15bc500 whose index 0 is "Invalid", 1 CityCash, 2 MagicBananaBag … 25 GoldenEggScrambler; full list in
BTD5-bot `monkey-city/sim/src/chest.rs`), `rarity` at +0x24, `minCityIndex` at +0x2c, `hideUntilOwned`
at +0x30, `text_type` at +0x20.
More keys: `mob_effectJSON` {`Type`, `Value`, `Building`} is the item's bonus in the city, `mob_gameSetupModJSON`,
`mob_gameRulesModJSON` and `mob_towerModifierJSON` {`TowerModifiers`} change a battle. The last four are JSON texts inside JSON.
An item with `minCityIndex` −1 is skipped. `SpecialItemName` (0x861de8), used for reports, starts its table of ids at 2 instead
of 1, so the reported name is one item too low (id 2, MagicBananaBag, is reported as "Invalid").

When a tile with a chest is captured, the city screen calls `PickRandomItem(manager, type)` (0x76bab8)
with `type = (code >> 1) & 3` (`ubfx w1, w8, #1, #2` at 0xa63384 and 0xa69b10; Ghidra drops the
argument) and stores the item's id in the battle result (+0x78):

* **Type 1: CityCash.** The first item with id 1; no draw.
* **Type 2 (any type ≠ 1): a random special item.** A `CRndm` seeded with `rand()` (so not
  reproducible from the city seed). Eligible, in table order: `minCityIndex >= currentCity`
  (profile +0x210; `cmp w12, w11; b.lt skip`, signed), id ≠ 1, not owned (`id & city[+0x240] == 0`),
  `rarity != −1`. Each gets `start = total`, then `total += rarity`. One draw `r`; `r %= total`
  (unsigned) if `total >= 1`. From the last eligible item back to the first, the first with
  `r > start` (signed) wins; if none, CityCash. So item k covers `r` in `(start_k, start_k + rarity_k]`
  and `r = 0` gives CityCash.

With the shipped JSON (all `minCityIndex` 0) the random pool in the first city is 11 items, total
rarity 2895: MagicBananaBag 500, BlessedDart 1000, BananaReplicator 600, RevengeStick 250,
PortableDartMonkey 50, MagicCoinPurse 200, EpicMagicCoinPurse 20, LogisticalBoots 100,
MagicSpanner 40, DarkTempleIdol 5, BottleRocket 130. Read literally, the city-index test excludes
every item from the second city on, so type-2 chests there give CityCash; not checked in game.
How much cash CityCash gives was not traced.

Ported: BTD5-bot `monkey-city/sim/src/chest.rs`.

### Beautify (Windows 0x5e8d30), the last step

`CRndm` on sub-seed 10, row by row. For a tile with a special (bits 13–16 ≠ 15) the special's
definition is used; otherwise river and edge tiles are skipped, and grass, snow, desert and lake tiles
first draw once and are skipped when `draw / 2147483646.0 >= 0.699999988` (the float 0.7). Then, if the
definition has pictures (`mob_variations`), picture = draw % count; bit 0 is set either way.

### Generate and retries (Android 0x862130, `CCityManager::SetupMap` 0x8f1aa0)

`SetupMap` calls `srand(startup time)` (the time is stored at app start, `CApp`), then loops
`Generate(gen, grid, village, &seed, arg)` until it succeeds, building a new grid each time; after the
first failure the seed is set to 0. `TerrainSeeds` (0x875690) turns seed 0 into a `rand()` draw (retried
while 0), and `Generate` writes the seed it used into the grid's first word, which is what the save
keeps. So a saved `TerrainSeed` always generates on the first try, and only brand-new cities depend on
the C library's `rand()` (which differs between the Android and Windows builds).

The 5th argument (`*(cityData + 0x14)`) only decides whether Specials adds the EventMission request,
whose quantity is 0, so it never changes a map.

Port speed: about 440 maps per second per thread; Perlin noise is about 85% of the time.

### Checked against a real city

A Steam city save (`Profile.save`: see `monkey-city/tools/read_save.py` in the bot repo; the archive's
password is in `secrets/bmc/bmc.env`) gave `TerrainSeed` 1767701723 with no `TerrainMods`. Every river,
lake, desert, hills, mountain, volcano and jungle tile in eight screenshots around the village lines up
with the port's output. The one tile that differed after Desert, the starting tile, is grass in the game,
and the port turns it into grass at the Difficulty step.

Save format: ZipCrypto archive written by minizip with `crcForCrypting = 0`, so each member's password
check byte is 0 and stock unzip tools reject the right password. Members: `Profile.data` (DGDATA →
JSON; `Cities[].TerrainSeed`, `TerrainVersion`, `TerrainMods`) and `City_N.data` (binary, magic
`CMKN`; its stored CRC does not match the data). Steam keeps it at
`<Steam>/userdata/<account>/1252780/local/Data/Docs/<NK id>/Profile.save`
(`CProfileControl::SaveThread`, Android 0x7f89dc).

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
* `TrackDifficulty.json`: 94 tracks with a difficulty multiplier and the terrain they belong to. Each terrain's list is sorted by
  difficulty when it is read (0x85bcd4).
* The five files are read by `CTerrainDefinitionManager` (0x85e0e0; matching source in `tools/match/mc/TerrainDefinitionManager.cpp`).
  A terrain without `replayable` in the special file can't be played again; plain terrains always can.

## Fog (`CityView.cpp`)
Tiles up to four away from an owned tile are looked at. Neighbours, and tiles with a chest or a special terrain, are fully
visible (2); the others are dimmed (1). This is only a picture, no rule depends on it here.

## Next

Port the remaining steps exactly (they are 45–572 lines of decompiled C each), the Perlin permutation shuffle and
Android `rand()`, then check the port against a real city save's `TerrainSeed` and its tiles.
