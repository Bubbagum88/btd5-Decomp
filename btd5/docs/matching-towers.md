# Byte-matching towers, weapon tasks and modifiers (Android 4.8)

Sources: `tools/match/src/tower/`. Setup, flags and the compare are in `matching.md`.

## State
| Part | Exact | Left (`// NEAR` in the file) |
|---|---|---|
| Tower stat modifiers, TU 0x4bb510 | 75 of 78 | HasDisplay 0x4bd414, IsSubtaskEnabled 0x4bd764 |
| CBaseTower, TU 0x4b67c8 | 69 of 71 | Update 0x4b7da0, Shoot 0x4b838c |
| Weapons 0x530b38, weapon slots 0x4beea8 | all | |
| Tower manager, TU 0x43ed64 | all | |
| CManualWeaponManager, TU 0x52f42c | all | |
| Boss abilities 0x534ed0, 0x538678, 0x53b8dc | all but one | Stun towers Shoot 0x53c104 |
| 31 weapon task files 0x55e000-0x585000 | 24 files complete | 8 functions in the other 7 |

The NEAR functions were compared by hand: they differ in register choice, instruction order or landing pads, not in
what they do. SacrificeTask EnableWeapons 0x581a34 has
the right length and differs only in the operand order of four additions.

## Facts found
- CBaseTower::GetPlace 0x4b9190 asks the modifiers for the width (0x4bda84) for both sides, with the base height as the
  second argument. 0x4bdb34 (height) has no direct caller, so a height modifier does nothing here.
- CTowerBoostTask::Fire 0x584df4 takes the smaller of the old time and `cooldown - 30`.
- For a manual weapon the cooldown is the ability cooldown (weapon vtable slot 9).
- Shield, haste and other effects are the bloon side's classes; the task only picks and constructs them.

- Tower XP (CTowerManager 0x441360, 0x441480): the XP of a round is split over the player's own towers by what they
  cost so far. From round 70 on only 0.3 of it is given. A Pro tower's XP counts for the normal tower, and the Pro
  version unlocks when that tower reaches its last XP level.
- The three boss abilities have `levels` stages: stage = `int(levels - levels * health / max health)`.
  - Shield (Dreadbloon) 0x534ed0: the shield is 100 x boss level below level 10, then 10 x level squared. While it stands
    or grows (3 s) the boss takes no damage. A new stage brings all of it back. Above level 10 a part also comes back
    after 25-34 s, then every 28-37 s. Damage left over when it breaks goes to the boss.
  - Slow (Vortex) 0x538678: a pulse every 7 s slows towers in range for 6 s. The factor of every stage gets
    boss level / 100 added, so the slowdown is weaker at higher levels. A slowed tower doesn't get more time.
  - Stun (Blastapopoulos) 0x53b8dc: shoots at the most expensive towers: 1 below boss level 5, 2 below 10, else 3. A shot
    lands after 1 s and stuns for 5 s; a second hit starts the 5 s again. Selling any tower makes it shoot at once.
- CWeapon has an `announced` flag (0x531300 clears it), set when the event for a new ability has been sent, so it is sent once.

## Source patterns that decide the bytes
- One `b` more or less in the landing pads: every scope with a local variable or a temporary has its own pad, even for a
  plain int. `match-tools/btd5/tower/pads` lists the pads of both sides by call site. Usual causes: loop iterators
  declared before the `for`, `x = f()` through a named bool, `member(0)` in the constructor list instead of the default,
  a setter instead of an assignment, a value read into a variable inside the `if` instead of before it.
- `cmp a, b; b.eq; cbz a; delete a` and then the store is `std::auto_ptr::reset`, reached through the assignment of a
  temporary: `sprite = std::auto_ptr<T>(new T(...))`.
- Reversed operands of a compare (`cmp x8, x20` with `b.hi`) can come from a small inline helper that took the value as
  an argument.
- `std::map::count` walks the tree with three-way branches, `find` with `csel`.
- A static member of a template that is reached with adrp+add is defined in the header (`Obfuscated` key tables).
- Two switch cases with the same body, written twice, change the order of the comparisons.
- Contraction: `x * x + y * y` becomes `fmul y,y` + `fmadd x,x`. With a constant 0 in the first term it becomes `fmul` + `fadd`.
  So `Vec2(0, length)` and `Vec2(length, 0)` differ after SetAngle.
- By-value class parameters (std::string, CColour) get no lifetime markers: each temporary keeps its own stack slot.
- `a && !b` on two bool members as `cset`/`and` or `ccmp` means an inline member function (`CanGo()`).
- Iterator loops that load the end once declare `end` first. Index loops that load the size once use `unsigned n = v.size()`.
- `push_back` of a named variable compares the capacity with `b.ne`/`b.eq`, of a temporary with `b.lo`/`b.hs`.
- Switch blocks follow the order of the cases in the source.
- A vtable loaded through the GOT belongs to a class whose first out-of-line virtual is in another file.
- The start-up constants decide which headers a file includes, and their order.
- A wrong struct size changes stack slots everywhere: check the size of by-value results before trying source variants.
- An unrolled search from the top of a limits table (`for (int j = 4; j >= 0; --j) if (x > kLimits[j])`) compares the first
  step as `x < limit + 1`; an if/else chain does not.
- A number shown as unsigned but cut from a float first (`fcvtzs`) is `(unsigned)(int)(scale * n)`.

## Open pattern
`_ZThn416_...On` event thunks keep `sub x19, x0, #416` in the original where this build folds it into the next offset
(BloonSpawned 0x566258, ChangeTerrain 0x5695bc, CreateTower destructors 0x56d0d4 and 0x56d1a0).
