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
