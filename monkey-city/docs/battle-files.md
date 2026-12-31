# How game mode files become rules, setup and rounds (Android 1.13)

Files in `Assets/JSON/GameModeDefinitions/`. Everything below comes from code in `tools/match/mc/` that compiles to the
game's bytes, except `CRoundFactory::Create` (8 of 660 words differ, two registers swapped). Nothing was checked in the
running game.

## Rules (`CGameRuleFactory::Create` 0x6cac98)
- A second file changes a copy of the first one's rules (factory +0xa8 off: the rules themselves). With +0xa9 on, its numbers are
  added instead of replacing.
- One missing required key or wrong type stops the reader: it logs, and keeps the rules read so far.
- `BloonLevelOffsets[i]` is for bloon kind `i + 1` (kind 0 can't be shifted).
- `LockedUpgrades`: `[{Type, Upgrades: [a, b]}]`, the caps of the two paths. `LockedTowers`, `BloonsForcedCamo`: names.
- `TowerCostModifier` sets the factor of a tower, `ItemTowerCostModifier` multiplies it (1 if there was none).
- `InventoryBonuses`: `[{ApplyOn: [GameStart, EveryNthRound], TowerType, TowerCount, RoundPeriod}]`. The list replaces the one
  of the first file. Bonuses for every n-th round are stored by n, so of two with the same `RoundPeriod` only the later one counts.

## Setup (`CGameSetupFactory`, `GameSetupFactory.cpp`)
`Health`, `Money`, `BonusMoney`, `StartRound`, `CratesUsed`, `ExtraTower`, `Inventory` (`[{Type, Amount}]`, `Amount` at least 0),
`Towers` (`[{Type, Position, Upgrades}]`) and `RoundFiles`, which go before those of the first file.

## Rounds (`CRoundFactory::Create` 0x6db16c)
`Rounds` is a list of `{Round, Hint, Waves}`. `Round` is the place in the list; without it, or below 0, the round is put at the end.
A wave has `Bloon`, `IsCamo`, `IsRegen`, `Count`, `StartTime` and `Duration` (at least 0.1).

The rules change waves while the file is read, in this order:
1. `BloonLevelOffsets` moves the bloon up or down by whole kinds (`type << 1`, `type >> 1`). It stops at 0x4000 going up and
   at 2 going down.
2. `BloonsForcedCamo` is tested with the bloon after the move.
3. `DisableRegenBloons` clears `regen`, but the required key `IsRegen` is read after that and overwrites it. So this rule does
   nothing for rounds from files.
