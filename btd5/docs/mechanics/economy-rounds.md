# Economy and round flow (Android 4.8)

Build: Android 4.8. Addresses are image offsets (Ghidra − 0x100000). Everything here was read from
the decompile, and float order from the `objdump` disassembly. Open points are at the end. Related:
`economy-and-ammo.md` (pop cash, overkill, ammo weapons), `game-loop.md` (tick order).

Names used below:
* `screen` = `CGameScreen`. `systems` = `screen+0x158` (`CGameSystemPointers`).
* `rules` = `CGameRules` = `screen+0x820` = `systems+0x190`.
* `game` = game data = `screen+0x830` = `systems+0x188`. `game+0x90` is lives (int), `game+0x98` is
  cash (double), and `game+0xF0` is the game-over byte (§7).
* `rm` = round manager = `systems+0xF8`. `rm+0x08` is the current `CRound*`, `rm+0x28` the round
  number (int), `rm+0x30` the round's spawn length (float), `rm+0x34` the byte "round running".

## 1. Mode files and how they merge

`CGameSelectPopup::ButtonPressed` (0x662668) builds the mode list in `SGameSetup+0x70` (vector of
strings), in this order:
1. `Default/Default.mode`
2. the difficulty: `Difficulty/{Easy,Medium,Hard,Impoppable}.mode` (switch on `+0x84`; no
   difficulty throws "Trying to load a game with no difficulty")
3. the mode, if any: `Modes/Apopolypse.mode`, `Modes/Deflation.mode`, `Modes/Sandbox.mode`, …
   (switch on `+0x80`)
4. `Modes/Mastery%d.mode` when the Mastery flag (`+0xf4`) is set (number at `+0xf8`)
5. `Maps/<map>.mode` (map name at `+0x60`)
6. by game type (`+0x78`): 0 nothing; 1 `missions/<x>.txt`; 2 `special_missions/<x>.mode`;
   3 `Modes/<x>.mode` (with a tower mask at `SGameSetup+0x20`)

`CGameScreen::SetupGameRules` (0x5c0978) loads them with a fresh `CGameRuleFactory` (ctor 0x3bbf40:
`+0x80` base info = null, `+0x88` copy flag = 1, `+0x89` = 0):

```
for name in list (in order):
    factory.base (+0x80) = GetInfo(name)        // 0x3bf360, cached per name
GetInfo -> CGameRuleFactory::Create(json)        // 0x3bc1d4
    info = base ? (copyFlag ? copy(base) : base) : new SGameRulesInfo
    read each key of json["Rules"] into info; a missing key keeps the value already there
```

So **every file overlays the previous one, and the last file wins key by key**.

How the non-scalar keys combine (read in `Create`):
* String lists (`BlockedPremiumUpgrades`, `BlockedSpecialties`, `BlockedLabUpgrades`, …; reader
  0x37723c → 0x381f4c) are **replaced**: the vector is cleared, then refilled, when the key is present.
* `LockedTowers` and `BloonsForcedCamo` are turned into flags and **OR'ed** into `info+0x58` /
  `info+0x60`, so they accumulate across files.
* `CashRoundModifiers` (only Default has it) is cleared, then refilled, when present.
* `info+0x24` is `ConsumeMostExpensiveTowerRounds`: the key string is built with
  `builtin_strncpy(.., "ConsumeMostExpensiveTowerRounds", 0x20)` right before the int read into `+0x24`. The key readers
(0x376298 bool, 0x376450 int, 0x37b370 float, 0x3799ac int) return without writing when the key is
absent. A float is read as `(float)(json × scale)` (see `json-property-reader.md`).

Example: on Hard, `SellPriceModifier` stays 0.8 from Default.mode, `PriceModifier` becomes 1.08 and
`SpeedModifier` 0.125.

After the loop:
* The rules of the last name are instantiated once into a temporary, to test the in-game items list
  (`screen+0x890`, `+0x300`). For each owned item with a matching `<item>.json`, the level entry
  (stride 0x148) is applied with `0x3bc18c` while the copy flag is **0**, so it changes the cached
  info of the last name in place. `BigBloonSabotage` has its own path. Offline play with no items
  does nothing here.
* `screen+0x820` = `new CGameRules(info of the last name)` (`CGameRules::CGameRules`, 0x4b1174). If
  `SGameSetup+0x278` is set, the rules come from 0x5c4c6c instead (`"AdditionalRules"`).
* If `SGameSetup+0x18`: `rules+0x60 = ~SGameSetup+0x20`. If `screen+0x548 == 5`: `rules+0x60 |= 0x300000000`.
* `systems+0x190 = rules`.
* Lose-lives timer: `t = rules.LoseLivesGracePeriod + rules.LoseLivesTimer` (ints); if `t > 0`:
  `screen+0x7DF = 1`, `screen+0x7E0 = (float)t` (§6).

`Setup` (Health, Money, StartRound, Inventory) goes through `CGameSetupFactory::Create` (0x3c1e2c),
which has the same base / copy-flag code (`+0x80`, `+0x88`, `+0x89`). The loop is in 0x5c1a54: the
same list, in the same order, `base = GetInfo(name)` per file, then `AdditionalRules` if present. So
`Setup` overlays exactly like `Rules`. `Health` is an int (+0),
`Money` a float (+4), `StartRound` an int (+8). Shipped values: Health 150 (Default, Medium),
200 (Easy), 100 (Hard), 1 (Impoppable); Money 650.0.

### `SGameRulesInfo` → `CGameRules` fields

The constructor copies most fields to `info offset + 4`, but it builds some on the way. Offsets were
decoded from `Create`'s key strings.

| JSON key | type | info | rules |
|---|---|---|---|
| `CanEarnMoney` | bool | +0x00 | +0x05 |
| `CanSave` | bool | +0x01 | +0x04 |
| `PauseBetweenRounds` | bool | +0x02 | +0x06 |
| `TargetRound` | int | +0x04 | +0x08 = TargetRound + StartRoundOffset |
| `BonusTokenRound` | int | +0x08 | +0x0C |
| `RoundStep` | float | +0x0C | +0x10 |
| `PriceModifier` | float | +0x10 | +0x14 |
| `SellPriceModifier` | float | +0x14 | +0x18 |
| `CashPerPopModifier` | float | +0x18 | +0x1C |
| `SpeedModifier` | float | +0x1C | +0x20 |
| `TowerLifespan` | int | +0x20 | +0x24 |
| (long name, probably `ConsumeMostExpensiveTowerRounds`) | int | +0x24 | +0x28 |
| `MoneyPerRound` | int | +0x28 | +0x2C |
| `BossDamageCash` | int | +0x2C | +0x30 |
| `StartRoundOffset` | int | +0x30 | +0x34 |
| `TowersAutoUpgrade` | bool | +0x34 | +0x38 |
| `FreeTowersSecondRound` | bool | +0x35 | +0x39 |
| `WaterToCrucible` | bool | +0x36 | +0x3A |
| `CrucibleLimit` | int | +0x38 | +0x3C |
| `CrucibleRangeCheck` | float | +0x3C | +0x40 |
| `DisableHints` | bool | +0x40 | +0x44 |
| `DisableEveryplay` | bool | +0x41 | +0x45 |
| `LoseLivesGracePeriod` | int | +0x44 | +0x48 |
| `LoseLivesTimer` | int | +0x48 | +0x4C |
| `LoseLivesAmount` | int | +0x4C | +0x50 |
| `MaxNumberOfEachTower` | int | +0x50 | +0x54 |
| `MaxNumberOfTotalTowers` | int | +0x54 | +0x58 |
| `DisableRegenBloons` | bool | +0x64 | +0x6C |
| `AllowRetryOnGameOver` | bool | +0x141 | +0x89 |

`rules+0x00` is a float set to 1.0. The tower-sale fields `rules+0x158` (tower-type mask), `+0x160`
(tower discount), `+0x164` (upgrade discount), `+0x168` (second mask), `+0x170`, `+0x174` are copied
from `info+0x148..+0x164`. They are overwritten by 0x5c13d8 from two special-event records of the
`CGameProfile` (mask = OR of the type flags of the listed tower names):

| rules | source |
|---|---|
| `+0x158`, `+0x160`, `+0x164` | Preferred Monkey event at `profile+0x180` (getter 0x4719e8): its tower names, `+0x70`, `+0x74` |
| `+0x168`, `+0x170`, `+0x174` | Monkey Team event at `profile+0x190` (getter 0x471a48): its tower names, `+0x54`, `+0x58` |

The rates are the events' percent keys × 0.01: `CBTD5SpecialEvents::MonkeyTeamEvent`
(`monkey_discount_percent`, `monkey_upgrades_discount_percent`) and `PreferredMonkeyEvent`
(`Preferred_Monkey_Discount_Percent`, `Preferred_Monkey_Upgrades_Discount_Percent`). The save file's keys
tell which slot is which event (`Save` 0x465c08). With no event, nothing is written.

## 2. Round start

`RoundManager::StartNextRound` (0x431ef8) calls `RoundManager::StartRound(rm, rm+0x28 + 1)` (0x431f18):

```
if round < 0: return
effective = (int)fmaf(rules.RoundStep, (float)(round - 1), 1.0f)   // fmadd s0, s1, s0, s2 (s2 = 1.0)
[systems+0x158]+0xA0 = effective                                 // object at systems+0x158 (round source; not named)
build the CRound (from the round files, or the freeplay generators 0x3cae8c / 0x3cb3a8)
rm+0x08 = round object, rm+0x28 = round
rm+0x30 = CRound::GetLength (0x4ab30c) = max over waves of (StartTime + Duration)   // float, 0 if no waves
rm+0x2C = round+0x18
rm+0x34 = 1                                                          // round running
dispatch CRoundStartedEvent { +8 = round (int), +0xC = length (float bits) }
```

With the shipped `RoundStep` = 1.0, `effective` = `round`. Callers: `ProcessGame` when rounds don't
pause (§3, call at 0x5c6248), 0x5ca32c (`ProcessPopUps`) and 0x5d46c8. `Default.mode` has
`StartRound` 0 and `Default.rounds` has an empty "Round 0" entry, so the first round started is 1
(not traced end to end; see open points).

## 3. Round end (`CGameScreen::ProcessGame`, 0x5c54cc)

After the systems update (`game-loop.md` §1) and the lose-lives timer (§6):

```
if rm+0x28 >= 0 and RoundManager::IsRoundFinished(rm) (0x4312b4) and rm+0x34
   and game+0xF0 == 0 and screen+0x4D1 == 0:
    if bloons alive == 0  or  not rules.PauseBetweenRounds (rules+6):
        dispatch CRoundEndedEvent { +8 = rm+0x28, +0xC = rm+0x30 }
        ...BonusTokenRound handling when round == rules+0xC...
        won = (game+0x78 == 1 and rm+0x28 == rules+8)         // TargetRound + StartRoundOffset
        if PauseBetweenRounds or won:
            rm+0x34 = 0
            if won (or debug ForceWinAfterRound): win (0x5c75a4)
        else if screen+0x7DE == 0:
            RoundManager::StartNextRound(rm)                    // same tick
```

* `IsRoundFinished` = no round object, or `CRound::IsFinished` (0x4ab350): every wave's remaining
  count (`wave+0x10`) is 0. So **the round ends when spawning has finished and the screen is clear**.
  Bloons still in flight from a finished round keep the round open.
* With `PauseBetweenRounds` = false, the round ends as soon as spawning has finished, even with bloons
  on screen, and the next round starts in the same tick.
* **The ended event carries the same round number as the started event** (the round that just
  finished, 1-based). So the end-of-round bonus after round 1 is $100 (99 + 1, step 8 below).

`CGameScreen::OnRoundEnded` (vf28, 0x5ce354) handles the event. If `screen+0x7DE` (game over) is set
it returns at once. Otherwise, in this order:
1. 0x5ccccc(round); fast-forward reset unless co-op/remote.
2. `TowerLifespan` (`rules+0x24` != −1): every tower's age `+0x18C` += 1; if `age >= lifespan`, the
   tower is removed (0x5cdbc8, `+0x184 = 1`).
3. `ConsumeMostExpensiveTowerRounds` (`rules+0x28` != −1): if `round % N == 0`, the most expensive tower
   is removed. With no tower to remove, the game is lost (`CLostGameEvent` 7).
4. 0x431c64(rm, round): runs the per-round callback registered for this round, if
   `FreeTowersSecondRound` (`rules+0x39`) is set.
5. `TowersAutoUpgrade` (`rules+0x38`): upgrades every tower (0x441010, which adds
   `GetUpgradePrice` to the tower's spent total `+0x19C`).
6. **Lives bonus (Healthy Bananas):** if the profile owns `btd5healthybananas` (string at 0x22b903)
   and `screen+0x540 != 3`: for each tower with type flag 0x4000 (BananaFarm),
   `lives += tower+0x190 + tower+0x194 + 1` (path-1 level + path-2 level + 1). Without the item: +0.
7. 0x441480(towerManager, round, rm+0x2C).
8. **End-of-round cash**, if `rules.CanEarnMoney` (`rules+5`) and `screen+0x544 != 1`:
   ```
   bonus = (rules.MoneyPerRound + (int)((float)round + 99.0f)) << doubleCash   // scvtf, fadd s, fcvtzs
   Economy::AddCash(game, (double)bonus)
   ```
   `doubleCash` = owns `btd5_double_cash` or the `$btd5_double_cash…` SKU. The 99.0 constant is
   `mov w8, #0x42c60000` at 0x5cea88, and `round` is the event's `+8` (`ldr s8, [x26, #8]`, 0x5cea08).
   So the bonus is **`99 + round`: $100 after round 1** (×2 with double cash). No round modifier applies.
   `MoneyPerRound` is 0 in the normal modes; four special missions set it: `mix_n_match` 75,
   `the_crucible` 100, `short_lived` 200, `fast_upgrades` 700.
9. Hint event for this round (when hints are on), Odyssey lives sync (`screen+0x548 == 4`).

Ammo weapons have their own round handlers (`economy-and-ammo.md` §4).

## 4. Cash per pop — exact float order (`CGameScreen::OnBloonPopped`, 0x5cf40c)

The rule is in `economy-and-ammo.md` §1. The exact order, from 0x5cfd38–0x5cfed8:

```
pops  = (float)(uint)(event.whole ? CBloon::GetRBE(bloon) : 1)          // ucvtf s9
if bloon+0x299 == 0 or rules.CanEarnMoney == 0: no cash
m     = CGameRules::GetCashRoundModifier(rules, rm+0x28)               // 0x4b1948
c     = (bloon.cashMult(+0x2B4) * pops) * m                             // two fmul (float)
if doubleCash: c = c + c
if screen+0x4D0:                                                         // special event screen
    c = 1.0
    if screen+0x86C == 0x80000:
        N = [systems+0x1D8]+0x60
        c = (N < 10) ? 1.5 : ((float)N * -0.5 + 20.0) / 10.0             // fmul, fadd, fdiv (no fma)
        if not (c >= 1.0): c = 1.0
k     = (screen+0x6E4 /* co-op */ ? 0.5 : 1.0) * (double)rules.CashPerPopModifier
Economy::AddCash(game, k * (double)c)                                    // double
```

`Economy::AddCash` (0x4713a8): `cash += d` (double), then `CMoneyUpdatedEvent`. `Economy::SpendCash`
(0x4713f0): `cash = (d <= cash) ? cash - d : 0`.

## 5. Prices, sell value and rounding

`RoundHalfUp` (0x821dec): `f = floorf(x); return (x - f < 0.5f) ? f : ceilf(x)`. Halves round up.

**Tower price — `CGameRules::GetTowerPrice(rules, tower, STowerInfo*)` (0x4b1c30).** Used by
`CTowerPlacementScreen::vf5` (0x5ee424) and three more placement paths (0x5efa80, 0x5efad4, …).
`BaseCost` is `STowerInfo+0x38` (uint):
```
d1 = (rules+0x158 & tower.type) ? 1 - rules+0x160 : 1
d2 = (rules+0x168 & tower.type) ? 1 - rules+0x170 : 1
p  = ((rules.PriceModifier * d1) * d2) * (float)(uint)BaseCost
p  = CModifierStack::GetCost(tower+0x1A0, p)       // 0x4bc3a4
price = (int)(RoundHalfUp(p / 5) * 5)              // fdiv, round, fmul, fcvtzs
```
**Upgrade price — `CGameRules::GetUpgradePrice(rules, tower, uint cost)` (0x4b1b84).** `cost` =
`info.upgradeCosts[path][level]` (vector at `info+0x48`, stride 0x18). Used by the upgrade panel
(0x736b34, 0x736d88) and by `TowersAutoUpgrade` (0x4410c8):
```
d1 = (rules+0x158 & tower.type) ? 1 - rules+0x164 : 1
d2 = (rules+0x168 & tower.type) ? 1 - rules+0x174 : 1
p  = ((rules.PriceModifier * d1) * d2) * (float)cost
p  = (float)(uint)RoundHalfUp(p)                   // fcvtzu + ucvtf: an extra rounding to a whole $
p  = CModifierStack::GetCost(tower+0x1A0, p)
price = (int)(RoundHalfUp(p / 5) * 5)
```
`CModifierStack::GetCost`: for each group in the stack's vector (`+0x08`, stride 0x18) in order, and
for each node of that group's tree in order: `v = fmaf(v, node.mult(+0x30), node.add(+0x34))`
(`fmadd s0, s0, s1, s2`). This is where Monkey Village discounts and similar effects apply.

Both price functions round to a multiple of 5 **after** the modifier stack. Examples with no
discounts: Dart Monkey (200) on Easy, `0.85 × 200 = 170` → 170; on Hard, `1.08 × 200 = 216` →
`216/5 = 43.2` → 43 → **215**. Halves round up: 212.5 → 42.5 → 43 → 215.

**Spent total.** Placement stores the price in `tower+0x19C`. Upgrades add theirs:
`+0x19C += price` (0x4410cc). Then `Economy::SpendCash(price)`.

**Sell — `CGameRules::GetSellPrice(rules, tower)` (0x4b1cc8):**
```
sell = (int)(rules.SellPriceModifier * (float)(uint)tower+0x19C)   // fcvtzs: truncation, no rounding
```
The sell button (`CTowerUpgradeScreen_Phone::vf25`, 0x73051c) removes the tower (0x5cdbc8,
`+0x184 = 1`), then `AddCash((double)(uint)sell)`. With the default 0.8, a $215 tower sells for
`(int)172.0 = 172`, and a $170 one for 136.

## 6. Lives

* **Leak** (`CGameScreen::OnBloonEscaped`, 0x5d0cf0): unless co-op is driving lives
  (`screen+0x6E4 && screen+0x6E0`) or `screen+0x544 == 3`: if the bloon's health (`+0x29C`) > 0,
  `lives -= CBloon::GetRBE(bloon)`. If `lives < 1`: `lives = 0`, and unless already game over,
  dispatch `CLostGameEvent` (7).
* **Lose-lives timer** (`ProcessGame`, before the round-end check; set up in §1): when `screen+0x7DF`
  is set, at least one bloon is alive and `game+0xF0 == 0`: `timer -= dt`. If `timer < 0` and
  `lives > 0`: `lives -= rules.LoseLivesAmount` (`rules+0x50`). If `lives < 1` the game is lost;
  otherwise `timer = (float)rules.LoseLivesTimer` (`rules+0x4C`). The first period is
  grace + timer.
* **Round-end bonus** (Healthy Bananas), §3 step 6.
* `CGameScreen::vf31` (0x5d062c): `lives += event+8` for an event with an amount (not identified),
  ignored when game over or `screen+0x544/0x540 == 3`.

## 7. The game-over byte `game+0xF0` (`[systems+0x188]+0xF0`)

Set to 1 by:
* `CGameScreen::OnLostGame` (vf36, 0x5d18b4), together with `screen+0x7DE = 1`;
* `OnBloonPopped`, when the popped bloon has `+0x2AC` set: `rm+0x34 = 1`, `screen+0x4D1 = 1`,
  `game+0xF0 = 1` (a boss-type bloon ends the game).

Cleared to 0 by 0x5be81c and 0x5bf6b0 (continue / set round: both dispatch `CRoundSetEvent`, reset
`rm+0x28` and its length, and clear `screen+0x7DC/0x7DE`).

While it is 1:
* `RoundManager::Update` (0x43142c) does nothing: no wave advances and no bloon spawns.
* `CBaseTower::Update` (0x4b7da0) returns right after the tower's sprite/animation updates, so no
  weapon fires and the duration timer (`+0x2E4`) stops.
* The lose-lives timer and the round-end check (§3, §6) are skipped.

Bloons and weapon tasks still update, because their managers run before and do not test it.

## 8. Tower type flags and the update sort

The tower type (`tower+0x108`, uint64) is read from the tower JSON key `TypeName` with **category 0**
of the tower factory's flag convertor (`CTowerFactory::vf5`, call `0x3ba95c(..., 0)`). Category 0
is a static table built by the static initializer 0x3d1fdc. It is **not** the category 5 table in
`flag-tables.md`:

| bit | value | category 0 (`TypeName`) | category 4 | category 5 |
|---|---|---|---|---|
| 0–23 | 0x1–0x800000 | TestTower … MonkeySub (same as category 5) | NA | same names |
| 24 | 0x1000000 | MeerkatSpy | NonPro | MeerkatSpyPro |
| 25 | 0x2000000 | MeerkatSpyPro | Pro | MeerkatSpy |
| 26/27 | 0x4000000 / 0x8000000 | TribalTurtle / TribalTurtlePro | NonPro / Pro | swapped |
| 28 | 0x10000000 | **PortableLake** | NonPro | PortableLakePro |
| 29 | 0x20000000 | **PortableLakePro** | Pro | PortableLake |
| 30 | 0x40000000 | **Pontoon** | NonPro | PontoonPro |
| 31 | 0x80000000 | **PontoonPro** | Pro | Pontoon |
| 32–47 | | BloonsdayDevice, AngrySquirrel, SuperMonkeyStorm, BeeKeeper, BloonberryBush, Radadactyl, BananaFarmer, NinjaKiwi (NonPro even, Pro odd) | NonPro / Pro | swapped |
| 48–57 | | WizardLord … MonkeyEngineerSentry (same as category 5) | NA | same names |
| 59 | | GameDummy | | |

Categories 4 and 5 are not type names. `CTowerFactory::GetProVersion` (0x3df134) and
`GetNonProVersion` (0x3df518) use them: category 4 says whether a type bit is `Pro`, `NonPro` or `NA`,
and category 5 names the **other** version (for MeerkatSpy, `"MeerkatSpyPro"`), which is then looked up
in category 0. Only the specialty-agent pairs (bits 24–47) are swapped.

**Update order** (`CTowerManager::SortTowers`, comparator inlined in 0x443a54 etc.; see `game-loop.md`
§5): the special set is `(flag − 0x10000000) ror 28 ∈ {0, 1, 3, 7}` (mask 0x8b), so it is
{0x10000000, 0x20000000, 0x40000000, 0x80000000} = **PortableLake, PortableLakePro, Pontoon,
PontoonPro**, the water platforms other towers stand on. They sort before everything else; the rest
sort by y.

The comparator is not a strict weak order when two different platform types meet: `less(Pontoon,
PortableLake)` and `less(PortableLake, Pontoon)` are both true. The result then depends on the libc++
sort's exact steps (also on equal-key ties), so a port must copy the algorithm, not only the key.

## Open points

* `game+0x78`: 1 lets the target-round win trigger, 0 doesn't (freeplay after a win?). The writer was not traced.
* The `SGameSetup` merge loop is 0x5c1a54 (§1). Whether `RoundFiles` from several files are appended
  or replaced: not traced. `rm+0x28` before the first round (set from
  `StartRound`) is not traced either.
* `screen+0x540`, `+0x544`, `+0x548` (game kind: 3 = co-op/remote?, 4 = Odyssey, 5 = ?) are not named.
* The tower-sale defaults (`info+0x148..`) are assumed to be 0 when no sale is active (`SGameRulesInfo`
  ctor not read). With mask 0 the discount never applies, whatever the rates.
