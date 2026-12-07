# CBloon (Android 4.8, arm64) — sizeof 0x378

From `CBloon::CBloon` (0x4485b8), `Update` (0x449144), `MoveAlongPath` (0x449408),
`TakeDamage` (0x449754), `CBloonManager::PopBloon` (0x401858). Base class `CCompoundSprite`.

| Offset | Type | Meaning |
|---|---|---|
| `+0x000` | vtable | `vtable_CBloon` |
| `+0x018` | byte | visible / drawn (cleared while underground) |
| `+0x1C8` | int | unique bloon ID (global counter at construction) |
| `+0x1CC` | int[16] | ring of recent attacker IDs ("already hit by"), index `+0x210`, count `+0x20C` |
| `+0x214` | int[20] | second hit-history ring, index `+0x268`, count `+0x264` |
| `+0x270` | `SBloonInfo*` | definition (`structs/SBloonInfo.md`); type flag at `def+0x38` |
| `+0x27C` | uint | active status-effect flag bits |
| `+0x284` | uint | damage-immunity mask |
| `+0x28C` | uint | draw layer (8 = underground) |
| `+0x294` | byte | paused (no update) |
| `+0x296` | byte | movement blocked |
| `+0x297` | byte | initially frozen |
| `+0x298` | byte | popped (health ≤ 0) |
| `+0x29C` | float | health |
| `+0x2A0` | float | damage taken multiplier (1.0) |
| `+0x2A8` | float | time alive |
| `+0x2AC` | byte | special/boss flag (affects events and scale) |
| `+0x2F8` | `std::map` | status effects (key = flag, value = effect*) |
| `+0x310` | uint | last damage type |
| `+0x318` | `CPath*` | path being followed |
| `+0x320` | float | **distance along path** |
| `+0x324` | struct | path sample: position, segment, flags (`+0x334`), segment speed mult (`+0x344`) |
| `+0x360` | uint | path flags copy |
| `+0x368` | object* | attached sprite/positionable |
| `+0x370` | systems* | game systems: round object `+0xF8` (round number at `+0x28`), speed config `+0x190`, event manager `+0xC8` |
