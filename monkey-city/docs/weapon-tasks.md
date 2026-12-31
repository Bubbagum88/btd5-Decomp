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
| Random fire | Uses `minstd_rand0`, seeded from the tower's own random numbers. | `RandomFireTask.cpp`; `RandomOffset` 0xa3e958: 8 words differ; `Shoot` 0xa3eb80: 14 words differ |
| Reset cooldown | When the tower that was made last is removed. | `ResetCooldownWeaponTask.cpp` |
| Harpoon | Holds one bloon, with a line from where it was fired. A hit uses pierce but fires no subtasks; those are fired at the held bloon when it arrives. | `Harpoon.cpp`, `Fire` 0xa38af8: load order |
| Overclock | The player picks a tower, the subtasks are fired there. | `OverclockTowerTask.cpp` |
| Boost | Also fires the weapon. Its cooldown is reset; the reload clock is set to cooldown - 30. | `TowerBoostTask.cpp` |
| Restore ammunition | `amount` goes to the first weapon that uses ammunition, or one by one to the weapons that aren't full, or to a fixed weapon. | `RestoreAmmoTask.cpp` |
| Launch aircraft | At most `most` living ones per tower. They copy the side and get a seed from the tower. With a path they spread evenly along it. | `LaunchAircraftTask.cpp`, 0xa3940c differs |
| Change terrain | Towers can stand on a circle or an area. They go when the tower that made it goes. Its subtasks are fired at each tower placed there. | `ChangeTerrainTask.cpp`, 0xa32d38 differs |
| Make a tower | Copies the side, and optionally upgrades. Its time counts only while a round is on, unless the weapon runs between rounds. Fires subtasks when the time is up. | `CreateTowerTask.cpp` |

## Collectables (`CollectableTask.cpp`, `CollectCollectableTask.cpp`)
0xa3375c and 0xa33a20 are not byte-exact.
- Money when it appears: `trunc(lerp(min, max, random))`, limits after the tower modifiers, random number from the tower.
  Lives work the same way.
- With `toBank` it goes to the weapon's bank instead, up to the bank's limit.
- Money when collected: `trunc(money * moneyScale)`, plus `levelMoney * (cityLevel * 100 + 250)`. Lives:
  `trunc(lives * livesScale)`.
- Collecting within the lifetime adds `growth` to the scale. After the lifetime it vanishes or collects itself.
- Only the owning side gets it.
- A collector takes the first one in its radius that is ready, after `delay`, and pulls it in at `speed`; it has arrived
  within 2 px. It can count a pop and turn on weapon slots while a round is on.

## Lightning (`ChainWeaponTask.cpp`, `Update` 0xa31e54 not byte-exact)
- `chains` strikes start at the first bloon. Every bloon that is hit fires all subtasks.
- After 0.05 s each end jumps to the **last** bloon of the in-range list that wasn't hit yet, not the nearest one.
- A jump makes `jumps` new ends; the count left falls by 1 with each new end.
- MOABs don't get the hit id, so a strike can hit them again. Camo bloons need a tower that sees them.
- The picture fades over 0.65 s and changes nothing.

## Projectile with an RBE limit (`RBELimitedProjectile.cpp`, `Clone` 0xa3e158 not byte-exact)
MOABs pass. Others are taken whole until the RBE taken is at least the limit, so the last one can go over it. When it
ends, the cash is `CashPerPop(bloons inside) * round cash factor`, given as a collectable.

## Sun God sacrifice (`SacrificeTask.cpp`, `EnableWeapons` 0xa40a04 not byte-exact)
Takes the towers in weapon range on the same side, not itself and not made or temporary ones. Worth x `SacrificeScale` is
summed in 5 groups by tower type:

| Group | Tower types |
|---|---|
| 0 | 0x40, 0x8000 |
| 1 | 0x80 |
| 2 | 0x100 |
| 3 | all others |
| 4 | 0x1000 |

- Tier of a group by its worth: above 0, 1,500, 4,000, 10,000, 30,000 = tier 0 to 4.
- A group with a tier turns on weapon slot `10 + 5 * group + tier`. The main weapon (slot 7) gets the sum of `tier + 1` as
  damage. Slot 8, the ability, depends on knowledge; slot 18 is on if slot 19 is.
- Other slots that are off are removed.

## Tower buffs (`ApplyTowerModifierTask.cpp`, `Fire` 0xa2f2ac: 1 word differs)
- For towers in range (`TargetRange` goes through the modifiers) or in a box, its own tower only if set.
- New and moved towers are checked again; towers made by a tower in range get it too. `towersLeft` limits the number.
- `replaces` clears the list first. List 0 only marks towers as changed.
- Ends with its time, or when the source tower is upgraded, removed or changes its target mode, as the flags say.

## Random shots near the track (`CRandomFireTask::Shoot` 0xa3eb80)
- On the track: tries up to 102 random places until one is within 15 px of a path, then snaps to the path. The place is
  remembered in the tower. If none is found, the last place is used, moved by -5 to 4 px on each axis (`rand()`).
- For a tower: a random place, clamped to the track. If the tower doesn't fit there, the game draws up to 30 new places
  but never uses them: it tests the first place again. So the first place always counts.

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
