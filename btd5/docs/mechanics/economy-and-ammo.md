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
    if special flag (screen+0x4d0): cash = 1.0, or for mode 0x80000: N < 10 ? 1.5 : max(1, (20 - 0.5*N)/10) (N = game stat at +0x60)
    AddCash(((co-op ? 0.5 : 1) * (double)rules.CashPerPopModifier) * (double)cash)
```
Exact float/double order: `economy-rounds.md` §4.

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
| `OnRoundEnded` (0x530ffc) | round end | target cleared; bank (+0x150): `balance = min((u32)(Interest(+0x154) * (float)balance), MaxMoney(+0x14c))`; `FiresOnRoundEnd` weapons count `NumberOfRoundsBetweenShots`, then fire |

`FiresOnRoundEnd` in `OnRoundEnded` (0x531034):
```
if FiresOnRoundEnd(+0x140) and slotActive(+0x40) and state(+0x58) == 2 (idle):
    count(+0x148) += 1
    if NumberOfRoundsBetweenShots(+0x144) <= count (unsigned):
        TryEngage(null)                       // vf 0x70
        if state == 0 (wind-up): Fire() (vf 0x68); timer(+0x60) = 0; state = 1; tower notified (0x5b7c90/0x5b7188)
        count = 0
```
`NumberOfRoundsBetweenShots` is read with the int reader 0x3799ac at 0x3ecbfc. The ctor (0x530b38)
does not set +0x144, so absent means 0 (fire every round end) in practice: the Radadactyl and its
reset-pops weapons have no key. The Bloonberry Bush Pro creepers use 3. The update never engages
these weapons itself (`FiresOnRoundEnd` blocks idle/cooldown engagement). Ported: BTD5-bot
`Weapon::on_round_ended`.

* **Starting ammo.** The `CWeapon` ctor (0x530b38) writes `TotalAmmo` (+0xf4) = −1 and `Remaining`
  (+0xf8) = 0 in one 64-bit store (`movi d0, #0xffffffff`, `stur d0, [x19, #0xf4]`). The weapon file
  loader then reads `TotalAmmo` (0x3ec5d8) and `RemainingAmmo` (string 0x238646, 0x3ec61c), both with
  the int reader 0x376450, which leaves the field alone when the key is missing. So Bloon Trap, Glaive
  Lord, Rocket Storm, Radadactyl and Bloon Scrambler start with their `RemainingAmmo`, and Banana Farm and
  Monkey Bank weapons (no key) start empty until the round-start refill (or `OnTowerSpawned` 0x5310d4
  during a round). `Clone` (0x532b90) copies both fields. Ported: BTD5-bot `WeaponDef::start_ammo`.
* Banana drops are spread evenly over the round's spawn time. The JSON `CooldownTime` is overwritten.
* `ApplyUpgrade` changes `TotalAmmo` but not `Remaining`, so an upgrade mid-round keeps the old
  count with the new drop type (Banana Republic → Research Facility: 13 crates).
  Checked in 0x3f8960: the `TotalAmmo` read (string at 0x23fb98, int reader 0x376450) writes
  only +0xf4; nothing in the function writes +0xf8 (`Remaining`) or +0x178 (the in-round
  cooldown `OnRoundStarted` stored). This is the players' "farm glitch": a 3-2 farm upgraded to
  4-2 right after a round starts drops 13 crates of 400 × 1.5 that round, the BRF's own count is
  5. Upgraded between rounds, the refill uses 5. BTD5-bot reproduces it (test
  `farm_upgraded_after_round_start_keeps_its_ammo`) and the build-order scripts use it.
* Monkey Town (`CashPerPop` 1.5) does not raise banana or crate cash: neither collectable fire
  (0x56bb44) nor collect (0x56bdfc) reads the tower stack's `CashPerPop` (vtable +0x78).

* Round spawn length is `CRound::GetLength` (0x4ab30c): the max over waves of `start + duration`
  (`fcsel gt`, so ties keep the earlier value). Length 0 gives cooldown 0.
* Bank: deposit 0x532970 adds to +0x150 (capped by MaxMoney); withdraw 0x53298c returns the balance
  and zeroes it.

### 4a. Collectables (`CCollectableTask`, ctor 0x56b3c4)

JSON keys: `MoneyRange`, `LivesRange`, `MonkeyMoneyRange` ([min,max]), `MoneyMultiplier`,
`LivesMultiplier`, `MonkeyMoneyMultiplier`, `AgentAward`, `Duration` (default −1 = forever),
`CollectionRadius`, `ClickOnly`, `AllowMagnetCollection` (default true), `Bank`, `MonkeyMoneyAward`,
`GivesCashWhenExpired`, `BonusMultiplierForManualCollection`.

* **Fire** (vf51, 0x56bb44): three tower-RNG draws, in order money, lives, monkey money. Each is
  `(int)Lerp(min, max, r · 2^-31)` with `Lerp` 0x821f4c = `fma(max − min, t, min)`. With `Bank`
  the money is deposited into the tower's bank weapon (0x532970) and the task ends. Fire's
  arguments are the position (s0, s1) and direction (s2, s3); its last step starts the movement
  (+0x168, `CForwardMovement::Init` 0x58e5e8, see projectiles.md): a banana is thrown from the farm
  along the RandomFire offset at `Speed · 0.625` and slows by `SpeedDecay` per frame (BananaFarm:
  156.25 px/s, 0.95, so it travels at most `156.25 · dt / 0.05` ≈ 52 px at 60 fps), bouncing
  inside the play area (`KeepOnScreen`).
* **Update** (vf3, 0x56bd3c): advances the timer by dt. Once it passes `Duration` (when ≥ 0),
  `GivesCashWhenExpired` collects (no manual bonus, since the timer is past duration); otherwise
  the collectable just dies. If it did not expire this frame, the movement updates (vf 0x30) while
  +0x1f1 is set (ctor stores `0x00010101` at +0x1f0: +0x1f0, +0x1f1, +0x1f2 = 1, +0x1f3 = 0), then
  the sprite (+0x1a0, vf 0x18).
* **Collect** (0x56bdfc): `mult = MoneyMultiplier` (+0x1bc); if `BonusMultiplierForManualCollection > 0` and
  `timer ≤ Duration`, `mult += bonus` (money only). In co-op, a collectable whose tower's player
  (+0x2f4) is not the local player gives nothing and skips to step 3. Otherwise:
  1. one event per non-zero amount, in order: `CGiveMoneyEvent` (`(int)(mult · (float)(u32)money)`),
     `CGiveLivesEvent` (`(int)(LivesMultiplier · (float)(u32)lives)`, +0x1cc),
     `CGiveMonkeyMoneyEvent` (`(int)(MonkeyMoneyMultiplier · (float)(u32)mm)`, +0x1dc);
  2. with `AgentAward` (+0x1ee), a `CGiveAgentEvent` (Bloon Hunt);
  3. 0x56bfc8 (`CCollectableTask::FireSubtasks`) fires the enabled subtasks (0x3eebdc) at the
     collectable: a `TextEffect` gets the amount as its text (premium double-cash checks pick the
     shown value); `ChangeSubtaskEnabled` runs; then the task is destroyed (vtable +0x1a8).
* **GiveMoney handler** (`CGameScreen` vf29, 0x5d0494): only if the rules allow earning money;
  `(float)(u32)amount`, doubled under double cash, then `AddCash`. The round cash modifier is not
  applied here (section 1).
* **GiveLives handler** (`CGameScreen::OnGiveLives`, 0x5d06a4, observer at screen +0x248):
  unless game over (screen +0x7de) or screen +0x540/+0x544 == 3, `lives += n` (game data +0x90),
  then the new total goes to the co-op partner (`SOpponentSyncRetrieved`, type 9).
* **GiveMonkeyMoney handler** (`CGameScreen::OnGiveMonkeyMoney`, 0x5d0744, observer at +0x258):
  same gates; `0x5a5898(screen+0x890, n, 1)` credits the profile. No battle state changes.

### ChangeSubtaskEnabled (Vital Supplies)

`CChangeSubtaskEnabledTask` (type 26; ctor 0x568580; factory case 0x3f0178 in `CreateTask`
0x3ef814): `ToEnable` (uint array, +0x1a0) and `ToDisable` (+0x1b8).

* A weapon's `CTargetingFilter` at +0x88 holds the disabled top-level tasks in its list 1
  (+0x20/+0x28) as 24-byte rules `{depth 1, mask 1 << i, 1}`. `CWeaponFactory` vf5 (0x3ec284, at
  0x3ed040) adds one per `DisabledTasks` index (0x53215c). `CWeaponFactory::GetWeaponTasks`
  (0x3ee644) copies the filter, folds in the tower's modifier stack (0x3ee370 on tower +0x1a0)
  and gathers the weapon's top-level tasks (+0xd8) through it.
* **Fire** (vf51, 0x5683f4) on the task's weapon (+0xc8): for each `ToEnable` index,
  `CWeapon::EnableSubtask` (0x532124) removes the first equal rule (`CTargetingFilter::RemoveRule`
  0x4392f8); then for each `ToDisable` index, `CWeapon::DisableSubtask` (0x53215c) appends one
  (`AddRule` 0x4393e8, duplicates allowed). Then the task is destroyed.
* Vital Supplies (`DisabledTasks: [1]`): task 0 is a money box whose collection enables 1 and
  disables 0; task 1 is a lives box that does the reverse. So drops alternate money, lives,
  money, … and a box that expires uncollected changes nothing.

Sim: BTD5-bot `btd5/sim/src/collectable.rs` (`Payout`, `SubtaskToggle`), `weapon.rs` (refill/bank,
`Weapon.disabled`), `tower.rs` (`fire_tasks`), `Sim::{give_money, give_lives, monkey_money}`.
Not ported yet: agent awards, collectable movement, magnet collection, the handlers' game-over and
mode gates, the co-op gate.

## 5. Weapon tasks

* **MultiFire** (`CMultiFireTask::Fire`, 0x575ab8; full trace in `multifire.md`): the fire count comes from the `FireCount`
  stat (modifier vtable +0xa0). When it changes, `AngleIncrement` is rescaled by
  `old × count / (new − 1)` so the spread stays the same width.
* **AreaOfEffect** (`CAreaOfEffectTask::Fire`, 0x565110):
  * Builds a filter: no camo unless the projectile sees camo. Unless `CanHitLead` (+0x1ad) is set, it
    excludes bloon type flags 0x100 (Lead) and 0x1000 (Golden). Full trace in `projectiles.md`.
  * Radius is fixed (+0x19c), or modifier-scaled if +0x1ac is set.
  * Applies the subtasks to every bloon found, up to `MaxTargets`.
* **OverclockTask** (`COverclockTowerTask`, type 30, ctor 0x577304, 0x1b8 bytes; no JSON fields):
  * Fire (vf51 0x577334) finds "GameScreen" and opens "TowerTargetScreen" with the task as its
    target (+0x1a0 = game screen); nothing else happens yet.
  * `CTowerTargetScreen` vf18 (0x5f3e8c), on a tap: candidates from 0x5f3b98 =
    `CTowerManager::FindTowersInCircle(tap, 65)` (0x440e48: `fma(dx,dx,dy·dy) < r²` and the
    manager's filter +0x90) minus towers with +0xf8 set. The nearest with `d² < 4225` (strict,
    first wins ties) is stored at screen +0x1b0, screen +0x1d0 = 1, task +0x1a8 = 1 and task
    +0x1ac = that tower's position. With no candidate the tap does nothing.
  * Update (vf3 0x577470): while +0x1a8 is set it sends `SOpponentOverclock` (co-op, own towers
    only), gathers the enabled subtasks (0x3eebdc) and fires each at +0x1ac (vf 0x198 with
    +0x1b0 as the second argument), then Destroy. The Engineer's subtasks are two
    `TowerModifier`s with `TargetIsWeaponTaskOrigin` (range 20, 60 s: Cooldown/FireDelay ×0.5,
    and TargetRange ×1.25 for a Monkey Village) and an `Effect`.
  * Co-op load / opponent path (0x5d526c): a type-30 task gets +0x1a8 = 1 and +0x1ac = tower
    position + offset.
  * Ported in bot #102 (`Sim::overclock_target`).
  * As a weapon's own task, `CWeapon::Fire` fires it at once at the fire position, so the search
    runs inside the tower update. Weapons built this way: Ice Tower, Arctic Wind, Ring of Fire,
    Monkey Sub pulse and Radioactive, Heli Downdraft and Razor Rotors, Ninja Kiwi pushback,
    Radadactyl planes, the temple freeze, and the abilities Absolute Zero, Glue Strike, Pop and
    Awe, Bloon Annihilation and Ground Zero. Ported in bot #101.
* **EnableWeaponSlot** (`CEnableWeaponSlotTask`, type 23, ctor 0x572038, Fire vf51 0x5720e8):
  CreateTask reads `SlotIndex` (uint, +0x19c, default 0) and `Enable` (bool, +0x199, default 1).
  On fire, the task's tower (+0xd0) slot `SlotIndex` (when below the slot count, +0x1e0 list) gets
  its active flag (+0x10) = Enable; then Destroy (vf 0x1a8). Rocket Storm fires it with
  `RestoreAmmo` (SlotIndex 2, Amount 5) on the rockets weapon, which turns its slot off again with
  `DisableSlotWhenOutOfAmmo` after the fifth volley (`towers-and-timing.md`). Ported in bot #99.
* **ChainTasks** (`CChainWeaponTask`, task type 12, ctor 0x566d98; parsed in `CWeaponFactory::CreateTask` 0x3f2470..0x3f2578):
  * Reads `NumPersists` → +0x1d0 and `NumJumps` → +0x1d4 (int reader 0x381c50), and
    `CutOffDistance` × 0.625 → +0x1d8 (0x7b3d7c). The ctor zeroes all three.
  * Fire (vf51 0x56784c), with the weapon's target bloon (none: Destroy):
    ```
    id (+0x1e4) = NextProjectileID()               // 0x578b18
    subtasks (+0x218) = GetSubtasks(...)           // 0x3eebdc
    state (+0x230) = 0; fade (+0x1f8) = 0.65
    repeat NumPersists: Hit(target, null)
    ```
  * `Hit(bloon, parent)` (0x56746c):
    ```
    if bloon.id not in hit (+0x200 vector):
        each subtask: clone (vf 0x180), add to the task list, Fire at bloon.pos on bloon (vf 0x198)
        if bloon.type < 0x2000: push id into the bloon's ring (+0x214, 20 entries, count +0x264)
        hit.push(bloon.id)
    jumps = parent ? parent.jumps : NumJumps
    if jumps >= 0: push_back node {timer 0, jumps, bloon.pos, bolt sprite} to the list at +0x1a0
    ```
  * Update (vf3 0x567a50): state 0: each node in list order, `timer = dt + timer` (float compare
    with 0.05); above 0.05 it hops and is removed (nodes added during the walk are reached in the
    same walk). No node left: state 1. State 1: `fade -= dt`, and Destroy at <= 0 (the bolt
    sprite's alpha is `fade / 0.65 · 255`, vf55 0x567b80).
  * `Hop(node)` (0x567008): with the weapon gone (+0xc8 null) Destroy. Else:
    ```
    found = FindAllInRange(node.pos, CutOffDistance)      // 0x400bf4; weapon filter + camo rule
    pick = LAST bloon in found not in hit and !WasHitByID(bloon, id)   // 0x449b34
    if pick: draw the bolt; repeat NumJumps: node.jumps -= 1; Hit(pick, node)
    ```
  * So each hop hits one new bloon and starts nodes with `jumps − 1 … jumps − NumJumps` (those
    >= 0). A node with J jumps reaches 2^J bloons, and Chain Lightning (4 persists, 3 jumps) hits
    up to 1 + 4·8 = 33 bloons per bolt, in waves 1, 4, 12, 12, 4 three ticks apart. The Energy
    Beacon (1 persist, 0 jumps) hits only its target: its node hops and finds a bloon, but the
    loop runs 0 times.
  * Ported in BTD5-bot `chain.rs`.

* **CollectCollectables** (`CCollectCollectableTask`, type 27, ctor 0x56a294, 0x1e0 bytes):
  Banana Farmer and Banana Farmer Pro (`Range` 100) and the Bloonchipper's always-on
  `BloonchipperCollect` weapon (`Range` 110); all with `Speed` 300 and `CollectionDelay` 0.5, weapon
  cooldown 0 and `RequiresTargetToFire` false, so they fire every tick.
  * CreateTask (at 0x3f0820): `Range` → +0x1b4 and `Speed` → +0x1b0 (`ReadFloat`, **not** ×0.625),
    `CollectionDelay` → +0x1d4, `EnableSlots` (int list) → +0x1b8, `AnimateOnCollection` → +0x1d0.
    +0x1dc is only zeroed (ctor) and copied (clone 0x56a338); nothing sets it.
  * Fire (vf51 0x56a44c): target (+0x1a8) = the tower's position. 0x56a500 lists the weapon tasks of
    type 13 (collectables) within `Range` of the fire position (0x446cb0: a linear scan of the task
    list, `fma(dx, dx, dy·dy) <= r·r`) and takes the first that is claimable and alive (0x56b948:
    collectable +0x1f2 set, +0xd8 clear) and not `ClickOnly` (+0x1ef). (`ClickOnly` with
    `AllowMagnetCollection` (+0x1f0) would pass only with task +0x1dc, so `AllowMagnetCollection` has
    no effect.) The pick gets +0x1f2 = 0, so no other collector takes it. None: the task ends.
  * Update (vf3 0x56a5ec): ends when its collectable is gone or dead. Else `elapsed (+0x1d8) = dt +
    elapsed`; from `CollectionDelay <= elapsed`: collectable +0x1f1 = 0 (its own movement stops) and
    one pull step (0x56a724): `d = target − pos`, `d /= sqrt(fma(dx, dx, dy·dy))` unless 0,
    `pos = pos + (d·Speed)·dt`; with `r = target − pos` it keeps going while `fma(rx, rx, ry·ry) > 4`
    and `fma(rx, dx, ry·dy) >= 0`, else it snaps onto the target. On arrival: collect (0x56bdfc), the
    tower's collect animation with `AnimateOnCollection` (0x4b6f98), and while a round runs
    (systems+0xf8 +0x34) every `EnableSlots` index below the slot count gets the slot's active flag
    (+0x10) set; then the task ends.
  * `CCollectableTask::Update` (0x56bd3c) runs the lifetime only while +0x1f2 is set, so a banana
    being pulled in never expires, and its movement only while +0x1f1 is set. The ctor sets
    +0x1f0..+0x1f2 to 1.
  * vf53 (0x56a854, the collectable-removed hook): +0x1a0 = 0, dead.
  * Ported in BTD5-bot (collectable positions stay at the fire position there: their own movement
    is not ported yet).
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

End-of-round cash, in `CGameScreen::OnRoundEnded` (vf28, 0x5ce354), when `CanEarnMoney`
(`[screen+0x820]+5`; `screen+0x820` is the game's `CGameRules`, rules+5 = info+0) is set and the
screen mode (+0x544) is not 1:
```
bonus = (rules.MoneyPerRound + (int)((float)event.round + 99.0f)) << doubleCash   // doubleCash: btd5_double_cash SKU owned
AddCash((double)bonus)
```
`event.round` (event +8) is the round object's +0x28 when the event is sent, which is the 1-based
number of the round that just ended: round start (0x431ef8 → 0x431f18) uses `+0x28 + 1`, starting
from `Setup.StartRound` = 0, and `CRoundFactory::Instantiate` (0x3cc554) indexes the round list by
that number directly (`Default.rounds` entry 0 is an empty "Round 0"). So the bonus is $100 after
round 1 and $139 after round 40. No round modifier applies. `MoneyPerRound` is absent from the
normal mode files (0); four special missions set it (see `economy-rounds.md` §3).
See also `economy-rounds.md` §3 for the full round-end order.

Before the cash, with the **Healthy Bananas** premium (`btd5healthybananas`) and screen mode ≠ 3, every
tower of type 0x4000 (Banana Farm) adds `path0 level (+0x190) + path1 level (+0x194) + 1` lives.

When the round ends (end of `CGameScreen::ProcessGame` 0x5c54cc, after the systems update): the round
object's running flag (+0x34) is set, every wave has spawned (`Game::AllWavesSpawned` 0x4312b4 →
0x4ab350: every wave's remaining count is 0), and either the bloon list is empty or
`PauseBetweenRounds` (rules +6) is off. `CEventManager::Dispatch` calls the subscribers at once.

Starting values: the economy setup (0x470ee4) stores `lives = Setup.Health` (+0x90, int) and
`cash = (double)(float)Setup.Money` (+0x98).

Ported: BTD5-bot `btd5/sim/src/{economy,modes,sim}.rs`.

## 8. Prices and selling

`RoundHalfUp` (0x821dec): `f = floor(x); x − f < 0.5 ? f : ceil(x)` (single float; Ghidra shows a
plain `(int)` cast, the disassembly is `frintm` / `fsub` / `frintp` / `fcsel mi`).

The rules object has per-tower-type discounts: type masks at +0x158 and +0x168, factors at +0x160 /
+0x170 (towers) and +0x164 / +0x174 (upgrades). A factor applies as `1 − f` when the tower's type
(+0x108) is in the mask, else 1.

`CGameRules::GetTowerPrice` (0x4b1c30; `manual.csv` previously had the two names swapped):
```
v = ((PriceModifier * d1) * d2) * (float)(u32)BaseCost      // BaseCost: prototype +0x38
v = tower.modifiers.Cost(v)                                 // stack +0x1a0, vtable +0x20
return (int)(RoundHalfUp(v / 5) * 5)                         // fcvtzs
```
`CGameRules::GetUpgradePrice` (0x4b1b84), called by `CTowerManager::UpgradeTower` (0x441010) with
`UpgradePrices[path][level]` (prototype +0x48 + path·0x18, indexed by the path's current level):
```
v = ((PriceModifier * d1) * d2) * (float)(u32)price
v = (float)(u32)RoundHalfUp(v)                               // fcvtzu, ucvtf
v = tower.modifiers.Cost(v)
return (int)(RoundHalfUp(v / 5) * 5)
```
So a Dart Monkey costs 170 / 200 / 215 / 240 on Easy / Medium / Hard / Impoppable (0.85, 1.0, 1.08, 1.2).

Paying: `TryPlaceTower` (0x5ef818) buys when `(double)price <= cash`, stores the price in
`tower+0x19c` and calls `SpendCash`. `UpgradeTower` (with its pay flag) adds the upgrade price to
`+0x19c`. Selling (`CTowerUpgradeScreen_Phone::vf25` 0x730338) pays
`CGameRules::GetSellPrice` (0x4b1cc8) `= (int)(SellPriceModifier * (float)(u32)tower+0x19c)`
with `AddCash`, then removes the tower.

Pop cash details (§1): the bloon's cash multiplier (+0x2b4) starts at 1.0 and `givesCash` (+0x299)
at 1 (`CBloon::CBloon` 0x4485b8). Every damage task sets `+0x2b4 = stack.CashPerPop((float)(u32)+0x2b0)`
(`CBloon::SetCashPerPop` 0x449718; +0x2b0 is 1), so a pop pays the multiplier of the last tower
that damaged it. Pop children start at 1.0; only the carry-over branch of `PopBloon` copies
`(float)(u32)parent+0x2b4`. The float order is `(cashMult * pops) * roundMod` (`fmul`, `fmul`),
then `c + c` for double cash, then the double product.
