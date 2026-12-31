# Seasonal events: which day, map and prizes

From the managers in `tools/match/src/event/`. All of them take their event from the server's list
(`CSpecialEvents`, `tools/match/src/boss/special_events.h`), with times in milliseconds of the server's clock.
Rewards are names: the server's settings hold `globalRewardSelectors`, one object for each name. A name that is
missing there uses the entry `default`.

## Bloonvasion (`btd5_bloonvasion`, `CBloonvasionManager`)
- Day number = seconds since the start / seconds per day, rounded down. Seconds per day = the event's length / its number
  of days (`SetEvent` 0x406de4), 86,400 until an event is loaded.
- A day has its own list of allowed towers and seven prizes. A day that is out of range uses the towers of day 0, and
  seven empty prizes (0x407e14, 0x407ca8).
- Prizes are given at rounds 5, 10, 15, 20, 25, 35 and 50 or the list `prize_rounds` of the settings'
  `bloonvasionData`. `GetPrizeForRound` 0x4092c8 counts how many of those rounds were reached, minus one.
- After a game, every prize between the last paid round (profile +0x5b8) and the reached round (+0x5bc) is given, once.
  If the list of prizes is shorter, its last one is given again (`GiveRewards` 0x406728).
- The day's prizes are saved in the profile when a game starts (`CacheCurrentPrizes` 0x4092f8), so a game that ended while
  the app was closed is paid with the prizes of its own day.
- Time between two tries: 2 hours, or `cooldown_ms` (0x4088e4), counted from profile +0x5a8.
- The event and the day do not change while a game runs. A new day clears the reached round and that waiting time.
- The rules above are exact code. The names of the profile's fields are ours, after their use.

## Mix 'n' Match (`btd5_mixnmatch`, `CMixNMatchManager`)
- Needs the event's `rankUnlock` (`GetEvent` 0x41b19c). Cycle number = time since the start / `refreshHours`, rounded down.
- The map of cycle `c` (`SetDataFromEvent` 0x41bf60): make the list of maps, then take entry `first % size`, where `first` is
  the first number of `CRandomNumberGenerator` (mt11213b) with the 32-bit seed `hash(event id) + (c + 1) * 100 + start`.
  `start` is the event's start in milliseconds, low 32 bits. The hash (0x83d450) is `h = h * 33 ^ byte`, from 0.
- The list of maps: every name in the event's `mapPool` is a track list (from the settings' `mapSelectors`, which this event
  reads from `bossData`, or a built-in one, 0x70a0c4). Doubles are taken out, the first one stays. An empty list
  becomes `*all_maps`. Then all of `mapBlacklist` goes; if nothing is left it is `*all_maps` again, then `monkey_lane`.
- The game (`BuildGamePacket` 0x41d784) is always Medium: difficulty 1, mode 8, with the mode files `Default/Default.mode`,
  `Difficulty/Medium.mode` and `special_missions/mix_n_match.mode`. It does not use this event's rank or time again.
- Prizes: `rewardAmount` names for each cycle, drawn by `PopulateCycleRewardsHelper` 0x70aa1c (not matched yet). Without
  one: `monkeyMoney_100`. An event shorter than `refreshHours` loads nothing.
- To test a map of this event, only the packet above is needed; `GetInfo` 0x41b504 gives the map and prizes of any cycle.

## Monkey Team (`btd5_monkeyteam`, `CMonkeyTeamManager`)
- `GetMonkeyTeamInfo` 0x420a54 works out everything from the event and a time. Map number `n` = time since the start /
  `mapRefreshHours`, rounded down. The game screen gets map, team, `discount`, `upgradeDiscount` and `rewardMultiplier`.
- Maps: every name in `mapSelectors` is a track list (settings `bossData.mapSelectors`, or built in: `*all_maps`,
  `*all_beginner`, `*all_intermediate`, `*all_advanced`, `*all_expert`, `*all_extreme` by the difficulty in `tracklist.json`,
  0x41fef4). Doubles go, the first stays. Empty: `*all_maps`. Then `mapBlacklist` goes; nothing left: `*all_maps` again,
  this time with the blacklisted maps.
- The seed is `hash(event id) + n + start` (Mix 'n' Match has `(n + 1) * 100`). The map is entry `number % size`.
- A team with a tower that only stands in water (it can stand in water, not on land) needs a map with water (value 5 of a
  track in `tracklist.json`): a map without water is taken out of the list and the next number picks again. If no map is
  left it is `monkey_lane`.

## Preferred Monkey (`btd5_preferredmonkeyskin`, else `btd5_preferredmonkey`, `CPreferredMonkeyManager`)
- `GetPreferredMonkeyInfo` 0x42e600. Same maps, seed and water rule as Monkey Team (`refreshHours`), but the numbers are drawn in
  this order from one generator: how many towers, each tower and its number, the map, the special building.
- How many towers: one of `counts` (`count[number % size]`, 1 when empty), at most the size of `towers`.
- Each tower: `towers[number % size]`, and it is taken out of the list. How many of it have to be placed: with `k` towers still
  to come after it and `used` placed so far, `high = max(1, min(maxTotalRequired - used - k * minRequired, maxRequired))`,
  `low = min(high, minRequired)`, and the result is `low + number % (high - low)`: `high` itself only comes up when it equals
  `low`. No number is drawn when they are equal.
- Special building: `addBuilding` 1 always, 2 when the top bit of the next number is set. One of the towers is picked at
  random until one with a special building is found; towers without one are taken out.
- In the skin event, `skin` only stays on while the settings' normal rewards are on (`settings +0x2c`).

## The Crucible (`btd5_thecrucible`, `CTheCrucibleManager`)
- One fixed map (`map` of the event), Medium: mode 7, difficulty 1, files `Default/Default.mode`, `Difficulty/Medium.mode`,
  `special_missions/the_crucible.mode` (`BuildGamePacket` 0x43cb2c). Cycles of `refreshHours` only change the prizes. No rank
  is needed (`GetEvent` 0x43ae80).
- The plinths belong to a tower that the game screen holds (+0x888). Its weapon for them has type 0xc4 when the game belongs to
  the event (the number at `CGameData +0x78` is 7), else 0xc5, so the map works outside the event with another weapon.
- `PlaceOnPlinth` 0x43cf48: when that weapon is automatic and cooling or ready, it aims at the placed tower, fires at once and
  starts its cooldown again. The tower and the towers it made are marked (+0x2ee). Towers with a type above 2^45, and the types
  2^19, 2^20, 2^40 and 2^41, do nothing there. The side (left or right half of the screen) only picks the pictures.
- While a tower is dragged over a plinth (0x43c5d8) it already has the tower modifier of the weapon's first task of kind 15, so
  the player sees its range. The modifier goes when the tower leaves the plinth or is placed (0x43c7b4).

## Odyssey (`btd5_od`, `COdysseyManager`)
- Three paths of maps; path 0, 1, 2 has difficulty Easy, Medium, Hard. One pool of lives lasts for a whole path. The menu shows
  it as new from rank 20 (`IsNew` 0x426020). The profile keeps the state (0 not started, 1 running, 2 won, 3 rewarded), the
  path, the lives, how far each path is, and the seed.
- **Event JSON** (`ReadOdysseyFromJSON` 0x42439c): `nk_rank_required`, `InitialMap`, `Paths[]` with `PathInfo.Health` (lives),
  `MapInfo[]` (`Map`, `Difficulty`), `CompletionReward`, `AdditionalRules` (merged into the rules of each game). `Rules` is
  read and not used. The initial map is the first map of every path. A map that does not exist, or that the path already has,
  is replaced by a random one (`CheckTrack` 0x4288fc).
- **No event from the server** (`GenerateForWeek` 0x4264e8, `Generate` 0x423160): seed = `(yday - wday + 10) / 7 + year`, the
  generator is minstd (48271). The first map is an easy one and is the same for all paths; the paths have 3, 4 and 5 maps.
  The other maps come from track difficulty 0 for path 0, 1 for path 1, 1 or 2 for path 2 (`PickTrack`), never twice in a
  path. `ice_flow` and `challenger_deep` only count when tower 2^23 is unlocked (`SortTracks` 0x423e04). Prizes: 1000 / 2000 /
  4000 Monkey Money, 20 / 50 / 100 XP, 2 / 5 / 10 tokens. It ends at midnight (local time): one day later on Monday, two on
  Sunday, else `8 - weekday` days.
- **Lives** (`UpdateLives` 0x427040): the path's own number, or 200, 150, 100, 1 by its difficulty, plus the lab upgrade
  `StartingLives`.
- **Each game** (`PrepareGamePacket` 0x427e08): mode 1, files `Default/Default.mode`, `Difficulty/<name>.mode`,
  `Maps/<map>.mode`, `Modes/Odyssey.mode`, then `AdditionalRules`. A saved game (`Odyssey.save`) is continued when there is one.
- **Prizes** (`AddUpRewards` 0x427a78): for each kind, (the normal prizes of the maps + the path's own) times the multiplier of
  the path. The maps are left out when the JSON sets `...IgnoreMapRewards`. Special agents become the pro version when the tower
  has the XP for it (`GiveRewards` 0x429cc0). The generated week only adds the XP of the maps, not their money or tokens.
