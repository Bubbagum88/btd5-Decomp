# The battle from step to step (`CGameScreen`, Android 1.13)

What the game screen does around the simulation. Read from sources that compile to the same bytes
(`tools/match/mc/GameScreenUpdate.cpp`, `GameScreenEvents.cpp`, `GameScreenStart.cpp`), except where it says so.
Nothing was checked in the running game. How a battle starts: [battle-setup.md](battle-setup.md). Order inside a step:
[tick-order.md](tick-order.md).

## Frame and step
- Each frame (0xae1b80): `timeLeft = min(6 / 60, timeLeft + dt * speed)`, then one step of 1/60 s while there is enough
  left. So a slow phone loses game time instead of taking larger steps; at speed 4 that starts below 40 frames a second.
- Below 0.001 the rest is thrown away.
- A paused battle takes no steps, but a live battle against another player isn't stopped by the pause menu.
- A step (`ProcessGame` 0xadd3bc): systems, map, battle clock, the tower that builds from supply crates, ability timers,
  boss, effects, end of round, boss sprites, state for the other player (every 0.1 s).

## End of a round
Checked once per step, not in Sandbox, not after the boss died:
1. All bloons of the round are out (0x767aac) and a round is running.
2. With the rule `PauseBetweenRounds` it also waits until no bloon is left. Without it the round ends as soon as the last
   bloon is out, and the next round starts in the same step.
3. After round `TargetRound` with no bloon left the battle is won, except in contested territory and against bosses.
4. The next round starts by itself if the player turned that on (screen +0x61d), except against bosses.

The end of a round itself (0xae1c4c; the source is close, not exact) does this:
- Cash `round + MoneyPerRound + 99` while `round < TargetRound` and cash can be earned, and the interest of banks.
- Contested territory: each milestone reached pays once; packs only from city level 12.
- Towers with a limited life lose a round. `consumeMostExpensiveTowerRounds` takes away the most valuable tower except
  "WizardLord"; with no tower left the battle is lost.
- Towers with `roundToUnlock` can be placed from then on. `towersAutoUpgrade` gives each tower one upgrade.

## Lives and losing
- A bloon that escapes costs its RBE, if its health is above 0; nothing in Sandbox (0xae4340).
- A boss that escapes sets the lives to 0. Its health is kept for the next try.
- Continuing after a loss (0xada400) gives the lives of the start back, removes all bloons, restarts the round and adds
  `1000 + 100 * round` cash. What that costs is asked before, not traced here.

## Damage and bosses
- Damage to a boss without a shield pays `damage`, or `1.5 * damage` for Blastapopoulos and Vortex (0xae4010). Pops of
  bosses pay too: [battle-setup.md](battle-setup.md).
- In a live battle against another player all pop and damage cash is halved.
- The boss comes when its timer reaches 0 (0xaddfd8); its sound and picture start 0.3 s before, for Vortex 3 s before.
- 3 s after the boss died the end screen opens; every bloon left is popped in the first step of these.

## Abilities and Monkey Knowledge (0xae5c6c)
Using any ability can, depending on what the player owns:
- raise the pierce of all towers by 1 for `extraPierceDuration` seconds;
- change all cooldowns by a factor for 10 seconds;
- with `abilityBoostChance`: 5 lives (bit 1), 100 cash (bit 2), all bloons stunned for 0.5 s (bit 4).

## Speed button (0xadc99c)
Normal, then fast (4 times), then fast with rounds that start by themselves, then normal again. The third step is missing
in Apopalypse and when a tutorial blocks it. Back at normal speed the option from the settings decides about starting rounds.

## Live battles
The host starts rounds and sets the speed. A tower that the other player builds appears at
`their time + ping / 2 * speed + 0.2`. All towers get a new random seed from the host at each round start.

## Seen on the way
- When a particle emitter is done, the loop deletes the one before it instead, and steps back three places (a delete
  macro that uses `i--` three times). Only effects are concerned.
