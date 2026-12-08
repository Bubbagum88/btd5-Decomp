# Money flow, prices and how rule files combine

Build: Android 4.8. Addresses are image offsets (Ghidra − 0x100000). Pop cash, overkill cash,
traps and bank interest are in [economy-and-ammo.md](economy-and-ammo.md); this page covers
buying, upgrading, selling, the end-of-round bonus and where the rule values come from.

## 1. The cash balance

`Economy::AddCash` (0x4713a8) / `SpendCash` (0x4713f0) act on the object at `CGameScreen+0x830`,
which is the **`CGameProfile`** (the same pointer is passed to `CGameProfile::Load` in the screen
setup 0x5c13d8). The balance is a **double** at `+0x98`. `SpendCash` clamps at 0.

## 2. Tower price — `CGameRules::GetTowerPrice` (0x4b1c30)

Called by `CTowerPlacementScreen::TryPlaceTower` (0x5ef818) with the tower and its
`STowerInfo` (`CTowerFactory` lookup 0x390d24 by the tower's type flag at `tower+0x108`).
`STowerInfo+0x38` is the JSON `BaseCost` (`CTowerFactory::vf5`, read with key `"BaseCost"`).

```
f1 = (rules.teamMask  (+0x158) & tower.type) ? 1 - rules.teamTowerDiscount  (+0x160) : 1
f2 = (rules.prefMask  (+0x168) & tower.type) ? 1 - rules.prefTowerDiscount  (+0x170) : 1
v  = rules.PriceModifier(+0x14) * f1 * f2 * (float)(u32)info.BaseCost     // fmul in this order
v  = tower.statStack(+0x1a0).Cost(v)          // vtable +0x20; Village/specialty "Cost" modifiers
price = (int)(Round(v / 5) * 5)               // fdiv, Round, fmul, fcvtzs
```

## 3. Upgrade price — `CGameRules::GetUpgradePrice` (0x4b1b84)

Called by the upgrade screen (0x732200) and by the upgrade commit `CTowerManager::UpgradeTower`
(0x441010) with the upgrade's JSON cost (`towerInfo + path*0x18 + 0x48`, indexed by the path's
current level `tower+0x190 / +0x194`):

```
f1 = (rules+0x158 & tower.type) ? 1 - rules+0x164 : 1
f2 = (rules+0x168 & tower.type) ? 1 - rules+0x174 : 1
v  = Round(rules.PriceModifier * f1 * f2 * (float)(u32)cost)   // extra rounding step, then
v  = (float)(u32)v                                             // fcvtzu / ucvtf
v  = tower.statStack.Cost(v)
price = (int)(Round(v / 5) * 5)
```

The only difference from the tower price is the extra `Round` + unsigned convert before the
cost modifier.

> `manual.csv` before this change had 0x4b1b84 and 0x4b1c30 swapped. 0x4b1c30 reads
> `STowerInfo+0x38` (`BaseCost`); 0x4b1b84 takes a raw upgrade cost and is the one the upgrade
> commit calls.

**`Round` (0x821dec)** is round-half-up on floats:
```
fl = floorf(x);  return (x - fl < 0.5f) ? fl : ceilf(x)
```

Worked examples (BaseCost → price; `f1 = f2 = 1`, no Cost modifier):

| BaseCost | Easy 0.85 | Medium 1.0 | Hard 1.08 | Impoppable 1.2 |
|---|---|---|---|---|
| 200 (Dart) | 170 | 200 | 215 | 240 |
| 360 | 305 | 360 | 390 | 430 |
| 25 | 20 | 25 | 25 | 30 |
| 650 | 555 | 650 | 700 | 780 |

**Discount fields.** `rules+0x158..+0x174` are copied from `SGameRulesInfo+0x148..+0x164` by the
`CGameRules` constructor (0x4b1174). They are not read from any `.mode` file. The screen setup
(0x5c13d8) fills them on the live `CGameRules` (`screen+0x820`) from two special-event records of
the `CGameProfile`:

| rules | source |
|---|---|
| `+0x158` mask | OR of the tower-type flags named in the event at `profile+0x180` (getter 0x4719e8) |
| `+0x160` / `+0x164` | that event's `+0x70` / `+0x74` (tower / upgrade discount fraction) |
| `+0x168` mask | OR of the tower-type flags in the event at `profile+0x190` (getter 0x471a48) |
| `+0x170` / `+0x174` | that event's `+0x54` / `+0x58` |

The fractions are the events' percent keys × 0.01 (`CBTD5SpecialEvents::MonkeyTeamEvent`:
`monkey_discount_percent`, `monkey_upgrades_discount_percent`; `PreferredMonkeyEvent`:
`Preferred_Monkey_Discount_Percent`, `Preferred_Monkey_Upgrades_Discount_Percent`). Which profile
slot holds which event is not pinned yet. **With no event active both masks are 0, so `f1 = f2 = 1`
— the simulator can ignore them for normal play.**

### Paying

Placement (`CTowerPlacementScreen::TryPlaceTower`, 0x5ef818): if `price <= cash` then
`tower+0x19c = price` and `SpendCash(price)`. The tower is free (no charge, `+0x19c` untouched) when
the profile owns a free copy (0x471444, inventory) or 0x4a5c1c says so, when the screen mode
(`screen+0x544`) is 3, or when `[systems+0x180]+0x6f9` is set. Mode 3 sets `+0x19c = price` without
spending.

Upgrade commit (0x441010): `tower+0x19c += GetUpgradePrice(...)` (only when its 4th argument is set,
i.e. a paid upgrade), then `CTowerUpgradedEvent`.

**`tower+0x19c` (u32) is the total money spent on the tower.**

## 4. Sell price — `CGameRules::GetSellPrice` (0x4b1cc8)

```
sell = (int)(rules.SellPriceModifier(+0x18) * (float)(u32)tower.spent(+0x19c))   // fcvtzs: truncates
```

`Sell` button (`CTowerUpgradeScreen_Phone::vf25`, 0x730338): sets `tower+0x184` (removed) = 1,
`AddCash(sell)`, 0x441914 on the tower manager, dispatches `CTowerSoldEvent`, and sends
`SOpponentSoldATower` in co-op. The tower is deleted by the next `CTowerManager::Update`
(`game-loop.md` §5). `SellPriceModifier` is 0.8 in `Default.mode` and `Sandbox.mode`; no other
shipped file sets it. Example: a $215 Dart Monkey on Hard sells for `(int)(0.8f * 215) = 172`.

No round, difficulty or "sold this round" rule touches the sell price.

## 5. End-of-round bonus and the round number

`StartNextRound` (0x431ef8) calls `StartRound(roundManager.round + 1)` (0x431f18), which stores
the new number at `roundManager+0x28` before spawning. It starts at `Setup.StartRound`
(0 normally, 30 in Deflation), so **`+0x28` is the 1-based number of the round being played**
(Deflation's first round is 31). `StartRound` also sets `systems+0xA0 =
(int)((float)(n − 1) * Rules.RoundStep + 1.0)` (the round definition index; `RoundStep` = 1.0 in Default).

`CGameScreen::ProcessGame` (0x5c54cc) dispatches `CRoundEndedEvent { round = roundManager+0x28,
+0x0c = roundManager+0x30 }` when the round manager reports the round finished (0x4312b4 → `CRound` 0x4ab350) and its `+0x34` flag is set. So the bonus in
`economy-and-ammo.md` §7 is, for round `N`:

```
bonus = (MoneyPerRound + (int)((float)N + 99.0)) << doubleCash     // N = 1 → $100
```

`MoneyPerRound` is 0 in the normal modes; special missions set it (`mix_n_match` 75,
`the_crucible` 100, `short_lived` 200, `fast_upgrades` 700). The same function compares
`round == rules+0x08` (`TargetRound`) for the win and `round == rules+0x0c` (`BonusTokenRound`).

## 6. How Default, difficulty, mode and map files combine

`CGameSelectPopup::ButtonPressed` builds the launch list (`SGameLaunch+0x70`, vector<string>) in
this order:

1. `Default/Default.mode`
2. `Difficulty/{Easy,Medium,Hard,Impoppable}.mode`
3. `Modes/{Apopolypse,Deflation,Sandbox}.mode` (only for those modes)
4. `Modes/Mastery%d.mode` (Mastery only)
5. `Maps/<map>.mode`
6. by game type: `missions/<x>.txt` (1), `special_missions/<x>.mode` (2) or `Modes/<x>.mode` (3)

**Rules** (screen setup 0x5c0978, on a stack `CGameRuleFactory`):

```
factory.base(+0x80) = null; factory.copyBase(+0x88) = 1; factory.mergeInPlace(+0x89) = 0
for name in list:                       // in order
    factory.base = GetInfo(name)        // cached by name; else Create(json)
Create(json):                           // CGameRuleFactory::Create 0x3bc1d4
    info = base ? (copyBase ? copy(base) : base) : new SGameRulesInfo (defaults, 0x3be7d4)
    for each known key: if present in json.Rules, overwrite the field; else keep it
```

So each file is applied **on top of** the previous one; a key that a file omits keeps the earlier
value. Details:

* Scalars (`PriceModifier`, `SellPriceModifier`, `CashPerPopModifier`, `SpeedModifier`,
  `MoneyPerRound`, `TargetRound`, …): last file that has the key wins.
* String lists (`LockedTowers` names, `BlockedPremiumUpgrades`, `BlockedSpecialties`,
  `BlockedLabUpgrades`, …; reader 0x37723c → 0x381f4c): a file that has the key **replaces** the
  list (the vector is cleared, then filled).
* `BloonsForcedCamo` and `LockedTowers` are turned into flags and **OR'ed** into `info+0x60` /
  `info+0x58`, so they accumulate across files.
* `CashRoundModifiers` (only in Default) is cleared and refilled when present.

After the list: inventory items with a rules block ("BigBloonSabotage" etc., `[screen+0x890]+0x300`)
are merged with `CGameRuleFactory::Merge` (0x3bc18c), which sets `+0x89 = 1` and `+0x88 = 0`
first, so they edit the last file's info **in place**. Then the final info (or, if the launch has
an `AdditionalRules` JSON object at `+0x268`, a copy of it with that object applied, 0x5c4c6c) goes
through `CGameRuleFactory::Instantiate` → `CGameRules` at `screen+0x820` = `systems+0x190`.

**Setup** (`Money`, `Health`, `StartRound`, …) uses the same chain with `CGameSetupFactory`
(screen setup 0x5c1a54, Create 0x3c1e2c), so e.g. Hard = Default Setup with `Health` 100.

Example, Hard on any map: `PriceModifier` 1.08 (Hard), `SellPriceModifier` 0.8 (Default),
`CashPerPopModifier` 1.0 (Default), `SpeedModifier` 0.125 (Hard), `TargetRound` 85 (Hard),
cash round modifiers from Default, `Money` 650 / `Health` 100.
