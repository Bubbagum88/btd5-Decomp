# Tile capture rewards

What winning a tile battle pays: city cash, city XP, Bloonstones, Bloontonium and a special
item. Android 1.13 image offsets; every float step was read in the disassembly (plain
`fmul`/`fadd`/`fdiv`, no `fmadd`). Port: BTD5-bot `monkey-city/sim/src/reward.rs`.

## Flow

1. Battle setup 0xa5b3d0 builds `STileReward` with 0x67e860 (zeroed first by 0x67ecdc) and copies
   it into the battle setup object (systems +0x118) at +0x10. When 0xa5b3d0 is called with bit 0 of
   its flags set (the branch that takes the difficulty tier from the replay manager, systems
   +0x230), it zeroes the XP field. *Assumed: that flag means a replay.*
2. If the tile has a chest (tile bits 1–2 ≠ 0) and the battle is not contested (+0x155), 0xa69b10
   calls `CSpecialItemManager::PickRandomItem` and writes the item id over the reward's item
   (+0x10+0x70). See `city-generation.md`, "Chest rewards".
   **Monkey Knowledge packs** are given at the same place, straight into the profile (+0xb90 packs, +0xba0 ancient packs;
   0xa625d4 for a played win, 0xa69908 for a skipped one):
   * chest tile (not contested), city level 12 or higher: 1 pack, and with a chance of 10% (`(float)(rand() / 2^31) <= 0.1`)
     also 1 ancient pack;
   * no chest, but a special tile other than Caves: 1 pack at any level, **only when the battle is played**. A skipped one
     gives none.
3. On a win, 0xa6a738 (victory handler): if the tile has a chest and the battle is not contested,
   the city's chest counter (+0x598) goes up by 1, and a CityCash item (id 1) is turned into
   **+2000 cash** (`add w24, w0, #0x7d0` at 0xa6b274) and item 0.
4. 0xa6c158 pays the reward: +0x00 cash (0x7e7f18, `CCityCashUpdated`), +0x10 XP (0x7e781c with
   reason "TileCapture"; this is the XP and level-up routine, `CCityLeveledUp`), +0x20 Bloonstones
   (0x7ffd8c, `CBloonstonesUpdated`), +0x30 Bloontonium (0x7e9dbc, capped by 0x16b21c0 Ghidra),
   +0x70 item (`gotSpecialItem` event, then city +0x240 |= item). If the item is 1 here it also
   adds 2000 cash. +0x40, +0x74, +0x84 ("PVP Loss"), +0x94 are MvM fields, 0 for a tile capture.

Values in the struct are stored twice, each XORed with a key picked by `rand() % 16` (tables
0x1672d11 / 0x1672d93 Ghidra); decoders 0x6814c0 (u32), 0x676464 (`ObfuscatedInt::Get`), 0x681300 (u64).

## Inputs

* `CTile` +0x160 word 0 (difficulty = bits 17–23), +0x168 word 2 (float jitter), +0x16c word 3
  (float in [0, 1)), +0x170 terrain definition (by terrain code), +0x178 special definition (null
  without a special).
* `CTerrainDefinitionBase` (ctor 0x85b420, loaders 0x85e114 / 0x85ecf8): +0x8 id, +0xc special item
  flag (`mob_specialItem` through 0x861cd4; "" gives 0), +0x10 `levelModifier`, +0x18 variations,
  +0x30 track list (32-byte entries: name, `difficulty` float at +0x18), then obfuscated ints
  +0x48 `mob_cashFixed`, +0x58 `mob_cashDiff`, +0x68 `mob_cashLives`, +0x78
  `mob_bloonstonesFixed`, +0x88 `mob_bloonstonesDiff` (float), +0x98 `mob_bloontoniumFixed`,
  +0xa8 `mob_xpFixed`, +0xb8 `mob_xpDiff`.
* Track list: 0x860948 reads `TrackDifficulty.json`; each entry goes to the terrain named by
  `mob_terrainType`, or the special named by `mob_terrainSpecial` when the type is empty. `difficulty` is 1 when it is missing.
  0x85bcd4 updates an entry with the same `_ID` or appends one, and **then sorts the list by difficulty, easiest first**
  (`std::stable_sort`), so tracks of the same difficulty stay in file order. (An earlier version of this page said that the list is in
  file order.) The source matches byte for byte: `SetTrackDifficulty` in `tools/match/mc/TerrainDefinitions.cpp`.
* City level: city +0x30 (also sent with `new_city_level`).
* `ExtraCaptureReward`: 0x86bd94 sums `Value` over owned items (city +0x240) whose effect `Type`
  is "ExtraCaptureReward" and whose second key is empty. Only Logistical Boots has it (0.1).

`def` below is the special definition when the tile has one, else the terrain definition.

## Formulas

`D = ((float)difficulty + word2) + ((float)terrain.levelModifier + (special ? (float)special.levelModifier : 0))`
(0x681854: `ucvtf`, `fadd`, `fadd`). The same `D` sets the battle's rounds (`rounds.md`).

**Cash** (0x86d45c, called with `lives_factor` = 0, so `mob_cashLives` never counts):

```
base = (int)(((float)def.cashFixed + (float)def.cashDiff * (float)(int)D) + (float)(lives_factor * def.cashLives))   // 0x6817e0
cash = (uint)((float)base + (float)base * ExtraCaptureReward)                                                       // fcvtzu
```

**Track difficulty** (0x86d72c): the terrain definition's list (also on a special tile) at
`(int)(clamp(word3, 0, 1) * count)`. This is also the tile's battle map.

**Capture tier** (0x681870, args: city level, D, (float)difficulty, track difficulty):

* `(float)difficulty <= 1` → 0.
* `p = D * track`, `r = p / (float)cityLevel`. Tier k is the first with `r` in
  `[bound[k-1], bound[k]]` (`bound[-1]` = 0), bounds at 0xf63be0 = 0.55, 0.8, 1.1, 1.4, 1.8, FLT_MAX.
  No match (r < 0, NaN) → 0, returned at once.
* Then: tier 0 and `cityLevel - p < 10` → 1; tier > 3 and `p < 6` → 3; tier 5 and `p < 10` → 4.

**XP** (0x86d5a4 → 0x68173c):

```
m  = (int)(mult[tier] * D)          // mult at 0xf63ee4 = 0.5, 1, 1, 1, 1, 1; D not truncated
m  = max(m, 1) * def.xpDiff
xp = clamp(m, 0, 500) + def.xpFixed // cap at 0xf63efc
```

**Bloonstones** (0x86d794 → 0x681828): `(int)((float)def.bloonstonesFixed + def.bloonstonesDiff * (float)(int)D)`.
Only when the reward has no item.

**Bloontonium** (0x86d840): reads `mob_bloontoniumFixed` but its formula 0x68184c is `mov w0, wzr`,
so always 0.

**Item** (0x86d890): `def+0xc`, kept only if nonzero and not already owned (city +0x240).

## Worked values (shipped JSON)

* Plain tiles: cash `100 + 10 * (int)D`; XP `10 * max(1, (int)(mult * D))`, at most 500.
* Volcano (`levelModifier` 5): Bloonstones `5 + 0.5 * (int)D`.
* Caves: cash `200 + 25 * (int)D`, Bloonstones `5 + 0.2 * (int)D`, XP like a plain tile.
* Other specials: fixed cash and XP (`xpDiff` 0), Bloonstones only once their item is owned.

## City XP and levels

`CCityProfile::AddXP` (0x7e781c, `this` = city, XP as a float pointer). Port: BTD5-bot
`monkey-city/sim/src/level.rs`.

Tables: `ProfileDefinitions/RankGateway.json`, loaded by 0x7e7104 into city +0x110 `RankXP`, +0x128
`RewardCash`, +0x140 `RewardBloonstones` (vectors of 32-byte obfuscated u64, 40 entries each).
State: +0x30 level (u32), and obfuscated doubles (get 0x7ea3f0, set 0x7ea268) +0x40 total XP,
+0x60 previous target, +0x80 target; +0xa0 an obfuscated int "debt".

A new city (code at 0x7e6b2c) starts at level 1, XP 0, previous target 0, target
`(double)(float)RankXP[1]` = 100 (0x7e70c8: `ucvtf s0, x0; fcvt d0, s0`; past the table the target
is 1e37, the float at 0xf6d620 widened, or the same value as a double at 0xf797c8).

1. If the profile byte +0xc30 (city +0x8 is the profile) is 0, return false: no XP at all.
   *Meaning of the byte not traced.*
2. `debt = (int)((float)debt - xp)`. If `debt < 0`: `rem = (double)(-debt)`, `debt = 0`; else `rem = 0`.
   With `debt` = 0 (the normal case) this just truncates the XP to an int. The debt grows
   when a building is removed ([city-economy.md](city-economy.md)).
3. While `rem > 0`: stop if `target <= 0`; fill (0x7f5040): `add = rem` if `xp + rem <= target`,
   else `target - xp`; `xp = add + xp`; `rem -= add`. If `target <= xp`, level up: add
   `RewardCash[level]` to city cash (+0x1d0, `CCityCashUpdated`) and `RewardBloonstones[level]`
   (0x7ffd8c) when `level` is inside each table, `level += 1`, `prev = target`,
   `target = (double)(float)RankXP[level]` or 1e37.
4. On a level change: analytics `cityLevelUp` (`new_city_level`, `city_index`) and
   `CCityLeveledUp`; always `CRankUpdated`. Returns whether the level went up.

So `RankXP[i]` is the total XP that ends level i, and leaving level i pays `RewardCash[i]` and
`RewardBloonstones[i]` (1→2 pays 100 cash and 4 Bloonstones; `RewardCash[0]` = 300 is never paid).

## Attacks on the city and Monkey vs Monkey (`RewardForBattle` 0x67f71c)

The battle's source is 0 for bloons that attack the city, 1 for Monkey vs Monkey, 2 for a beacon and 3 for a custom battle.
Nothing is paid when the battle wasn't played.

- **Monkey vs Monkey:** Bloontonium 50 + `rand() % 6` for a win; a loser gets `rounds / allRounds` of it. A win adds 10 honor, a loss
  takes 2. A loss also costs 75 cash per city level (0x7208d8). What the city can't pay becomes damage to its buildings.
- **Any other battle that is won:** `cashPerRound` × rounds beaten. At most `level * 5 + 15` rounds are paid, and never more than 300.
  Bloonstones (one fixed number, 0x1572e20) come on top, except for beacons and source 4.
- **500 cash more** for a win with the second endless flag of the attack (`endless2`; its meaning isn't traced).

`operator+=` (0x67ffec) adds rewards field by field and keeps the first item.

## What a player battle is worth (`0x6821a4`)
Arguments: city level, whether it is a part result, rounds survived.

| Result | Cash | Honor | Bloontonium |
|---|---|---|---|
| full | level × 150 | 15 | protected value at 0x1573fc0 |
| part, 6 rounds or more | level × 100 | 10 | protected value at 0x1573fd0 |
| part, 2 to 5 rounds | level × 75 | 5 | 0 |
| part, fewer | 0 | 2 | 0 |

That the first argument pair means "full" and "part" is our reading; the numbers are from the code.

## Prizes of events (`CalculateEventReward` 0x682350, `GiveEventReward` 0x682850)
An event has a list of city levels and a list of prizes. The prize is the first whose level is **above** the city's level, or
the last one. `cash` pays **city level × amount**. `bloonstones`, `RedHotSpikes`, `TowerBoost`, `crates`, `BonusSpin` and
Monkey Knowledge packs add the amount. Other kinds (`pack`, `decoration`) are only returned to the caller here.

**Monkey Teams** (0x682cf8) pays its prize when a tile is won with the event's towers only. Road Spikes, Exploding Pineapples,
Red Hot Spikes and Banana Farmers don't count against it. The city needs the event's lowest level, and events must be on.

## Not traced

* What sets bit 0 of 0xa5b3d0's flags (replay assumed).
* Profile +0xc30 (gates all XP).
