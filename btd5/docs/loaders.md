# JSON loaders (Android 4.8)

Sources: `tools/match/src/loaders/`. Run `python3 tools/match/match.py tools/match/src/loaders/*.cpp`.

## Reading values: `JSON_PropertyReader` (0x7b3a60-0x7b4d54, templates in most loader files)
- Holds an object, a second object whose values are *added* on top (used by events), the same two for arrays, and a flag
  "optional" (+0x20). A missing value throws `JSON_PropertyException`, a wrong type `JSON_IncompatibleTypeException`.
- `TryRead` (for example 0x376450 int, 0x37b370 float) leaves the variable alone when the name is missing **or the type is
  wrong**: a float in place of an int counts as missing.
- Flags (0x3ba95c): the value is one name or a list of names, `CFlagStringConvertor` turns each into a number or bit.

## Factories: `CBaseFactory<Info, Product>`
Each reads the files of one folder and keeps what it read by file name (`GetInfo`, vf3): a file is read once. `ReadAll` (vf4)
clears that store and reads every file that `CacheList.json` names. `Create` (vf5) makes the info from JSON, `Instantiate`
(vf6) makes the game object.

## Game rules: `CGameRuleFactory::Create` 0x3bc1d4 (NEAR: one instruction of clean-up code), `CGameRules` 0x4b1174
- A mode's file changes the rules of the mode before it: with a base set, `Create` starts from a copy of it.
- **Not initialised** in `SGameRulesInfo` (0x3be7d4): `CanEarnMoney`, `CanSave`, `PauseBetweenRounds`, `TargetRound`,
  `CashPerPopModifier` and `SpeedModifier`. The files have to set them.
- Defaults: `SellPriceModifier` 0.8, `RoundStep` and `PriceModifier` 1, `CrucibleLimit` 1, `CrucibleRangeCheck` 100,
  `BloonHuntBloonStartHealth` 100, "any number" limits -1, retry and continue allowed.
- An error in a file is logged and the rules read up to that point are used.
- `CGameRules` target round = `TargetRound` + `StartRoundOffset`.

| Function | Rule |
|---|---|
| `GetUpgradePrice` 0x4b1b84 | `p = Round(PriceModifier * (1-d1) * (1-d2) * base)` as an integer, then the tower's price modifiers, then `Round(p/5)*5` |
| `GetTowerPrice` 0x4b1c30 | the same, without the first rounding |
| `GetSellPrice` 0x4b1cc8 | `(int)(SellPriceModifier * worth)` |
| `GetBloonHealthMultiplier` 0x4b1894 | MOAB types (>= 0x2000), rounds 86-115: `(round-85)*0.02 + 1.5`; later: `(round-115)*0.05 + 1.5 + 0.6`; times the mode's `BloonInitialHealthModifier` |
| `RoundSpeedBonus` 0x4b19cc | `max(1, (round-85)/115*6.6) * SpeedModifier` |
| `GetCashRoundModifier` 0x4b1948 | last entry of `CashRoundModifiers` with `Round <= round`, else 1 |
| `GetMonkeyMoney` 0x3bf120 | `(int)(event multiplier * (unsigned)(MonkeyMoneyMultiplier * scale * ModeMonkeyMoneyMultiplier * MonkeyMoney))`; scale is 2 when settings+0x2c is 0 |

d1, d2 are two discounts for tower types (rules +0x158 and +0x168); who sets them is not traced yet.

## Setup: `CGameSetupFactory::Create` 0x3c1e2c (NEAR: one jump of clean-up code)
- Reads the `Setup` part: `Health`, `Money`, `StartRound`, `Inventory`, `Towers` and `RoundFiles`.
- Inventory: a tower whose Pro version is unlocked is replaced by the Pro tower. Negative amounts become 0.
- Inventory entries and round files of a mode go **in front of** those of the mode it is based on, towers after them.

## Monkey Lab: `CLabFactory::Create` 0x3c5b38
- `Upgrades` lists the levels. Each has `FactoryData` (JSON that is added to the files the factories read) and/or
  `TowerModifier` (read by `CTowerFactory::ReadModifier` 0x3dbe94).

## Tower upgrades: `CUpgradeFactory::Create` 0x3e850c
- Upgrades are kept by name as JSON (`TowerUpgrade`, `WeaponUpgrade`, `WeaponUpgrades`) and applied later. This loader
  has no `try`: a missing `Name` throws out of it.

## Towers: `CTowerFactory` 0x3d2e30-0x3e7fc8 (source `tools/match/src/loaders/TowerFactory.cpp`)
- `Create` 0x3d4a9c reads a tower file into a prototype, `Instantiate` 0x3d9b40 makes a tower on the map from it. Both are
  exact, so the key names, defaults and order in the source are the game's.
- The prototype gets tiers I and X of every specialty building, and each tower copies the prototype's modifiers
  (`mechanics/modifiers.md`). In co-op the other player's specialties, premium upgrades and labs come from the battle mode.
- The only premium upgrade that changes a tower here is `btd5biggerbeacons`: Monkey Village (type 0x2000) gets +104 range.
- `ReadModifier` 0x3dbe94 reads a `TowerModifier` of labs and specialties: 18 numbers as (scale, add), camo, popping all types,
  `PlacementRect`, `EnabledSubtasks`, sprites and `ActiveWeapon`, and a `TargetingFilter` with `Include` and `Exclude`.
- `UpgradeTower` 0x3e08c0: a weapon that an upgrade puts into a slot first gets all upgrades that the tower already has.
- A thread named `Weapon Caching` (0x3dd7c8, 0x3ddd68) builds every tower with every allowed pair of upgrades once and throws it
  away, so the changed weapon tasks are ready when a player buys the upgrade.
- `AnnounceUnlocks` 0x3e2820 sends the pop-ups for towers and upgrades that a new rank, pops or tower XP unlock.
- Skins (`SetSkin` 0x3e2f24, `RemoveSkins` 0x3e38c0) swap the sprites of the loaded towers per player and keep the old ones.
- NEAR: `LoadSprites` 0x3d8880 and `UpgradeTower` 0x3e08c0 (clean-up code only), `GetActiveTiers` 0x3dbbd0 (one load reads a
  signed instead of an unsigned byte), `CacheWeapons` 0x3ddd68 (one extra null check), `MakeAircraft` 0x3db138 (two registers swapped),
  `AddWeapon` 0x3dac44 (order of blocks; not marked in the source).
- `UpdateSpriteGraphic` 0x3db2d8: with a `DefaultSprite` the tower always shows that sprite (a skin can replace it; the part up
  to the last `/` is the folder, `Assets/JSON/TowerSprites/` without one). Else it copies the sprite for its two upgrade
  counts.
- Texts: `LOC_<tower>_TOWER`, `..._TOWER_CAPS`, `LOC_TOWER_DESC_<tower>` (`LOC_TOWER_DESC_OSX_` with a mouse),
  `LOC_UPGRADE_<A or B><n>_<tower>`, `LOC_<tower>_UPGRADE_DESC_<A or B><n>`.
- XP bar of an upgrade path (0x3e07d8): from the XP of the other path's level just before it (left 1, right 1, left 2, ...) to
  the XP of the next level, for the tower's own XP.
- Weapon caching (0x3dd9a4, a thread of its own) goes through tower types 0x2 to 0x200000000000 and makes each tower with every
  upgrade pair in which one path is below 3, so that its weapon files are read before the battle needs them.

## Lists and skins: `CBaseDataList` 0x39a9a4-0x39c2cc and 0x38d7d4, `CProjectileSkinDataList` 0x3c8014-0x3ca69c (all exact)
- A list is a JSON array. Each entry is made by `Create` and kept under the value of its name key (`ID` for skins) and in
  order. A name that comes twice is reported, and the later entry wins; both stay in the ordered list.
- `RebuildCache` 0x39b0d8 writes the array back to text and takes its MD5. With the same sum as last time nothing is read,
  unless it is forced.
- `BuildFromFolderData` 0x38d7d4 adds the files that the folder's `CacheList.json` names (`Files`). A file is skipped when the
  part of its name before the first dot is in the list already.
- A skin has `ID`, `DisplayIcon`, `SmallIcon`, `Type`, `Group`, `RequiresSkin`, `RequiresTower`, `MedallionCost`, `Cost`,
  `Tags`, and two maps `ProjectileMap` and `TowerMap` from a sprite's name to `Prefix`, `Name` and `Location` of the new one.
  All keys are optional.
- `BuildCombinedSkinData` 0x3c8014 puts skins together. For a sprite that two skins replace, the later skin only gives `Name`:
  `Prefix` and `Location` stay those of the first.
- Skins only change sprites. Nothing in them changes what a tower does.

## Rewards: `CGameRewardData` 0x4ac070-0x4b075c (source `tools/match/src/loaders/GameRewards.cpp`, all exact)
What a quest, special mission or chest gives. `ReadFromJSON` 0x4ac09c reads (missing = 0 unless said):

| Key | Meaning |
|---|---|
| `MonkeyMoney` | whole number; doubled when the caller asks for it and the settings' normal-rewards flag is off |
| `Tokens` | whole number |
| `MultiplyMonkeyMoney_Hours`, `_Multiplier` | a monkey money boost; the multiplier (default 1) is read only when hours > 0 |
| `SpecialItem` | `BloonScrambler` = 0, missing = -1 |
| `Agents`, `Towers` | lists of tower names; a repeated name counts up. An unknown name is logged and skipped |

* `Give` 0x4aca20 adds money, tokens, the special item, agents and towers, then starts the boost.
* An agent is given as its Pro version when that tower's XP reached the XP of its first level (or multiplier 0x70,
  a special event, is above 0.5) and a Pro version exists (0x4acc40). Entries of `Towers` are given as they are.
* `Add` 0x4ae4e0 sums two rewards: hours add up, the higher multiplier wins.
* The money shown on the icon (0x4ae984) includes the player's boost, times 1.5 with the
  `btd5monkeymoneybooster_sub` subscription; the text (0x4acde4) shows the plain amount.

## Weapons: `CWeaponFactory` 0x3ec284-0x3fb0d4 (source `tools/match/src/loaders/WeaponFactory.cpp`)
- `Create` 0x3ec284 reads the weapon, `ReadTasks` 0x3ed89c its task tree and `ReadTask` 0x3ef814 one task of any of the 35
  types (`Type`). All three are exact, so key names, defaults, units and order in the source are the game's.
- Lengths are scaled by 0.625: `Range`, `Speed`, `CutOffDistance`, `TargetRange`. `Radius` and `MinimumRange` are not.
- A projectile without `Radius` gets half of its sprite's height, or 5 without a sprite.
- `SpriteFile` of effects, sacrifices and collectables may have folders in it; they replace `Assets/JSON/WeaponSprites/`.
- Effects: `Explosion.json` always plays sound 1. The only other name `Audio` knows is `ANGRY_SQUIRREL` (sound 14).
- `OnlyTargetPlacementLocations` of a random fire task counts only if there is no `OnlyTargetPathLocations`.
- Subtasks with `DisabledTasks` start switched off.
- Upgrades (`ApplyUpgrade` 0x3f8960): `TaskUpgrade` is kept per path (4 at most) and used when a task tree for that pair
  of upgrade counts is first needed (`UpgradeTasks` 0x3ef190). `Operation` there: 4 adjusts the numbers of a task, 8
  replaces them. `Replace` and `Adjust` change the weapon itself; `RequiresMinUpgradeCounters` can hold them back.
- Skins: `SetSkin` 0x3f9704 swaps the sprites of every weapon that is loaded and remembers the old ones, `RemoveSkin`
  0x3f9a80 puts them back. `Clone` 0x3fa4d0 makes a copy with its own weapons, probably for the second player and their skin.
- NEAR: `ReadMovement` 0x3f7328 (registers only). `Speed` and the scale rule above are from it.

- The tree of tasks itself (`WeaponTaskNode` 0x3fb6ac-0x3fbbc4): a task is found by its path of child numbers (`Find`) or by its
  type (`FindKind`, depth first).

## Specialty buildings: `CSpecialtyFactory::Create` 0x3cec7c (NEAR: registers around `RelatedTower`)
- Tiers I to IV and X, each with `TowerModifiers` and `InventoryBonuses` (`GameStart` or `EveryNthRound`).
- A tower modifier may name one weapon slot (`WeaponSlotIndex`) and a `Period`. For a modifier of the whole tower
  `ReadModifier` runs twice in a row on the same data.

## Maps: `CMap` 0x456194-0x458aac, `CMapMask` 0x554c00-0x5563f0 (sources in `tools/match/src/map/`)
Rules are in `mechanics/placement.md` and `mechanics/terrain.md`; the matched sources confirm them. More details:
- Placement test order: track towers only look at the track. Towers for both land and water skip the bounds and water
  tests. Every other tower: bounds, then water, and last the blocked cells.
- With `WaterToCrucible` a tower that isn't a land tower can never be placed. A land tower fully on water counts the
  crucible users in `CrucibleRangeCheck` and is refused at `CrucibleLimit`. Partly on water is refused.
- `LoadDefinition` 0x457020 catches a wrong path name and falls back to the first path.
- NEAR: `IsOutside` 0x4569b4 and a circle test of `CCircleMapMaskModifier` (0x555b3c), registers only.

## Saved battle (`CGameProfile`, 0x45e948-0x472fb4)

`CGameProfile` holds the state of the battle outside the map: cash, lives, round, free towers, event battles. `Save` (0x465c08)
writes it with the towers as JSON to `Game.save`, `Odyssey.save` (type 4) or `Bloonvasion.save` (type 6). Source:
`tools/match/src/loaders/GameProfile.cpp`. Keys come from the code; fields without a key have made-up names.

| Offset | Key | Offset | Key |
|---|---|---|---|
| +0x30, +0x48 | MissionId, MissionLocId | +0xf1, +0xf2 | FastTrackEnabled, ReverseEnabled |
| +0x60 | Level | +0xf3, +0xf4, +0xf8 | ClassicEnabled, Mastery, MasteryLevel |
| +0x78 | GameType | +0x100, +0x118, +0x11c | CollectibleEventID, Reward, StartDay |
| +0x80 | Mode (4 = none) | +0x120 to +0x160 | BloonHunt event: ID, Type, Round, Index, MMAward, MMRange, AgentAward, RespawnTime, Rules |
| +0x84 | Difficulty (4 = none) | +0x178 | UsedBloonScrambler |
| +0x88 | AllowedTowers | +0x180, +0x188 | Preferred Monkey event, its reward conditions met |
| +0x90, +0x98 | Health, Money | +0x190 | Monkey Team event |
| +0xa0 | CurrentRound | +0x198, +0x1a0 | The Crucible event, MixNMatch event |

- Game types: 0 Standard, 1 Random, 2 Special, 3 Challenge, 4 Odyssey, 5 Boss, 6 Bloonvasion, 7 The Crucible, 8 MixNMatch.
- +0x7c is the map's difficulty from `tracklist.json` (5 = not known).
- Tower fields: +0x135 CanBeSold, +0x137 CanUpgradeInMenu, +0x18c Age, +0x2ee IsInCrucible.
- `BirdCount` is the number of weapons with a limit on ammo and none left. Banked money, bushes and creepers are saved from the
  first weapon of types 0x6b, 0xa2/0xa3 and 0xa4.
- `GetUsableTower`: a multiplier (+0x70 of the round's rules) above 0.5 turns towers into their Pro version. Otherwise a Pro
  tower falls back to the normal one while its XP is below the first upgrade level.
- A save that takes longer than 5 s sends a "slowSave" analytics event.

`Load(type, full)` (0x45fcd8) reads the same file back; close, not yet exact. Any exception is logged and returns false.

- Towers are only restored when `full` is set. A tower needs Type, Position (2 values), PopCount and Target.
- Position is moved by the map's origin minus the saved MapOffset. Saves without MapOffset: device type 0 with version
  major <= 3, minor <= 11 and origin x > 0 adds the origin; so does device type 1 with major <= 1.
- A tower gets a **new random seed** (`rand()`), so a reloaded battle doesn't repeat the same random shots.
- A saved target mode that the tower no longer allows becomes its first allowed mode.
- Upgrades are replayed one by one through `CTowerManager::Upgrade`, not copied.
- TempleBonusDamage is put back as a damage modifier on every shot of the tower.
- Cooldowns: active time = cooldown - saved value, per weapon slot.
- Banked money, bushes and creepers are put back in the first weapon of types 0x6b, 0xa2/0xa3 and 0xa4. Bird towers fire again.
- IsInCrucible makes the event's dummy tower fire weapon 0xc4 (The Crucible) or 0xc5 (MixNMatch) at the tower.

## Player profile: `CPlayerProfileV1` 0x474008-0x4ab00c (source `tools/match/src/profile/`)
The object is 0x708 bytes. `player_profile.h` has the whole layout, member names follow the JSON keys. All of the file is exact except
`Reset` 0x4746dc, 0x48a1fc, 0x4a8928 (NEAR, registers or order) and `Save` 0x48ab5c (NEAR, 2 of its 26,986 instructions are swapped).
- **Loading** (`InternalLoad` 0x47dbf0, 46 KB): reads the save file as JSON. When it can't be read, it reads the copy with "Old" in front of
  the file name. Every section is optional, a missing one keeps the value of a new profile. Order of the sections: `Version`, `Levels`,
  `MapMedals`, `Quests`, `MissionCompletion`, `AdData`, the `Viewed...` and `Unlocked...` lists, `Items`, `Upgrades`, `Chest`,
  `DailyChallenge`, `AchievementAndScoreTracking`, `AchievementProgressObject`, `DateTime`, `Odyssey`, `Mastery`, `Collectibles`, `Bosses`,
  `Bloonvasion`, `BloonHunt`, `TheCrucible`, `MixNMatch`, `PreferredMonkey`, `MonkeyTeam`, `Timers`, `CloudSavePrompt`,
  `FakeSubscriptionArray`. Quirk: a specialty with the name "MonkeyCity.json" makes it start over with a new profile.
- **Saving** (`Save` 0x48ab5c, 105 KB) writes the same sections, then `BypassRanks` (the opposite of `canEarnXP`), `UnlockAll` and
  `DebugTime`. It writes "Temp" + file first; when that worked, the current file gets "Old" in front of its name and the new one takes its
  place. A second save within the same second is refused and only sets the flag at +0x8, `SaveIfChanged` 0x48ab20 tries again.
  Saves that take more than 5 s are reported ("slowSave").
- Quirks, two keys are written under another name than they are read, so the values are lost when the game restarts: finished odysseys
  (written as "Odyssey", read as "Odysseys_Completed") and today's spins of the daily challenges (written as "EasySpinsToday" and so on,
  read as "ChallengeEasySpinsToday"). Read from the code, not tried in the game.
- **Rank**: `RankXP` in `ProfileDefinitions/RankGateway.json` is a list of whole numbers, entry `rank` is the XP at which that rank ends
  (0x47d8f0). `AddXP` 0x477b94 fills up to that number, raises the rank and goes on with what is left. It returns whether the rank went
  up. Nothing is added while `canEarnXP` (+0x6f8) is off.
- **Tower XP** (0x478110) is a float per tower. It can never fall: the larger of the old and the new sum is kept. A tower that was never
  used starts at 0. `GetTowerXP` 0x47594c gives it as a whole number next to the XP for the first upgrade of the left path
  (`UpgradeGateway`), 0x4759b0 compares both.
- **Lab XP** (0x477a4c) is a float per lab item, `GetLabLevel` 0x4756a4 makes a missing one 0.
- **Owned towers** (+0x238) are a count per tower; `ReplaceTowers` 0x47da34 turns all of one kind into another.
- **Upgrades from the shop**: only one of a group can be on. `TurnOffOthers` 0x476318 switches off the others of the same group and
  redraws the shop. It leaks one `SPremiumUpgradeInfo` per call.
- **Special items** (+0x298) are bits, `AddSpecialItem` 0x476104 sets one.
- A new profile has rank 1, 100 Monkey Money, no tokens, music, sound and hints on, auto start off. `Reset` 0x4746dc goes back to that.
- The 58 store items (name, store ids, price) are at 0xb076d8 and 0xb078a8 (`store_items.h`), `FindStoreItem` 0x4766ec takes any of the ids.
- The daily challenges have, per difficulty: done, seed, locked, count of this week and spins of today (+0x414, 0x14 bytes each).
- **Special missions** (+0x1b0) keep six medals and two counts per mission (`SetQuestMedal` 0x48929c takes one bit, `SetQuestCounts` 0x489558).
  **Daily quests** (+0x1c8) keep done, step and progress, `SetQuestState` 0x4897c0 returns whether something changed.
- **Which kind of tower is bought**: `GetTowerByName` 0x489e54. While multiplier 0x70 is above 0.5 a tower with a Pro version is the Pro
  one. Otherwise a Pro tower goes back to the plain one as long as the plain one has less XP than its first upgrade needs.
- **Monkey Money** earned is multiplied by multiplier 0x65 and cut to a whole number (0x4a5898). `SpendMonkeyMoney` 0x4a5930 and
  `SpendTokens` 0x4a5bbc refuse when there is too little. `UseTower` 0x4a5c1c takes one of the owned towers.
- Saves of version 1.x get their seen upgrades from the unlocked ones (`FillLevelSeen` 0x48a5cc, tower bits 2 to 0x800000).
- **Cloud**: `LoadFromCloud` 0x4a521c replaces the whole profile, `SaveToCloud` 0x4a5350 saves and uploads. `ReadCloudFileDateTime`
  0x4a53d0 reads `DateTime` of the cloud file. `ShouldAskToSave` 0x4a5698 compares it, plus a number of days, with the clock.
- **Pops**: `CountPop` 0x4a793c counts all pops (+0x348) and those of lead, ceramic, MOAB, BFB and ZOMG by the bloon's type flag, camo by
  status bit 0x400. The same call adds one to the count of every tower that pops unlock (`GetPopUnlocks` 0x3e3b34), whichever tower popped.
- **Money boost**: `StartRewardMultiplier` 0x4a62a4 keeps a factor (+0x328) and its end in seconds (+0x330). Past the end both go to 0
  and the factor is 1 (0x4a6334).
- **Mastery**: the rank shown is the mastery level (+0x4f0) + 8 (0x4a5ecc).
- **Specialty upgrades** can only be turned on while the subscription is there (0x4a7660).
- **Daily challenges** start again when their time (+0x408) has passed (`CheckDailyChallenges` 0x4a805c): done, locked, spins and seeds go
  to 0. The count of the week goes to 0 as well from the start of the Sunday after that time (local).
- **Collectible event** ("btd5_collectible"): a map gives its things if it is on the day's list and isn't in the list of finished ones
  (`CanCollectOnMap` 0x4a8928). The day is the calendar's with `usesDailyMaps`, otherwise the count of finished maps (+0x500).
  Finishing one (0x4a8c38) starts a wait of `GetRefreshTime(difficulty)` seconds without daily maps, `StartCollectibleTimer` 0x4a8f20 sets
  when the current map ends (`expiryTimer`).
- **Bloon hunt** ("btd5_bloonhunt") gives rewards from rank `rankUnlock` on (0x4a9194).

## Fake subscriptions (`src/profile/FakeSubscription.cpp`, 0x4133f0-0x414f58)
A reward that a player can collect once a day. The profile keeps them by type (`fakeSubscriptions`).
- Type 1 is the only one that does something: 30 awards of 200 Monkey Money each (0x413c2c, 0x413ec0). Type 0 is never ready.
- It is ready when awards are left and more than 86,399,999 ms of server time have passed since the last one (0x4140bc).
- Collecting (0x414218) takes one award off, stores the server time, gives the reward and removes the subscription at 0 awards.
- The key table of an obfuscated value is filled by a function of its own (`MaskedCopy<T>::FillKeys`, 0x414a08 for 64 bits).

## Event multipliers (`src/event/Multipliers.cpp`, 0x435530-0x4386a4)
One entry by kind: a modifier for the rewards, and what the menu shows (icon, text, colour, end time, product ids).
- Kinds: Monkey Money 0x65, tokens 0x6f, Pro Agents 0x70, sale 0x71, Preferred Monkey 0x96, Monkey Team 0x97, The Crucible 0x98,
  Mix 'n' Match 0x99, promotions of other games 200-206.
- `Find` (0x43594c) gives the modifier of a kind. Without an entry it is 1, and 0 for the sale, Pro Agents, the seasonal events and the
  promotions.
- `Refresh` (0x435a70) clears the list and enters only the bought Monkey Money boost: the profile's boost (0x4a6334), times 1.5 with the
  product `btd5monkeymoneybooster_sub`. It does nothing until the next `Update` has run.
- `Update` (0x436284) adds the running events. A Monkey Money event multiplies the boost that is there already (0x43745c), so both count.
- A sale is taken out again when the player owns one of its upgrades.
- The menu gets a button for a Monkey Money event only from a modifier of 2 on (0x4381f4). The Mix 'n' Match button has another icon for
  Halloween and Christmas.

## JSON files (`src/loaders/JSONWrapper.cpp`, 0x7b1bd0-0x7b3800)
- A file is plain JSON or wrapped: `DGDATA`, the CRC-32 of the text as 8 hex digits, then the text encrypted by `CStephenEncryption`
  (0x7b1d7c writes, 0x7b3110 reads). The CRC is of the text before encryption.
- A wrapped file whose CRC is wrong is refused. A file without the header is taken as plain text, unless the wrapper only allows wrapped
  files (+0x8).
- An unreadable or missing file gives an empty object, with a line in the log and no exception.
- Numbers are written without their trailing zeros (option 4 of `json_spirit::write_string`).

## Progress (`src/profile/Progress.cpp`, 0x4730f0-0x47318c)
An amount between two limits. `Add` goes up to the next limit only and returns what is left over; the fraction is 1 without a next limit.
