# Status effects (Android 4.8)

Addresses are image offsets. Status flags are bloon-factory category 1 (`flag-tables.md`): Ice 0x1,
Glue 0x2, GlueOnTrack 0x4, Napalm 0x8, MoveToPath 0x10, Stun 0x20, CrippleMOAB 0x40, ViralFrost 0x80,
IceShards 0x100, Regen 0x200, Camo 0x400, MultiLayerDamage 0x800, Permafrost 0x1000, Slow 0x2000,
Sabotage 0x4000, SignalFlare 0x8000, BeeTarget 0x10000, BeeSting 0x20000, AbsoluteZero 0x40000,
AbsoluteZeroPermafrost 0x80000, Foam 0x100000, ShredBloon 0x200000, MoveOnCurve 0x400000,
DazeEffect 0x800000, VacStatus 0x1000000, Freeplay 0x2000000, BloonChipperSuck 0x4000000,
DamageOverTime 0x8000000, DamageMultiplier 0x10000000.

## 1. `CStatusEffect` base

Constructor 0x550e90 `(this, persistsArg)`:

| off | type | meaning |
|---|---|---|
| +0x08 | ptr | owner bloon (set by `ApplyStatus`) |
| +0x10 | u8 | **stops movement** (checked by `CBloon::Update`) |
| +0x14 | f32 | duration (default 2.0) |
| +0x18 | f32 | remaining time for count-down effects (default 2.0) |
| +0x1c | u8 | **expired** |
| +0x20 | ptr | source tower (0x550eec; credited with pops) |
| +0x28, +0x2c | i32 | the constructor argument (the task's `NumPersists`; not traced further) |

Vtable slots: 0/1 dtors, 2 `Clone`, 3 `GetStatusFlag`, 4 `OnApply`, 5 `OnRemove`, 6 `Update(&dt)`,
7 render, 8 `ModifySpeed(speed) → speed` (base 0x53dfc4 = identity), 9 base 0x550f2c.

Per tick, `CBloon::Update` (0x449144) walks the status map (`bloon+0x2f8`, a `std::map<flag, effect*>`,
so **in ascending flag order**):
```
for each effect:
    effect.Update(&dt)                   // slot 6 (+0x30)
    speed = effect.ModifySpeed(speed)    // slot 8 (+0x40)
    if effect.expired (+0x1c):
        effect.OnRemove()                // slot 5
        delete effect; statusFlags (+0x27c) &= ~key; erase
    else if effect.stopsMovement (+0x10): frozen = true
```

## 2. Applying — `CBloon::ApplyStatus` (0x448c9c)

`ApplyStatus(bloon, effect, &force)`:
1. If the bloon already has an effect with the same flag: **the new effect is deleted. Nothing is
   refreshed** (no duration reset, no stacking).
2. Else if `bloon.statusImmunity (+0x280) & flag` and not `force`: deleted.
3. Else: `map[flag] = effect`, `effect.owner = bloon`, `effect.OnApply()`, `statusFlags |= flag`.

`CBloon::RemoveStatus(bloon, mask)` (0x448e6c): every effect whose flag is in `mask` gets `OnRemove`,
its flag cleared, and is deleted.

**Pop children** (`CBloonManager::PopBloon` 0x401858): every effect of the parent is `Clone`d (slot 2)
and applied to each child with `force = 0`, so child immunities apply. Regen (0x200) clones also copy
`+0x6c` for the first child list entry.

## 3. `StatusEffect` task — `CApplyStatusEffectTask` (fire 0x5612d8)

JSON keys (parsed in `CWeaponFactory::CreateTask`, 0x3f0fcc onward; reader → field):

| key | field | type |
|---|---|---|
| `Status` | +0x1a0 | flag (category 1) |
| `Duration` | +0x1a8 | float, through the tower's `StatusDuration` modifier (stack vf10) |
| `DamageRate` | +0x1ac | float: seconds between 1-damage ticks (< 0: none) |
| `InitialTimer` | +0x1b0 | float |
| `NumPersists` | +0x1b4 | int (passed to the effect base) |
| `SpeedScale` | +0x1b8 | float, through `StatusSpeedScale` (stack vf11) |
| `TargetSpeed` | +0x1bc | float |
| `ViralDepth` | +0x1c0 | int |
| `PercentageChance` | +0x1c4 | float, default 1.0 |
| `Kill` | +0x1cc | bool |
| `FireMode` | +0x1d0 | |
| `ApplyDelay` | +0x1d4 | int |
| `BloonLifetime` | +0x1d8 | float |
| `RangeFromTower` | +0x1dc | float |
| `Amount` | +0x1e0 | int |
| `ShredsMultipleLayers` | +0x1e4 | bool |
| `IgnoreImmunity` | +0x220 | bool |

On fire with a bloon that passes the task's targeting filter (0x53920c), it builds the effect for
`Status` (below) and calls `ApplyStatus` with
`force = (stack.vf23() && bloon.type < 0x2000) || IgnoreImmunity`, i.e. a modifier-stack flag forces
it only on non-MOAB-class bloons.

| Status | effect built (constructor) |
|---|---|
| Ice | `CIceStatusEffect(Duration)` 0x561a1c |
| Glue | `CGlueStatusEffect(Duration, SpeedScale, DamageRate, (int)InitialTimer)` 0x561aa0 |
| GlueOnTrack 0x4 | `CWeaponStatusEffect` (tower weapon slot 2) |
| Napalm | `CNapalmStatusEffect(Duration, DamageRate)` 0x54b98c |
| MoveToPath | only if `PercentageChance >= tower.NextRandom() / 2^31` (`× 4.656613e-10`; 0x4b98c4, tower RNG); `CMoveToPathStatusEffect(0.05, 0.7, 0x23)` |
| Stun | `CStunStatusEffect(Duration)` 0x551968 |
| CrippleMOAB | first `RemoveStatus(0x40)` (so it **refreshes**), then `CCrippleMOABEffect(Duration × (ZOMG ? 0.35 : 1))` |
| ViralFrost | `CViralFrostStatusEffect(NumPersists?, weapon slot 4, …)` |
| IceShards 0x100 | `CWeaponStatusEffect` (weapon slot 3) |
| MultiLayerDamage | base effect (arg 1000, `+0x28 = +0x2c = 1000`), `+0x34 = ShredsMultipleLayers?` (+0x1cc) |
| Permafrost 0x1000 | `CModifySpeed(SpeedScale, duration −1 = forever)` |
| Slow 0x2000 | non-boss: `CModifySpeed(SpeedScale, Duration)`; boss (`bloon+0x2ac`): `CBossModifySpeed(TargetSpeed, Duration)` |
| Sabotage 0x4000 | non-boss and (`BloonLifetime < 0` or `bloon.timeAlive (+0x2a8) <= BloonLifetime`): `CModifySpeed(SpeedScale, Duration)` |
| SignalFlare, BeeTarget, BeeSting, AbsoluteZero, Foam, ShredBloon, MoveOnCurve, DazeEffect, VacStatus, BloonChipperSuck, DamageOverTime(DamageRate, RangeFromTower), DamageMultiplier | their own classes |
| AbsoluteZeroPermafrost 0x80000 | `CModifySpeed(SpeedScale, −1)` |

## 4. Speed effects

`CModifySpeedStatusEffect` (ctor 0x547d94: `+0x38 = scale`, `+0x14 = duration`, `+0x34 = flag`,
`+0x3c = elapsed = 0`):
* `ModifySpeed` (0x547e04): `speed * scale` (single `fmul`).
* `Update` (0x547ea8): if `duration >= 0`: `elapsed += dt`; `if duration <= elapsed: expired`.
  Duration −1 never expires.
* `GetStatusFlag` (0x543a90) returns `+0x34`.

Built on it (same `ModifySpeed`, but they count `+0x18` **down**: `remaining -= dt; if remaining <= 0:
expired`):
* **Glue** (flag 2): `scale = SpeedScale`. If `DamageRate >= 0`: `acc (+0x188, starts at
  InitialTimer) += dt; if acc >= DamageRate: acc -= DamageRate, TakeDamage(1.0, type 0)`, and if the
  bloon popped (`+0x298`) the source tower gets a pop (`tower vf +0x198`). (Update 0x545fdc.)
* **Stun** (0x20): `scale = 0`, so the bloon does not move. (Update 0x551d60.)
* **Daze** (0x800000): `scale = 0.5`. (Update 0x5439fc.)

`CBossModifySpeedStatusEffect` (Slow on a boss): `ModifySpeed` (0x548344) returns `TargetSpeed`
(`+0x38`) while `elapsed (+0x3c) < duration (+0x14)`, else the incoming speed.

## 5. Freezing — Ice / AbsoluteZero (shared code)

* `OnApply` (0x546cfc): `stopsMovement = 1`; remembers whether the bloon was already immune to
  **Piercing** (damage immunity `bloon+0x284` bit 0x1), then sets that bit.
* `Update` (0x546fb8): if not expired: `remaining -= dt`; when `remaining <= 0`: if the bloon has
  IceShards (0x100) that effect is marked expired too; `expired = 1`.
* `OnRemove` (0x546f1c): clears the Piercing immunity bit unless the bloon had it before; if the bloon
  has ViralFrost (0x80) that effect is marked expired.
* `GetStatusFlag` = 1 for Ice.

So a frozen bloon stops moving and **sharp (Piercing) damage can't hurt it** until the ice ends.

## 6. Damage over time

* **Napalm** (0x8): `remaining -= dt; if remaining < 0: expired` (strict `<`). If `DamageRate >= 0`:
  `acc += dt; if acc >= DamageRate − 0.0001: acc -= DamageRate, TakeDamage(1.0)` and credit the tower
  (Update 0x54bdcc).
* **DamageOverTime** (0x8000000, ctor 0x542a04: `+0x34 = DamageRate`, `+0x3c = RangeFromTower`): no
  timer. Expires when the bloon is farther than `RangeFromTower` from the source tower
  (`r² < dx² + dy²`, positions from vf +0x108). Damage: same `acc` rule as Glue (no epsilon). Its
  `Clone` keeps `acc` (`+0x38`).

## 7. Cripple MOAB (0x40)

`CCrippleMOABEffect(duration)` (0x540a40). `OnApply` (0x540b14): `stopsMovement = 1`; BFB (0x4000):
`remaining = min(remaining, 2.0)`; ZOMG (0x8000): `remaining = min(remaining, 0.5)` (after the ×0.35
in the task). `Update` (0x540e58): if `duration >= 0`: `remaining -= dt; if remaining <= 0: expired`.
`ModifySpeed` (0x540e1c): 0 on a boss (`bloon+0x2ac`), else unchanged (the bloon is held by
`stopsMovement`).

## Not traced yet

ViralFrost spreading, MoveToPath / MoveOnCurve / Vac / BloonChipperSuck movement, Foam, DamageMultiplier,
ShredBloon, BeeSting, what `NumPersists` (+0x28/+0x2c) does, `FireMode` / `ApplyDelay` / `Amount` use.
