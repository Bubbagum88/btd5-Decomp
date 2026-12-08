# Monkey Knowledge: rules effects (Android 1.13)

`City/MonkeyKnowledge.json` has one object per tree (`BananaFarm`, `BigBloonSabotage`, …). Each tree has
`TargetingFilter`, `displayOrder`, `icon` and an `Effect` array with 15 levels. A level holds one of
`TowerModifier`, `TowerModifiers`, `InventoryBonus` or `RulesMod`. This page covers `RulesMod`. Tower
modifiers are not traced yet.

Port: BTD5-bot `monkey-city/sim/src/battle/knowledge.rs`.

## Parse (`CMonkeyKnowledgeFactory::Load`, 0x6d57b4)

A level's `RulesMod` becomes a 0x58-byte struct. `Load` zeroes it, then stores the 16 bytes at
0xf6b240, which are `{1.0, 1.0, 0, 0}`, at +0x40. The struct is stored in the tree's level slot at
node+0x3c0 + 8·i. The fold reads it at info+0x3d0 + 8·i, which is assumed to be the same slot behind a
0x10-byte hash-node header. The level's tower modifier goes to node+0x78 + 8·i.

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

## Fold into the battle rules (0xad8f08)

While building the battle `CGameRules` (screen+0x690, later systems+0x1b8), the screen walks the
knowledge definitions (systems+0x180, a hash table; its order is not traced). For each tree it gets
`points = 0x803d14(systems+0x1a8, info+0x4c)` and, for i in `0 .. min(points, 15)` with a non-null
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

## Open

* Readers of +0x64, of the cost maps +0x170/+0x188, of +0x68/+0x6c/+0x74 and of screen+0x648.
* The order the trees are walked in. With the shipped file, no two trees write the same float.
* Bloon Research (`City/BloonResearch.json`) does not reach this fold; its battle effect is not traced.
