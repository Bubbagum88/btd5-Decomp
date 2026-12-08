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
distance = max(0, fma(ramp * speed * segMul, dt, distance))  // +0x320, float; ARM fmadd
pathState = Path.Sample(path, distance)           // 0x557cb8 -> position, flags, segment
```
- `segMul` reads the path state stored by the **previous** tick's `CPath::Advance` (flags +0x334,
  SpeedMult +0x344). Advance runs after the move, so the multiplier belongs to the segment the
  bloon was on before this tick's move (one-tick lag at a speed-node boundary).
- Exact float order (0x449478..0x4494b8): `rate = fmul(fmul(ramp, speed), segMul)`, then
  `fmadd(rate, dt, distance)`, then `max(0, ·)` (0x821e0c).
- Advance's result defaults SpeedMult to 1.0 (0x3f800000). It sets bit 0x20 and copies SpeedMult
  only for nodes with JSON flag 16. River Logging, Dark Dungeon and Level Crossings have nodes
  without flag 16 that carry a garbage `"SpeedMult": 1.4e-45` (int 1 written as a float). Those
  values are never used.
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

`PopBloon(parent, out children, bool noChildren)`: unless `noChildren` or overkill-carry, children
are created from `def.ChildBloons` in order (0x4b9f9c), then `CBloonPoppedEvent` fires.
```
spacing = (maxX - minX) * 0.5 ; if not (spacing < 20): spacing = 20     // 0x401998
d = fmsub(spacing, (float)(n / 2), parent.distance)  // n/2 INTEGER (byte count >> 4)
for each child:
    child.distance = d ; position = Path.SampleAtDistance(path, d) ; MoveAlongPath(0) -> max(0, d)
    child copies: path (+0x318), path state +0x324..+0x358, timeAlive (+0x2A8)
    MOAB-class parent (type flag >= 0x2000): parent ID added to child's 16-entry hit ring
    child copies hit rings: 16 attacker IDs (+0x1CC, count +0x20C), 20 entries (+0x214, count +0x264)
    status 0x800 on parent and health < 0: child.TakeDamage(-health) (overkill carry)
    status effects copied
    d = spacing + d
```
So children are **centred on** the parent: one child at the parent, two at parent − s and parent.
In `CBloonManager::Update` a bloon found popped after its update is replaced; its children
(recursively popped if already dead, 0x4016f4) are appended to the **end** of the bloon list after
the pass, so they first move next tick.

### Bloon width (sprite extents)

`maxX/minX` (vslots 53/52, 0x449e28/0x449de0; they return the whole max/min corner as a vec2 in s0/s1, and Ray of Doom uses the y part, see projectiles.md) = `x + scale·ext` (no FMA), where `ext` (+0x18C/+0x194)
is copied from the prototype as `0 + scale·raw` (0x3b93d0) — so width = **scale² · raw**.
`raw` = union of **all** actors of the bloon's compound sprite, hidden ones included
(`CCompoundSprite` extents 0x763460, called with w1 = 0 from the loader tail 0x7633e8 because the
prototype loads with flag bytes 1,1; start ±100000, or 0 with no actors):
- sprite actor (`CSprite` 0x36cbec/0x36cc7c): `c = fma(off, sx, x)`, min/max = `c ∓ sign(sx)·(sx·aw/2)`
  (fused). `sx` = actor Scale x, negated if `Flip & 1` (`Flip & 2` negates y; stage loader).
  `aw/2` = +0x44 (0x36cb4c). `off` (+0xD8, 0x82b8a0) by Alignment x: 0 → 0 (or 0.5/screenScale with
  pixel snapping — device dependent), 1 → +aw/2, 2 → −aw/2, 5 → `Point` x, 3/4 → error.
- nested compound (type 2): `x + sx·(sx > 0 ? min : max)` (0x449ce0 …), its extent computed the same way.
- widths are Low-atlas pixels: `CTextureManager::GetSpriteScale` table 0x24a980 = {1.0, 0.5, 0.5, 0.25}.
  Duplicate cell names exist across atlases (`zebra` in InGame 20 px vs upgrades_popup 54 px); InGame wins.

Regular bloons' raw width is 30 (the hidden `stock_regen_bloon`), so spacing = 15·scale²:
Red 9.6, Blue 10.84, Green/Lead/Zebra 12.15, Yellow 13.54, Pink/Rainbow/Ceramic 15, Black/White 8.44;
MOAB-class all 20. Ported: BTD5-bot `btd5/sim/src/sprites.rs`, `sim.rs`.

## Waves — `CBloonWave` (ctor 0x52caac, tick 0x52cb1c)

From `SWaveInfo` (+8 Count, +0xc StartTime, +0x10 Duration; JSON `Default.rounds`):
```
interval = Duration / (float)Count
timer    = -StartTime
each tick: timer += dt
           if timer >= interval: spawn one bloon (0x52cb54), timer -= interval
```
At most one bloon per wave per tick. Spawned bloons go to the bloon manager (`systems+0xE0`, vf2).

## Tick order

Fixed 60 Hz (`dt` = 0x3c888889). `ProcessGame` (0x5c54cc) → `CGameSystemPointers::Update` (0x39fc80):
`+0xE0` bloon manager (vf5 0x402278), `+0xE8` weapon tasks (`CWeaponTaskManager::Update` 0x4467a8:
projectiles), `+0xF0` towers (`CTowerManager::Update` 0x4403dc, sorted order), `+0xF8` round manager
(waves, 0x43142c → 0x4ab4c4), `+0x108` aircraft (0x4403dc), `+0x1D0` bloon abilities
(`BloonAbilityList::Update` 0x3fdcd8), then `CWeaponTaskManager::ClearDeadTargets` (0x446c58) on
`+0xE8`. Full write-up: [game-loop.md](game-loop.md) (btd5-Decomp PR #51). So projectiles update
before towers: a projectile fired in tick N first collides and moves in tick N+1.

`CBloonManager` update (0x402278), per bloon in list order: if `HasReachedEnd` (from last tick's
move) → `CBloonEscapedEvent`, remove; else `Update(dt)`; if popped (+0x298) → `PopBloon` + children;
if +0x278 set → remove. So a bloon spawned this tick first moves next tick, from distance 0.

`BaseSpeed` is read as JSON double × (double)9/14f (0x3f249249) then rounded to float (0x3b8234,
reader 0x3b5040).

Ported: BTD5-bot `btd5/sim` (`bloons.rs`, `rounds.rs`, `sim.rs`).

## Leaks — `CGameScreen::vf26` (0x5d0cf0, `CBloonEscapedEvent` observer)

If the escaping bloon's health (+0x29c) > 0: `lives (gameData+0x90) -= RBE` (`SBloonInfo+0x3c`,
0x448c40). Lives < 1 → set to 0 and the game-over path runs (`FUN_006ccccc` with round − 1).
Skipped when screen mode (+0x544) is 3. Co-op (+0x6e4 set) forwards the bloon to the partner
(`FUN_005b9634`) instead unless its type flags >> 13 are nonzero. Ported: BTD5-bot `sim.rs`.

## Not yet decompiled
(Regrow, camo, type/damage/status flag tables: see `bloon-types.md`.) Spawn-node choice and initial bloon state (`CBloonManager::vf2` 0x4013ac),
projectile collision (`CSpatialHashing`), movement tasks, targeting filters.
