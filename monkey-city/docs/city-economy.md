# City economy (Monkey City Android 1.13)

What buildings cost, how many a city may own, power and storage, and the income of farms and
Bloontonium factories. Rust: `buildings.rs` and `placement.rs` in BTD5-bot `monkey-city/sim/src`,
used by the planner in `monkey-city/planner`. Related: [buildings.md](buildings.md) (upgrade files), [research.md](research.md), [rewards.md](rewards.md).
Addresses are image offsets. "Manager" is `CCityManager`, "city" is `CCityProfile`.

## Capturing a tile costs no cash

`CCityProfile::SpendCash` (0x7e9f5c) has these callers, each with a reason string:

| Reason | Callers |
|---|---|
| `BuyingBuilding` | 0xac5da4, 0xaca568 |
| `MoveBuilding` (amount 0) | 0xac5da4 |
| `ResourceUpgrade` | 0x9db44c, 0x9dc004 |
| `TowerUpgrade` | 0x8e3a6c, 0x8e4e08 |
| `BloonUpgrade` | 0x888760, 0x889bbc |
| `Boss Activation` | 0x944254 |
| `PVP Loss` | 0xa6c158 (`ApplyReward`) |
| from Lua | 0xb17f1c |

City cash (+0x1d0) is otherwise written only by `AddCash` 0x7e7f18 and 0x7e6e30. So an attack on a tile
is free. The only optional prices are the Bloonstone supply crate and bonus tower ([store.md](store.md)).
Which tiles may be attacked: [tile-attacks.md](tile-attacks.md).

## Building definition fields

Loader 0x6c4ebc (`BuildingDefinitionFactory.cpp` in `tools/match/mc`, an exact match), offsets into the definition. "needed" means
that a missing key ends the load of the file. A second building with the same `_ID` is skipped.

| Offset | Key | Without the key |
|---|---|---|
| +0x00 / +0x08 | `_ID`, as a hash and as text | needed |
| +0x20 | `populationType`, the tower type | 1 (no tower) |
| +0x28 | `mob_SpawnMonkey` | empty |
| +0x40, +0x5c, +0x58 | `mob_SpawnAircraft`, a JSON text with `Aircraft`, `Speed`, `UseParticles` | empty, 1, false |
| +0x60 | `monkeyMoneyCost` | needed |
| +0x70 | `bloonstoneCost` | 0 |
| +0x80 | `productId`. With it, a building isn't in the list of buildings to buy (factory +0x40) | empty |
| +0x98 | `requiredEvent` | empty |
| +0xb0 | `timeToBuild`, minutes | needed |
| +0xc0 | `mob_minTownLevelAdjusted` | needed |
| +0xd0 | `mob_numAtMinLevel` | -1 |
| +0xe0 | `levelsPerBuild` | 0 |
| +0xf0 | `powerUsed` | needed |
| +0x100 | `xpGivenForBuilding` | needed |
| +0x110 | `mob_inGameTowerCount` | 0 |
| +0x120 | `mob_footprint`, "WxH" in cells | needed |
| +0x128 | `requiresTerrain`, then `requiresTerrainProperty`, in one list | needed; empty |
| +0x140 | `disallowTerrain` | needed |
| +0x158 | `requiresBuilding` | empty |
| +0x170 | `upgrades`: the towers whose upgrades are researched here | needed |
| +0x188 | `buildingUpgrades` | empty |
| +0x1a0 | `requiresMission` (index in the 15-name table at 0x15bc398, 0x861ac4; unknown names are dropped) | empty |
| +0x1b8 | `buildingCategory`: 0 Tower, 1 Upgrade, 2 Special, 3 PVP, 4 Resource, 5 Decorations; anything else 2 | needed |
| +0x1bc | `buildingDisplayCategory`, the same names | needed |
| +0x1c0 | `decorationCategory`: 0 Path, 1 Decor, 2 Fence, 3 Buildings, 4 Monkeys | -1 |
| +0x1c8 | made here: `building_<_ID>_l%02i`, the picture by level | |
| +0x1e0 / +0x208 | `mob_soundEffect` / `particleEmitter` | empty |
| +0x1f8 | `canBuild` | true |
| +0x1f9, +0x1fa | `canStore`, `isPath` | false |
| +0x1fc | `forcedConfiguration` | -1 |
| +0x200 to +0x205 | `forceNoFlip`, `isFence`, `isWall`, `canBeStackedOn`, `canStackOn`, `hasRiverConfig` | false |
| +0x206 | `orientations`, bits (0x8f71a8) | 0 |
| +0x220 | `priority` | false |

Decorations (category 5) are not in the list of buildings to buy either.

## How many: 0x7157b0

`n = mob_numAtMinLevel`, `min = mob_minTownLevelAdjusted`, checked in this order:

1. `n < 0`: unlimited (returns n).
2. `level < min`: 0.
3. `level > 34` and the building is the Windmill or Watermill: unlimited.
4. `levelsPerBuild == 0`: 1. `n` is ignored.
5. `n + (level - min) / levelsPerBuild` (integer division).

## What blocks a purchase: 0x715364

Returns a mask; 0 means it can be bought.

| Bit | Condition |
|---|---|
| 0x01 | a `requiresMission` entry has no owned tile (0x715b3c counts owned tiles whose bits 13..16 of +0x160 are that mission; 15 = none) |
| 0x02 | `level < min` and no stored copy (0x7ff0d8, profile +0x180) |
| 0x04 | the **first** `requiresBuilding` has no finished copy (0x715648); later entries are ignored |
| 0x08 | limit > 0 and limit <= copies in the city, finished or not (0x715928). A limit of 0 does not set it |
| 0x10 | cash < cost |
| 0x20 | Bloonstones < cost |
| 0x40 | `powerUsed != 0` and capacity − used < `powerUsed` |

Placing (0xac5da4, and 0xaca568 after a top-up panel) checks power, cash and Bloonstones again and
spends them. A stored copy is placed for free, with no such checks. If the cost is above the city's cash
capacity the game shows a capacity panel instead of the cash top-up.

## Where a building can stand

The placement overlay's check is 0xacab98. Positions and sizes are in cells, 4×4 to a tile, so the map is
240×208 cells. The footprint is `mob_footprint` ("WxH", definition +0x120 / +0x124). All of these must hold:

* the building touches at most `ceil(W / 4)` by `ceil(H / 4)` tiles. A 3×3 building stays inside one tile and
  a 7×7 farm fills a 2×2 block;
* no other object is in the way (0xacad58 → 0x8f460c). Paths and fences have their own stacking rules;
* the city owns every tile (0xacb0ac → 0x715124);
* no tile is in `disallowTerrain` (+0x140), by the name of its special or its terrain (0x786c44);
* with `requiresTerrain` (+0x128), at least one tile is in that list (0x786f60). The entry `WaterEdge`
  means a dry tile with river or lake among its 8 neighbours.

The city buildings are 3×3, 4×4, 7×7 or 3×7 cells, so two of them can't share a tile.

Also in 0xacab98: the position must be on the map in pixels (`0 <= x < 3840`, `0 <= y < 3328`; a cell is 16 px),
and a flag at overlay +0x341 skips the tile-count rule. A fence turns to the side, of those its definition
allows, that is closest to the pointer inside its cell (0xac83c0; a tie keeps the first in up, right, down, left).

## A new city

Level 1, 0 XP, **1000 cash**, 0 Bloontonium (0x7e6ac8). It owns the 3×3 village (see
[tile-attacks.md](tile-attacks.md)) with these finished buildings, placed by 0x7b7ba0 from the village's
top-left tile:

| Tile | Building |
|---|---|
| (0, 0) | Windmill |
| (1, 0), (2, 0) | Monkey Dart Hall |
| (0, 1) | Monkey Town Hall |
| (0, 2) | Monkey Bank |
| (1, 1) to (2, 2) | Banana Farm |

So the village is full, and the first building needs a captured tile. `Default_City.save` lists the same
buildings one row higher (y 24..26). That file isn't valid JSON (`"TerrainSeed":,`), and the terrain
generator's village and the real city both use y 25..27, so the simulator uses 25. *Assumed: the file is not
what a new city starts from.*

## Building a building

`PlaceBuilding` 0x71a2d4 → 0x8ec278. The timer runs `timeToBuild * 60` seconds; 0 is finished at once.
Power is used from placement (0x718f34), but capacity comes only when it is finished (0x77c6a8 → 0x719050):

| Building | Adds | To |
|---|---|---|
| Windmill, Watermill | tier `Value` | power capacity, manager +0x220 |
| Monkey Bank | tier `Value` | cash capacity, manager +0x230 (read through 0x721e70) |
| Bloon Inflation Factory | 100 (0x158e6c0), any tier | Bloontonium capacity, manager +0x240 |

A new resource building is tier 1 (+0x2b), so `tier1_*` in `ResourceUpgrades.json` is the plain building
and `tier1_Cost` is never charged. 0x71894c takes the capacity (and the power use) away again. It is not
called when a building is damaged, so damaged mills and banks still count.

Finishing gives `xpGivenForBuilding` city XP (`CCityScreen::vf52` 0xa6fd24).

**Quirk:** a finished resource upgrade (0x7194d0) runs 0x71894c, which also subtracts `powerUsed` from the
used power, and nothing adds it back (0x718f34 is only called from 0x8ec278). Used power therefore looks
too low by `powerUsed` until the city is loaded again. Read from the code, not checked in the game, and not
in the simulator.

### What `create_building` 0x8ec278 does

It is the one function that puts a building on the map: a new one, one from a saved city, and one that is moved
(then it gets the existing record and only the map part runs). From `Game/Objects/ObjectFactory.cpp`.

1. **Record** (`CBuildingData` constructor 0x786240, each gets the next number of a global counter). A new building
   starts now and ends `timeToBuild * 60` seconds later; it is built at once only if that time is 0. A saved one keeps
   its flags (built, damaged, upgrade running, research running) and times, with one repair: if its start is more
   than 432,000 s (5 days) after the device's clock, the start becomes now, the end keeps its distance to the start,
   and a `brokenBuildingTime` report is sent.
2. The record goes to the list of decorations (category 5) or of buildings, its power is counted (0x718f34), and if it
   is built its effects are added (0x719050).
3. **Timers:** `AddBuildingTimer` 0x77f904 (build, upgrade and research) and `AddCollectionTimer` 0x77f180, which gets
   the `Value` of the building's resource upgrade tier as limit (0 without one). Both are called for every building.
4. **Map:** every cell of the footprint gets an object with flags from the definition (road, large, path, fence,
   stackable, wall). The last cell holds the picture, taken from the picture store by type, level and path shape
   (0x78de4c). A stackable building goes below what is in the cell, others on top. Paths are joined again (0x8f511c),
   and the tiles around get new corner pictures unless it is a wall.
5. **Pictures that depend on the surroundings** (`SetUpObject` 0x8ed8f8): a wall by its 4 neighbours (table 0x1558380),
   a river building by the river tile's shape, a turned building by its direction, and a Port by the coast or lake
   side it faces.
6. A definition with `spawnMonkey` gets a walker (0x8edf58) with interval `rand() % 30 + 60` and duration
   `rand() % 20 + 100` (*units not traced; they look like seconds*). These two `rand()` calls are the only random
   numbers of placing; they use the C library's generator, not the game's seeded ones.

None of this changes cash, power capacity or XP beyond what the section above lists.

## Resource upgrades

Start (0x9dc004 → 0x77fc50): the panel needs `level >= tierN_RequiredLevel` (0x9dc3e0), then spends
`tierN_Cost`; the timer is `tierN_TimeToUpgrade * 60` s. End (0x77cf2c → 0x7194d0): tier + 1, capacities
swapped, `tierN_XP` city XP (vf55 0xa70d68). For a farm the income clock restarts (0x8a76d4), so
**uncollected cash is lost**: collect before starting, since a farm can't be tapped while it upgrades.

## Farm and factory income

`CCollectionTimer` (0x8a6bfc) belongs to a Banana Farm (type +0x12c = 0) or a Bloon Inflation Factory (1).
Its clock is the building's +0x08 in seconds, set when construction ends. Amount waiting (0x8a808c), with
`t = (double)(now - clock)`; a clock in the future is set to now:

* **Farm:** `(int)(t / (double)s)`, `s` = 10.0f at tier 1, else 5.0f. During the `bmc_bountifulharvest`
  event `s` is divided by the event multiplier (+0x188), when the city level reaches the event's +0xf4.
  So 360 cash per hour at tier 1, 720 above.
* **Factory:** 0x6822b8, `(int)(t / (30.0 / (double)m))`, `m` = 1 or the `bmc_meltdown` multiplier:
  120 per hour.

0x8a79dc clamps it to the timer's cap. The cap is the tier `Value`; for a farm 0x8a856c raises it to
`Value + (int)((float)Value * (float)barns * 0.1f)`. `barns` (manager +0x250, 0x71a9d0) counts finished,
undamaged buildings whose `populationType` is tower flag bit 63 (BananaFarmer): the Banana Barn.

Collecting (`Collect` 0x8a7834) by tap needs a finished, undamaged building with no upgrade or research
running (0xa5d8dc), and at least 1 waiting.

* **Farm (0x8a7ad4):** `room = capacity - cash`. All of it if it fits, and the clock is set to now.
  Otherwise `room` is added and the clock becomes `now - (int)((float)rest * s)` (0x8a7c88), so the rest
  stays in the farm. With no room nothing changes.
* **Factory:** collected by the city screen as soon as 1 is waiting. The clock is reset **before** the room
  check, so what doesn't fit is lost. `AddBloontonium` 0x7e9dbc also clamps the stock to 200 (0x15b21c0).

## Removing and cancelling

* Construction (0xa608d8): if `remaining > total / 2`, `cost / 2` cash back, else nothing. Bloonstones are
  not returned.
* Resource upgrade (0xa608d8 → 0x780364): same rule, `(float)cost * 0.5f`.
* A finished building gives nothing back.
* Removing a building (0x71b444, 0x71ba30) sends `CBuildingDemolishComplete`, whose handler (`vf53`
  0xa70450) adds `xpGivenForBuilding` to the city's **XP debt** (+0xa0, see [rewards.md](rewards.md)).
  Rebuilding therefore gives no net XP. The handler doesn't check whether the building was finished.

Taking a building off the map (0x8ee5bc, close to exact) puts the ground pictures back, stops its spawner, timer and particles,
and renews the corner pictures of the tiles around it.

## Path pictures: 0x8f511c
The picture of a path is a number: north 1, east 2, south 4, west 8, plus the corners north-east 0x10, south-east 0x20,
south-west 0x40, north-west 0x80. A corner counts only when both sides next to it are joined.

## PvP loss: 0x71ac10

`ApplyReward` passes a damage budget. The city's finished, undamaged Tower buildings are shuffled
(`std::__rs_get`) and broken one by one (0x77e580), each taking its `monkeyMoneyCost` from the budget, until
the budget is <= 0. Not in the simulator (no player-vs-player there).

## Item bonus for buildings: 0x71f9d4

An item with the effect `FirstBuildingCapacity` raises the capacity of one building: of all finished buildings of that kind, the one
that was finished first gets its tier's capacity + the amount. The other ones keep their tier's capacity. (The source is close to
the original but not exact.)

## A new city's map: 0x7b7ba0

From the village's corner: Windmill (0, 0), Monkey Dart Hall (+4, 0) and (+8, 0), Monkey Town Hall (0, +4), Monkey Bank (0, +8),
Banana Farm (+4, +4), half full. Every other free cell of the village gets a dirt path, and the city's theme adds its own building.
0x7b8308 puts the buildings of a saved city back; walls are not restored.
