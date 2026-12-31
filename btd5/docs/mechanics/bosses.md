# Bosses: health and abilities (BTD5 Android 4.8)

Read from functions in `tools/match/src/ability/` and `src/bloon/` that compile to the same bytes as the game's, except
`CStunTowersAbility::Shoot` 0x53c104 (one store pair differs). Nothing was checked in the running game.

- Health is not a formula here: `CBloonFactory::Instantiate` 0x3b934c takes it from the boss setup (`systems+0x1d8`):
  health +0x58, boss level +0x60. Boss type flags: 0x10000, 0x20000, 0x40000, 0x80000 (`IsBoss` 0x3b9300).
- Damage pictures are spread evenly: picture i of n shows at `health / (n + 1) * (n - i)`.
- Abilities are given by `AddAbilities` 0x3b9a64: bit 1 spawns bloons 0x539f44, 2 stuns towers 0x53b8dc,
  4 slows towers 0x538678, 8 shield 0x534ed0. Their numbers come from `CBloonAbilityFactory::Create` 0x3b5db0.
- The rules are the same as Monkey City 1.13's.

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
- The shot flies along a Bezier curve (`CBossStunProjectile` 0x45b13c), arrives after 1 s and stuns for 5 s. The stun multiplies fire delay and cooldown by 100,000. A tower that is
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

## The boss event (`CBossManager`, `tools/match/src/boss/`)
- `Update` 0x40b290 runs only when the profile's rank value (+0x28) is 25 or more. It looks for a running `btd5_boss` event.
- Attack number `index` (+0xcc) picks the map, boss, health, level and reward. Past the end of a list: maps start again from
  the first; attacks and rewards start again only if the event says so (`wrapAttackData`, `wrapRewardsData`), else the
  last entry stays (0x40c848, 0x40ca9c). Without map data the map is `monkey_lane`.
- Health 0 or missing means the boss' own (`SetupAttack` 0x40b910): Bloonarius 3000, Blastapopoulos 2500, Vortex 2500,
  Dreadbloon 1800, anything else 1000. Boss level is 1 when missing.
- An attack lasts `secondsAvailable`, or 4 hours without it. When it is beaten (0x40ccbc) the reward is given, `index` goes up
  by one, and the next attack starts at the old start + that time, if that is still ahead.
- An attack that was started but not beaten in that time is skipped: `index` goes up too, without a reward.
- The lists come from the server's settings: `bossData` with `mapSelectors`, `attackSelectors`, `rewardSelectors`
  (0x40cfe0). An event names its entry; if it is missing, the entry `default` is used.

### Starting a boss fight (`CBossFightPopUp`, `tools/match/src/boss/BossFightPopUp.cpp`)
- `BuildGamePacket` 0x60e4c4 is all that a menu needs to start one. It fills an `SGameScreenPacket`: +0x8 the attack's
  difficulty, +0xc 0, +0x10 mode 5, +0x88 the map's name, +0xac the boss' type, +0x268 the attack's additional rules.
- The game mode files at +0x70, in this order: `Default/Default.mode`, `Difficulty/<difficulty>.mode`, `Maps/<map>.mode`,
  `Modes/Boss.mode`. Then `CTransitionScreen` loads the screen `GameScreen` with that packet.
- The fight button works while the event waits for nothing (`IsWaiting` 0x40cd9c); it is checked once a minute.
- The first time the pop-up opens, the first attack's clock starts (`Init` 0x60b2f0 writes profile +0x560 and +0x568).
- Monkey Money shown as a reward is multiplied by the running multiplier 0x65 (0x43594c); tokens and agents are not.
- The map's name in the pop-up is only its difficulty: text and colour from `Tracks` and `DifficultyColours` in
  `tracklist.json` (0x60da88).
