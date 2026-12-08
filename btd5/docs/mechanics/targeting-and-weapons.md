# Targeting and weapon firing (Android 4.8) — from decompiled code

Source: full Ghidra dump (20,272 functions), 2026-12-06. Image offsets as in `symbols/`.

## Choosing a target — `CBaseTower::FindTarget` (0x4b881c)
Mode = tower targeting mode (`tower+0x1FC`), unless the weapon overrides it
(`weapon+0xE4` set → `weapon+0xE8`). Bit-flag values:

| Mode | Search | Rule |
|---|---|---|
| `1` First | `FindFirst` 0x3ff9fc | in range; **furthest along the path** (`bloon+0x320`); tie → higher rank |
| `2` Last | `FindLast` 0x3ffe5c | in range; least far along; tie → lower **or equal** rank (later find wins) |
| `4`, `0x10` Close | `FindClose` 0x4008a4 | nearest to the tower position, in range; ties → later find wins |
| `8` Strong | `FindStrong` 0x4002d0 | highest rank; tie → furthest along. Scans the off-grid list of grid B (`manager+0x3080`) first, then grid B cells (`manager+0x1870`) |
| `0x20`,`0x40`,`0x80` | `FindFirstAnywhere` 0x40069c | First over the whole map, no range (infinite-range towers) |
| `0x100` | `FindAllInRange` 0x400bf4 + angle | among bloons in range, the one with the **smallest angle from the tower's facing**, limited to half the weapon's field of view |

`CBaseTower::FindTargetFar` (0x4b2e7c) is a second dispatcher with a fixed range of 1000
(modes 1, 2, 4, 8).

### In-range test (all range-limited searches)
```
candidate if: not popped, not paused, active,
              dist²(bloonPos, towerPos) <= (range + bloon.def.HitAddon)²   // def+0x44, HitAddon × 0.625
              and weapon.filter.Matches(bloon)                                // 0x43920c
```
Only MOAB-class bloons and bosses have a `HitAddon`, so towers reach them early (MOAB 45 × 0.625 = 28 units).
Ordinary bloons are measured to their centre. `TargetRange` itself is stored × 0.625 (see towers-and-timing §0).
Searches scan the 24×16 collision grid cells covering `pos ± range` plus a one-cell margin
(same grid as `docs/mechanics/projectiles.md`), then the off-grid list.

### `FindFirst` exactly (0x3ff9fc)
```
c0 = clamp(floor((x - r) / cellW) + -1.0, 0, 23)   // floor = frintm (0x821dc0); float add, clamp in double, then (int)
c1 = clamp(floor((x + r) / cellW) +  1.0, 0, 23)   // rows the same with y, cellH, 15
best = none
for col in c0..=c1: for row in r0..=r1: scan(gridA[col][row]); then scan(offGridA)
scan(list): for b in list (sorted distance desc, RBE desc):
    if best is none or b.distance > best.distance
                    or (b.distance == best.distance and RBE(b) > RBE(best))   // unsigned
        if eligible(b): best = b; break       // eligible: !popped, !paused, active, in range, filter
in range: fma(dx, dx, dy*dy) <= (HitAddon + range)^2      // dx/dy = bloon - tower; fmadd at 0x3ffc34
```
Exact ties keep the first bloon found. Ported: BTD5-bot `btd5/sim/src/targeting.rs`.

Note: the cell index helper 0x821dc0 is `frintm` (floor), not truncation. It differs from
truncation only when `x + r < 0` (the high side then gives cell 0, not 1); the low side is
clamped to 0 either way. The same helper is used by `CollideProjectile` and `RebuildGrid`.

### Arc (mode `0x100`) exactly — `FindAllInRange` 0x400bf4 + `FindTarget` 0x4b88d0..0x4b8b20
`FindAllInRange(x, y, range, manager, out vector)` collects, in order, every eligible bloon of the
grid A cells (`manager+0x70`, same cell span and helpers as First; each list walked forward), then
of the off-grid list (`manager+0x3070`). Eligible = the usual !popped (+0x298), !paused (+0x294),
active (+0x295), in range (`fmadd(dx, dx, dy*dy) <= (HitAddon + range)^2`, 0x400ef0/0x401058),
then the weapon filter 0x43920c. It first counts every node in those lists to reserve the vector.

`FindTarget` then picks the bloon closest in angle to the tower's facing:
```
facing = ((tower+0xbc) + -90.0) * 3.1415927 / 180.0     // degrees → radians, 0x821eec (fmul, fdiv)
limit  = Modifier_WeaponTargetingArc(2 * weapon+0xd0) * 0.5   // stack vtable +0x60 (0x4bc9d4), fadd s0,s0,s0
best = none
for b in FindAllInRange(...):
    a = (float)atan2((double)(b.y - y), (double)(b.x - x))   // 0x821e80
    if !(0 <= a): a = a + 6.2831855
    d = a - facing
    if d > 3.1415927:       d = fmodf(d + 3.1415927, 6.2831855) + -3.1415927   // 0x821f34
    else if d < -3.1415927: d = fmodf(d - 3.1415927, 6.2831855) +  3.1415927
    if fabs(d) < limit: limit = fabs(d); best = b              // strict: first found wins ties
```
`tower+0xbc` is the facing in degrees that the weapon sets (`atan2 … * 180 / π + 90`, see
towers-and-timing). `weapon+0xd0` is `TargetingArc × 0.5`, read (as float, radians) by the weapon
factory 0x3ec284 only when `SelfTargetMode` is present; `SelfTargetMode` sets +0xe4 and +0xe8.
Only `MonkeyAceStrafe` uses it (`"Arc"`, `TargetingArc` 1.1780972 = 67.5°). A bloon outside half
the arc is never picked, so no target. Ported: BTD5-bot `targeting::find_arc`.

### `FindLast` exactly (0x3ffe5c)
Same cells and order as First (grid A, columns outer, then the off-grid list), but each list is
walked **backwards** (via the node's prev link), so the lowest distance / lowest RBE comes first:
```
scan(list reversed):
    if best is none or b.distance < best.distance
                    or (b.distance == best.distance and RBE(b) <= RBE(best))   // unsigned, note <=
        if eligible(b): best = b; break
```
Because of `<=`, an exact tie in a later cell replaces the best.

### `FindStrong` exactly (0x4002d0)
Grid B (sorted RBE desc, then distance desc). First the off-grid B list (`+0x3080`): the first
eligible bloon is the best. Then the grid B cells (columns outer):
```
    if best is none or (RBE(b) == RBE(best) ? best.distance < b.distance : RBE(best) < RBE(b))  // unsigned
        if eligible(b): best = b; break
```

### `FindClose` exactly (0x4008a4), also mode 0x10 AnyInRange
Grid A cells (columns outer, lists forward), then the off-grid list; every eligible bloon:
`d = fma(dx, dx, dy·dy)` (bloon − tower, fmadd at 0x400aec), `if d <= best_d: best = b, best_d = d`,
`best_d` starting at 1e37 (0x7cf0bdc2). Ties go to the last bloon found.

### `FindAny` (0x40069c), modes 0x20 Any, 0x40/0x80 manual
First's scan over all 24 × 16 grid-A cells and the off-grid list, with no range test (eligible =
not popped/paused, active, filter).

### Rank
`CBloon::GetRBE` (0x448c40) = `def+0x3C` (int, the bloon's RBE). Strong picks the highest; First/Last use it
as the tie-break. `CBloonFactory::CreateInfoFromJSON` reads it from the key `RBE` (inline string
0x454252, integer reader 0x7b3e84 into `+0x3c`).

### Target filter — `CTargetingFilter::Matches` (0x43920c)
Two rule lists of `{property u32 @0, value/mask u64 @8, exclude u32 @0x10}` (0x18 bytes each).
Properties from `CBloonTargetingFilter::GetProperty` (0x4390bc): `1` type flag, `2` status flags
(`+0x27C`), `4` status immunity (`+0x280`), `8` damage immunity (`+0x284`), `0x10` the bloon itself,
`0x20` bloon ID (`+0x1C8`), `0x40` `IsUndergroundNonMOAB` (0x4496c8) & 1, `0x80` `IsHidden` (0x4496e8) & 1.
- Equality list (`AddRule` 0x4393e8 mode ≠ 1, +0x08..): a rule with exclude = 1 whose property
  **equals** its value → rejected. Checked first.
- Mask list (mode 1, +0x20..): `(property & mask) != 0`, inverted when exclude; all must pass
  (the loop stops at the first failure). Empty → accept.

**Weapon filter** (`CWeaponFactory::Create` 0x3ec284 → targeting info +0x10): if `TargetingFilter`
exists, `AddRulesFromJSON` (0x3ee02c) runs on `Include` (exclude 0) then `Exclude` (exclude 1). Each
present key adds one mask rule, in this order: `TowerType` (prop 1, tower names), `BloonType` (prop 1,
bloon types), `StatusEffect` (prop 2), `StatusImmunity` (prop 4) (both bloon statuses), `DamageImmunity`
(prop 8, damage types). The mask comes from `ReadFlags` 0x3ba95c, which zeroes it and ORs `1 << index`
per name. Then, unless `CanTargetUnderground` (+0x17d), two more mask rules: `{0x40, 1, exclude}` and
`{0x80, 1, exclude}`. `ApplyUpgrade` (0x3f8960) never touches the filter. `UpdateWeapon` (0x4b838c)
copies it and adds the camo rule (towers-and-timing.md).

**Tasks reuse it.** Projectiles and weapon tasks store the firing tower's type (+0x128) and the
weapon key (+0x130). `CWeaponFactory::GetWeaponInfo` (0x3eed8c) looks up that weapon's targeting
info, and these searches copy its filter (+0x10):
- `CAreaOfEffectTask::Fire` (0x565110): + camo rule unless the task sees camo, + Lead (0x100) and
  Golden (0x1000) exclusions unless `CanHitLead`.
- `CTargetMovement::AcquireTarget` (0x594b88): + camo rule unless the projectile sees camo.
- `CDamageSpreadTask` (same lookup at its fire; not traced further).
- `CMultiFireTask::AcquireTarget` (0x576188) reads it straight from its weapon (+0xc8 → +0x190 → +0x10),
  with no camo rule (multifire.md).

Shipped weapon filters: Glue Gunner / Glue Strike / temple glue (exclude Glue; include Red..Golden,
so no MOAB-class), Radioactive sub (exclude DamageOverTime), Downdraft (exclude MoveToPath), Sabotage
(exclude Sabotage), Bloonchipper (exclude its suck/shred statuses), Bee Keeper (exclude BeeTarget/
BeeSting and Lead). Ported in BTD5-bot `btd5/sim/src/filter.rs`.

## Firing — `CWeapon::Fire` (0x53228c)
```
if shots limit reached (+0x80 vs +0x78) or fire limit (+0x11C) reached: return
modifiers = tower's modifier stack (upgrades)
for each "every N shots" entry (map at +0x128): if shotCount % N == 0: add its modifier
shotCount += 1                                                     // +0x120
tasks = clone(weapon.Tasks)
for each task:
    apply modifiers (damage/pierce/speed/... from upgrades); camo detection from the stack
    register with the task manager
    aim: target = weapon target (+0xC0) if any; muzzle offset (+0x10C,+0x110) rotated by
         the tower's angle (+0x114 extra angle)
    task.Fire(target)
```
"Every Nth shot" upgrades are exact: `shotCount % N == 0`, counted per weapon.

### Tasks fired straight at the target
A weapon-level `Damage` (`CApplyDamageTask::Apply` 0x560620), `StatusEffect` (`CApplyStatusEffectTask`
vf51 0x5612d8) or `RemoveStatusEffect` (0x57ed90) acts on the weapon's target bloon (+0xC0) as soon as it is
fired, exactly as when a projectile's collision fires it; with no target it only Destroys itself. These
are the whole weapon of the Sniper Monkey (`Damage` + `MultiLayerDamage`), the Bee Keeper's `BeeTarget`,
Viral Frost's spread weapon and the boss weapons. Port: BTD5-bot #110 (`FireTask::AtTarget`).

## Not yet written up
Cooldown timer/`FireDelayTime` scheduling (tower update), `AreaOfEffect`/status-effect tasks, the
other movement types — all present in the full dump; next passes. `MultiFire` is in
`multifire.md`; `RandomFire` and `TimerFire` are in `random-and-timer-fire.md`.
