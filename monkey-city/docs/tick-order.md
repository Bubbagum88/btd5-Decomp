# Tick order: Monkey City vs BTD5 (Android 1.13)

Addresses are image offsets of the Android 1.13 `libnative.so` (Ghidra − 0x100000). BTD5 references
are Android 4.8, from [btd5/docs/mechanics/game-loop.md](../../btd5/docs/mechanics/game-loop.md).
Read from the Ghidra decompile; the sort thresholds and comparator offset were checked in the
disassembly.

## 1. Systems update — `CGameSystemPointers::Update` (0x6a1b08)

`CGameScreen::ProcessGame` (0xadd3bc) calls it once per step with dt from `CGameScreen+0x610`.

```
bloonManager.Update(t)          // +0xE0  vf5 0x7097cc
weaponTaskManager.Update(t)     // +0xE8  vf5 0x775a58
towerManager.Update(t)          // +0xF0  vf5 0x76e8a0
RoundManager::Update(+0xF8, t)  //        0x767e1c -> 0x84395c
aircraftManager.Update(t)       // +0x108 vf5 0x76e8a0 (same code as towers)
BloonAbilityList::Update(+0x218, t)  //   0x705cf0: ability->vf2(t), index walk
```

Differences from BTD5 (0x39fc80):

| | BTD5 4.8 | Monkey City 1.13 |
|---|---|---|
| Bloon ability list | `systems+0x1D0` | `systems+0x218` (`CBloon` destructor calls `BloonAbilityList::RemoveForBloon` 0x705df0 on it) |
| `CWeaponTaskManager::ClearDeadTargets` at the end | yes (0x446c58) | **none** |
| Round manager skip flag | `[systems+0x188]+0xF0` | `[systems+0x1B0]+0x178` |
| Game data (clock) pointer | `systems+0x188`, clock double `+0x18`, run flag `+0x20` | `systems+0x1B0`, clock double `+0x10`, run flag `+0x18` (`GameData::AdvanceClock` 0x7f3a34) |

With no `ClearDeadTargets`, a projectile's target pointer (`+0x280` in BTD5) is not nulled when its
bloon is popped or leaks. (The function exists, 0x775e60, but only the clean-up of a battle, 0x6a1a60, calls it.) What the projectile does with it then was not traced.

## 2. Weapon tasks (0x775a58)

Same as BTD5: iterating flag `+0x40`; for each task, if dead (`+0xD8`) untrack from its weapon
(`+0xC8`, 0x8eaca4), delete and erase, else `task->vf3(t)`; then append the pending list
(`+0x28/+0x30`).

## 3. Bloons (0x7097cc)

Same shape as BTD5 0x402278: store dt at `+0x28`; delete every bloon in the deferred list
`+0x30D0/+0x30D8`; then per bloon in list order: `HasReachedEnd` (0x77ab94: `distance +0x310 >=
path length`) → `CBloonEscapedEvent`, remove; else `Update(t)`; if popped (`+0x298`) → children
(0x809024, 0x808da8), and each child with bit 3 of `+0x27D` gets status 0x800 (0x879ef8); pop sound
(MOAB-class or not); if `+0x278` → 0x809c04. The deferred list and the child status step are not in
the BTD5 summary in `bloons.md`; whether BTD5 has them was not re-checked.

## 4. Towers and aircraft (0x76e8a0)

Same structure as BTD5 0x4403dc, with the member offsets shifted:

```
changed = false
for each {time, tower} in delayed list (+0x58):
    if time < 0 or clock < time: 0x87a0a4(tower)     // (tower+0x140)->vf3 if set
    else: this->Add(tower); detach tower+0x140; children (tower+0x108) to aircraft manager;
          erase; changed = true
for each tower in list order (+0x08):
    if tower+0x1B8 (buffs dirty): ApplyTowerBuffs(this, tower)     // 0x76e738
    tower.Update(t)                                                // vf3
    if tower+0x1C8 (MC only): b = 0x707df0(bloonManager)
        if b and dist²(b, tower) < (tower+0x1CC)²:
            tower+0x16B = 1; 0xbe19f4(systems+0x1D0, tower); 0x87a6d0(25.0, b, 0, 0)
            if no other tower has +0x1C8 and [systems+0x1B0]+0x180 == +0x188:
                CLostGameEvent
    if tower+0x16B (removed):
        CTowerRemovedEvent; CBaseTower::Release (0x878770: +0xEC -= 1); tower->vf49; erase
CTowerManager::DeleteReleasedTowers (0x76dfd4): owned list +0x78, refcount +0xEC < 1
flush = +0xC8; +0xC8 = 0
for each tower in pending (+0x40): [if flush: this->Add(tower)]; if +0x1B8: ApplyTowerBuffs
if flush: pending.clear(); changed = true
for each tower in list +0x28: if +0x1B8: ApplyTowerBuffs
if changed or byte +0x71: SortTowers (0x770c04)
```

The `+0x1C8` block is new in Monkey City. It is the **Monkey Engineer cage**:
`MonkeyEngineerCage.tower` is the only tower with `KillOnBloonContact: true` and
`BloonKillRadius: 30.0`. The tower parser reads them into the template at +0x1C8 (bool reader
0x66f7bc, at 0x6e515c) and +0x1CC (float reader 0x66e8bc, at 0x6e51ac); `CTowerFactory::vf6` copies
both to each new tower (0x6e7fa8..0x6e7fb4). Each tick, after the cage's own update:

* `b = CBloonManager::FindFirstOnScreen` (0x707df0, below). Only this one bloon is tested.
* Contact: `(bx − tx)·(bx − tx) + (by − ty)·(by − ty) < r·r` with separate `fmul`/`fadd`
  (0x76ec14..0x76ec4c), x/y from vf34/vf35.
* On contact: cage +0x16B = 1 (removed; `CTowerRemovedEvent` and erase follow in the same loop
  iteration), a break effect (0xae19f4 on `systems+0x1D0`, sprites only), and
  `CBloon::TakeDamage(b, 25.0, 0, 0)` (0x77a6d0, `fmov s8, #25.0` at 0x76eb8c).
* If no other tower in the list has +0x1C8 set and the vector `[systems+0x1B0]+0x180..+0x188` is
  empty: `CLostGameEvent` (words 6, 4, 3, 3, 1). What that vector holds was not traced.

**`CBloonManager::FindFirstOnScreen` (0x707df0)**, checked in the disassembly: grid A cells
(`manager+0x70`, cell `col·0x100 + row·0x10`, 24 columns × 16 rows, column-major), then the off-grid
list (`+0x3070`). With no best yet, take the first eligible bloon of a list; with a best, take the
first bloon that is better and eligible, then leave that list. Better: distance (+0x310) greater, or
equal distance and RBE (`SBloonInfo+0x3C`, 0x779c6c) greater unsigned. This is BTD5 `FindFirst`
(0x3ff9fc) without the range test. Eligible: not popped (+0x298), bloon +0x294 == 0 (set to 1 by
`CTrapBloonTask` and `CReturnToSenderMovement`), +0x295 != 0 (1 from the constructor; what clears it
was not traced), and `CTargetingFilter::Matches(manager+0x30, bloon)` (0x76cc48; the filter's rules
were not traced). Read as one `ldrh [bloon+0x294]`: `>= 0x100` and low byte 0.

Offset map (BTD5 → MC): removed flag `+0x184` → `+0x16B`; buffs dirty `+0x1C8` → `+0x1B8`; stat
modifier `+0x1A0` → `+0x198`; refcount `+0xFC` → `+0xEC`; type flag `+0x108` → `+0xF8`; children
vector `+0x118` → `+0x108`; delayed-update object `+0x150` → `+0x140`.

## 5. Tower order — `CTowerManager::SortTowers` (0x76eee8 → 0x770c04)

The same libc++ `std::sort` as BTD5: lengths ≤ 5 use sorting networks, `len·8 <= 0xF7` (≤ 30)
insertion sort, 5-point pivot from `len·8 >= 0x1F39` (1000). Comparator, inlined, type flag
`ldr [tower,#0xF8]`:

```
less(a, b):
    if a.typeFlag != b.typeFlag:
        if a.typeFlag in {0x100000000000, 0x200000000000, 0x400000000000, 0x800000000000}: return true
        if b.typeFlag in {same set}: return false
    return a.y < b.y        // *vf35 (+0x118)
```

The four flags are PortableLake, PortableLakePro, Pontoon, PontoonPro (bits 44–47,
[flag-tables.md](flag-tables.md)), the same towers as BTD5's bits 28–31. Besides the end of
`Update`, `SortTowers` runs when `+0x71` is set.

Ported: BTD5-bot `monkey-city/sim/src/battle/tick.rs` (sort) and `battle/cage.rs` (cage check).
