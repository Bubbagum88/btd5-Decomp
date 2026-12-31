# Projectiles, hits and popping

Read from the Android 1.13 binary, from functions in `tools/match/mc/` that compile to the same bytes, except
the ones [`matching.md`](matching.md) lists as `NEAR`. Nothing was checked in the running game. "MOAB" means
every type from 0x1000 up.

## Pierce (`Projectile.cpp`)
- Pierce = the modifiers applied to the base pierce, plus the rules' extra pierce (`rules+0x70`). The fraction
  is kept in the weapon (+0x194) and added to the next projectile's pierce. -1 means no limit.
- A hit on a bloon that is immune sets the pierce to 0: lead (0x200), type 0x80000, or a frozen bloon, unless
  the damage has type 0x10.
- Hit mode 1: a MOAB is hit once. The projectile keeps the ids it hit, and a child counts as hit if one of its
  ancestors was. Mode 4: hits only when it arrives.
- Non-MOAB bloons remember the last 20 projectiles that hit them.
- Tasks marked as end tasks fire when the projectile ends. Lifetimes go through the modifiers.
- Projectiles on the track refill at the end of a round, up to a maximum. They end with the round, with the
  tower, or when used up, as the flags of the task say. In battles of kind 1 the end of a round doesn't remove them.

## Movement
| Movement | Rule | Source |
|---|---|---|
| Forward | Speed changes by an acceleration, ends at the cut-off distance, can bounce off the edges of the track | `ForwardMovement.cpp` |
| Go to target | Straight to a fixed point | `GoToTargetMovement.cpp` |
| Curve | Along Bezier curves, a set number of loops | `MotionCurveMovement.cpp` |
| Around the tower | A circle around it | `RotateAroundTowerMovement.cpp` |
| Homing | Turns at most the turn speed towards the target, inside an arc. Targets: 1 first, 2 last, 4 close, 8 strong. The distance counts only after it left the carrier's range. | `TargetMovement.cpp` |
| Return to sender | Drags the bloon back along the track | `ReturnToSenderMovement.cpp`, `Update` 0xa49618 is near |
| Bee | Flies to its bloon and returns to the tower, which then has one bee less out | `BeeMovement.cpp` |
| Bee swarm | Lives 7 to 10 s. Wanders and picks a new direction every 0.2 to 1 s. Takes the nearest bloon within 10 that no bee targets or stings; not lead, camo only if allowed. | `BeeSwarmMovement.cpp` |

## Which bloon is hit (`BloonManager.cpp`)
- The screen is a grid of 24 x 16 cells. Each update puts every bloon in the cell of its centre; a bloon with a
  radius larger than the smaller side of a cell goes to a separate list that is always searched.
- Each list is sorted twice per update: by distance on the track (RBE breaks ties) and by RBE (distance breaks ties).
- In range means `distance^2 <= (target radius + range)^2`. The cells searched are those of the range, one more
  on each side.
- "Strongest on the whole screen" compares the cells' winners by distance on the track. The strongest in a
  range compares them by RBE.
- A projectile hits a bloon when their circles touch, or when the segment from its last position crosses the
  bloon's circle. Hidden bloons, bloons under a bridge and bloons with a status in the task's `passes` list are skipped,
  camo bloons too unless the task may hit them.

## Popping
- Children come out around the parent: `apart = min(half the picture's width, 20)`, the first at
  `distance - apart * (n / 2)`, the next ones `apart` further each.
- They take over age, hit ids, ancestors and copies of the status effects. Only the first child gets the regrow
  time of the parent. A MOAB's id is added to the ancestors.
- Damage that reaches several layers: the rest goes to every child in full. With `killsAll` and more damage than
  the bloon's RBE nothing comes out.
- In freeplay and contested territory a bloon of type 0x800 or below (ceramic) gives one child
  (`CreateChildren` 0x6c28c4).
- Regrowing keeps the damage types of the last hit and forgets the type to grow back to when it is reached.

## How a bloon is made (`BloonFactory.cpp`)
Every bloon is a copy of a prototype read once from its `.bloon` file (`SpawnCopy` 0x6c1a48, near):
1. Health from the file. A boss takes the profile's boss health if that isn't 0, else the table for the boss
   round and type (`BossHealth` 0x70f23c). That value also replaces the one in the definition.
2. Copies of the prototype's status effects (camo, regrow).
3. The round's health multiplier (`CGameRules::BloonHealthMultiplier`), applied as damage of
   `health - multiplier * health`.
4. MOABs that aren't bosses: health times `rules+0x58 * rules+0x5c`. The health limits of the damage pictures scale
   with it.
5. Bosses: abilities from the bits of `+0x288`: 1 spawns bloons, 2 stuns towers, 4 slows towers, 8 shield. The list
   of bloons to spawn is chosen by the boss round, the last list for all later rounds.
