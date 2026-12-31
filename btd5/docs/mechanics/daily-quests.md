# Daily quests (`CDailyQuestManager` 0x40e838-0x411a7c, the quests 0x44a8c8-0x45567c)
From `Assets/JSON/Challenges/DailyQuests.json`. All of this code is matched (`tools/match/src/quest/`).

## File
`Data[]`: `_ID`, `Type`, `Target`, `Long`, `DescID`, `DescUseValue`, `Reward`, `TypeData`. The name is the text
`LOC_DAILYQUEST_NAME_<_ID>`; the description is `DescID` (with the target when `DescUseValue`), else made by the kind of quest.

| Type | Counts | TypeData |
|---|---|---|
| `PopBloon` | popped bloons | `BloonTypes`, `IsCamo`, `IsRegen`, `IsFrozen`, `WithTower` (the pro version counts too), `TowerPathA`, `TowerPathB` |
| `SpecialityBuilding` | buildings | done at once when all 16 are at level 4 |
| `CollectCash` | cash | `Type`: a tower |
| `BuyAgents` | special agents bought | `Type`: one agent |
| `SpecialAbility` | abilities used | `Ability`: one ability |
| `Earn` | Monkey Money earned | |
| `TracksCompleted` | won games | `MapDifficulty`, `GameDifficulty`, `GameDifficultyAndAbove`, `Type` |

## Which quests run
- A day is `time / 86400` (UTC). A quest runs one day, a `Long` one five: it ends at `(start day + 1 or 5) * 86400` seconds.
- Three run at once. `Refresh` (0x4100c0) first takes out those past their end (0x41018c). A finished quest whose prize was not
  taken stays. Then it fills each free slot (0x4105c8):
  - `roll = minstd(48271) % 100`; below 20 the slot gets a long quest, else a short one. The generator is seeded with the day
    when the manager is made.
  - From the quests of that length, in file order, it takes number `(3 * day + slot) % count`. When that one runs already, or its
    prize holds the tower 2^23 and the player does not have it, the next one, and so on.
- So the quests of a day are the same for all players who start the game that day with three free slots.
- Quests don't count in games of kind 3 (no real game, 0x410a44).
- `PopulateQuestsFromProfile` (0x40fbc8): a saved start day in the future is set to today.
- Done when progress >= target; the prize is given once (`GiveReward` 0x410f10).

Found on the way: the error text for an unknown bloon type in `PopBloon` prints a text that is never set.
