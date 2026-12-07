# Bloon mechanics (Android 4.8) — from decompiled code

Source: Ghidra decompile of `libnative.so` (2026-12-06). Function offsets are image offsets
(as in `symbols/android-4.8/*.csv`). Field layout: `structs/CBloon.md`.
Everything here is written as rules for the simulator; quoted constants are exact.

## Per-frame update — `CBloon::Update` (0x449144, vtable slot 3)

```
timeAlive += dt                                   // +0x2A8
if bloon is paused (+0x294) -> nothing else
speed = def.BaseSpeed * (def.SpeedMultiplier + RoundSpeedBonus(round))   // def.BaseSpeed = JSON BaseSpeed × 9/14
for each status effect (std::map at +0x2F8):
    effect.Update(dt)
    speed = effect.ModifySpeed(speed)             // ice/glue/etc. scale or zero it
    if effect.expired: remove it, clear its bit in statusFlags (+0x27C)
    else if effect.stopsMovement: frozen = true
if not frozen and not +0x296: MoveAlongPath(dt, speed)
```

`RoundSpeedBonus` (0x4b19cc): `max(1, ((round - 85) / 115) * 6.6) * speedConfig[+0x20]`
(round = `[[systems+0xF8]+0x28]`, speed config = `[systems+0x190]`).

## Moving along the path — `CBloon::MoveAlongPath` (0x449408)

```
ramp   = max(1.0, ((round - 85) / 115) * 6.6)     // freeplay ramp: 1.0 until ~round 102,
                                                  // 2.3x at 125, 4.3x at 160, 6.6x at 200
segMul = pathState.flags & 0x20 ? pathState.speedMult : 1.0   // per-segment SpeedMult (.path)
distance = max(?, distance + dt * ramp * speed * segMul)      // +0x320, float
pathState = Path.Sample(path, distance)           // 0x557cb8 -> position, flags, segment
```
- Underground: if `def.CanGoUnderground` and the path state has bit 0x08 (JSON node flag 4), the draw
  layer becomes 8 (underground). Untargetable segments (state 0x08 or 0x10, JSON flags 4 and 8) are
  covered in maps.md, "Path graph".
- Facing: only if `def.RotateToPathDirection` (MOAB-class): angle = atan2 of path direction,
  converted to degrees + 90.
- Leaks when `distance >= path.TotalLength` (`CBloon::HasReachedEnd` 0x449b90;
  `CPath::GetTotalLength` 0x557860 = last cumulative segment length).

## Damage — `CBloon::TakeDamage` (0x449754)

```
TakeDamage(bloon, amount, attackerId?, damageTypeMask, flags)
if (bloon.immunityMask(+0x284) & damageTypeMask) and not (flags & 1):   // immune
    fire CBloonDamagedEvent(blocked) ; return
dealt = amount * bloon.damageMultiplier(+0x2A0)
bloon.lastDamageType(+0x310) = damageTypeMask
bloon.health(+0x29C, float) -= dealt
if health <= 0: bloon.popped(+0x298) = true
fire CBloonDamagedEvent(dealt)
update damage-level sprite (cracked ceramic, damaged MOAB stages)
```
Damage type = bitmask (Sharp, Explosive, Cold, Energy, ... — names in the weapon JSON
`DamageType`, e.g. "Piercing"); bloon immunity = `def.DamageImmunity` flags.

## Popping and children — `CBloonManager::PopBloon` (0x401858)

```
fire CBloonPoppedEvent
children = def.ChildBloons (already created)
spacing = min(20, bloonWidth / 2)
d = parent.distance - children.count * spacing
for each child:
    child.distance = d ; child position = Path.Sample(path, d)        // 0x5578e0
    child copies: path state, timeAlive, segment speed mult
    child copies "recently hit by" histories: 16 attacker IDs (+0x1CC ring, count +0x20C)
        and 20 entries (+0x214 ring, count +0x264)
        -> the projectile that popped the parent can't instantly re-hit its children
    if parent is MOAB-class (type flag >= 0x2000): parent's own ID is added to the history
    if parent had status flag 0x800 set and health < 0:
        child.TakeDamage(-parent.health)      // overkill carries into children
    status effects are copied to the child
    d += spacing
```
Children therefore spawn **behind** the parent, spread over up to 20 px each.

## Not yet decompiled
(Regrow, camo, type/damage/status flag tables: see `bloon-types.md`.) Spawning (`CBloonManager::vf2` 0x4013ac),
projectile collision (`CSpatialHashing`), movement tasks, targeting filters.
