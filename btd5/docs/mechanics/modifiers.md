# Tower stat modifiers and external buffs

How a tower's stats get changed by things outside its own upgrades: Monkey Village style
buffs, specialty buildings, premium upgrades and the Monkey Lab. Simulator port:
BTD5-bot `btd5/sim/src/modifier.rs` and `external.rs`. The short stat table is also in
[towers-and-timing.md §4](towers-and-timing.md#4-stat-modifiers-cmodifierstack-ctowerstatmodifier).

## 1. `CTowerStatModifier` (0x110 bytes, vtable 0xb08af8)

The ctor (0x4bb528) sets every `[mult, add]` pair to `[1, 0]`, except `DoublePierceChance`
which is `[0, 0]`. Everything else is 0 / false / empty.

| off | JSON key | kind | stack getter |
|---|---|---|---|
| +0x08 | `Cost` | pair | +0x20 0x4bc3a4 |
| +0x10 | `TargetRange` | pair | +0x28 0x4bc454 |
| +0x18 | `FireDelay` | pair | +0x30 0x4bc504 |
| +0x20 | `Cooldown` | pair | +0x38 0x4bc5b4 |
| +0x28 | `CashPerPop` | pair | +0x78 0x4bcbe4 |
| +0x30 | `AbilityCooldown` | pair | +0x48 0x4bc664 |
| +0x38 | `ProjectileLifetime` | pair | +0x40 0x4bc714 |
| +0x40 | `ProjectileCutOff` | pair | no vtable slot; non-virtual fold 0x4bc7c4 (`v = fmadd(v, mul, add)` per modifier), called only by `CForwardMovement` init 0x58e5e8 on `CutOffDistance` |
| +0x48 | `StatusDuration` | pair | +0x50 0x4bc874 |
| +0x50 | `StatusSpeedScale` | pair | +0x58 0x4bc924 |
| +0x58 | `PoppingPower` | pair, uint | +0x80 0x4bcc94 |
| +0x60 | `DoublePierceChance` | chance (+0x64 unused) | +0x88 0x4bcd50 |
| +0x68 | `Damage` | pair, uint | +0x90 0x4bce60 |
| +0x70 | `MotionCurveLoops` | pair, uint | +0x98 0x4bcf1c |
| +0x78 | `FireCount` | pair, uint in/out | +0xa0 0x4bcfd8 |
| +0x80 | `WeaponTargetingArc` | pair | +0x60 0x4bc9d4 |
| +0x88 | `AircraftSpeed` | pair | +0x68 0x4bca84 |
| +0x90 | `ProjectileSpeed` | pair | +0x70 0x4bcb34 |
| +0x98 | `TargetMode` | flag, 0 = none | +0xa8 0x4bd090 |
| +0x9c/9d | `CanTargetCamo` `[override, value]` | bools | +0xb0 0x4bd13c |
| +0x9e/9f | `CanPopAllBloons` `[override, value]` | bools | +0xb8 0x4bd1fc |
| +0xa0/+0xa8 | `PlacementRect` `[[w],[h]]` | pairs | +0xe8 0x4bda84, +0xf0 0x4bdb34 |
| +0xb0 | `Display` | sprite | +0xc0 0x4bd2bc, +0xd0 0x4bd414 |
| +0xb8 | `BaseDisplay` | sprite | +0xc8 0x4bd368 |
| +0xc0 | `ActiveWeapon` `[[slot, bool]]` | list | +0xd8 0x4bd4ec |
| +0xd8 / +0xf0 | `EnabledSubtasks` `[[slot, [path], bool]]` | enabled / disabled lists | +0xe0 0x4bd764, +0xf8, +0x100 |
| +0x108 | (the owning tower, set by vf2 when added) | | |

`FromJSON` (0x3dbe94) reads the `Modifier` object of an entry, then its `TargetingFilter`
(`Include` / `Exclude`, through 0x3ee02c). Pairs are read as doubles (0x3dd668) and stored as
`(float)`. Unknown keys are ignored. `EnabledSubtasks` entries go through 0x4bb774: an entry
with `true` lands in the enabled list and is removed from the disabled one, and the reverse.

## 2. `CModifierStack` (tower +0x1a0)

A vector of priority groups; each group is a `std::map<int, CTowerStatModifier>` (the modifier is
embedded at map node +0x28). `AddModifier(stack, mod, group)` (0x4bc0f0):

1. grow the vector to `group + 1` groups;
2. `key = ++counter` (a global int at 0xb97b2c), so a group's order is insertion order;
3. copy the modifier into `map[key]` (0x4be310) and call its vf2 with the stack's tower.

Getters fold every group in index order and every modifier in key order:

```
float stat:  v = fmadd(v, mult, add)              (add + mult*v, one fmadd)
uint stat:   v = (float)(uint)fmadd(v, mult, add) (fcvtzu + ucvtf after EVERY modifier)
             return (uint)v                       (negative intermediates saturate to 0)
TargetMode:  v = mod.TargetMode if != 0
bool stats:  v = mod.value if mod.override
Display:     last non-null wins; HasDisplay = v || any Display
ActiveWeapon(slot, weapon): per modifier: slot has no weapon -> false; else first entry for slot sets v
EnabledSubtasks(slot, path): per modifier: in disabled list -> false; elif in enabled list -> true
```

**Pierce** (+0x88, 0x4bcd50) does not use the pair. For each modifier whose chance (+0x60) is not
0 it calls `CBaseTower::NextRandom` (0x4b98c4) on the modifier's tower (its own tower's minstd)
and doubles `v` when `(float)r * 2^-31 < chance`. Then `v = (float)(uint)v` for every modifier.
This is the Monkey Lab "Popping Power" upgrade.

Known groups:

| group | added by |
|---|---|
| 0 | `CTowerManager::ApplyTowerBuffs` (0x44026c): one merged buff modifier (`tower-buffs.md`); `CTheCrucibleManager::OnTowerMoved` (0x43c5d8); `CWeapon::Fire` (0x53228c), which stack is not traced |
| 1 | `CTowerFactory` external sources (§3–§5); 0x53912c and 0x53c3cc (not traced) |
| task +0x318 | `CApplyTowerModifierTask` (0x562c1c) for `PriorityLevel > 0` (`tower-buffs.md`); `RemoveModifier` 0x4bc210, `ClearGroup` 0x4bc348 |

Callers of the getters seen so far: `CWeapon::Update` (0x531474) compares
`GetFireDelay(weapon+0x174)` in wind-up and `GetCooldown(weapon+0x178)` in cooldown
(`GetAbilityCooldown` when weapon+0xef, the ability flag, is set). Range is
`GetTargetRange(weapon+0x170)` (the 0.625-scaled value). Shop prices (0x4b1b84, 0x4b1c30) fold
`GetCost` over the scaled base price.

## 3. Specialty buildings (`SpecialtyDefinitions/*.json`)

Each file has `Effects`, an object, so json_spirit keeps the keys sorted: `I`, `II`, `III`, `IV`,
`X`. `X` is always last; it is the +5% price penalty on the rival tower. A tier can set
`ReplacesPreviousTier` (effect +0x18): the tier below it is then not applied.

**Active effects** (`CSpecialtyInfo::GetActiveEffects` 0x3dbbd0, info vector +0x98, result in +0xb0):

```
out = [effects[n-1]]                          # X, always
idx = (level-1 <u n-2) ? level-1 : n-2        # unsigned compare (csel lo)
while idx >= 0:
    out.push(effects[idx])
    idx += ~replaces(effects[idx])            # -1, or -2 if the tier replaces the one below
reverse(out)                                  # e.g. level 4 Rifle Range: [I, II, IV, X]
```

Quirks: level 0 wraps to "every tier"; a file with a single effect (`SpecialtyLand.json`) reads
`effects[level-1]` unchecked, past the vector for level > 1.

**Applying** (`CTowerFactory::ApplySpecialty` 0x3d99a8, `(tower, name, level, skipEnds)`): for the
active effects from index `skipEnds` to `n - skipEnds`, add every `TowerModifiers` entry whose
filter matches the tower (`CTargetingFilter::Matches` 0x43920c; property 1 is the tower type
flag, `CTowerTargetingFilter::GetProperty` 0x439168) to group 1.

`CTowerFactory` calls it in two places:

* **Shop prototype** (end of `CreateFromJSON` 0x3d4a9c): every name in the profile's specialty
  list (profile +0x2e8) at **level 1, skipEnds 0**: tiers I and X, i.e. Cost x0.95 for the
  building's tower and x1.05 for its rival.
* **Placed tower** (`CreateTower` 0x3d9b40): every name at its profile level (map +0x268,
  `GetSpecialtyLevel` 0x4a762c, 0 if missing) with **skipEnds 1**, which adds
  tiers II..IV. Before that it copies the prototype's modifier stack (`modifiers = from->modifiers`: groups at
  0x3d9d44-0x3d9d48, owner at 0x3d9d60), and that copy already holds I and X. So a placed tower has the x0.95 or
  x1.05 on Cost too, and its upgrades cost 5 % less or more. (Corrected 2026-12-31 from the matched source
  `tools/match/src/loaders/TowerFactory.cpp`; this file used to say that the stack started empty.)

**Per-shot weapon modifiers (`WeaponSlotIndex`, `Period`).** `CSpecialtyFactory::vf5`
(0x3cec7c) parses each `TowerModifiers` entry's `Modifier` and `TargetingFilter`, then looks for
`WeaponSlotIndex`. Without it, the entry goes to the effect's tower-modifier list (+0x20), which is
what `ApplySpecialty` reads. With it, `{slot u32, Period u32, modifier, filter at +0x118}` (0x150
bytes) goes to a second list (+0x38) that `ApplySpecialty` never sees. Only 0x3db898
`(factory, tower, name, level)` reads that list. `CreateTower` calls it at its very end
(after `UpdateSpriteGraphic` and `SetAngle`) for every specialty, with the same owner profile
and levels:

```
for e in GetActiveEffects(level):                 # all of them, no ends skipped
    for m in e.weaponMods (+0x38):
        if m.filter.Matches(tower):               # 0x43920c
            w = tower.slots[m.slot].weapon        # 0x4befc4 on a copy of +0x1e0; no bounds check
            if w: w.SetShotModifier(m.Period, m.modifier)   # 0x532240, map keyed by Period
```

`CWeapon::Fire` adds a shot modifier when the pre-increment shot count is a multiple of its
Period (see [temple.md](temple.md)). The shipped entries are all on slot 0:

| specialty | III | IV (replaces III) |
|---|---|---|
| Tack Research | PoppingPower +1, Period 2 | PoppingPower +1, Period 1 |
| Rifle Range | Damage +1, Period 2 | Damage +1, Period 1 |

So tier III helps every second shot (shots 0, 2, 4, …), not every shot, and neither tier
touches slots other than 0. **Nothing re-applies them.** An upgrade whose `TowerUpgrade.Weapons`
rebuilds slot 0 makes a fresh weapon (`CreateWeaponInSlot` 0x3dac44), and `SetWeapon`
(0x4befcc) copies no shot modifiers, so the bonus is lost on that tower. Upgrades that only
adjust the weapon (`WeaponUpgrade`) keep it. This looks unintended. A missing `Period` would be
read from a stack slot left over from the previous entry; every shipped entry sets it.

Port: BTD5-bot `TowerModifier::weapon_slot`, `SpecialtyInfo::apply_weapons` (from
`external::apply_to_tower`). Before that port the sim put these entries on the tower stack (+1 on
every shot of every slot).

Tier III `InventoryBonuses` (Dart: a free Dart Monkey at game start and every 10th round;
Spikes: one Road Spikes every round) are not tower modifiers. They are handed out by the round
bonus code (`CInventoryTowerRoundBonus`), not traced yet.

Data notes (from the shipped files): Rifle Range IV and Tack Research IV replace III, so they give
+1 damage / +1 popping power on every slot-0 shot, not +2 (per-shot modifiers, above). Engineer III also covers the sentries; Mage IV
covers WizardLord.

## 4. Premium upgrades

Only one premium touches tower stats at creation: `ApplyPremiumUpgrade` (0x3da9dc), called for
every id in the profile's premium list (+0x2d0). If the id is exactly `btd5biggerbeacons` and the
tower type is exactly MonkeyVillage (0x2000), it adds a default modifier with
`TargetRange = [1.0, 104.0]` (one 8-byte store 0x42d000003f800000 to +0x10) to group 1.
The other premiums (double cash, lives, ...) act elsewhere.

## 5. Monkey Lab (`LabDefinitions/*.json`)

`CLabFactory::Create` (0x3c5b38) reads `LevelGateway` (u32 list, info +0x60) and `Upgrades`
(0x148-byte entries, +0x78). An entry with `TowerModifier` keeps it at +0x18 and sets +0x128.
`ApplyLab` (0x3daa98), for each lab name in the profile list (+0x300) with its value
(`GetLabValue` 0x4756a4, a float truncated with `fcvtzs`):

```
k = index of the first gateway > value (unsigned), or len(gateways)
if k != 0 and k <= len(upgrades) and upgrades[k-1] has a TowerModifier:
    add upgrades[k-1].modifier to group 1          # no filter: every tower
```

Tower labs: AttackSpeed (`Cooldown`), AbilityCooldown, DoublePierce (`DoublePierceChance`).
The others carry `FactoryData` (`Setup.Money`, `Setup.Health`, `Rules.SellPriceModifier`,
`Rules.BloonInitialHealthModifier` for MOAB/BFB/ZOMG) and change the game rules instead; see §7.

## 6. Order on a placed tower and co-op

`CreateTower` adds, in order: specialties (list order), premiums, labs. The owner id is the
`CreateTower` argument (w2, stored at tower +0x2f4 by the `CBaseTower` ctor). With no co-op struct
(systems +0x188 = null), or when the owner equals the co-op struct's +0x1a8 (`cmp w10, w22;
b.eq 0x3d9edc`), the tower gets the **local** profile's lists. Any other owner gets the partner's
lists from that struct (+0x1c8 name, +0x1f0 specialty names, +0x208 levels, +0x220 premiums,
+0x238 lab names, +0x250 lab values as u32).

Co-op +0x1a8 is the **local** player's id: the co-op setup (0x5c13d8) copies it from screen
+0x6e0, and `CGameScreen::GetSkinData` (0x5be108, `screen+0x6e0 == owner` → local
premiums, else screen +0x748) uses the same test. (An earlier version of this page had the two
cases swapped.)

So each player's specialties, premiums and labs reach only the towers that player places; both
sets are active in one game, each on its owner's towers. The shop prototype (`vf5` 0x3d4a9c) uses
the local profile only, so shop prices show the local specialties.

That holds for tiers II..IV only. Tiers I and X come with the prototype, which is always built from the local
profile, so the partner's towers copy the **local** player's I and X on this device.

Everything made by name goes the same way: 0x3e2730 fetches the prototype and calls `CreateTower` (0x3d9b40). Its
callers include pad aircraft (0x3db138), sentries and Shadow Doubles (`CCreateTowerTask::Fire` 0x56d214) and
called-in planes (`CLaunchAircraftTask::Fire` 0x574310), so those get specialties, premiums and labs too.

### Partner leaves: continue alone (0x5d3d98)

When the local player confirms the disconnect popup (`GenericConfirmYes` in `CGameScreen::vf46`
0x5d3bcc), 0x5d3d98 runs:

```
screen[+0x6e4] = 0                       # co-op flag off (pop cash no longer halved, economy-rounds.md)
screen[+0x6e0] = 0; coop[+0x1a8] = 0     # local id becomes 0
for t in towers (systems+0xf0 list) and the list at systems+0x108:
    t[+0x2f4] = 0                        # every tower now belongs to the local player
    0x4b73fc(t); 0x4b7448(t)             # per-weapon calls (0x531300 / 0x531308), no modifier rebuild
AddCash(coop[+0x1e0]); coop[+0x1e0] = 0  # the partner's last SAllySentMoneyUpdate value (vf70 0x5d6094)
```

The towers keep the modifier stacks `CreateTower` built, so the partner's towers keep the partner's
specialty, premium and lab modifiers. Towers placed afterwards have owner 0 = coop +0x1a8, so they
get only the local profile. This matches isaac's in-game observation: after a disconnect, only the
towers the partner placed before leaving carry the partner's bonus.

Assumed: 0x531300 / 0x531308 do not touch the modifier stack (not read); `coop[+0x1e0]` holds the
partner's cash (the network event's name is `SAllySentMoneyUpdate`; its sender is not traced).

Right after, `CreateTower` reads `GetTargetMode(tower+0x1fc)` and, when it differs, records the
mode in a list on the factory argument (+0x138). Whether that rewrites +0x1fc is not traced.

## 7. Lab FactoryData (rules and setup)

`CGameScreen::SetupGameRules` (0x5c0978) and `SetupGameSetup` (0x5c1a54) build the mode's
rules/setup, then re-run the factory on each lab's `FactoryData` with the factory in
*adjustment* mode (factory +0x89 = 1). `CGameRuleFactory::ApplyAdjustment` (0x3bc18c) and
`CGameSetupFactory::ApplyAdjustment` (0x3c1de4) read each key into an adj slot and fold it:

* float fields (`PriceModifier`, `SellPriceModifier`, `CashPerPopModifier`, `SpeedModifier`,
  setup `Money`): `v = (float)fma(adj, 1.0, (double)v)`. Setup `Money` is converted through
  float first.
* int fields (`MoneyPerRound`, setup `Health`): `v += adj`.
* `BloonInitialHealthModifier`: map insert-or-assign per bloon type, i.e. **replace**. This is
  the root of known bug #15.

Lab selection: a lab is applied when its level is > 0 and, for local labs only, its name is not in
`BlockedLabUpgrades` (`CGameRules::IsLabAllowed` 0x4b1a58, list at rules +0xc0). In co-op,
`BigBloonSabotage` (rules pass) and `BigBloonSabotage` + `StartingLives` (setup pass) use
`max(local, opponent)` level, applied once; the opponent's other labs are applied after the
local ones. The setup pass skips `StartingLives` when the request's game kind (+8) is 3 (meaning
of kind 3 not traced).

## 8. Bloon health multiplier

`CGameRules::GetBloonHealthMultiplier` (0x4b1894), for MOAB-class types (flag test) at round r
(systems+0xf8+0x28, the same round as the speed bonus):

* r < 86: m = 1
* 86 ≤ r < 116: `m = fmadd(r-85, 0.02f (0x3ca3d70a), 1.5f)`
* r ≥ 116: `m = fmadd(r-115, 0.05f (0x3d4ccccd), 1.5f) + 0.6f (0x3f19999a)`

then `m *= BloonInitialHealthModifier[type]` (map at rules +0xe0; missing key = 1).
`CBloonFactory::Instantiate` (0x3b934c) applies it right after construction as
`TakeDamage(h - m*h)` (fmul then fsub; damage type 0; ignores immunity), so m > 1 *raises* health
through a negative hit.

## 9. Inventory bonuses (free towers)

`CSpecialtyFactory::vf5` (0x3cec7c) parses each `InventoryBonuses` entry: `ApplyOn` is scanned for
`GameStart` and `EveryNthRound`; `TowerType` goes through the tower-type flag table, `TowerCount`
is an int, and `RoundPeriod` is read only with `EveryNthRound`. The parser builds a
`CInventoryTowerRoundBonus` (0x20 bytes: +8 systems, +0x10 type, +0x18 count) for each kind:
`GameStart` ones are pushed to the effect's vector at +0x50; `EveryNthRound` ones go to the map at
+0x68, keyed by period, insert-or-assign. Its vf2 (0x3d1300) runs `count` times
`Inventory::Add(systems+0x188, type)` (0x45faa0).

**Inventory.** A `std::map<u64 type, int>` in game data (+0xa8). `Add` (0x45faa0) inserts 0 when the
key is missing, then adds 1. `Take` (0x471444) returns 0 when the type is missing or its count is 0;
otherwise it does `count -= 1` and returns 1. `TryPlaceTower` (0x5ef818) handles placement like this:
* Screen mode 3: the tower is placed free, with +0x19c = price.
* Otherwise it tries `Take`, then the mission free-tower check (0x4a5c1c), then the mission object's
  +0x6f9 flag. Each of these places the tower free and leaves +0x19c unwritten (0).
* Otherwise it compares price to cash and calls `SpendCash`.

**Round manager.** `RoundManager::SetupRoundBonuses` (0x4314e4) is reached through 0x43144c, with
`new_game` = 1 from the new-game setup (0x5be81c) and 0 from loading a save (0x5bf6b0). Per profile
specialty, for every effect that 0x3dbbd0 returns at the profile level:
* if `new_game`: each `GameStart` bonus gives immediately (vf at +0x10);
* each `EveryNthRound` bonus is copied into rm+0x38 (`map<u32 period, bonus*>`), insert-or-assign.
  Two specialties with the same period keep only the later one.

With `Rules.FreeTowersSecondRound` (rules +0x39; only `special_missions/mix_n_match.mode`):
* if `new_game`, `Add(type 2)` (DartMonkey).
* For type bits 4 .. 1<<23, skipping 0x80000 (RoadSpikes) and 0x100000 (ExplodingPineapple), it
  inserts `{type, count 1}` at rm+0x50[round], with round = StartRoundOffset (rules +0x34) + 2, +4, ….
  That is 20 towers.

`RoundManager::GiveRoundBonuses` (0x431e4c) is called with rm+0x28 (1-based round) from
`CGameScreen` vf27 (0x5cefb4, the round-started handler: it also sets fast-forward, saves the
profile and stores profile+0xa0 = round). It walks rm+0x38 in key order and gives each bonus where
`round == (period ? round / period : 0) * period`. The division is unsigned, and period 0 only fires
on round 0. When screen+0x5d9 is set, the new-game path also calls it for rounds 1 .. rm+0x28 − 1.

`RoundManager::GiveFreeTowers` (0x431c64) is called with the round that ended, from `OnRoundEnded`
(vf28). If the rule is on and rm+0x50 is non-empty, it does `operator[](round)`, which inserts an
empty node when the round has none, and gives the value if it is non-null.

Shipped data: Dart Training Facility III gives 1 Dart Monkey at game start and every 10th round.
Spikes R Us III gives 1 Road Spikes every round.

## Not verified

* That vf27 is registered for `CRoundStartedEvent` (inferred from its body).
* What screen+0x5d9 is (the new-game replay flag above).

* `ActiveWeapon` with a null slot pointer takes a vectorised path in 0x4bd4ec that is not ported.
* The profile key names behind +0x2e8 / +0x268 / +0x2d0 / +0x300.
* `TargetMode` in `FromJSON` is read with the flag table at factory +0x80, assumed to be the
  target-mode table.

## EnabledSubtasks fold — `CWeaponFactory::FoldTowerFilter` (0x3ee370)

`FoldTowerFilter(stack, filter, slot, path)` folds the tower stack's `EnabledSubtasks` into a copy
of a weapon's or task's disabled-children filter. Callers: `GetWeaponTasks` (0x3ee644, the
weapon's top-level tasks: stack = tower +0x1a0, slot from 0x5b7c58, empty path) and `GetSubtasks`
(0x3eebdc, a task's children: the task's stack copy +0x170, slot +0x134, path +0x138/+0x140).
Both copy the filter, fold, and gather, at every fire.

```
if stack.HasEnabledSubtasks() (vf31 0x4bdbe4) or stack.HasDisabledSubtasks() (vf32 0x4bdca8):
    p = path + [0]
    for i in 0..=19:
        p.last = i
        if IsSubtaskEnabled(false, slot, p):            # vf 0xe0, 0x4bd764
            RemoveRule({depth 1, mask 1 << i, flag 1})  # 0x4392f8: re-enable child i
        elif not IsSubtaskEnabled(true, slot, p):
            RemoveRule({1, 1 << i, 0}); AddRule({1, 1 << i, 1})   # 0x4393e8: disable child i
```

`DisabledTasks` rules carry flag 1, so the flag-0 `RemoveRule` finds nothing in shipped data.
Shipped users: Boomerang Dojo IV `[0, [1], true]` (the second boomerang that the weapon's
`DisabledTasks: [1]` hides), Dart Training Facility IV `[0, [0, 1], true], [0, [0, 2], true]`,
Ice Fortress, Engineer's Workshop, Mortar Emplacement and the other specialty tier IVs, and
`EvilTemple.weapon`. Ported: BTD5-bot `ModifierStack::fold_disabled`, `Tower::fire_tasks`.
Assumed: a child task's path (+0x140) is its parent's path plus its index.
