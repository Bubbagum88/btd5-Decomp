# How a tile battle starts (Monkey City Android 1.13)

What an attack on a tile sets up: track, difficulty, lives, cash, rules, rounds and the cash a pop pays.
Read from the decompile and the disassembly, not checked in the running game. Image offsets.

Port: BTD5-bot `monkey-city/sim/src/battle/setup.rs`; `monkey-city/battle` plays the battles. Related:
[tile-attacks.md](tile-attacks.md) (which tiles can be attacked), [rounds.md](rounds.md) (the rounds),
[rewards.md](rewards.md), [battle.md](battle.md) (engine differences), [tower-caps.md](tower-caps.md) (towers from
buildings).

## Track and difficulty (`CCityBattle::PrepareTileBattle` 0xa5b3d0)

- Track (0x85e018): the terrain's list from `TrackDifficulty.json`, **sorted by difficulty** ([rewards.md](rewards.md)), index `clamp((int)(word3 · count), 0, count − 1)`,
  with `word3` the tile's fourth word as a float. Special tiles have their own list.
- Setup +0x100: float difficulty (0x86d540, [rounds.md](rounds.md)).
- Setup +0x104: capture tier ([rewards.md](rewards.md)); a difficulty 1 tile gets 1 while the city is below level 3.
- Setup +0x108: `seed % 3 + 1`. The round generator doesn't read it.

## Lives, cash and rules (`CCityBattle::SetupTileBattle` 0xa67370)

| Value | Rule |
|---|---|
| Lives | `clamp(5 · city level + 15, 0, 300)`, plus the `InGameStartingLives` special items |
| Cash | `100 · city level + 250`, plus the `InGameStartingCash` special items |
| `TargetRound` | the number of rounds for the difficulty (0x843f58) |
| `MOABHealthModifier` | by city index, table 0xf8b204: 0.66, 0.8, 0.9, then 1.0 |
| `LockedTowers` | the terrain's `disallowed` towers in `TerrainTowers.json` |
| `TowerCostModifier` | the terrain's `favoured` towers and their `modifier` |

A special mission can replace or add to the lives and cash.

Rule files, in this order: `Difficulty/Medium.mode`, then `Default/Default.mode` (`Modes/Apopolypse.mode` for contested
territory and bosses), then the rules above as generated JSON. `CGameScreen::SetupGameRules` (0xad8f08) lays each over
the last, so `SpeedModifier` ends up 0.0 from `Default.mode`, not Medium's 0.05. 0xadcbf4 applies the generated ones.

Tower price (0x859a08): `(int)(round(cost · PriceModifier · modifiers · terrain factor / 5) · 5)`.

## Rounds

The game start (0xad80e4) sets round 0 with 0x767ac0. `RoundManager::StartNextRound` (0x7681a8) starts the current round
+ 1 through 0x7681e8. So a battle plays rounds 1 to `TargetRound`, and the generated round 0 is never seen.

`CGameScreen::OnRoundEnded` (0xae1c4c) pays `round + MoneyPerRound + 99` through `AddCash` (0x7f4538), only while
`round < TargetRound` (0xae3074..0xae308c).

## Cash per pop (`CGameScreen::HandleEvent(CBloonPoppedEvent)` 0xae3968)

`(float)rbe · cash multiplier (+0x2b0) · tier factor`. The tier factor comes from `CashPerPop` in `RoundGenerator.xml`, and
is all that is left of BTD5's cash falloff:

| `StartsAt` | 0 | 10 | 14 | 21 | 26 |
|---|---|---|---|---|---|
| `NormalMultiplier` | 1.1 | 1.0 | 0.65 | 0.2 | 0.05 |

Tier k ≥ 1 starts once `round > StartsAt + (int)max(0, d · −0.15 + 6)`, with d the float difficulty (`fmul`, `fadd`, not
fused). On a difficulty 1 tile the second tier therefore starts at round 16.

The tiers are in the round theme: `StartsAt` +0x1ac + 0x18·k, normal multiplier +0x1b0 + 0x18·k, beacon multiplier
+0x1c0 + 0x18·k. The `CashStarve` theme writes its multiplier without `StartsAt` and `Multiplier` children, so the parser
(0x8443fc) keeps the standard values: that theme pays the same as the others.

Dreadbloon pays `max(1, (20 - level / 2) / 10)`, and 1.5 below boss round 10; other bosses pay 1. Nothing in Sandbox or when the
rules forbid earning. More of the battle itself: [battle-screen.md](battle-screen.md).

## Fast forward

Screen +0x618 is the game speed and fast forward sets it to 4.0. 0xae34a4 applies it again when flag +0x61c is set, and
`OnRoundEnded` puts it back to 1.0. +0x61d is the flag that starts the next round by itself.

## Upgrades in battle

The upgrade screens ask 0xb57e28 (tablet) or 0xb3df50 (phone, the same checks with results 7 and 8 swapped) whether a tower's next upgrade on a path can be
bought. Checks in order, with `level` = upgrades already bought on that path:

| Result | When |
|---|---|
| 4 | no tower, no definition, or a path above 1 |
| 7 | the tower type is in a list at systems +0x118, +0xc8 (what fills it isn't traced) |
| 8 | the path is at its end, or tower byte +0xe9 is set |
| 3 | `level == 2` and the other path is above 2, or `level` has reached the rules' cap for this tower and path (0x859690, −1 = none) |
| 6 | **not researched**: `CCityProfile::IsTowerUpgradeOwned` (0x7e9630) says no for (tower, path, `level`), and the tower isn't in the rules' list at +0xf8 (0x8596d8) |
| 1 | cash below the price |
| 0 | it can be bought |

So a tower only gets the upgrades its city has researched ([research.md](research.md)). The rules' list lifts that for whole
tower types; what fills it isn't traced (assumed empty in tile battles).

Upgrade price (0xb0a810 → 0x85984c): `v = (float)(u32)round((float)price · PriceModifier)`, then the tower's `Cost` modifiers,
then the terrain factor, then Monkey Knowledge entries (rules +0x178: `v · mult + add` when the entry's upgrade mask matches),
then `(int)(round(v / 5) · 5)`. Without knowledge that is BTD5's formula times the terrain factor.

Sell price (0x859b64): `(int)((float)spent · SellPriceModifier)`.
