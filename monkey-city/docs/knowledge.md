# Monkey Knowledge: rules effects (Android 1.13)

`City/MonkeyKnowledge.json` has one object per tree (`BananaFarm`, `BigBloonSabotage`, …). Each tree has
`TargetingFilter`, `displayOrder`, `icon` and an `Effect` array with 15 levels. A level holds one of
`TowerModifier`, `TowerModifiers`, `InventoryBonus` or `RulesMod`. This page covers `RulesMod` and the
`Modifier` parse of a tower modifier. How tower modifiers reach a battle tower is only partly traced (see
[tower-changes.md](tower-changes.md#weapon-modifier-lists) for the per-stat helpers).

Port: BTD5-bot `monkey-city/sim/src/battle/knowledge.rs`.

## Parse (`CMonkeyKnowledgeFactory::Load`, 0x6d57b4)

A level's `RulesMod` becomes a 0x58-byte struct. `Load` zeroes it, then stores the 16 bytes at
0xf6b240, which are `{1.0, 1.0, 0, 0}`, at +0x40. The struct is stored in the tree's level slot at
info+0x3b8 + 8·i (info is at node+0x18). A missing key or wrong type drops this level's `RulesMod` only.

`Load` in [`KnowledgeFactory.cpp`](../../tools/match/mc/KnowledgeFactory.cpp) has the same instructions as the game, with
other registers (247 of 1,687 words). What a tree holds (`SMonkeyKnowledgeInfo`, 0x430 bytes):

| Offset | What |
|---|---|
| +0x00, +0x18 | name, `icon` |
| +0x30, +0x34 | `displayOrder` (-1: not shown), type |
| +0x38 | `TargetingFilter` of the tree |
| +0x70 | 15 pointers: `TargetingFilter` of a level |
| +0xe8 | 15 lists of tower modifiers: `TowerModifiers`, or the one `TowerModifier` |
| +0x250 | 15 × {modifier, n}: a modifier with `Period` n goes here instead |
| +0x340 | 15 pointers: `InventoryBonus` {`TowerType`, `TowerCount`} |
| +0x3b8 | 15 pointers: `RulesMod` |

Levels past 15 are ignored.

| Offset | Key | Reader / note |
|---|---|---|
| +0x00 | `TowerCost` | vector of `{u64 tower type, float scale}`, in key order |
| +0x18 | `UpgradeCost`, `SpecificUpgradeCost` | vector of 24-byte `{u64 type, i32 upgrade, float scale, float offset}` |
| +0x30 | `RoundEndCashBoost` | float |
| +0x34 | `AbilityBoostChance` | float |
| +0x38 | `AbilityBoostTier` | int (0x66e248) |
| +0x3c | `ExtraProjectilePierceDuration` | float |
| +0x40 | `TowerCooldownModifier` | float, default 1.0 |
| +0x44 | `SellPriceModifier` | float, default 1.0 |
| +0x48 | `MOABHealthScale` | float |
| +0x4c | `MOABMovementScale` | float |
| +0x50 | (byte) | the `SellPriceModifier` reader's return value: 1 when the key is present |

* `UpgradeCost` `{type: s}` → `{type, -1, s, 0}`.
* `SpecificUpgradeCost` `{type: [{Upgrade: [p, l], value: [a, b]}]}` → `{type, 1 << (p·5 + l), a, b}`.
  The id comes from 0x87d350: `1 << ((p & 0xff)·5 + (l & 0xff))`.
* Doubles are converted to float with `fcvt`. Tower names go through a flag table (reader 0x6831f8),
  assumed to be the tower-type table (flag-tables.md, 0x687940).

## Bounty file (`CMonkeyKnowledgeBountyFactory::Load`, 0x6d41e0)

For each object in `Data`: `_ID` (`mkp`, `wkp`, `amkp`, `rhs`, `boosts`, `crates`, `boss_abilities`, `cash`, `bloonstones` or
`secret`), `requiredLevel`, and `rewards`, a JSON text that an archive reads into the 0x190-byte reward record (0x67657c). A text
that the archive can't read leaves the record as it is. `GetTypes(level)` 0x6d4114 gives every kind with
`requiredLevel <= level`.

## Fold into the battle rules (0xad8f08)

While building the battle `CGameRules` (screen+0x690, later systems+0x1b8), the screen walks the
knowledge definitions (systems+0x180, a hash table; its order is not traced). For each tree it gets
`rank = 0x803d14(systems+0x1a8, info+0x4c)` (0 to 15, the number of rank thresholds that the points at profile +0x958 reach, 0x803d34) and, for i in `0 .. min(rank, 15)` with a non-null
RulesMod `m`, it applies the following in order:

```
for (type, s) in m.TowerCost:        rules.AddTowerCost(type, s)         # 0x859cdc: map +0x188 [type].push(s)
for (type, u, s, o) in m.UpgradeCost: rules.AddUpgradeCost(type, {u,s},o) # 0x859bb8: map +0x170 [type].push 12 bytes
rules[+0x64] += m.RoundEndCashBoost                                      # 0x859ba8
if m[+0x50]:                          rules[+0x10] = m.SellPriceModifier
if m.AbilityBoostChance > 0:          rules[+0x68] = chance; rules[+0x6c] = tier
if m.ExtraProjectilePierceDuration > 0: rules[+0x74] = it
if m.TowerCooldownModifier != 1.0:    screen[+0x648] = it
rules[+0x5c] -= m.MOABHealthScale                                        # fsub
rules[+0x60] -= m.MOABMovementScale                                      # fsub
```

So the writers of rules +0x5c and +0x60 (battle.md) are this fold. Big Bloon Sabotage lowers the
MOAB-class spawn-health factor and the MOAB-class speed factor from their constructor value of 1.0.
For example, levels 1–3 give 0.95 health (1 − 0.02 − 0.03) and 0.95 speed. The constructor
(0x8589e4) zeroes +0x64 to +0x74.

## Tower modifier parse (`CTowerStatModifier::FromJSON`, 0x6e9448)

Source: [`TowerModifierReader.cpp`](../../tools/match/mc/TowerModifierReader.cpp), which compiles to the game's bytes. The
offsets of the stats that tower-changes.md lists (range, ceramic, MOAB, max targets, damage, fire count,
`CanPopAllBloons`, the slot and upgrade masks) agree with the helpers that read them.

The function reads a level's `Modifier` object into a 0x1b0-byte entry. A numeric key holds a pair `[a, b]`;
both are read as doubles by 0x6eb638 and stored as `(float)a` at the offset and `(float)b` at offset + 4.
The helpers apply it as `v = v * a + b` (fmul, then fadd), so `a` is the multiplier and `b` the addend.

| Offset (a / b) | Key |
|---|---|
| +0x04 | `Cost` |
| +0x0c | `TargetRange` (helper 0x87e6a8 uses it as range) |
| +0x14 | `FireDelay` |
| +0x1c | `Cooldown` |
| +0x24 | `BaseWeaponCooldown` |
| +0x2c | `CashPerPop` |
| +0x34 | `AbilityCooldown` |
| +0x3c | `ProjectileLifetime` |
| +0x44 | `ProjectileCutOff` |
| +0x4c | `ProjectileRadius` |
| +0x54..+0x60 | `CeramicDamageScale [a, b]`: +0x54 = a, +0x58 = 0, +0x5c = 1.0, +0x60 = b |
| +0x64 | `MOABDamageScale` |
| +0x6c | `StatusDuration` |
| +0x74 | `StatusSpeedScale` |
| +0x7c | `PoppingPower` |
| +0x84 | `MaxTargets` |
| +0x8c | `DoublePierceChance` |
| +0x94 | `Damage` |
| +0x9c | `MotionCurveLoops` |
| +0xa4 | `FireCount` |
| +0xac | `WeaponTargetingArc` |
| +0xb4 | `AircraftSpeed` |
| +0xbc | `ProjectileSpeed` |
| +0xc4 | `TowerDuration` |
| +0xcc | `RemoveStatusChance` |
| +0xd4 | `SacrificeScale` |
| +0xdc | `AngleVariation` |
| +0xe4 | `TimerFireTime` |
| +0xec | `CostScale` |
| +0xf4 | `CooldownScale` |
| +0xfc | `CashPerPopScale` |
| +0x104 | `CollectableMoney` |
| +0x10c | `CollectableHealth` |
| +0x114 | `TotalAmmo` |
| +0x11c | `InterestMultiplier` |
| +0x124 | `NumLoops` |
| +0x12c | `AnimationLoops` |

So `CeramicDamageScale [a, b]` makes ceramic damage `(d * (s * a + 0)) * 1.0 + b` through the two ceramic
helpers (0x87ee8c, then 0x87ef68), where `s` is the task's `CeramicModifier`.

Other keys:

| Offset | Key | Meaning |
|---|---|---|
| +0x134 | `SelfTargetMode` | a flag name, looked up through the table at 0xcd3b74 |
| +0x138 / +0x139 | `CanTargetCamo` | (present, value) bytes |
| +0x13a / +0x13b | `CanPopAllBloons` | (present, value) bytes; helper 0x87ff20 ORs them |
| +0x13c..+0x148 | `PlacementRect` | four floats |
| +0x14c | `MinUpgradeLevel` / `SpecificUpgrades` | upgrade mask, see below |
| +0x150 | `EnableWeaponSlot` / `EnabledWeaponSlots` | slot mask, `1 << slot` per slot |
| +0x158 | `Display` | |
| +0x160 | `BaseDisplay` | |
| +0x190 | `EnabledSubtasks` | list, parsed by 0x87d740 |
| | `ActiveWeapon`, `TargetingFilter` (`Include` / `Exclude`) | read at the end; offsets not recorded |

Upgrade mask (+0x14c):

* `MinUpgradeLevel [p, l]` calls 0x87d368, which sets bit `p·5 + k` for every `k` in `l ..= 4`, and only when
  `p < 5` and `l < 5`.
* Otherwise `SpecificUpgrades` is a list of `[p, l]`; the mask is the OR of `UpgradeId(p, l)` (0x87d350,
  `1 << (p·5 + l)`).

The matcher (tower-changes.md) tests bit `path1·5 + path2` of this mask with the tower's two path levels, so
`MinUpgradeLevel [p, l]` matches a tower whose first path is exactly `p` and second path is at least `l`. This
reading follows from the two formulas; it is not checked against the shipped `MonkeyKnowledge.json`.

### Open (tower modifiers)

* How the knowledge entries are copied onto a tower's task lists (+0x168) in battle, and which helpers read the
  fields not in tower-changes.md (cost, cooldowns, cash per pop, projectile and status stats).

Seen in the matching source:

* After `PlacementRect` the reader goes back to the outer object, not to `Modifier`. An `EnabledSubtasks` in the same `Modifier`
  would then be looked for in the wrong object. This is the game's own bug.
* `CeramicDamageScale` `[a, b]` puts `a` in one stat and `b` in another.
* `EnabledSubtasks` entries are `[slot, [places], on]`, `ActiveWeapon` entries `[slot, on]`.

## Open

* Readers of +0x64, of the cost maps +0x170/+0x188, of +0x68/+0x6c/+0x74 and of screen+0x648.
* The order the trees are walked in. With the shipped file, no two trees write the same float.
* Bloon Research (`City/BloonResearch.json`) does not reach this fold; its battle effect is not traced.
