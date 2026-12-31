# Matched: projectiles, movements, targeting (Android 4.8)

Sources: `tools/match/src/proj/`. Class names come from the binary, member names are ours.

## Movements
All ten classes match, together with their start-up functions: bee, bee swarm, forward, go to target, motion curve,
move to touch, return to sender, rotate around tower, target, and their base class CWeaponTaskMovement
(0x58b750-0x595cfc). The rules are in `mechanics/projectiles.md`.

## What the bytes say about the original source
- `Vec2(const float &, const float &)`, and structs such as `FilterRule` are passed by const reference.
- `CTargetingFilter` has no virtual destructor (0x3c639c); its only virtual function is `Get`.
- `CObserver<T>` slot 4 (`On(T *, bool *)`) calls slot 5 (`On(T *)`), which is empty.
- Members with virtual functions are reached through a getter that returns a reference. Direct use lets clang
  call the function directly, and the original calls through the vtable.

## Layouts
| Class | Members |
|---|---|
| CWeaponTask | weapon +0xc8, tower +0xd0, done +0xd8, enabled subtasks +0xe0, kind +0x118, layer +0x11c, source +0x120, path +0x140, systems +0x158, weapons of this side +0x160, movement +0x168, modifiers +0x170, can target camo +0x198 |
| battle systems | screens +0x38, events +0xc8, bloons +0xe0, weapons +0x140 (one for each side), track +0x1b0 |
| CBaseTower | users +0xfc, spotter +0x140, aim +0x21c, side +0x2f4 |
