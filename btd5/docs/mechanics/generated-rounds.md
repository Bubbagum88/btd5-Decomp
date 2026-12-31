# Rounds without a file, spawning and paths (BTD5 Android 4.8)

Read from `tools/match/src/bloon/` (RoundFactory, RoundManager, Round, BloonWave, PathManager): the named functions
compile to the same bytes as the game's. `r` is the round, `rand` a new random number from 0 to 1 at every use.

## Endless mode (`GenerateEndless` 0x3cae8c)
- `growth = min(r/80, 1)^0.63`, `length = min(r/80, 1)*66 + 24`, `step = r > 40 ? 0.6 - 0.0015r : 1 - 0.01r`.
- Each bloon: `level = clamp(floor(rand^1.2 * 8 - 8 + growth*18), 0, 13)`. Camo if `rand + growth > 1.6` and level < 11.
  Regrow if `rand + growth > 1.4` and level < 11, then `level = max(level - 3, 1)`. Type flag `1 << (min(level, 10) + 1)`.
- Blimps on top: MOABs from round 40 `min((r-40)/10, 1)*40 + 3`, BFBs from 50 `min((r-50)/10, 1)*30 + 3`,
  ZOMGs from 60 `min((r-60)/10, 1)*20 + 3`.

## Freeplay (`GenerateFreeplay` 0x3cb3a8)
- Waves: `r - 79` for rounds 85 to 95, else `min((r-95)*0.2 + 16, 20)`. They run one after another.
- Wave type by `rand*(r+15)`: above 95 ZOMG, above 60 BFB, above 20 MOAB, else ceramic.
- Count `Lerp(waves, waves+6, rand)`, seconds per bloon `max((r-85)*-0.005 + 0.425, 0.2)*(rand+1)`.
  Ceramics: count x3, time /3. ZOMGs: count /3, time x4.
- The rules' type shift, forced camo and disabled regrow apply. In rounds from files (`Create` 0x3cb704) the rules'
  "disable regrow" is overwritten by the file's IsRegen, so it has no effect there. Shortest wave there: 0.1 s.
- The generator is seeded with `clock()` (0x3cabe0), so these rounds differ from game to game.
- Freeplay effect 0x544fa4: ceramics have 38 health and give 80 cash. With it, a bloon up to a ceramic (0x800) gives at
  most one child (`CreateChildren` 0x3b9f9c).

## Which file round is played
`1 + roundStep*(r-1)`, cut to a whole number (`CRoundManager::NextRound` 0x431ef8).

## Bloons as they are made (`CBloonFactory`)
- `BaseSpeed` from the file x 0.64285713 (9/14), `HitAddon` x 0.625, radius without `Radius`: 13 x `Scale`.
- Bloon type 0x1000 (golden) takes its health from the rules (+0x150), at least 10.
- `TryHit` 0x403268 skips bloons that `IsHidden` 0x4496e8 is true for (see `../maps.md`).

## Track paths
- `Load` 0x55a188 can also load the track the other way round. JSON key `SpeedMult` of a node is its speed factor.
- Path modifiers: "pattern" (its `reversePattern` when the track is reversed) and "random" (mt19937 seeded with `time(0)`,
  a random entrance per bloon).
