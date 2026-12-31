# Bosses: health and abilities

Read from the Android 1.13 binary, from functions in `tools/match/mc/` (`BossHealth.cpp`, `BloonAbility.cpp`,
`SpawnBloonAbility.cpp`, `StunTowersAbility.cpp`, `SlowTowersAbility.cpp`, `ShieldAbility.cpp`). All compile to the
same bytes except `BossHealth` 0x70f23c and `CShieldAbility::Update` 0x8fcdd0. Nothing was checked in the running game.

## Health (`BossHealth` 0x70f23c)
By boss level:

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|
| 2,000 | 4,000 | 6,000 | 8,000 | 10,000 | 14,000 | 18,000 | 22,000 | 28,000 | 36,000 | 48,000 |

| 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 | 22 |
|---|---|---|---|---|---|---|---|---|---|---|
| 64,000 | 84,000 | 108,000 | 136,000 | 170,000 | 210,000 | 256,000 | 308,000 | 366,000 | 432,000 | 506,000 |

Above 22: 8,000 more per level. Below 1: health 1. Factor by boss:

| Boss | Type flag | Factor |
|---|---|---|
| Bloonarius | 0x10000 | 1 |
| Blastapopoulos | 0x20000 | 1 |
| Vortex | 0x40000 | 0.45 |
| Dreadbloon | 0x80000 | 0.25 (plus its shield) |

## Ability level
Every ability has `levels` steps: `level = (int)(levels - levels * health / maxHealth)`, at most `levels - 1`.
A boss gets worse as it loses health.

## Bloonarius: spawns bloons
The list of bloons depends on the boss level. Each time `(int)(health / maxHealth * count)` falls by one, the next
bloon of the list is made: not the first, not after the last. If several are due at once, number `i` starts
`5 * i` behind the boss.

## Blastapopoulos: stuns towers
- Shoots every `delays[level]` seconds, and at once when a tower is sold.
- Targets are the most valuable towers: 1 below boss level 5, 2 below 10, else 3.
- The shot arrives after 1 s and stuns for 5 s. The stun multiplies fire delay and cooldown by 100,000. A tower that is
  stunned already gets the full 5 s again.
- Towers made by the target are stunned too.

## Vortex: slows towers
- A pulse every 7 s, the first at once. It reaches towers within the bloon's radius + `radii[level]`.
- For 6 s, fire delay and cooldown are multiplied by `scales[level] + bossLevel / 100`.
- A tower that is slowed already isn't refreshed. When the ability level changes, all slowed towers are freed.
- The destructor does not take the slowdown off, unlike the one of the stun.

## Dreadbloon: shield
- Full shield: `bossLevel * 100` below boss level 10, else `bossLevel^2 * 10`.
- While the shield is above 0 or growing, the bloon takes no damage. Damage beyond the rest of the shield goes to the bloon.
- The shield grows over 3 s. At the start and at every new ability level it grows to full. The boss stands still for the
  first 3 s.
- From boss level 11 on, it also gets `shares[level]` of the full shield back every 28 to 37 s (the first time after 25
  to 34 s).
- Cracks show at 75, 50, 25 and 0%.
