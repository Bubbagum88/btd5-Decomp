# Byte-matching towers, weapon tasks and modifiers (Android 4.8)

Sources: `tools/match/src/tower/`. Setup, flags and the compare are in `matching.md`.

## State
| Part | Exact | Left (`// NEAR` in the file) |
|---|---|---|
| Tower stat modifiers, TU 0x4bb510 | 75 of 78 | HasDisplay 0x4bd414, IsSubtaskEnabled 0x4bd764 |
| CBaseTower, TU 0x4b67c8 | 69 of 71 | Update 0x4b7da0, Shoot 0x4b838c |
| 31 weapon task files 0x55e000-0x585000 | 20 files complete | 15 functions in the other 11 |

The NEAR functions were compared by hand: they differ in register choice, instruction order or landing pads, not in
what they do. Bigger ones left: SacrificeTask EnableWeapons 0x581a34, RandomFire Shoot 0x57c544.

## Facts found
- CBaseTower::GetPlace 0x4b9190 asks the modifiers for the width (0x4bda84) for both sides, with the base height as the
  second argument. 0x4bdb34 (height) has no direct caller, so a height modifier does nothing here.
- CTowerBoostTask::Fire 0x584df4 takes the smaller of the old time and `cooldown - 30`.
- For a manual weapon the cooldown is the ability cooldown (weapon vtable slot 9).
- Shield, haste and other effects are the bloon side's classes; the task only picks and constructs them.

## Source patterns that decide the bytes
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

## Open pattern
`_ZThn416_...On` event thunks keep `sub x19, x0, #416` in the original where this build folds it into the next offset
(BloonSpawned 0x566258, ChangeTerrain 0x5695bc, CreateTower destructors 0x56d0d4 and 0x56d1a0).
