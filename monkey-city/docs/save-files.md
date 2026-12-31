# Saved profile and city

The game keeps one JSON object per player: `CPlayerProfile` (0xc58 bytes), with its cities in `Cities`. The names below are the
names in the file. They come from the code that reads it: `CPlayerProfile::ReadJSON` 0x80b03c and `CCityProfile` 0x824d6c. The writer is
0x804aa0. Nothing here was compared with a real save file.

Reading (`tools/match/mc/save_archive.h`):
- A value that is missing leaves the member as it is.
- A list is a JSON list. A map is a list of `[key, value]` lists. A pair is a list of two.
- Protected numbers (`Obfuscated`) are plain numbers in the file.

What the reader does besides copying:
- `TerrainVersion` 0 becomes 1.
- `ControlScheme` is set after everything else.
- **`PendingIap` is lost.** The code inserts the range from `begin()` to `begin()`, which is empty, so purchases that were paid but
  not handed out before the save are not taken over by this path (0x80b03c calls 0x6d1f3c with the same iterator twice).
- `BestRound` of a contested territory player starts as `HighestRound`.
- `BuildingUnlock` of a reward is read only if `Building` is empty.

What the writer (0x804aa0) does differently:
- The special item of a reward is not written.
- `NKAPIId` is written only when there is an account.
- `BloonBeaconValid`, `BloonBeaconX` and `BloonBeaconY` come from the beacon manager, not from the profile.

## Files on disk

The profile is a zip file with `Profile.data` and one `City_<number>.data` per city. The zip has a password, which is not recorded here.

`Profile.data` (writer 0x822d18, reader 0x82405c):
- `DGDATA`, 8 hex digits of the CRC32 (0xca5f34) and the text, in which byte `i` has `0x15 + i % 6` added.
- The text is JSON: a `version`, then the object below.

`City_<number>.data` (writer 0x7ec0c8, reader 0x7eb40c) is binary. First a magic number and version 1, then eight lists. Each starts
with a 4-byte count:

| List | Bytes per entry |
|---|---|
| captured tiles (tile numbers) | 4 |
| buildings | 12 |
| collections | 8 |
| constructions | 12 |
| improvements | 12 |
| repairs | 12 |
| upgrades | 12 |
| research | 16 |

After the lists come the attacks by other players, as a 4-byte length and an encrypted JSON text like the one of the profile (a map from
a number to `CAttackData`), then the times of the city's two span timers (shield and boost), a 4-byte start and end each. The state is collected by `CProfile_CityState::Fill` 0x7ec724; a tile number is `x + width * y`.

### Saving

`CProfileControl::SaveThread` (0x7f89dc) writes the zip in a thread of its own:
1. It writes a new zip next to the profile, with `.new` added to the name.
2. It deletes the `.old` file, renames the current one to `.old`, and the new one to the profile's name.
3. When it has no state for a city, it copies that city's file from the current zip. The code puts every copied city under the name of
   the current city.
4. It uploads the profile if it was never uploaded or if the last upload is older than the interval: 300 seconds, or
   `upload_interval` of the server's `profile_config` (0x7f98f0). Urgency 2 and 3 upload without waiting.

### Loading

`CPlayerProfile::Load` (0x7fd9e4) tries the profile, then `.new`, then `.old`. If the account id in the profile isn't the one of the
signed-in user, the file is deleted and the profile starts again, unless flag 0x20 of the user is set. A new profile gets its city
from `Assets/JSON/City/Default_City.save`.

### A battle that was left: `Game.save`

Read by `CGameProfile::Load` 0x7efdd4 (`tools/match/mc/GameProfileLoad.cpp`; close, not exact). Same wrapping as `Profile.data`. Keys:

- `Misc`: `TimePlayed`, `Version` {`Major`, `Minor`, `Revision`}.
- `Level`: `MissionID`, `MissionLocId`, `Level`, `Mode` (`Standard`, `Apopolypse`, `Deflation`, `Sandbox` = 0 to 3), `Difficulty`
  (`Trivial`, `Easy`, `Medium`, `Hard`, `VeryHard` = 0 to 4), `GameType` (`Standard`, `Random`, `Special` = 0 to 2).
- `Player`: `Health`, `Money`, `CurrentRound`, `FastTrackEnabled`, `ReverseEnabled`, `Inventory` [{`Type`, `Amount`}].
- `Towers`, one object each:
  - all: `Type`, `Position`, `PopCount`, `Target`, `UpgradePathA`, `UpgradePathB`, `TargetPosition`, `MoneySpent`, `CanUpgradeInMenu`,
    `CanBeSold`, `TowerColour`, `Age`, `TowerHasLimitedTime`, `TowerLimitedTimeRemaining`, `WeaponCooldowns`, `EnabledWeaponSlots`;
  - by type: `AceFlightPath`, `AceFlightPathDistanceTravelled`, `BirdCount`, `BankedMoney`, `TempleBonusDamage`, `HeliFlightMode`,
    `HeliPosition`, `HeliTargetPosition`, `HeliPatrolPointB`, `HeliTargetPatrolState`, `BushPersists`,
    `RoundsSinceLastCreeperShot`, `Creepers` [{`Persists`, `Angle`, `Position`}].

Bloons and projectiles aren't saved, so a battle goes on at the start of a round.

### Settings

Written and read by `SettingsFiles.cpp`: `sound.settings`, `cmp.settings` (`SeenCMP`) and
`<account id>/ContestedTerritoryData.json`, which is a JSON string that itself holds JSON.

## Profile

| Name | Type | Offset |
|---|---|---|
| `LastSave` | i64 | +0xc8 |
| `CreatedTime` | i64 | +0xd0 |
| `PreventAutoSignIn` | bool | +0xd9 |
| `NKAPIId` | string | +0xe0 |
| `ControlScheme` | int | +0xf8 |
| `Music` | bool | +0xfc |
| `SFX` | bool | +0xfd |
| `AutoRoundStart` | bool | +0xfe |
| `Everyplay` | bool | +0xff |
| `LangCode` | string | +0x100 |
| `Version` | SavedVersion | +0x8b0 |
| `PendingIap` | vector<string> | +0x118 |
| `OwnedIap` | unordered_set<string> | +0x130 |
| `OfferTimers` | map<string, i64> | +0x160 |
| `StoredBuildings` | map<u32, u32> | +0x178 |
| `ActivePrems` | vector<string> | +0x190 |
| `PurchasedPrems` | vector<string> | +0x1a8 |
| `BSHistory` | vector<Spending> | +0x1c0 |
| `AdViews` | map<string, u32> | +0x1d8 |
| `PlaysSinceAd` | u32 | +0x1f0 |
| `SeenAgeGate` | bool | +0x8 |
| `SyncClock` | i64 | +0x0 |
| `AcceptedTOS` | bool | +0x9 |
| `Cities` | vector<CCityProfile> | +0x1f8 |
| `CurrentCity` | int | +0x210 |
| `UnlockedTracks` | unordered_set<string> | +0x218 |
| `Bloonstones` | u64 | +0x248 |
| `FreeSpins` | u32 | +0x268 |
| `FreeSpikes` | u32 | +0x278 |
| `FreeBoosts` | u32 | +0x288 |
| `BossBanes` | u32 | +0x298 |
| `BossChills` | u32 | +0x2a8 |
| `BossBlasts` | u32 | +0x2b8 |
| `BossWeakens` | u32 | +0x2c8 |
| `EventCurrency` | u32 | +0x2d8 |
| `easter_idx` | u32 | +0x2e8 |
| `lastFireworkLaunched` | u64 | +0x300 |
| `lastFireworkEventSeen` | string | +0x308 |
| `seenFirstFireworkTutorial` | bool | +0x320 |
| `seenSecondFireworkTutorial` | bool | +0x321 |
| `seenFirstMKTutorial` | bool | +0x322 |
| `seenSecondMKTutorial` | bool | +0x323 |
| `eventBloonstoneSpend_Normal` | u64 | +0x328 |
| `eventBloonstoneSpend_Ancient` | u64 | +0x348 |
| `lastBloonstoneEventSeen` | string | +0x368 |
| `eventLandGrab` | u64 | +0x380 |
| `lastLandGrabSeen` | string | +0x3a0 |
| `BloonBeaconRecharges` | u32 | +0x2ec |
| `lastCollectibleSeen` | string | +0x3e0 |
| `CratesAvailable` | u64 | +0x410 |
| `CratesWaiting` | u64 | +0x430 |
| `FriendsDone` | int | +0x450 |
| `RequestCrateDays` | vector<u32> | +0x458 |
| `RequestCrateIds` | vector<string> | +0x470 |
| `SentCrateDays` | vector<u32> | +0x488 |
| `SentCrateIds` | vector<string> | +0x4a0 |
| `SentSeasonalGiftDays` | vector<u32> | +0x4b8 |
| `SentSeasonalGiftIds` | vector<string> | +0x4d0 |
| `ViewedHelp` | vector<string> | +0x4e8 |
| `ViewedAchievements` | vector<string> | +0x500 |
| `ViewedTowers` | vector<string> | +0x518 |
| `CompletedTutorials` | u64 | +0x530 |
| `SeenTips` | u32 | +0x538 |
| `BloonsPopped` | u64 | +0x540 |
| `MOABsPopped` | u64 | +0x548 |
| `BFBsPopped` | u64 | +0x550 |
| `ZOMGsPopped` | u64 | +0x558 |
| `DDTsPopped` | u64 | +0x560 |
| `LeadPopped` | u64 | +0x568 |
| `CeramicPopped` | u64 | +0x570 |
| `CamoPopped` | u64 | +0x578 |
| `Honor` | u64 | +0x590 |
| `Chests` | u64 | +0x598 |
| `SentAttacks` | u64 | +0x5a0 |
| `WonAttacks` | u64 | +0x5a8 |
| `SentRevenge` | u64 | +0x5b0 |
| `WonRevenge` | u64 | +0x5b8 |
| `AttemptedDef` | u64 | +0x5c0 |
| `WonDef` | u64 | +0x5c8 |
| `CurrentAStreak` | u64 | +0x5d0 |
| `BestAStreak` | u64 | +0x5d8 |
| `CurrentDStreak` | u64 | +0x5e0 |
| `BestDStreak` | u64 | +0x5e8 |
| `TotalPillaged` | u64 | +0x5f0 |
| `SpiesPopped` | u64 | +0x5f8 |
| `CTPlays` | u64 | +0x600 |
| `CTWins` | u64 | +0x608 |
| `BattlesAttempted` | u64 | +0x610 |
| `BattlesWon` | u64 | +0x618 |
| `HasSeenMOAB` | bool | +0x620 |
| `HasSeenBFB` | bool | +0x621 |
| `HasSeenZOMG` | bool | +0x622 |
| `HasSeenDDT` | bool | +0x623 |
| `AchievementProg` | map<string, float> | +0x628 |
| `PubSubStamps` | map<string, u64> | +0x640 |
| `ProviderLinkAttempts` | unordered_set<u32> | +0x658 |
| `LastAttack` | i64 | +0x688 |
| `MatchIDs` | vector<string> | +0x690 |
| `PlayerIDs` | vector<string> | +0x6a8 |
| `PlayerNames` | vector<string> | +0x6c0 |
| `Times` | vector<i64> | +0x6d8 |
| `ExtraStrong` | map<string, bool> | +0x6f0 |
| `CTData` | TerritoryData | +0x708 |
| `LastEventMissionCompleted` | string | +0x7b8 |
| `NumEventActors` | int | +0x3d8 |
| `LastEventActorSpawned` | u64 | +0x3d0 |
| `LastEventId` | string | +0x3b8 |
| `FriendPresents` | vector<FriendPresent> | +0x830 |
| `FriendsVisitedToday` | vector<string> | +0x848 |
| `FriendBunnyIds` | vector<string> | +0x860 |
| `FriendBunnyVals` | vector<u32> | +0x878 |
| `LastReset` | i64 | +0x8a8 |
| `NKGifts` | vector<Gift> | +0x890 |
| `AdTrackingData` | AdTracking | +0x7d0 |
| `AnalyticsThrottle` | int | global 0x15b65f8 |
| `NoteData` | vector<NoteData> | +0x8c0 |
| `SeenServerTime` | bool | +0xc1c |
| `FirstServerTime` | u64 | +0xc20 |
| `OfflineTimer` | u64 | +0xc28 |
| `MK_GrowthRate` | float | +0x8e4 |
| `MK_Curve` | float | +0x8e8 |
| `MK_Charges` | int | +0x8ec |
| `MK_BonusProbability` | float | +0x900 |
| `MK_GenerationsSinceHit` | int | +0x904 |
| `MKB_GrowthRate` | float | +0x924 |
| `MKB_Curve` | float | +0x928 |
| `MKB_Charges` | int | +0x92c |
| `MKB_BonusProbability` | float | +0x940 |
| `MKB_GenerationsSinceHit` | int | +0x944 |
| `MK_XP_%d` | int | +0x958 + 16 i, i = 1 to 25 |
| `MK_LastSeenXP` | vector<int> | +0xaf8 |
| `MK_Card_Unlocked_%d%d` | bool | +0xb28 + 4 i + j, i to 25, j to 3 |
| `WildCards` | vector<int> | +0xb10 |
| `NormalPacks` | int | +0xb90 |
| `SpecialPacks` | int | +0xba0 |
| `WildCardPacks` | int | +0xbb0 |
| `NormalPackQualitySeed` | u32 | +0xbc0 |
| `SpecialPackQualitySeed` | u32 | +0xbc4 |
| `NormalPackTypeSeed` | u32 | +0xbc8 |
| `SpecialPackTypeSeed` | u32 | +0xbcc |
| `WildCardPackQualitySeed` | u32 | +0xbd0 |
| `BountySeed` | u32 | +0xbd4 |
| `NewsEventPromptTime` | u64 | +0xc10 |
| `NewsContentHash` | u32 | +0xc18 |
| `BloonBeaconValid` | bool | +0xc48 |
| `BloonBeaconX` | int | +0xc4c |
| `BloonBeaconY` | int | +0xc50 |
| `BossHealth` | float | +0xbd8 |
| `BossLevel` | int | +0xbe8 |
| `LastBossEventSeen` | string | +0x3f8 |
| `BossAttempt` | int | +0xbf8 |
| `HackCheck` | int | +0xc08 |
| `MFSSaveData` | AlienEvent | +0x10 |

## City

`Rank` is the city level. `BuildingUnlocks` and the tower maps use the hashes of the names.

| Name | Type | Offset |
|---|---|---|
| `TerrainSeed` | u32 | +0x10 |
| `TerrainVersion` | u32 | +0x14 |
| `TerrainMods` | vector<pair<u32, u32> > | +0x18 |
| `Rank` | u32 | +0x30 |
| `R.Progress` | CappedCounter | +0x40 |
| `XPDebt` | int | +0xa0 |
| `TowerXP` | map<u64, float> | +0xb0 |
| `CompleteQuests` | vector<string> | +0xc8 |
| `ViewedQuests` | vector<string> | +0xe0 |
| `ActiveQuests` | vector<QuestProgress> | +0xf8 |
| `TowerLevelUps` | map<u64, vector<int> > | +0x158 |
| `TowerLevelSeen` | map<u64, vector<int> > | +0x170 |
| `BuildingUnlocks` | vector<u32> | +0x188 |
| `NewItemsSeen` | vector<string> | +0x1a0 |
| `CompSpecialMissions` | vector<string> | +0x1b8 |
| `Cash` | u64 | +0x1d0 |
| `Bloontonium` | u64 | +0x1f0 |
| `Honour` | u64 | +0x210 |
| `BloonResearch` | int | +0x230 |
| `SpecialItems` | u32 | +0x240 |
| `ActiveWall` | string | +0x248 |
| `IsInMVM` | bool | +0x260 |
| `DefenseProgress` | DefenseProgress | +0x264 |
| `Registration` | OpenBattle | +0x278 |
| `PacifistPrompt` | i64 | +0x2b0 |
| `CTReminderSeen` | i64 | +0x2b8 |
| `CTMilestoneId` | string | +0x2c0 |
| `CTMilestoneReached` | u64 | +0x2d8 |
| `LastCTRewardClaimed` | int | +0x2e0 |

## CappedCounter

`R.Progress`, XP. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `Xp` | double | +0x0 |
| `Start` | double | +0x20 |
| `RequiredXP` | double | +0x40 |

## QuestProgress

`ActiveQuests`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `QuestID` | string | +0x0 |
| `Progress` | map<string, float> | +0x18 |

## DefenseProgress

`DefenseProgress`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `TileIndex` | GridPoint | +0x0 |
| `RoundReached` | u32 | +0x8 |
| `TotalRounds` | u32 | +0xc |

## OpenBattle

`Registration`, a battle that was left open. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `Match` | BattleMatch | +0x0 |
| `Pacifist` | bool | +0x30 |

## BattleMatch

`Match`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `MatchID` | string | +0x0 |
| `GameID` | string | +0x18 |

## Spending

`BSHistory`: amount, reason, time. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `a` | u32 | +0x20 |
| `r` | string | +0x8 |
| `t` | u64 | +0x0 |

## FriendPresent

`FriendPresents`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `FriendName` | string | +0x0 |
| `FriendID` | string | +0x18 |
| `Crates` | int | +0x30 |
| `Bloonstones` | int | +0x40 |
| `Cash` | int | +0x50 |
| `EventCurrency` | int | +0x60 |
| `Claimed` | bool | +0x70 |
| `Type` | int | +0x74 |

## Gift

`NKGifts`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `msg` | string | +0x0 |
| `r` | Reward | +0x18 |

## Reward

reward of a gift. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `Bloonstones` | int | +0x0 |
| `Crates` | int | +0x10 |
| `EventCurrency` | int | +0x20 |
| `Cash` | int | +0x30 |
| `Spikes` | int | +0x40 |
| `Spins` | int | +0x50 |
| `RemoveAds` | int | +0x60 |
| `ID` | string | +0x158 |
| `Name` | string | +0x170 |
| `Type` | int | +0x188 |
| `IAP` | string | +0x138 |
| `Item` | string |  |
| `Building` | string |  |
| `BuildingUnlock` | u32 | +0x134 |
| `MKNormalPacks` | int | +0x90 |
| `MKSpecialPacks` | int | +0xa0 |
| `MKWildcardPacks` | int | +0xb0 |
| `Boosts` | int | +0xc0 |
| `BossBanes` | int | +0xd0 |
| `BossChills` | int | +0xe0 |
| `BossBlasts` | int | +0xf0 |
| `BossWeakens` | int | +0x100 |
| `BloonBeaconRecharges` | int | +0x110 |
| `AllBossPowers` | int | +0x120 |
| `TerrainMod` | pair<u32, u32> | +0x150 |
| `UnlockTutorial` | int | +0x70 |
| `CompleteTutorial` | int | +0x80 |

## NoteData

`NoteData`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `type` | int | +0x0 |
| `enabled` | bool | +0x4 |
| `init` | bool | +0x5 |
| `popupsSeen` | int | +0x8 |
| `nextPopupIn` | int | +0xc |

## TerritoryData

`CTData`, contested territory. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `tier` | int | +0x0 |
| `mm_bucket` | string | +0x8 |
| `room` | string | +0x20 |
| `map` | string | +0x38 |
| `seed` | int | +0x50 |
| `event` | string | +0x58 |
| `period` | int | +0x70 |
| `start_time` | u64 | +0x78 |
| `last_update` | u64 | +0x80 |
| `last_collect` | u64 | +0x88 |
| `players` | vector<TerritoryPlayer> | +0x90 |
| `holdingindex` | int | +0xa8 |

## TerritoryPlayer

`players`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `Id` | string | +0x0 |
| `Name` | string | +0x18 |
| `Level` | int | +0x30 |
| `Avatar` | u32 | +0x34 |
| `HighestRound` | int | +0x38 |
| `BestRound` | int | +0x3c |
| `TimeCaptured` | u64 | +0x40 |
| `PrevTimes` | u64 | +0x48 |

## AdTracking

`AdTrackingData`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `GameStartTime` | u64 | +0x0 |
| `GameSpend` | float | +0x8 |
| `TNInterstitial` | u64 | +0x10 |
| `NInterstitial` | int | +0x18 |
| `TNPrompt` | u64 | +0x20 |
| `NRewardedPrompts` | int | +0x28 |
| `NRewardedSeen` | int | +0x2c |
| `TNBoxPrompt` | u64 | +0x30 |
| `NBoxPrompts` | int | +0x38 |
| `TNCrossPromo` | u64 | +0x40 |
| `NCrossPromo` | int | +0x48 |
| `TNSalePrompt` | u64 | +0x50 |
| `NSalePrompts` | int | +0x58 |

## AlienEvent

`MFSSaveData`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `LastAlienTapTimestamp` | u64 | +0x0 |
| `LastVictoryTimestamp` | u64 | +0x8 |
| `LastIntroTimestamp` | u64 | +0x10 |
| `NumAliensTapped` | u32 | +0x30 |
| `UFOs` | vector<UFO> | +0x38 |
| `OptedIntoEvent` | bool | +0x50 |
| `LastOptInTimestamp` | u64 | +0x18 |
| `LastVictoryOnboardingTimestamp` | u64 | +0x20 |
| `LastBattleOnboardingTimestamp` | u64 | +0x28 |

## UFO

`UFOs`. The name is ours.

| Name | Type | Offset |
|---|---|---|
| `BuildingX` | int | +0x0 |
| `BuildingY` | int | +0x4 |
| `Disabled` | bool | +0x8 |

