# Towers, weapon timing, stat modifiers, RNG and freeplay rounds

Build: Android 4.8 `libnative.so` (Build ID b77ff25b0b85415b). Addresses are **image offsets**
(Ghidra address − 0x100000). Source: the full Ghidra dump plus the 4.8 game data.

## 0. Units: the factories rescale distances and speeds

The JSON reader computes `value = json[key] × scale + adjustment[key] × adjustScale`. While
reading certain keys the factories set `scale` (and `adjustScale`) to a constant, then reset it to 1:

| scaled × 0.625 | scaled × 9/14 (0.642857) | not scaled |
|---|---|---|
| weapon `TargetRange` (factory and upgrades); task `Range`, `RangeFromTower`, `CutOffDistance`; movement `Speed`, `ReturnSpeed`, `TargetSpeed`, `TargetRange`, `CutOffDistance`; bloon `HitAddon` | bloon `BaseSpeed` | projectile and bloon `Radius`, tower `PlacementRadius`/`W`/`H`, times, damage, pierce, counts |

So a Dart Monkey's JSON range of 100 is 62.5 world units in game. Collision radii keep their JSON size.
Relative comparisons between two ranges still hold, but anything that mixes a range with a radius,
a placement size or a path coordinate has to apply the scale.
(Sources: `CWeaponFactory::vf5` 0x3ec284, `ApplyUpgrade` 0x3f8960, `CWeaponFactory::CreateTask` 0x3ef814,
`CWeaponFactory::CreateMovement` 0x3f7328, whose 8 scaled windows were checked in the disassembly
because Ghidra didn't resolve its jump table, and `CBloonFactory::CreateInfoFromJSON` 0x3b7f70.)

## 1. The simulation clock: fixed 60 Hz

`CGameScreen::vf17` (0x5ce0a8) runs a fixed-timestep accumulator:

```
acc = min(acc + speed * frame_dt, 6 * step)      // step = 1/60 s (+0x7d0), speed at +0x7d8
while acc >= step: ProcessGame(); acc -= step
if acc < 0.001: acc = 0
```

* `step` is set to `0x3c888889` = 1/60 s when the game screen is created.
* Fast-forward sets `speed = 4.0`: four 60 Hz ticks per rendered frame. It is **not** a bigger dt.
* At most 6 ticks run per frame. If a frame takes longer, game time slows down instead of skipping.

So every timing rule below is quantised to 1/60 s ticks, and a run is deterministic regardless
of frame rate or fast-forward.

## 2. Tower update → per-weapon update

`CBaseTower::vf3` = `Update(dt)` (0x4b7da0):

* Walks the weapon slots (vector at tower+0x1e0) and calls `CBaseTower::UpdateWeapon` (0x4b838c).
* Round-robin slot mode at +0x22d (`FiresWeaponsInSequence`, see "Weapons in sequence" below).
* Normal mode (+0x22d clear, 0x4b8024): for each slot k in order, `w = slot.weapon` (0x4befc4,
  slot +0x08; an empty slot is skipped), `w+0x40 = IsWeaponActive(stack, slot.active(+0x10), k)`
  (0x4bd4ec), then `UpdateWeapon(w)`. Every slot updates each tick, so e.g. the Engineer's
  slot 0 (`SpawnTurret`, TargetRange 1) and slot 1 (`NailGun`) run side by side. A true
  return increments tower +0x2d4.
* Temporary towers: their lifetime accumulates in +0x180 against the limit at +0x17c, and the expired flag is +0x184.

### Weapons in sequence (`FiresWeaponsInSequence`)

Tower fields, read by `CTowerFactory::CreateFromJSON` (0x3d4a9c) and copied into the tower:
`FiresWeaponsInSequence` (+0x22d, bool), `FiringSequence` (+0x248, a vector of int vectors; each
inner list is read by 0x3d8398) and one position per list (+0x260, u32, pushed as 0 for each
list). `TowerUpgrade` (0x3e08c0) stores `FiresWeaponsInSequence` only when a `Replace` object
exists; a `FiringSequence` there replaces the lists and resets every position to 0.

With +0x22d set, `Update` (0x4b7da0) runs this instead of the normal loop:

```
for s in 0 .. len(FiringSequence):
    k = FiringSequence[s][pos[s]]
    if k < len(slots) and (w = slot[k].weapon) != null:          // 0x4befc4
        active = IsWeaponActive(stack, slot[k].active, k)        // 0x4bd4ec
        w+0x40 = active
        if UpdateWeapon(w):                                      // fired (CWeapon vf 0x50)
            pos[s] = (pos[s] + 1) % len(FiringSequence[s]); tower+0x2d4 += 1
        elif !active or (w.TotalAmmo(+0xf4) > 0 and w.Remaining(+0xf8) == 0):
            pos[s] = (pos[s] + 1) % len(FiringSequence[s])       // skip a slot that can't fire
for k in slots, in order:                                        // abilities again
    if slot[k].weapon and weapon.ManuallyFired(+0xef):
        weapon+0x40 = IsWeaponActive(stack, slot[k].active, k); UpdateWeapon(weapon)
```

A weapon that is not at its turn is not updated at all, so its wind-up and cooldown wait. An
ability that is also in a sequence updates twice in a tick.

| Tower | Set by | `FiringSequence` |
|---|---|---|
| Ninja Monkey | Flash Bomb (0/3) | `[[0, 0, 0, 1]]` (tower file): three shurikens, then a bomb |
| Monkey Sub | Twin Guns | `[[0, 1]]` (tower file): the two guns alternate |
| Monkey Ace | Spectre (aircraft upgrade) | `[[4], [2, 3]]`: slot 4 on its own (skipped while empty); `SpectreDart` (2) and `SpectreBomb` (3) alternate |
| Bloonberry Bush / Pro | tower file | `[[0]]` / `[[1]]` |
| Tribal Turtle | tower file | `[[0, 1]]` |

So a Flash Bomb Ninja fires its bomb a quarter as often as a side-by-side model would, and
its shurikens wait for the bomb's cooldown. Ported in BTD5-bot `Sim::update_tower_weapons`.

After either loop, the facing average (0x4b8178..0x4b82c0). Each loop sets a flag when a weapon it
updates has `TargetsIndependently` (+0x118); the ability pass of the sequence path does not. With the
flag and the tower's `RotatesToTarget` (+0x219):

```
sum = (0, 0); n = 0
for k, slot in slots:
    w = slot.weapon                                              // 0x4befc4
    if IsWeaponActive(stack, slot.active, k) and w and !w.ManuallyFired(+0xef)
            and w.RotatesToTarget(+0xed) and w.TargetsIndependently(+0x118)
            and w.ShowRange(+0x17e) and w.target(+0xc0):
        v = w.aim(+0xc8); l = fsqrt(fmadd(v.x, v.x, v.y·v.y))    // 0x821d80
        if l != 0: v = v / l
        sum += v; n += 1
if n:
    a = (float)atan2((double)(sum.y / n), (double)(sum.x / n))   // 0x821e80
    if a < 0: a += 6.2831855
    tower.SetAngle(a · 180 / 3.1415927 + 90)                     // vf 0xc8
```

The weapon's `RotatesToTarget` (+0xed) defaults to true: the ctor (0x530b38) stores the halfword
0x101 at +0xed, so `RequiresTargetToFire` (+0xee) defaults to true too. Robo Monkey and
Technological Terror face between their two arms' targets. Ported in BTD5-bot `Sim::average_facing`.

When `SlotsToFireEveryNShots` (+0x2b8) is
not empty and the counter +0x2d4 reached `NumberOfShotsToFire` (+0x2d0), the listed slots whose
weapon is idle (state 2) get vf 0x68 and 0x530fc0 (no active check, target unchanged), and the
counter resets. It runs after the +0x185 expiry and the duration check (0x4b82d4), which only
store the dead flag +0x184; this block never reads it, so a simulator may run it in either order.
That loop reads its
slot indices from the wrong list ([known-bugs.md](../known-bugs.md) #48).

### Leak trigger — `SlotsToFireOnBloonEscape` (tower +0x2a0)

The tower's placement fire (0x4b74f4) subscribes the tower's observer (+0xc8) to
`CBloonEscapedEvent` when `SlotsToFireOnBloonEscape` is not empty and the tower type is not
0x0800000000000000. The handler (0x4b9594; the observer thunk 0x4b96d4 is an inlined copy, and
0x4b9634 is the same loop taking the bloon directly):

```
b = event+0x8                                    // the leaking bloon
for s in SlotsToFireOnBloonEscape:
    w = slots[s].weapon                          // 0x4befc4; no bounds check on s
    if w and w.active(+0x40):
        w.target(+0xc0) = b                      // even when not idle
        if w.state(+0x58) == 2:                  // idle
            w.Fire()  (vf 0x68); CWeapon::RestartCooldown(w)   // 0x530fc0
```

Angry Squirrel (and Pro) list slot 1, the `ManuallyFired` angry ability (a self `TowerModifier`),
so a leak sets the squirrel off whenever the ability is ready.

The shot counter +0x2d4 goes up by one each time `UpdateWeapon` returns true in the normal loop
(0x4b80b4) or the sequence loop (0x4b7f28); the sequence path's ability pass doesn't count. Ported in
BTD5-bot (`Sim::escape_fire`, `Sim::every_n_shots`, `Tower::shots_fired`).

### `FireWeaponAndDestroy` (tower +0x185)

The tower loader reads `FireWeaponAndDestroy` into +0x185 (bool reader 0x376298, call at 0x3d6600).
`UpdateWeapon` (below) calls the weapon's `Fire` (vf 0x68, 0x53228c) first when it is set, with the
target the weapon kept from its last search (+0xc0, null on the first update), and then runs the normal
update. `Update` sets the tower expired (+0x184 = 1) right after the weapon loops and the facing
average (0x4b82c4), so the manager removes it on its next turn. The tasks it fired live on. Shipped:
Road Spikes, Exploding Pineapple, Super Monkey Storm (and Pro). Ported in BTD5-bot
(`TowerDef::fire_and_destroy`).

`UpdateWeapon` (0x4b838c), for slot weapon `w`:

```
if !tower.placed(+0x114): return false
if tower+0x185: w.Fire()  (vf 0x68)                      // FireWeaponAndDestroy, see below
filter = copy of w's filter (w+0x190 → +0x10), as a CBloonTargetingFilter
seesCamo = w.CanSelfTargetCamo set (+0xe0) ? w.CanSelfTargetCamo (+0xe1)
                                           : CanTargetCamo(tower stack, tower+0x218)   // 0x4bd13c
if !seesCamo: filter.AddRule(kind 1, property 2 (status +0x27c), mask 0x400)          // 0x4393e8: no Camo-status bloons
bloonManager.filter (+0x30) = &filter
at = tower.pos
if w.TargetsIndependently (+0x118):
    m = launch point (0x532194: LaunchOffset rotated by the tower angle)
    at = (m − at) * 0.1 + at              // vector fsub, fmul, fadd (not fused): 10% toward the muzzle
range = TargetRange(w stack +0x28, w+0x170)
target = FindTarget(tower, w, at, range)                    // 0x4b881c
if !target and w.CanSpotFromOtherTowers (+0x17f) and the bloon list isn't empty:
    others = copy of the tower list, sorted by distance to this tower (0x4b9a34)
    for o in others:
        if o and o != tower and o.placed and !o.expired(+0x184) and o+0x138:
            if o.type == 0x40000: o = o's first sub-tower (+0x118)[0]
            if !seesCamo and CanTargetCamo(o): filter.RemoveRule(camo rule) (0x4392f8); borrowed = true
            target = FindTarget(tower, w, o.pos, o.MaxWeaponRange)   // 0x4b8b58
            if target: tower.spotter(+0x140) = o; break
            if borrowed: filter.AddRule(camo rule) again
bloonManager.filter = its default (+0x38)
w.target (+0xc0) = target
if borrowed:                         // camo seen through a spotter
    tower+0x218 (CanTargetCamo) = 1; r = w.Update(dt) (vf 0x50); tower+0x218 = 0
else: r = w.Update(dt)
tower.spotter = null
```

* **Camo** is a status (0x400, bloon-types.md). A tower that can't see camo skips any bloon whose
  status flags (+0x27c) contain 0x400. `CanSelfTargetCamo` on the weapon (Cleansing Foam) overrides
  the tower's value both ways.
* **Spotting** (`CanSpotFromOtherTowers`, the Monkey Sub's Advanced Intel) only runs when the
  tower's own search found nothing. It tries other towers nearest-first and stops at the first one
  that finds a target. It searches with that tower's position, that tower's largest weapon range
  and this weapon's targeting mode. The spotter's camo detection is lent for that search and for the
  weapon update. Note that during that update `tower+0x218` is set to 1 and then back to **0**,
  not to its old value.
* Spotting details (traced for the BTD5-bot port, `Sim::spot_target`):
  * `others` is a copy of the tower manager's list (systems+0xf0, ground towers only; aircraft
    have their own manager), `std::sort`ed (0x4b9a34, libc++ introsort, not stable) by distance²
    to this tower: `fmadd(dx, dx, dy·dy)` with `d = other.pos − this.pos`.
  * `o+0x138` is `CanSpotForTowers` (tower factory, bool; the ctor 0x4b67e8 stores 1 through the
    32-bit write of 0x1010001 at +0x135). Only `BananaFarm.tower` sets it false.
  * Type 0x40000 is `HeliPilot`: the pad is swapped for its first aircraft (+0x118 list, read
    unchecked).
  * `borrowed` is never cleared inside the loop: once any spotter that sees camo was tried, the
    final weapon update runs with `tower+0x218 = 1` even if no spotter found a target.
  * Weapon `CanSpotFromOtherTowers` (+0x17f) is also read by `ApplyUpgrade` (0x3f8960): Advanced
    Intel sets it on slots 0–2.

`CBaseTower::MaxWeaponRange` (0x4b8b58):

```
if tower.UseDefaultRangeCircle (+0x168, default false):
    return stack.TargetRange(DefaultRangeSize (+0x16c, float, ctor default 35.0))   // vf5 = +0x28
m = 0
for k, slot in slots:
    if IsWeaponActive(stack, slot.active, k) and (w = slot.weapon):
        r = stack.TargetRange(w.range (+0x170))
        if m < r and !w.ManuallyFired (+0xef) and w.ShowRange (+0x17e, ctor default 1): m = r
return m
```

`UseDefaultRangeCircle` is set by Sniper, Mortar, Dartling, Heli Pilot, Monkey Ace and the
Bloonsday Devices (`DefaultRangeSize` 50 on the Devices, else 35). So such a tower spots in a
fixed circle, not its weapon range. `ShowRange` is false only on the Sub's Ballistic Missile and
First Strike weapons.

## 3. The weapon fire cycle (`CWeapon::Update`, 0x531474)

State at weapon+0x58, timer at weapon+0x60:

| state | meaning  | each tick |
|-------|----------|-----------|
| 2 | idle     | if it may engage: `CWeapon::TryEngage` (vf14, 0x5318fc) sets state 0, timer 0 and turns toward the target |
| 0 | wind-up  | `timer += dt`; turn toward target; when `timer >= FireDelay` → `Fire()` (0x53228c), timer 0, state 1 |
| 1 | cooldown | `timer += dt`; when `Cooldown - timer <= 0` → re-engage straight to state 0, else `EnterIdle` (0x531730, state 2) |

Firing happens only in state 0, and the cooldown → state 0 transition uses up its own tick. So
**no weapon can fire more often than once every 2 ticks (30 shots/s)**. The firing period in
ticks is:

```
period = ceil(FireDelay * 60) [min 1]  +  ceil(Cooldown * 60) [min 1]      (with FireDelay = 0: 1 + ceil(Cooldown*60))
```

Worked examples:

* **Ray of Doom** (Cooldown 1/30 s) fires every 3 ticks.
* **Overclock** (×0.5 cooldown) makes Ray of Doom fire every 2 ticks.
* **Jungle Drums** (×0.85) does nothing for it: the cooldown still rounds up to 2 ticks.
* **Laser vs Plasma Vision:** Laser fires 2 projectiles on a 0.058 s cooldown, a 5-tick cycle,
  so 24 projectiles/s. Plasma fires 1 projectile on a 0.0294 s cooldown, a 3-tick cycle,
  so 20 projectiles/s.

Gates checked before the state machine:

* `ManuallyFired` (+0xef) and `StartsOnCooldown` (+0x16c) weapons only tick while the round is
  running (game+0xf8 → +0x34). The gate is inside `CWeapon::Update`, so the tower's
  `UpdateWeapon` (0x4b838c) still runs the target search and stores the result in +0xc0
  (0x4b8724) first. Between rounds such a weapon's target is refreshed (null with no bloons);
  only its timer and state stand still.
* State 1 drops to idle instead of re-engaging if any of these is true:
  * `DisabledOnTargetModes` (+0x180) matches the tower's target mode (+0x1fc)
  * `FiresOnRoundEnd` (+0x140) is set
  * the weapon is manual
  * the slot-active flag (+0x40) is clear. The tower sets it every tick from `CModifierStack::vf27`, the `EnabledSubtasks`/`ActiveWeapon` result
  * `TryEngage` fails

`TryEngage` (0x5318fc): fails when there is no live target (none, or popped) and
`RequiresTargetToFire` (+0xee) is set, unless `CanFireWithNoTargetsAndRoundInProgress` (+0x119) and
the round is running. Then it needs ammo: `TotalAmmo` (+0xf4) < 0 means unlimited, else
`RemainingAmmo` (+0xf8) != 0. On success: state 0, timer 0, and the tower turns to the target.
Both failures go to 0x531960: when `RemainingAmmo == 0` and `DisableSlotWhenOutOfAmmo` (+0x17c,
bool) is set, the weapon's slot (found by 0x4b7c90) gets its active flag (+0x10) cleared. Rocket
Storm's rockets use it (bot #99).
`EnterIdle` (0x531730): timer 0, state 2.

Facing (both in wind-up and `TryEngage`, when the tower `RotatesToTarget` (+0x219), the weapon is not
`TargetsIndependently` (+0x118) and the mode isn't 0x40): `a = (float)atan2(dy, dx)` (double,
0x821e80); `if a < 0: a += 6.2831855`; `angle = a * 180 / 3.1415927 + 90` (float), set via vf 0xc8.

Manual (ability) weapons use the AbilityCooldown modifier (vtable +0x48) instead of Cooldown (+0x38).

### Abilities (`ManuallyFired`, +0xef)

* `CWeapon::Update` (0x531474) returns at once for a manual weapon (or a `StartsOnCooldown` one, +0x16c)
  while no round is running (`[systems+0xf8]+0x34`). Cooldown uses `AbilityCooldown` (stack vtable
  +0x48). At the end of cooldown, and in idle, a manual weapon never calls `TryEngage`: it waits.
* **Which weapons the ability bar offers.** `CBaseTower::RefreshWeapons` (0x4b7448) announces every manual
  weapon that sits in a slot, active or not (0x531308 checks only `ManuallyFired`), and `CManualWeaponManager`
  keeps the local player's in one set per weapon type (+0x5c). The bar (0x70fb10 phone, 0x715e34 wide phone)
  then makes a button for a type only if `IsWeaponActive(stack, slot.active, k)` (`CModifierStack::vf27`) is
  true for the **first** weapon of its set; sets are ordered by address. The tower's own ability icons
  (0x7328c4) and the double-press shortcut on a tower (0x5af2ac) test every weapon by itself. So an ability whose
  slot is not active, such as Shadow Double without Ninja Academy IV, can't be used.
* **Pressing a bar button** (0x4bffc8) takes the first weapon of the set with state 2 (idle), calls
  `TryEngage(0)` (vf 0x70, result ignored) and tells the partner. It does not test the slot again, and neither
  does the wind-up in `Update`. So with one tower that has the ability and one that has the same weapon in an
  inactive slot, the button can fire the inactive one, or be missing, depending on which weapon's address is
  lower. The weapon fires from its next `Update` (wind-up against `FireDelayTime`).
  The wide-phone bar (0x716e04) ignores the press unless a round is running and the button's idle count is not 0.
  `TryEngage` uses the target the weapon already has: with none, a weapon that needs one stays idle.
* `CWeapon::ActivateAbility` (0x5f0d24), reached through `CBossAbilitiesContainer::OnButton` (0x4c93f8) and
  0x725c60, is only for the four **boss battle** weapons (chill, bane, blast, weaken; +0x220..+0x238). It
  returns 0 unless state == 2, the weapon has a target (+0xc0) or `RequiresTargetToFire` (+0xee) is off, and the
  round is running. (Until 2026-12-31 this page took it for the ordinary ability bar.)
* `CWeapon::Clone` (0x532b90) copies state and timer from the template, then a `StartsOnCooldown` weapon is
  put into cooldown (state 1, timer 0). The constructor leaves state 2. So an ability bought with an upgrade
  starts its first cooldown, which only runs during rounds.
* `CBaseTower::Update` (0x4b7da0) updates the ability weapons of its +0x1e0 list in a second loop after
  the regular slots.

Port: BTD5-bot `Weapon::activate`, `Sim::activate_ability` (bot #77).

### Weapon JSON → field map (`CWeaponFactory::vf5`, 0x3ec284)

`CWeaponFactory::CWeaponFactory` (0x387eb0) registers four name tables: 204 weapon `Type` names,
35 task-type names, and two smaller ones (8 and 9 entries). A weapon's identity is the `Type` in
its file, not the file name (see known bug #1).

| key | offset | key | offset |
|-----|--------|-----|--------|
| TargetRange | +0x170 f | FireDelayTime | +0x174 f |
| CooldownTime | +0x178 f | ManuallyFired | +0xef b |
| RequiresTargetToFire | +0xee b | RotatesToTarget | +0xed b |
| ForwardFiring | +0xec b | TaskLimit | +0x80 i |
| AllowFiringOnlyOnRoundStart | +0xf1 b | TotalAmmo | +0xf4 i |
| RemainingAmmo | +0xf8 i | MaxMoney | +0x14c i |
| InterestMultiplier | +0x154 f | MaxShots | +0x11c i |
| DontResetAnimation | +0x10a b | DrawWhenOutOfAmmo | +0x10b b |
| DisableSlotWhenOutOfAmmo | +0x17c b | CanTargetUnderground | +0x17d b |
| ShowRange | +0x17e b | CanSpotForOtherTowers | +0x17f b |
| ForceTargetWeaponOrigin | +0xd4 b | CostToFire | +0x184 i |
| LaunchOffset | +0x10c/+0x110, angle +0x114 | CanSelfTargetCamo | +0xe1 (sets +0xe0) |
| SelfTargetMode | +0xe8 (sets +0xe4) | TargetingArc | +0xd0 = arc × 0.5 |
| FiresOnRoundEnd | +0x140 b | NumberOfRoundsBetweenShots | +0x144 i |
| TargetsIndependently | +0x118 b | CanFireWithNoTargetsAndRoundInProgress | +0x119 b |
| StartsOnCooldown | +0x16c b | DisabledOnTargetModes | +0x180 mask |

### Aim (+0xc8)

The direction a non-`ForwardFiring` shot leaves in is the weapon's aim vector at +0xc8, not a fresh
`target − tower`:

* The ctor (`CWeapon::CWeapon` 0x530b38) sets it to `(0, −1)`; `Clone` (0x532b90) copies it.
* `TryEngage` (0x5318fc), on the engage branch with a target (+0xc0): `aim = target.pos − tower.pos`
  (two `fsub`s), then the RotatesToTarget turn.
* Each wind-up tick of `CWeapon::Update` (state 0), **before** the fire-delay test: the same
  assignment, only when +0xc0 is not null.
* Nothing else writes it. With no target (the bloon popped or left range during the wind-up, so the
  tower's search stored null in +0xc0) the shot fires along the **last** aim. `CWeapon::Fire`
  passes the null target to the task's vf 0x198, which reads the aim from the weapon.

So a weapon never fires a zero vector unless the target sat exactly on the tower. (BTD5-bot before
this fix used `(0, 0)` for a lost target; those projectiles never moved, never reached their cutoff
and stayed alive forever.)

`CWeapon::Fire` increments a shot counter (+0x120) and decrements `RemainingAmmo` when it is above 0.
`ApplyUpgrade` (0x3f8960) only rewrites `TotalAmmo`. It never touches `RemainingAmmo`
(see the Banana Research Facility entry in [known-bugs.md](../known-bugs.md)).

## 4. Stat modifiers (`CModifierStack`, `CTowerStatModifier`)

Every tower has a `CModifierStack` at tower+0x1a0. It is a vector of priority groups, each an
ordered `std::map` of `CTowerStatModifier`s. Every stat is a pair `[mult, add]`, folded in order:

```
v = base
for group in groups:           # priority order
    for mod in group (by key): # map order
        v = mod.add + mod.mult * v
```

Integer stats (pierce, damage, …) are **truncated to int after every modifier**, not once at the end.

The JSON is parsed in `CTowerStatModifier::FromJSON` (0x3dbe94). It reads the `"Modifier": { "Cooldown": [0.5, 0], … }` blocks
used by villages, specialty buildings, Overclock, the lab, and so on.

| stack vtable | getter | stat (JSON key) | modifier offset |
|---|---|---|---|
| +0x20 | 0x4bc3a4 | Cost | +0x08 |
| +0x28 | 0x4bc454 | TargetRange | +0x10 |
| +0x30 | 0x4bc504 | FireDelay | +0x18 |
| +0x38 | 0x4bc5b4 | Cooldown | +0x20 |
| +0x40 | 0x4bc714 | ProjectileLifetime | +0x38 |
| +0x48 | 0x4bc664 | AbilityCooldown | +0x30 |
| +0x50 | | StatusDuration | +0x48 |
| +0x58 | | StatusSpeedScale | +0x50 |
| +0x60 | | WeaponTargetingArc | +0x80 |
| +0x68 | | AircraftSpeed | +0x88 |
| +0x70 | | ProjectileSpeed | +0x90 |
| +0x78 | | CashPerPop | +0x28 |
| +0x80 | 0x4bcc94 | PoppingPower (int) | +0x58 |
| +0x88 | 0x4bcd50 | pierce with DoublePierceChance (int) | +0x60 |
| +0x90 | | Damage (int) | +0x68 |
| +0x98 | | MotionCurveLoops (int) | +0x70 |
| +0xa0 | | FireCount (int) | +0x78 |
| +0xa8.. | | TargetMode, CanTargetCamo, CanPopAllBloons, Display | +0x98, +0x9c/9d, +0x9e/9f, +0xb0 |

Other keys:

* `ProjectileCutOff` goes to +0x40.
* `PlacementRect` goes to +0xa0..+0xac.
* `EnabledSubtasks`, `BaseDisplay` (+0xb8) and `ActiveWeapon` are also parsed.

**DoublePierceChance** (Monkey Lab "Popping Power"): for each modifier that has a chance, the code
draws from the tower's RNG. If `rand/2^31 < chance`, the running pierce is doubled.

## 5. RNG: `std::minstd_rand`

`CBaseTower::NextRandom` (0x4b98c4): `state = state * 48271 mod (2^31 - 1)`.

* Each tower keeps its own state at tower+0x2e8. The ctor (0x4b67e8) stores the 8 bytes
  `1 << 32` at +0x2e4, so a new tower's state is **1** until a co-op message reseeds it.
* Draws in single player: `CRandomFireTask::Start` (one per fire), then per projectile in
  `FireAt` order the MotionCurve `RandomDelay` (when not 0) and `HasRandomOrientation`
  (0x579a2c, sprite angle `u·2^-31·360`); `DoublePierceChance` and MoveToPath also draw.
* The round generator keeps one at round-factory+0xa4.
* Seeding: `state = seed % (2^31-1)`, with 0 replaced by 1. That is `std::minstd_rand` exactly.

In co-op, `CGameScreen::vf52` (0x5d45c8) handles `SHostStartingARound`:

* message +0x0c seeds the round generator;
* message +0x10 seeds **every tower** (tower+0xe8 and tower+0x2e8 both get the same value);
* `SOpponentUpgradedATower` (+0x14) and other sync messages reseed individual towers the same way.

That's how both phones stay deterministic. The host picks the seeds.

## 6. Round start and freeplay generation

The round-start function (0x431f18) fires `CRoundStartedEvent`:

1. `effective = (round-1) * mode.roundScale + 1`.
2. If the mode flag (+0x80) is 1, it uses generator A, `CRoundFactory::GenerateRandomRoundA` (0x3cae8c), which is driven by `round/80`.
3. Otherwise it looks the round up by name in the mode's round lists.
4. If no list has the round, it falls back to generator B, `CRoundFactory::GenerateFreeplayRound` (0x3cb3a8).

Generator B (true freeplay, rounds past 85):

```
waves = round - 79                       if 85 <= round <= 95
      = int(min(16 + 0.2*(round-95), 20)) otherwise
spacing_base = max(0.425 - 0.005*(round-85), 0.2)
per wave:
  r     = rand * (round + 15)
  type  = Ceramic if r < 21, MOAB if r < 61, BFB if r < 96, else ZOMG
  count = uniform(waves, waves + 6)         # FUN_00921f4c lerp with rand
  gap   = spacing_base * (rand + 1) * count; ZOMG: gap *= 4, count /= 3; Ceramic: gap /= 3, count *= 3
  type is shifted up/down by the mode's difficulty steps, camo/regen from mode flags
  wave weight = RBE(type) * count
```

So freeplay waves are random but **reproducible from the seed**. A simulator with the same
`minstd_rand` seed generates the same rounds.

Where the seed comes from:

* **Single player:** `CRoundFactory::CRoundFactory` (0x3cabe0) seeds it with `clock() % (2^31-1)`
  (process CPU time, 0 → 1). It is not saved: `CGameProfile::Load` has no seed key, so reloading a
  save re-rolls the coming freeplay rounds (known bug #20).
* **Co-op:** the host sends the seed in `SHostStartingARound` (§5).

## 7. Bloon RBE

`CBloon::GetRBE` (0x448c40, previously named GetRank) returns SBloonInfo +0x3C. It is used both
for Bloon Trap capacity and for freeplay wave weight, which confirms that SBloonInfo +0x3C is RBE.

## 8. How upgrades are applied

Full trace: [`upgrades.md`](upgrades.md). In short:

* `TowerUpgrade.Weapons` swaps whole weapon files into slots. When that happens, the tower-upgrade
  code (0x3e08c0) **re-applies every upgrade already bought on both paths** to the new weapon in
  that slot, path 0 levels then path 1. So buy order doesn't lose earlier upgrades.
* A `WeaponUpgrade` sets weapon-level values (`Adjust` / `Replace`) on the live weapon. Its
  `TaskUpgrade` list is stored per path. Fired tasks come from the weapon file's tree with all path
  0 lists applied, then all path 1 lists.
  * `SelectByType` selects the **first** task of that type in pre-order (only one), and
    `SelectByLocation` selects a path of child indices.
  * `Adjust` / `Replace` then edit the selected task.
  * A step with `RequiresMinUpgradeCounters [a, b]` runs only when the weapon has at least `a` / `b`
    task upgrades on the two paths. A `RequiresMinUpgradeCounters` inside a weapon-level
    `Replace`/`Adjust` is checked against the tower's upgrade levels instead.
* A selection that matches nothing makes the following edits no-ops (audit §7, known bugs #44–#46).
* Values inside a `Modifier` block must be keys `CTowerStatModifier::FromJSON` knows (§4).
  Anything else is ignored (audit §6, known bug #43).

### Upgrade commit — `CTowerManager::UpgradeTower` (0x441010)

`UpgradeTower(manager, tower, path, paid)` runs these steps in order:

1. `level = tower.pathLevel[path]` (`tower+0x190` path 0, `+0x194` path 1), read **before** the upgrade.
2. `CTowerFactory::ApplyUpgradeLevel` (0x3de144) with `{path, level}`. It returns 0 and does nothing if
   `path > 1` or `level >= max(len(info.Upgrades[0]), len(info.Upgrades[1]))` (`STowerInfo+0xf0/+0x108`,
   vectors of upgrade names; the check uses the longer path for both). Otherwise:
   * file = `<TypeName>.upgrades` (TypeName from the factory's type-flag table, `"INVALID"` if not
     found), entry = `info.Upgrades[path][level]` (`SUpgradeInfo`, map lookup 0x3e5224).
   * If the entry's flag `+0x9b` is set, the steps below run on **each child tower** (`tower+0x118`,
     e.g. a carrier's planes), not on the tower itself.
   * `+0x98` set: `TowerUpgrade` (`CTowerFactory::ApplyTowerUpgrade` 0x3e08c0, see `upgrades.md`, block at `+0x38`; weapon swaps, re-applying both paths).
   * `+0x99` set: one `WeaponUpgrade` (0x3e2234, block at `+0x50`, slot −1 = all).
   * `+0x9a` set: each `WeaponUpgrades` entry (`+0x68`, stride 0x18) through 0x3e2234.
3. `CBaseTower::IncrementPathLevel` (0x4b9418): `pathLevel[path] += 1`, then
   `tower+0x110 = 1 << (5·p0 + p1)` (0x4bb510: the upgrade-state bit used by upgrade-gated tasks and
   sprites), recursively on every child tower (with a sprite refresh each).
4. `CTowerFactory::UpdateSpriteGraphic` (0x3db2d8).
5. If `paid`: `tower+0x19c += GetUpgradePrice(rules, tower, info.UpgradeCosts[path][level])`
   (`STowerInfo + path·0x18 + 0x48`, indexed by the level read in step 1). The price is computed
   **after** the upgrade is applied, so a Cost modifier added by this upgrade would already count.
6. `CTowerUpgradedEvent`; then tower vf3 (save-state record with `time(NULL)`).
7. Weapon refresh, on the tower and then on each child: 0x4b7650 (re-evaluates each weapon slot's
   enabled flag `weapon+0x40` from the modifier stack, `CModifierStack::vf27`), 0x4b7448 (0x531308 on
   every weapon), 0x4b7320(tower, 0) (for each slot index in `PlacementFiringSequence` (`tower+0x230`),
   if the weapon's mask `+0x180` is 0 or does not intersect `tower+0x1fc`: `weapon+0xc0 = 0` and
   weapon vf13 (+0x68) = `CWeapon::Fire`. This refires the placement weapons; it is how a
   Monkey Village's buff task is restarted, see `tower-buffs.md`).
8. Sound, tutorial tips, and `manager+0xd8 = max(manager+0xd8, max(p0, p1))` (highest tier seen).

Buying always passes the level the tower is at, so the two paths can be bought in any order, and
the price index is the tier being bought (level 0 → first upgrade).
