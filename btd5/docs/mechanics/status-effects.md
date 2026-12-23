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
| +0x28, +0x2c | i32 | persists and pops left: the constructor argument goes in both (see §2a, `NumPersists`) |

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

## 2a. `NumPersists`: how many pops an effect goes through (0x4488fc)

`CBloon` 0x4488fc `(bloon, keep)` walks the status map in flag order. For each effect with
`persists (+0x28) != −1`: `count (+0x2c) -= 1`. It collects the effects with `persists != −1` and
`count == 0`, or every effect when `keep` is 0. Then, for each collected flag in order: `OnRemove`
(vf5), delete, erase from the map, clear the status bit.

Callers:
* `PopBloon` 0x40197c, `keep = 1`, on the parent right after the `CBloonPoppedEvent`, only when there
  are children to place, and before the children get their clones (step 3 below). So an effect
  that is used up is not passed on.
* `CBloonManager::Update` 0x402718, `keep = 1`, on a regrowing bloon after `CBloonUpgradedEvent`,
  before the new bloon gets the clones.
* `~CBloon` 0x448850, `keep = 0`: every effect gets `OnRemove` when the bloon is destroyed.

So `NumPersists` counts layers. 1 (base Glue Gunner, base Ice Tower) stops at the first pop. 2 (Snap
Freeze's Ice) lasts one layer down. −1 (Glue Soak) never counts. 0 (any task without the key)
counts to −1 and never reaches 0 again, so it lasts forever.

Constructor argument at each case of `CApplyStatusEffectTask::Fire` (0x5612d8):

| persists | statuses |
|---|---|
| task `NumPersists` (+0x1b4) | Ice, Glue, Stun, IceShards, Permafrost, Slow, Sabotage, AbsoluteZero, AbsoluteZeroPermafrost, Daze, Vac, BloonChipperSuck, DamageOverTime |
| 1 | BeeTarget, BeeSting, DamageMultiplier |
| 1000 | MultiLayerDamage |
| −1 | GlueOnTrack, Napalm, MoveToPath, Cripple, ViralFrost, Regen, Camo, SignalFlare, Foam, ShredBloon, MoveOnCurve |

What each `Clone` (vf2) gives the child:

| child (+0x28, +0x2c) | classes |
|---|---|
| parent's (+0x28, +0x2c) | Ice/AbsoluteZero, ModifySpeed (Permafrost, Slow, Sabotage), Napalm, Foam, Freeplay, MoveOnCurve, MoveToPath, SignalFlare, Vac, ViralFrost, Weapon (IceShards, GlueOnTrack), MultiLayer, DamageOverTime, DamageMultiplier, Regen, ShredBloon |
| (parent +0x28, parent +0x28): the count starts over | Glue 0x5461b0, Stun 0x551c98, Daze 0x543934 (rebuilt through the constructor) |
| (−1, parent +0x28) | Camo 0x53ffb4, Cripple 0x540a98 |
| (parent +0x2c, parent +0x2c) | BloonChipperSuck 0x53f4bc |
| (1, 1) | BeeSting 0x53dda8, BeeTarget 0x53ea28 |

So a Glue with `NumPersists` of 2 or more never stops (each child starts at the full count), while a Slow
with 2 stops at the second pop. A stung bloon's child is not stung. The bee's Popped observer
checks for this and stings the first child again.

Port: BTD5-bot `Bloon::persist_tick`, `Effect::{persists, count}` (stacked on #186). Not ported: the
`~CBloon` pass (`OnRemove` for every effect of a destroyed bloon).

**Pop children** (`CBloonManager::PopBloon` 0x401858):
1. If the parent has a MultiLayerDamage effect with `Kill` and `−health > (float)RBE`: no children.
2. For each child, when the parent has status 0x800 (byte +0x27d bit 3) and `health < 0`:
   `child.cashMult (+0x2b4) = (float)(u32)parent.cashMult`, then
   `child.TakeDamage(−parent.health, parent.lastDamageType (+0x310), 0)`. A child popped this way
   pays the tower like any pop. `TakeDamage` writes +0x310 only when the damage applies.
3. Then every effect the parent still has after §2a is `Clone`d (slot 2) and applied to the child with `force = 0`, so
   child immunities apply. Regen (0x200) clones also copy `+0x6c` for the first child list entry.
4. Back in `CBloonManager::Update` (0x402278), `PopDeadChildren` (0x4016f4) pops every child that the
   overflow already popped (+0x298): `PopBloon` on it, remove it, collect its children; the collected
   children go through 0x4016f4 too (recursively) and are appended after the survivors. So the overflow
   cascades through several layers in the same tick.
5. Then `RemoveStatus(0x800)` on each remaining child with status bit 0x800: MultiLayerDamage never
   stays on a child.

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
| Glue | `CGlueStatusEffect(Duration, SpeedScale, DamageRate, InitialTimer)` 0x561aa0 (all floats; `InitialTimer` goes in `s3`, no int conversion) |
| GlueOnTrack 0x4 | `CWeaponStatusEffect` (tower weapon slot 2) |
| Napalm | `CNapalmStatusEffect(Duration, DamageRate)` 0x54b98c |
| MoveToPath | only if `PercentageChance >= tower.NextRandom() / 2^31` (`× 4.656613e-10`; 0x4b98c4, tower RNG); `CMoveToPathStatusEffect(0.05, 0.7, 0x23)` (§9) |
| Stun | `CStunStatusEffect(Duration)` 0x551968 |
| CrippleMOAB | first `RemoveStatus(0x40)` (so it **refreshes**), then `CCrippleMOABEffect(Duration × (ZOMG ? 0.35f : 1))` (one `fmul` by the float constant 0.35f) |
| ViralFrost | `CViralFrostStatusEffect(Duration, weapon of tower slot 4, ViralDepth)` 0x553b20 (§8) |
| IceShards 0x100 | `CWeaponStatusEffect` (weapon slot 3) |
| MultiLayerDamage | base effect (arg 1000, `+0x28 = +0x2c = 1000`), `+0x34 = Kill` (task +0x1cc); `OnApply` 0x54aebc sets expired when `health >= 0`, so only an overkilled bloon keeps it |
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
* **Daze** (0x800000): `scale = 0.5`. (Update 0x5439fc.) Its pop children restart at the full duration;
  see [bloonchipper.md](bloonchipper.md#daze-cdazestatuseffect-flag-0x800000-ctor-0x543604).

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
* **DamageOverTime** (0x8000000, ctor 0x542a04 `(DamageRate, RangeFromTower, persists)`:
  `+0x34 = rate`, `+0x38 = acc = 0`, `+0x3c = range`). The task passes its `DamageRate` (+0x1ac)
  unmodified and `RangeFromTower` (+0x1dc), which the factory reads with scale 0.625 (0x3f13e4).
  The task constructor (0x561240) never initializes +0x1dc (a second uninitialized field, like
  `ApplyDelay`); every shipped DamageOverTime task sets it. Update (0x542ad8):

  ```
  if tower (+0x20) and range >= 0:
      dx = tower.x − bloon.x; dy = tower.y − bloon.y          // vf +0x108 positions
      if fmadd(dx, dx, dy·dy) > range·range: expired = 1     // the damage below still runs
  if rate >= 0:
      acc = dt + acc
      if !(acc < rate): acc −= rate; TakeDamage(bloon, 1.0, type 0, 0)
                        if bloon popped (+0x298) and tower: tower.AddPops(1, bloon) (vf 0x198)
  ```

  There is no timer; OnApply, OnRemove and vf7 are empty. `Clone` (0x542a48) copies rate, range,
  persists/count (+0x28) and the tower, and **keeps** `acc`. The only shipped user is the Monkey
  Sub's Bloontonium Reactor (`MonkeySubRadioactive.weapon`, slot 6: AreaOfEffect range 125 every
  0.05 s, `DamageRate` 0.5, `NumPersists` −1, `RangeFromTower` 125 → 78.125). It is active only in
  Submerge mode (`DisabledOnTargetModes` all others), and its filter skips bloons that already
  have the status. Port: BTD5-bot `Kind::Dot` (before that the status did nothing in the sim).

## 7. Cripple MOAB (0x40)

`CCrippleMOABEffect(duration)` (0x540a40). `OnApply` (0x540b14): `stopsMovement = 1`; BFB (0x4000):
`remaining = min(remaining, 2.0)`; ZOMG (0x8000): `remaining = min(remaining, 0.5)` (after the ×0.35
in the task). `Update` (0x540e58): if `duration >= 0`: `remaining -= dt; if remaining <= 0: expired`.
`ModifySpeed` (0x540e1c): 0 on a boss (`bloon+0x2ac`), else unchanged (the bloon is held by
`stopsMovement`).

## 8. Weapon-carrying effects and Viral Frost

### `CWeaponStatusEffect` (ctor 0x55493c)
`(this, flag, fireMode, weapon, persistsArg, applyDelay)`. It stores flag +0x34, weapon +0x38,
fireMode +0x40, applyDelay +0x44 and a popped-at-apply byte +0x48. The constructor already points
the weapon at the owner bloon (`weapon+0xc0` and the flag `+0xd4`). `Fire` (slot 10, 0x554c98)
retargets the weapon at the owner bloon and calls the weapon's fire (vtable +0x68).
`fireMode` bits:

| bit | when it fires |
|---|---|
| 0x1 | on apply (0x554a68), if `applyDelay` is 0 and the bloon isn't popped (with a non-zero delay it only decrements `applyDelay`) |
| 0x2 | on remove (0x554bf0), if the bloon popped after the apply |
| 0x4 | on remove, always |
| 0x8 | every `Update` (0x554bb0), after the weapon's own update (weapon vtable +0x50) |
| 0x20 | on remove, if popped after the apply and (`+0x2c == 0`, or `+0x2c == -1` and the bloon type is 2) |
| 0x40 | expire right after the apply when `+0x2c == 1` |

GlueOnTrack (weapon slot 2) and IceShards (slot 3) are plain `CWeaponStatusEffect`s.

**The weapon.** `weapon` is the firing tower's slot weapon itself (0x4befc4), shared by every
effect and clone, not a copy. `Fire` sets the weapon's target (+0xc0) to the owner bloon and
ForceTargetWeaponOrigin (+0xd4) to 1, then calls `CWeapon::Fire` (0x53228c). With a target and
+0xd4 set, `CWeapon::Fire` fires from the target's position, in the direction target − tower.
So the shards come out of the frozen bloon. The tower's own `CWeapon::Update` of an inactive
slot does nothing (TryEngage needs +0x40), so a disabled slot fires only through the effect.

**Which effects, with what arguments.** From `CApplyStatusEffectTask` (ctor 0x561240):

| status | slot | fireMode | applyDelay | persists |
|---|---|---|---|---|
| IceShards (0x100) | 3 | task `FireMode` (+0x1d0) | task `ApplyDelay` (+0x1d4) | task `NumPersists` |
| GlueOnTrack (0x4) | 2 | 0x20 (FireOnLastPop) | 0 | −1 |

The task's `FireMode` defaults to 2 (FireOnPop). `ApplyDelay` (+0x1d4) is **never initialized**
by the task constructor: it is whatever the allocator left, unless the JSON sets it. Every shipped
IceShards task sets it (Ice Tower: `[FireOnApply, RemoveOnLastApply]`, `NumPersists` 2,
`ApplyDelay` 1; Snap Freeze adjusts it by −1). Simulators should treat a missing key as 0.

**Clone (vf2, 0x554ae0).** Copies flag, fireMode, weapon, applyDelay, persists and count
(+0x28/+0x2c), the +0x14 pair and the owner. The popped-at-apply byte is reset to 0. The clone
points the shared weapon's target at its own (base-default) owner field before copying the owner,
which `Fire` overwrites anyway.

**What this means for Ice Shards (delay 1, persists 2, mode 0x41).**
1. The freezing hit applies it: delay 1 → 0, no fire. Count 2.
2. The frozen bloon pops a layer with children: `NumPersists` counts it to 1 (§2a). The children
   get clones (delay 0, count 1). Each child's `OnApply` fires the shards from that child, and
   RemoveOnLastApply expires the clone at once (count 1).
3. A layer that pops with no children never fires (OnRemove has no FireOnPop bit set).

With Snap Freeze (delay 0) the hit itself fires as well. When the Ice runs out
(`CIceStatusEffect::Update` 0x546fb8) and status bit 0x100 is set, the Ice marks the IceShards
effect expired, so an unpopped bloon that thaws loses its shards.

**GlueOnTrack (mode 0x20, persists −1).** The count stays −1, so the clones ride every layer.
FireOnLastPop fires on remove only when the bloon popped after the apply and it is a Red (type
flag 2, `GetTypeFlag` 0x448c34). The remove comes from the bloon's destructor: `~CBloon`
(0x448850) calls 0x4488fc with `keep` 0, which counts every effect once more and then gives
**every** effect `OnRemove` before deleting it (§2a). So the glue puddle drops where the last Red
layer pops. The Glue Gunner's `GlueOnTrack` slot ships disabled; a specialty building enables it.

Port: BTD5-bot `status.rs` (`Kind::Weapon`, `Bloon::destroy_effects`) and `Sim::run_bloon_fires`.
Assumed there: the destructor pass runs right after the bloon's own pop or escape, before its
popped children cascade (only the order of queued fires depends on it). Fires queued by effects
are run after each phase, as pop credits are.

### Viral Frost (0x80) — `CViralFrostStatusEffect`
Constructor 0x553b20: `CWeaponStatusEffect(flag 0x80, fireMode 8, weapon = tower slot 4,
persists −1, delay 0)`, then `duration = remaining = Duration`, `depth (+0x4c) = ViralDepth`.
Clone 0x553ba0 copies the duration, depth and source tower.

`Update` (0x553c28):
```
remaining -= dt                       // nothing ever tests this for expiry
if depth == 0: expired = 1; return
if !expired: CWeaponStatusEffect::Update  →  weapon.Update(); Spread()   // fireMode 8
```
`Spread` (slot 10, 0x553c5c):
```
list = FindAllInRange(owner.pos, 10.0, bloonManager)   // 0x400bf4; + HitAddon, manager filter +0x30
for b in list while depth != 0:
    imm = b.statusImmunity (+0x280) & 0x81             // Ice | ViralFrost
    behind = b.distance (+0x320) < owner.distance
    if imm == 0x81 and behind:  depth = 0              // a fully immune bloon behind stops the chain
    elif imm == 0 and behind:
        for each StatusEffect task (type 3) of the slot-4 weapon:
            Status 1 (Ice):        task.Duration = remaining
            Status 0x80 (Viral):   task.Duration = remaining; task.ViralDepth = depth − 1
        weapon.target = b; weapon.Fire()               // applies Ice + ViralFrost to b
        then on b's new effects: Ice.remaining = remaining;
                                 Viral.remaining = remaining; Viral.depth = depth − 1
        depth = 0                                      // each carrier spreads at most once
    // a bloon immune to only one of the two is skipped
```
Consequences:

* Only bloons **behind** the carrier (less far along the path) within 10 units catch it.
* The new freeze inherits the carrier's **remaining** time, not a fresh Duration. The longer a
  carrier waits before it finds a target, the shorter the frost it passes on. A carrier that waited
  past its own remaining time passes on a remaining ≤ 0, and that ice expires on its first update.
* The effect does not end with time. It stays on the bloon and tries to spread every tick until it
  spreads once (`depth = 0` → expired on the next update), until a fully immune bloon is found
  behind it, or until the Ice ends (Ice `OnRemove` expires it, §5).
* The chain length is `ViralDepth`: each hop passes `depth − 1`, and a depth-0 effect expires at
  once.

Details checked for the port:
* The effect gets the task's **raw** `Duration` (+0x1a8) and `ViralDepth` (+0x1c0) at 0x561780, not the
  stack's `StatusDuration` that Ice uses.
* The slot-4 weapon is not cloned (`CWeaponSlot::GetWeapon` 0x4befc4 returns the slot's own weapon), so
  every ViralFrost from one tower shares it, and Spread's writes to its task `Duration`/`ViralDepth`
  stay on the tower's weapon. The constructor points that weapon's target at the newest owner.
* `CWeaponStatusEffect::Update` calls the weapon's `Update` (vf10, 0x531474). The slot is inactive
  (`ActiveWeaponSlots` false), so the weapon stays idle and never fires by itself.
* Spread runs inside `CBloon::Update`, before `RebuildGrid` (end of `CBloonManager::Update`), so its
  `FindAllInRange` walks last tick's grid.
* Clone (0x553ba0) puts the duration (+0x14), not the remaining time, into both timers of a pop child's copy.

Port: BTD5-bot #111 (`status.rs` `Kind::Viral`, `Sim::viral_spread`), with weapon-level tasks at the target in #110.

## 9. Blow-back — MoveToPath (0x10), `CMoveToPathStatusEffect`

Used by the Ninja Monkey's Distraction upgrade, Whirlwind/Downdraft, Wizard Lord and Radderdactyl
whirlwinds, Ninja Kiwi push-back, the banana-skin cannon and the temple winds. The task applies it only if
`(float)(u32)tower.NextRandom() × 4.656613e-10 <= PercentageChance` (0x561610: `ucvtf`, `fmul` by 0x30000000, skipped on `b.hi`; the tower is the task's +0xd0) (§3). The constructor is
0x54a174 `(minScale 0.05 → +0x58, maxScale 0.7 → +0x5c, removeMask 0x23 → +0x54)`, with
`stopsMovement = 1`. Path movement stops while the effect lasts.

`OnApply` (0x54a1f4), when it is not already set up (+0x4c):
```
start (+0x34) = bloon.pos
t     = (float)(u32)tower.NextRandom() * 4.656613e-10          // second draw from the tower RNG, 0x4b98c4
scale = fmadd(maxScale − minScale, t, minScale)                // Lerp 0x821f4c → [0.05, 0.7)
bloon.distance (+0x320) = scale * bloon.distance               // set at once: targeting sees the new distance
target (+0x3c) = CPath::SampleAtDistance(path, new distance)   // 0x5578e0
dir (+0x44) = target − start;  len = sqrtf(fmadd(dx, dx, dy*dy));  if len != 0: dir /= len (vector fdiv)
RemoveStatus(bloon, 0x23)                                      // 0x448e6c: Ice, Glue and Stun end
```
Then, every time it is applied: it saves `bloon+0x28c` (draw layer) in +0x50, sets the layer to 2, and
sets the position to `start`.

`Update` (0x54a3d0) flies in a straight line, off the path:
```
v = BaseSpeed(def+0x48) * (SpeedMultiplier(def+0x4c) + RoundSpeedBonus)   // 0x448c64; without the MoveAlongPath ramp, path SpeedMult or status speed changes
pos = pos + (dir * v) * dt            // vector fmul, fmul, fadd (not fused)
SetPosition(pos)
if fmadd(target.x − pos.x, dir.x, (target.y − pos.y) * dir.y) <= 0:  // passed the target
    SetPosition(target); expired = 1
```
The base constructor gets duration −1, so only `Update` ends the effect. `OnRemove` (0x54a464) puts the draw layer back (only if the bloon wasn't popped) and clears
`bloon+0x296/+0x297`.

`Clone` (0x54a330, for pop children) copies start, target, direction and the "set up" flag, so the
children keep flying to the same point without a new random draw. The clone sets minScale to 0 and
maxScale to 1.0, but those values are never used again. Each MoveToPath application costs **two**
tower RNG draws (chance and scale). ApplyStatus doesn't refresh (§2), so a bloon that is already
being blown back can't be hit again until the effect ends.

## 10. Camo/regrow removal and damage multiplier

**Foam** (`CFoamStatusEffect`, 0x5444b0; Engineer Cleansing Foam puddles) and **SignalFlare**
(`CSignalFlareStatusEffect`, 0x5503c0) both report flag **0x8000** (`GetStatusFlag`). Foam's own
category flag 0x100000 is never the map key. `ApplyStatus` keys on `GetStatusFlag`
(0x448cc4), so:

* Foam `OnApply` (0x5444f0): `RemoveStatus(0x400)` (Camo), then `RemoveStatus(0x200)` (Regen).
* SignalFlare `OnApply` (0x550400): `RemoveStatus(0x400)` (Camo) only.
* Neither one has an `Update` or `OnRemove`, and neither expires. The effect stays on the bloon
  for life and is cloned to pop children. Children get it through `ApplyStatus` (force 0) after the
  parent's other effects in ascending-flag order. Camo 0x400 and Regen 0x200 come before 0x8000, but
  the parent no longer has those effects.
* The two share one key, so a bloon that has been foamed can never get a Signal Flare effect, and
  the reverse. A Signal Flare therefore blocks a later foam from removing regrow.
* Status immunity to 0x8000 (`+0x280`) blocks both.

**DamageMultiplier** 0x10000000 (`CDamageMultiplierStatusEffect` 0x5418c4, `BossWeaken`):
`OnApply` (0x541a0c) sets `bloon.damageMultiplier (+0x2a0) = 2.0`, which doubles every
`TakeDamage` (damage.md). `Update` (0x541b7c): when `duration >= 0`, `remaining -= dt`. When
`remaining <= 0`, the multiplier goes back to 1.0, and the effect expires once its particle list
(+0x50) is empty. `OnRemove` (0x541ee0) also sets 1.0. A negative duration means it never ends.

## 11. `BloonSpawnedEvent` task (Sabotage Supply Lines)

`CBloonSpawnedEventWeaponTask`, task type 10 (ctor 0x565f0c, size 0x1d8, Clone 0x566034, factory
case 0x3efdcc). JSON: `Duration` (+0x1b4, float). Shipped user: `NinjaMonkey/SabotageSupplyLines`
(Duration 15, subtask StatusEffect Sabotage, `Duration` −1, `SpeedScale` 0.5).

```
Fire (vf51 0x5660e8):
    if +0x1b0: return; +0x1b0 = 1
    subscribe CBloonSpawnedEvent; subtasks (0x3eebdc) -> +0x1c0 list
OnBloonSpawned (0x566258, observer at +0x1a0) and vf58 (0x566170):
    if !dead(+0xd8) and +0x1b0:
        b = event bloon (kept at +0x1b8 during the call)
        if b and !b.popped(+0x298):
            for each kept subtask: c = Clone (vf 0x180); setup (vf 0x1c8); taskManager.Add(c)
                                   c.Fire(b.pos (vf 0x108), dir 0, target b)   // vf 0x198
        +0x1b8 = 0
Update (vf3 0x566340): if +0x1b0: Duration -= dt; if <= 0: Terminate     // every tick, rounds or not
```
`CBloonSpawnedEvent` is dispatched only by `CBloonManager::vf2` (0x4013ac, wave spawns, after `Add`,
the start position and `MoveAlongPath(0)`) and 0x40154c (the reverse-path spawn). Pop children and
regrows don't dispatch it, so they don't get the status from this task (they inherit it from the
parent through the status copy). Dispatch calls the subscribers at once.

Port: BTD5-bot #106 (`LiveSpawnWatch`, `Sim::bloon_spawned`).

ShredBloon, BloonChipperSuck and MoveOnCurve: see [bloonchipper.md](bloonchipper.md).

## Not traced yet

`Amount` use, and the weapon filter that `FindAllInRange` uses for the spread (bloon manager +0x30).

## Bee statuses

* **BeeTarget** (0x10000, `CBeeTarget` 0x53e9e0): a marker with no update that never expires. The Bee
  Keeper's weapon fires it at its target, and its `TargetingFilter` excludes BeeTarget and BeeSting, so
  each bee picks a fresh bloon.
* **BeeSting** (0x20000, `CBeeSting(Duration, DamageRate)` 0x53dc88): uses the task's raw `Duration`. Update
  (0x53de70): `remaining -= dt`, expired unless `> 0`; if `rate >= 0`: `acc += dt`, and at `acc >= rate`
  **`acc = 0`** (not `-= rate`) and `TakeDamage(1.0, type 0, no force)`, credited to the source tower.
  Clone (0x53dda8): duration (+0x14) into both timers, same rate, acc 0.

Port: BTD5-bot #112.
