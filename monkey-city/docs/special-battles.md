# Special tile battles (Monkey City Android 1.13)

What `CCityBattle::SetupTileBattle` (0xa67370) does differently for contested territory, Monkey vs Monkey (MvM),
bosses, missions and the Beacon. Normal tiles are in battle-setup.md. Read from the code while rewriting it for
[matching.md](matching.md) (`tools/match/mc/SetupTileBattle.cpp`), not checked in the running game. Image offsets.

`Apopolypse.mode` stands for `Modes/Apopolypse.mode`; the other battles use `Default/Default.mode`.

| Battle | Difficulty | Rounds seed | Differences |
|---|---|---|---|
| Normal tile | tile difficulty | tile word 1, or the clock when there is no tile | theme from 0x843e4c |
| Mission | from the mission | same | own theme, bloon cap, round changes and rules. A round count above 0 replaces the normal one |
| Beacon | tile difficulty | the clock | theme from the city manager (+0x114) |
| Contested territory | from its level (table at generator +0x2a8) | the territory's own (+0x68) | track of the territory; bloon cap 0x8000 |
| MvM | 0x6822dc of the city level | tile word 1 | `Apopolypse.mode`; cap and theme from the attack |
| Boss | tile difficulty | the event's (+0x68), 0 without an event | `Apopolypse.mode`; cap 0x4000; starts at the saved boss round − 1; starting cash × 2 |

- **MvM camo and regen:** an attack of rank 3 or lower sends no camo, rank 2 or lower also no regen.
- **Highest bloon:** the cap is a bit that depends on the difficulty d. It is the last row that applies.

  | d ≥ | – | 2 | 3 | 4 | 5 | 9 | 10 | 11 | 12 | 13 | 15 | 20 | 25 | 30 |
  |---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
  | cap | 0x2 | 0x4 | 0x8 | 0x10 | 0x20 | 0x40 | 0x80 | 0x200 | 0x100 | 0x400 | 0x800 | 0x1000 | 0x2000 | 0x4000 |

  Theme 12 raises 0x4000 to 0x8000. That is the only way to 0x8000 outside contested territory.
- **Target round:** the round count of the difficulty. With either endless flag (city manager +0x154, +0x155) it is
  the number of generated rounds − 1, for a boss the number of generated rounds.
- **Contested territory** keeps the generated rounds, so every attack on it plays the same ones (0x734ca8, 0x735078).
  Rounds to beat (0x732bc0): `max(rounds of the level − 8, best attack so far)`, + 1 if there is an attack.
- **Mission cash:** its own cash if that is 0 or more, else the normal cash plus the mission's extra cash. Special items are added
  after that, then the boss doubling.
- **`Setup` keys:** `Health`, `Money`, `BonusMoney` (always 0), `CratesUsed`, `ExtraTower`, then the JSON of owned special items.
- **`Rules` keys:** `TargetRound`, `MOABHealthModifier`, then the mission's rules, or `LockedTowers` and
  `TowerCostModifier` of the terrain, then the rules of owned special items. A mission tile ignores its terrain's lists.
