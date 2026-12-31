# Weapon tasks: what a shot does

Read from the Android 1.13 binary, from functions in `tools/match/mc/` that compile to the same bytes unless
the table says otherwise. Nothing was checked in the running game. The BTD5 versions are in
[`btd5/docs/mechanics/`](../../btd5/docs/mechanics/) (`damage.md`, `multifire.md`, `random-and-timer-fire.md`).

| Task | Rule | Source |
|---|---|---|
| Damage | The modified damage is cut to a whole number. The fraction is kept in the weapon and added to its next hit. Ceramic and MOAB factors multiply. | `ApplyDamageTask.cpp` |
| Several shots | The number of shots keeps its fraction the same way. The arc is divided by count - 1. With `sharedHit`, all shots have one hit id for bloons that aren't MOABs, so only one of them can hit. | `MultiFireTask.cpp` |
| Area of effect | Hits up to `maxTargets` of the bloons that pass the filter within the radius. Knowledge and tower modifiers count only where the task's flags say so. The task stays for 1.5 s. Camo bloons need `canTargetCamo`. | `AreaOfEffectTask.cpp`, `Fire` 0xa303f8: 4 words differ |
| Damage spread | Sorts the bloons by RBE, then by distance, and shares one pool of damage. After a pop the first child is next, with its health times the round's factor. Repeats until nothing is hit. | `DamageSpreadTask.cpp` |
| Ray | A line as long as the target range. It hits a bloon if it crosses a circle of radius sprite height - 3, for a MOAB - 20. Hidden bloons and bloons under a bridge are skipped. | `RayIntersectionTask.cpp` |
| Bloon Trap | The tower gets the bloon's RBE as pops, the bloon gives no cash. The damage is RBE x 2000. | `TrapBloonTask.cpp` |
| Status effect | Builds the effect for the bloon; its chance and times go through the tower modifiers. A new Cripple MOAB replaces the old one. Permafrost has no time limit. Sabotage does not work on bosses or on bloons older than its limit. | `ApplyStatusEffectTask.cpp` |
| Remove status | By chance; a chance below 0 means always. | `RemoveStatusEffectTask.cpp` |
| Timer | Fires its tasks after the delay and repeats that a set number of times. | `TimerFireTask.cpp` |
| Random fire | Uses `minstd_rand0`, seeded from the tower's own random numbers. | `RandomFireTask.cpp`; `RandomOffset` 0xa3e958: 8 words differ; `Shoot` 0xa3eb80 not written |
| Reset cooldown | When the tower that was made last is removed. | `ResetCooldownWeaponTask.cpp` |

## Targeting filter (`TargetingFilter.cpp`)
A filter has a list of things a bloon must not match and a list of things it must match. In the required list,
mode 0 means "shares a bit", any other mode "shares none". In the excluded list, mode 1 means "equal".

| Bit | Property compared |
|---|---|
| 1 | type |
| 2 | status effects |
| 4 | status immunity |
| 8 | damage immunity |
| 0x10 | the bloon itself |
| 0x20 | id |
| 0x40 | hidden |
| 0x80 | under a bridge |
