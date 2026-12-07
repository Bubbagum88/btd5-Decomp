# SBloonInfo (bloon definition) and CBloon size — Android 4.8, arm64

Source: `CBloonFactory::vf5` (0x3b7f70, the `.bloon` JSON parser), read by hand 2026-12-06.

- `operator new(0x378)` then `CBloon::CBloon(this, 0.0, 0.0, nullptr)` (0x4485b8):
  **sizeof(CBloon) = 0x378** (888). The parser builds a prototype bloon per definition.
- `operator new(0x98)`: **sizeof(SBloonInfo) = 0x98** (152).

| Offset | Type | JSON key | Default | Evidence |
|---|---|---|---|---|
| `+0x00` | `std::vector<std::string>` | `ChildBloons` | empty | list-of-strings reader 0x381f4c, `x1 = info` |
| `+0x38` | uint32 | (type flag?) | | stored from 0x3ba95c result |
| `+0x3C` | int | RBE (confirmed: Bloon Trap capacity and freeplay wave weight use it) | | reader 0x7b3e84; used by Strong targeting and First/Last tie-breaks (`CBloon::GetRBE` 0x448c40) |
| `+0x44` | float | targeting radius (`Radius`?) | | added to tower range in every range check (`CBloon::GetTargetRadius` 0x448c58) |
| `+0x48` | float | `BaseSpeed` | | number reader 0x7b3d7c, `x1 = info+0x48` |
| `+0x4C` | float | `SpeedMultiplier` | 1.0 | `str 1.0f, [info+0x4c]` before read |
| `+0x50` | bool | `CanGoUnderground` | true | bool reader 0x376298 |
| `+0x51` | bool | `RotateToPathDirection` | false | bool reader 0x376298 |
| `+0x88` | number | `InitialHealth` | 0 | number reader, `x1 = info+0x88` |

`DrawLayer` is written into the prototype `CBloon` at `+0x28C` (flags reader 0x7b3a84, mode 3).

JSON readers used by the factory (worth naming): 0x7b3d7c number, 0x7b3e84 number/other,
0x376298 bool, 0x381f4c string list, 0x7b3a84 flag list (4th arg = flag category),
0x3ba95c string→type.

Not yet located (short keys built from immediates): `Type`, `RBE`, `Radius`, `HitAddon`,
`SpriteFile`, `GraphicsAtDamageLevels`, immunities' destinations.
