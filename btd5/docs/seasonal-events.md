# Seasonal events (`CBTD5SpecialEvents`)

`Game/BTD5SpecialEvents.cpp`, 0x3745c4-0x38275c. Every function of the file is matched byte for byte in
`tools/match/src/screen/BTD5SpecialEvents.cpp`. Field names are ours; class names, texts and keys are from the binary.

The server's settings hold a list of events. Each one becomes a `CSpecialEvents::SpecialEvent` (0x833fc4) with a type, an id, a start
and an end, and a free `metadata` object. The classes below only read that `metadata`. A test build can switch an event on by handing
one of these constructors a `metadata` object; no other state is needed to fill it.

| Class | Constructor | Own data starts at |
|---|---|---|
| `CollectibleEvent` | 0x3745c4 | +0xf8 |
| `BloonvasionEvent` | 0x376c74 | +0xf8 |
| `BossEvent` | 0x3776e0 | +0xf8 |
| `BloonHuntEvent` | 0x37866c | +0xf8 |
| `LeaderboardEvent` | 0x379e9c | +0xf8 |
| `PreferredMonkeyEvent` | 0x37b4d0 | +0xf4 |
| `TheCrucibleEvent` | 0x37cc48 | +0xf8 |
| `MixNMatchEvent` | 0x37d168 | +0xf8 |
| `MonkeyTeamEvent` | 0x37d9e0 | +0xf4 |

## Keys and defaults
A key without "required" keeps its default when it is missing. A missing required key logs an error and leaves the rest unread.

- **Collectible.** Under `value` (required): `rewarddata` (required) with `reward_levels` (required), `rewards` (required),
  `rewardsForDifficulty`, `refreshTimeForDifficulty`; `mapsOnDayIndex` (required), a list of `{"Maps": [...]}`; `displayData`,
  `uiicon`, `mapIcon`, `texture`, `uiLayoutLocation`, `UsesDailyMaps` (true), `canShowInCoop` (false), `ExpiryTimer` (14400 seconds).
- **Bloonvasion.** `track`, `extraRules`, then `rewards_data_1` and `allowed_towers_1`, `_2`, ... until one is missing. A day is kept
  when both lists start with a text that isn't empty; seven rewards are expected, another count is only logged.
- **Boss.** `bossesActive` (Blastapopoulos, Bloonarius, Vortex, Dreadbloon; others are dropped), `attackData`, `rewardsData`,
  `mapSelection`, `timeAvailableInSecs`, `wrapAttackData`, `wrapRewardsData`, `newsData`.
- **Bloon Hunt.** `bloonType` ("Golden"), `rankUnlock` (25), `roundRangeMin` (30), `roundRangeMax` (40; min + 1 when it is below min),
  `respawnTimerSecs` (14400), `additionalRules`, `mapsRotation` (`{"Maps": [...]}` a day), `rewardTiers` (required) with `easy`,
  `medium`, `hard`, `impoppable`: `mmMinDrop` (7), `mmMaxDrop` (15), `mmAvailable` (150), `agents`.
- **Leaderboard.** `Towers`, `Bloons`, `TrackType`, `Difficulty` (each `{name: true}`), `Percentiles`, `ImpoppableRewards`,
  `GoldRewards`, `SilverRewards`, `BronzeRewards`.
- **Preferred Monkey.** `RankUnlock` (25), `Map_Selectors`, `Map_Blacklist` (comma separated), `Random_Preferred_Monkey_Count`
  (`{"1": true, "2": ..., "3": ...}`, default 1), `Tower`, else `Random_Tower_Pool`, else every tower; `Add_Preferred_Building` ("never",
  "always", "random"), `Preferred_Monkey_Discount_Percent`, `Preferred_Monkey_Upgrades_Discount_Percent`,
  `Preferred_Building_Bonus_Percent` (10), `Min_`/`Max_Individual_Required_Monkeys` (1, 1), `Max_Total_Required_Monkeys` (6),
  `Preferred_Monkey_Refresh_Hours` (24), `Reward_Multiplier` (2).
- **The Crucible.** Map `the_crucible`. `The_Crucible_Refresh_Hours` (4), `The_Crucible_Reward_Amount` (1, at most 3),
  `The_Crucible_Rewards_Pool` (`monkeyMoney_100`).
- **Mix N Match.** `Mix_N_Match_Refresh_Hours` (4), `Mix_N_Match_Map_Pool`, `Mix_N_Match_Map_Blacklist`, `Mix_N_Match_Unlock_Rank` (22),
  `Mix_N_Match_Optional_Settings` (`HalloweenMode` false, `ChristmasMode` true), `Mix_N_Match_Reward_Amount` (1, at most 3),
  `Mix_N_Match_Rewards_Pool`.
- **Monkey Team.** `rank_unlock` (25), `map_selectors`, `map_blacklist`, `monkey_team` (every tower when empty),
  `monkey_discount_percent`, `monkey_upgrades_discount_percent`, `map_refresh_hours` (24), `reward_multiplier` (4).

## The list of events (`CSpecialEvents`, `LiNKHelpers/SpecialEvents.cpp`, 0x833348-0x83522c, all matched)
- The list is a JSON array. Each entry has `type`, `start`, `end`, `id`, `rewards` and `metadata` (required), and `frequency`,
  `rewardType`, `description`, `icon`, `priority`. `targeturl` is read from `metadata` (0x833fc4).
- Loading (0x833448) keeps the MD5 of the whole list; the same list again changes nothing. Otherwise all events are made anew, one that
  can't be read is logged and skipped, and they are sorted by start. It returns the types whose events changed.
- An event runs when `start <= time <= end` (0x834ab0). When several of a type run, the one with the earliest start counts.
- The last list is saved on the device as `events.data` with encryption type 1 (0x834858) and read back at start-up (0x834744). For a
  test build this is the one place to put events: a list with a wide `start` and `end` switches them on without the server.

## Which map on which day
- The day of a Collectible event (0x37687c) is `(int)(time - start) / 86400000`, so times are in milliseconds; -1 outside the event.
- Its maps that day are entry `day % count` of `mapsOnDayIndex` (0x376750). Bloon Hunt's rotation works the same way (0x379b0c), and so
  does the list of bosses (0x37860c).
- Rewards for finishing a map (0x376c04): `rewardsForDifficulty[difficulty]`, else 1, 2, 3, 5 for easy, medium, hard, impoppable.
- Seconds until a map gives them again (0x376c4c): `refreshTimeForDifficulty[difficulty]`, else 3600.

## Oddities in the original
- The discount defaults of Preferred Monkey and Monkey Team are 20 (0x41a00000), but the keys store `percent * 0.01`. Without the key
  the discount field holds 20, not 0.2. What reads the field is not matched yet, so whether this shows in play is open.
- The day of a Collectible event goes through a 32-bit int: after 24.8 days (2^31 ms) it turns into a huge number. The map lists still
  wrap, but the day no longer steps by one at midnight of the event.
- Mix N Match checks `HalloweenMode` for false before it reads `ChristmasMode`; when `HalloweenMode` is missing, the flag it checks was
  never set.

## Cycles and random rewards (SpecialTimedEventHelper)
Shared by Mix 'n' Match, The Crucible and the like. `hours` is the event's own cycle length, times are server time in milliseconds.
- Length = `(uint64)(hours * 60.0 * 60.0 * 1000.0)` in double. Cycle = `(now - start) / length`, -1 without an event (0x70856c).
- Seconds left in the cycle (0x708470) = `(start + (uint32)(cycle + 1) * length - now) / 1000`; of the event (0x7083c0) =
  `(end - now) / 1000`, 0 when it is over.
- Rewards (0x70aa1c): for cycle `i` and prize `j` (both from 0) a new `CRandomNumberGenerator` (mt11213b) gets the seed
  `(i + 1) * 10 + (j + 1) + Hash(event id) + start` in 32 bits (0x83d450 is the hash), and the prize is
  `pool[Next() % pool size]`. The same event gives the same prizes on every device. An empty pool becomes the default name.
- Each name is a key of the event's reward objects (0x70bf30); an unknown one falls back to `"default"`. The prizes of a cycle are
  added up, multiplied as `ReadFromJSON(..., true)` does.
- Track lists (0x70a0c4) from `tracklist.json`: `*all_maps`, and by difficulty 0 to 4 `*all_beginner`, `*all_intermediate`,
  `*all_advanced`, `*all_expert`, `*all_extreme`.
