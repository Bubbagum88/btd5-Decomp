# Cash, overkill, ammo and weapon tasks

Build: Android 4.8. Addresses are image offsets (Ghidra − 0x100000).

## 1. Pop cash (`CGameScreen::OnBloonPopped`, 0x5cf40c)

`CBloonManager::PopBloon` (0x401858) sends a `CBloonPoppedEvent` {bloon, first child, `whole` flag}
for every pop. The game screen pays cash for each event:

```
pops = whole ? RBE(bloon) : 1
if bloon.givesCash (+0x299) and cash is enabled:
    cash = bloon.cashMult (+0x2b4) * pops * rules.CashRoundModifier(round)
    if "btd5_double_cash" (or the "$btd5_double_cash_..." SKU): cash *= 2
    if special flag (screen+0x4d0): cash = 1.0, or for mode 0x80000: max(1, (20 - 0.5*N)/10) (N = game stat at +0x60)
    AddCash(cash * rules.CashPerPopModifier * (co-op ? 0.5 : 1))
```

* `CGameRules::GetCashRoundModifier` (0x4b1948) walks the sorted `CashRoundModifiers`
  list and takes the last entry with `Round <= round`. Default.mode uses ×1 up to round 50,
  ×0.5 from 51, ×0.2 from 61, ×0.1 from 86 and ×0.02 from 101.
* **This is the only place the round modifier is applied.** Collectables (bananas, crates,
  Bloon Trap) and end-of-round income never pass through it.
* **In co-op, each pop pays 50%.**
* A MOAB or ceramic layer pays $1 like any other pop. Damage to its health pays nothing.

Check against community measurements, computed from `Default.rounds` with this formula:

| Rounds | RBE (damage needed) | pop cash | video (Phenomix) |
|---|---|---|---|
| 1–50 (Easy) | 31,919 | $30,665 | 31,919 / $30,665 ✔ |
| 1–65 (Medium) | 123,486 | $55,234 | 123,486 / $55,234 ✔ |
| 1–85 (Hard) | 535,368 | $109,317 | 546,974 / $111,877 (100 more ceramics counted; regrow 168 and camo 72 match) |

## 2. Overkill: damage carries into children, and big hits destroy bloons whole

In `PopBloon`, when a bloon's health goes below 0:

1. **Whole destroy.** If the bloon has the overkill flag (status map at bloon+0x300, key 0x800,
   byte +0x34) and the leftover damage exceeds its RBE, it is removed without spawning children.
   The pop event has `whole = 1`, so it pays **RBE** cash.
2. Otherwise children spawn. If the "carry-over" flag (bloon+0x27d bit 3) is set, **every child
   takes the full leftover damage** (`TakeDamage(-health)` inside the per-child loop). It is not divided.

Pop events per full popping chain vs RBE:

| bloon | Ceramic | MOAB | BFB | ZOMG |
|---|---|---|---|---|
| pops | 95 | 381 | 1,525 | 6,101 |
| RBE | 104 | 616 | 3,164 | 16,656 |

Example, First Strike (6,000 damage) on a round-85 ZOMG:

* The ZOMG (4,000 HP) pops, and each of its 4 BFBs takes 2,000.
* Each BFB (700 HP) pops, and each of its 16 MOABs takes 1,300.
* 1,300 − 200 = 1,100 is more than the MOAB's RBE (616), so each MOAB is destroyed whole.
* Total: 1 + 4 + 16 × 616 = 9,861 pop-equivalents, against 6,101 for popping it normally.
  That's ×1.62. The video measured $2,156 vs $1,314, ×1.64.

This is the "explosions skip the income cut" bug: the cut is applied, but whole-destroy pays
RBE (which counts layer health) instead of pops.

## 3. Bloon Trap cash

`CTrapBloonTask` (0x585a10):

1. Adds the bloon's RBE to the trap.
2. Clears the bloon's `givesCash` flag (+0x299 = 0).
3. Kills it with `RBE × 2000` damage.

The money is paid when the trap is collected, as a collectable. The round modifier never applies,
so traps keep full value after round 50. Capacity check: see known-bugs #10.

## 4. Ammo weapons (bananas, banks, traps)

`CWeapon` handlers (vtable slot 4 of each observer base):

| handler | when | effect |
|---|---|---|
| `OnRoundStarted` (0x530f38) | round start | if `AllowFiringOnlyOnRoundStart`: `Remaining = TotalAmmo`; **cooldown = round spawn length (game+0xf8 → +0x30) / TotalAmmo**; state = cooldown, timer 0 |
| `OnTowerSpawned` (0x5310d4) | this tower placed while a round runs | same refill, so a newly bought farm drops its full count mid-round |
| `OnRoundEnded` (0x530ffc) | round end | bank: `balance = min(balance * InterestMultiplier, MaxMoney)`; `FiresOnRoundEnd` weapons count `NumberOfRoundsBetweenShots`, then fire |

* Banana drops are spread evenly over the round's spawn time. The JSON `CooldownTime` is overwritten.
* `ApplyUpgrade` changes `TotalAmmo` but not `Remaining`, so an upgrade mid-round keeps the old
  count with the new drop type (Banana Republic → Research Facility: 13 crates).

## 5. Weapon tasks

* **MultiFire** (`CMultiFireTask::Fire`, 0x575ab8): the fire count comes from the `FireCount`
  stat (modifier vtable +0xa0). When it changes, `AngleIncrement` is rescaled by
  `old × count / (new − 1)` so the spread stays the same width.
* **AreaOfEffect** (`CAreaOfEffectTask::Fire`, 0x565110):
  * Builds a filter: no camo unless the projectile sees camo. Unless flag +0x1ad is set, it
    excludes bloon type flags 0x100 and 0x1000, probably Black and Golden (to be confirmed).
  * Radius is fixed (+0x19c), or modifier-scaled if +0x1ac is set.
  * Applies the subtasks to every bloon found, up to `MaxTargets`.
* **ChainTasks** (`CChainWeaponTask`, Fire 0x56784c / Update 0x567a50; parsed in `CWeaponFactory::CreateTask` 0x3ef814):
  * Reads `NumPersists` → +0x1d0 (chains started per fire), `NumJumps` → +0x1d4 (hops per chain)
    and `CutOffDistance` × 0.625 → +0x1d8 (maximum hop distance).
  * Each hop waits 0.05 s, and the bolt lingers 0.65 s after the last hop.
## 6. Saves

* `CGameProfile::Save` (0x465c08) writes `Game.save`, including:
  * tower state: upgrade paths, cooldowns, targets, heli and ace flight state, temple bonus
  * game data under keys like `MoneySpent`, `BankedMoney`, `DistanceTravelled`
* No RNG or seed key is among the keys we could recover. `RandomSeed` belongs to the player
  profile (`CPlayerProfileV1::InternalLoad`).
* `CGameProfile::Load` (0x45fcd8; decompiled with `timeout1800`) reads:
  * the game: `CurrentRound`, `Difficulty`, `FastTrack`, mission data, map offset, inventory,
    time played, collectables, and Crucible / Mix-n-Match / Monkey Team / Bloon Hunt event state
  * per tower: everything `Save` writes
* There is no RNG or seed key, so freeplay rounds after a reload come from a fresh `clock()` seed.

## 7. Rules fields and the end-of-round bonus

`CGameRuleFactory::Create` (0x3bc1d4) fills `SGameRulesInfo`; the `CGameRules` instance
(`systems+0x190`) holds the same fields 4 bytes further on (its constructor 0x4b1174 copies
`info+0x1c` to `+0x20`; the boss-damage cash handler reads `CashPerPopModifier` at `+0x1c` and
`BossDamageCash` at `+0x30`).

| JSON (`Rules`) | info offset | rules offset |
|---|---|---|
| `PriceModifier` | +0x10 | +0x14 |
| `SellPriceModifier` | +0x14 | +0x18 |
| `CashPerPopModifier` | +0x18 | +0x1c |
| `SpeedModifier` | +0x1c | +0x20 |
| `MoneyPerRound` (int) | +0x28 | +0x2c |
| `BossDamageCash` (int) | +0x2c | +0x30 |

End-of-round cash, in `CGameScreen::OnRoundEnded` (vf28, 0x5ce354), when the flag at
`[screen+0x820]+5` is set and the screen mode (+0x544) is not 1:
```
bonus = (rules.MoneyPerRound + (int)((float)event.round + 99.0)) << doubleCash   // doubleCash: btd5_double_cash SKU owned
AddCash(bonus)
```
`event.round` (+8) is `roundManager+0x28`, the 1-based number of the round just finished, so
round 1 pays $100 and round N pays `99 + N` (traced in [money-and-rules.md](money-and-rules.md) §5).
No round modifier applies. `MoneyPerRound` is 0 in the normal modes; four special missions set it
(§5 there). Buy/upgrade/sell prices and the rule-file merge order: [money-and-rules.md](money-and-rules.md).
Ported setup values: BTD5-bot `btd5/sim/src/modes.rs`.
