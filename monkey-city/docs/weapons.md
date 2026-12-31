# Weapons and battle events (Android 1.13)

Read from the matched code: `Weapon.cpp`, `WeaponSlot.cpp`, `EventManager.cpp` in `tools/match/mc/`. Names of
members are ours. Not checked in the game. What a shot does is in [weapon-tasks.md](weapon-tasks.md), the order
of a tick in [tick-order.md](tick-order.md).

## States (`CWeapon::Update`)
| State | Ends after | Then |
|---|---|---|
| ready | the weapon can fire: it is automatic, not manual, not fired by rounds and not held by its target mode | firing |
| firing | the fire delay, changed by the tower's modifiers | the shot, then cooling |
| cooling | the cooldown × the cooldown scale of the battle's rules; abilities also use the ability cooldown modifier, base weapons the base weapon one | fires at once if it can, else ready |

- Manual weapons run only while a round is on, unless they run between rounds.
- Weapons that start cooling count down only in rounds.

## When it can fire (`CanFire`)
- It needs a living target, unless it needs none, or it fires in rounds and a round is on.
- A weapon with ammunition needs some left. An empty one that goes when empty turns its slot off.

## Ammunition
- Refilled at the start of a round, and when the tower is placed during one. The maximum goes through the total
  ammunition modifier.
- Then the cooldown is the length of the round / the ammunition, so the shots are spread over the round.

## The shot (`Fire` 0x8eae8c)
- Only when fewer than the maximum number of tasks and shots are out (0 shots = no limit).
- Every n-th shot can get extra modifiers. Each task gets its own copy of the tower's modifiers.

## Bank and rounds
- At the end of a round the bank is multiplied by the interest (after modifiers), rounded down and capped at its size.
  Adding money is capped too; emptying it sends a money event.
- Weapons fired by rounds fire at the end of every n-th round.

## Events (`CEventManager` 0xbae844)
- `Send` calls the observers of the event's type at once and deletes the event. Observers added meanwhile join after it.
- `Post` puts an event in a queue that `Update` empties. An event nobody has got stays queued if its type can wait.
- Bug in the original: removing an observer that still waits to be added moves the ones behind it up, but not their
  event types, so they end up on the wrong type.
