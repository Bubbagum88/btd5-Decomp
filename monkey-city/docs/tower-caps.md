# Tower caps from city buildings (Android 1.13)

In a Monkey City battle the player can place only towers that city buildings provide. Each built
tower building gives `mob_inGameTowerCount` towers of its `populationType` per battle.
In the shipped data that is 1 for most buildings and 5 for Pineapple Stand and Spike Shack.

Port: BTD5-bot `monkey-city/sim/src/battle/tower_pool.rs`. Addresses are image offsets.

## Building definition fields (`CBuildingDefinitionFactory::Load`, 0x6c4ebc)

| Def offset | Key | Note |
|---|---|---|
| +0x20 | `populationType` | u64 tower-type flag from the flag table (0x6831f8 on factory +0xa0). The default is 1 (`TestTower`) when the key is missing. |
| +0x110 | `mob_inGameTowerCount` | `ObfuscatedInt` (value XOR key, key index byte at +0x114), with a second copy at +0x118. Read with 0x676464. |
| +0x1b8 | `buildingCategory` | Parsed by 0x7877b8. |

0x7877b8 matches the string against six names that `_INIT_92` (0x2a2db8) writes at 0x15a5f30:
`Tower`=0, `Upgrade`=1, `Special`=2, `PVP`=3, `Resource`=4, `Decorations`=5. With no match it
returns 6, and `Load` changes 6 to 2.

`Load` also fills a global `std::map<int, building id>` (0x15804d8, read by 0x7881b4) for named
buildings: 0 `BananaFarm`, 1 `BloonInflationFactory`, 2 `BloonResearchLab`, 3 `WallPicketLarge`,
4 `MicroAgricultureDevelopmentBuilding`, 5 `MonkeyBank`, 6 `MonkeyTownHall`, 7 `Watermill`,
8 `Windmill`, 9 `AceAirport` and 10 `monkey_blimp`.

`BananaBarn`'s `populationType` is `BananaFarmer`, tower flag bit 63 (`flag-tables.md`).

## City building state (building +0x2d)

| Bit | Meaning | Writer |
|---|---|---|
| 0x01 | built | 0x77c6a8, when construction finishes. The save loader 0x8ec278 also writes it. |
| 0x02 | broken | 0x77e580. The repair takes `max(600, def+0xb0 * 60)` s. |
| 0x04 | upgrading | 0x77fc50 sets it. `Building::CancelUpgrade` 0x780364 clears it. |
| 0x08, 0x10 | upgrade slot | 0x77f924, 0x8ec278 |
| 0x20 | taken by a special event | 0x74f880 and 0x750740 (`MonkeysFromSpaceEvent`) |

## The pool (0xa69660)

The pool lives at tower inventory +0x1a0 (`*(game+0x1b0) + 0x1a0`). It holds two
`std::map<u64 type, ObfuscatedInt>`: `available` at +0x00 and `unavailable` at +0x18. The builder
is called from the game screen `InitImpl` (0x915dc0) and from five other screens. It runs these steps:

1. Clear both maps (0x843550).
2. `madb_missing` is true when no building has the id of key 4 (MADB, found by 0x7136c4, which
   searches city +0x110 then +0x128), or when that building lacks bit 0x01.
3. For each building in city +0x110 (16-byte entries `{building*, …}`, building +0 = def), in order:
   - If def category is not `Tower`, the building counts only if its id equals key 0
     (`BananaFarm`) and `madb_missing` is false. (Category `Upgrade` has a separate branch here. It
     fills a set at +0xb8 and does not touch the pool.)
   - It needs state bit 0x01 and def +0x20 other than 1.
   - If `state & 0x22` is 0, it calls `Give(type)` (0x8431a0) `count` times, re-reading the count
     each pass. Otherwise it calls `GiveUnavailable(type)` (0x842cec) once.
4. It calls `Give(1 << 39)` (Red Hot Spikes) N times. N is the `ObfuscatedInt` at 0x1656d40.
   `_INIT_361` (0x5340d8 → 0x537fc4) stores 10 there, and no other code references it, so N = 10.

So a broken or abducted building shows its tower as unavailable (button state 5), and an
upgrading building still counts.

Pool methods:

| Address | Name | Behaviour |
|---|---|---|
| 0x8429b8 | GetAvailable | Count in `available`, or 0 when absent. |
| 0x842a24 | GetUnavailable | Count in `unavailable`, or 0 when absent. |
| 0x842a90 | Contains | Whether either map has the key. |
| 0x842b5c | Take | Subtracts 1 when the entry exists and is not 0, and returns whether it did. |
| 0x8431a0 | Give | Adds 1. A new entry starts at 1. |
| 0x842cec | GiveUnavailable | The same, on `unavailable`. |

## Placement

`CanPlaceTower` (0xb07558, screen `p`):

- If screen +0x4e4 == 3, it returns true.
- If the free-tower count (inventory +0xd8 map, 0x7ef5a4) is not 0, it returns true.
- Otherwise `n = GetAvailable(type)`:
  - For Red Hot Spikes (1 << 39): if `n == 0`, false. If the int at game +0x1a8 +0x278 is not 0,
    true. Otherwise true when `(u64)cost <= u64 at game +0x1a8 +0x248`. A missing tower info
    makes the cost all ones. The two game +0x1a8 fields are not traced.
  - For other towers: if `n == 0`, false. Otherwise true when `(double)cost <= cash`, with
    cost from 0x859a08 (−1.0 when there is no info) and cash from 0x7ea3f0 on inventory +0xa0.

So a tower type with no building cannot be placed unless it is a free tower.

`GetTowerButtonState` (0xb07394) returns 0 when the tower can be placed or `towersIgnoreMoney` is
set. Otherwise it returns 5 when `GetUnavailable` is not 0, and 1 when neither applies. It returns
2 when the tower is not offered, and 3 when there is no tower. For Red Hot Spikes it returns 2 when
`free + available` is 0.

After a placement, `TryPlaceTower` (0xb032c4) calls `ConsumeTowerSlot` (0xb013d0) when the type
is limited and has a slot:

- With screen +0x4e4 == 3, it does nothing to the pool and sets a tower field from 0x859a08.
- Otherwise `TakeFreeTower` (0x7f469c) runs first and subtracts 1 when the free count is not 0.
- If no free tower was used, `Take(type)` runs.

Selling a tower (`CTowerUpgradeScreen_Tablet::vf26` 0xb55004, `_Phone::vf26` 0xb3a9d8) calls
`Give(type)` every time. So selling a free tower also adds a slot, and so does selling a tower
whose type was never in the pool.

## Assumed / not traced

- The inventory read at `*(game+0x1b0)` and the one read at `screen+0x6a0` are assumed to be the
  same object. Both read the free-tower map at +0xd8.
- The value 0x6831f8 returns for an unknown name is not traced. The port uses 0, like the rest of
  the MC sim.
- The meaning of screen +0x4e4 == 3, and of game +0x1a8 +0x248 / +0x278 for Red Hot Spikes, is
  not traced.
- The set that the `Upgrade` branch fills (screen +0xb8) is not ported.
