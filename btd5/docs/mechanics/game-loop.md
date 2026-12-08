# Game loop: the per-tick systems update (Android 4.8)

Build: Android 4.8. Addresses are image offsets (Ghidra − 0x100000). Source: Ghidra decompile and
the `objdump` disassembly of `libnative.so`. Everything here was read from code; open points are listed
at the end.

## 1. Where the tick comes from

`CGameScreen::ProcessGame` (0x5c54cc) runs once per fixed step. It builds a small time struct on the
stack (first field: `float dt` from `CGameScreen+0x7D0`, = 1/60, see `bloons.md`) and calls, in order:

1. `CGameSystemPointers::Update(systems, &time)` (0x39fc80), `systems = CGameScreen+0x158`
2. `CMap::Update` (0x4574c4, `CGameScreen+0x818`; forwards to `[map+0x38]` 0x55efe4),
   `GameData::AdvanceClock` (0x465be8, `CGameScreen+0x830`: if byte `+0x20` is set,
   `double +0x18 += (double)dt`; this is the clock the tower manager's delayed list compares with),
   `(CGameScreen+0x888)->vf3`
3. then round-end / game-over checks (not covered here).

Every `Update` below gets the same `&time` pointer; "dt" means its first field.

## 2. The systems object: `CGameSystemPointers`

RTTI class `CGameSystemPointers` (vtable 0xb02e98, base `IBasePointers`). It is built once in the game
constructor (`CBloonsTD5Game`, call at 0x384ee0) by `CGameSystemPointers::CGameSystemPointers`
(0x39f084), which stores the already-built managers. Slots verified in the disassembly (register and
stack argument order at 0x384e68–0x384ee0, stores at 0x39f20c–0x39f24c):

| Offset | Object | Built by | Per-tick call |
|---|---|---|---|
| `+0xE0` | `CBloonManager` (0x30f0 bytes) | 0x3ff4f8 | vf5 = `CBloonManager::Update` 0x402278 |
| `+0xE8` | `CWeaponTaskManager` (0x48 bytes) | 0x44669c | vf5 = `CWeaponTaskManager::Update` 0x4467a8 |
| `+0xF0` | `CTowerManager` (0xf0 bytes) | 0x387dac (\*) | vf5 = `CTowerManager::Update` 0x4403dc |
| `+0xF8` | round manager (0x68 bytes, no RTTI) | 0x4310c0 | `RoundManager::Update` 0x43142c |
| `+0x100` | `CPathManager` | 0x559244 | none |
| `+0x108` | `CAircraftManager` (derives `CTowerManager`) | 0x3fc78c | vf5 = 0x4403dc (same code as towers) |
| `+0x188` | game data (`CGameScreen+0x830`, set at 0x5c1480 / 0x5c193c) | | none |
| `+0x190` | `CGameRules` (`CGameScreen+0x820`, set at 0x5c1124) | `CGameRuleFactory` | none |
| `+0x1D0` | bloon ability list (0x20 bytes, no vtable) | 0x3fdcb4 | `BloonAbilityList::Update` 0x3fdcd8 |

(\*) Ghidra labels 0x387dac `CTowerTargetingFilter::CTowerTargetingFilter`, but it writes
`vtable_CTowerManager` at +0 and builds an embedded `CTargetingFilter` (vtable `CTowerTargetingFilter`)
at +0x90. The object is a `CTowerManager`; `CAircraftManager::CAircraftManager` calls the same
function first, then overwrites the vtable.

Cross-checks: `CProjectile` (0x57a49c) and `CTowerManager::ApplyTowerBuffs` (0x44026c) both reach the
weapon tasks through `systems+0xE8`; `CBloon::~CBloon` removes its abilities through
`[bloon+0x370]+0x1D0`.

## 3. Tick order — `CGameSystemPointers::Update` (0x39fc80)

```
bloonManager.Update(t)            // +0xE0  0x402278
weaponTaskManager.Update(t)       // +0xE8  0x4467a8   projectiles and every other CWeaponTask
towerManager.Update(t)            // +0xF0  0x4403dc   towers (fire -> new tasks)
RoundManager::Update(+0xF8, t)    //        0x43142c   waves -> spawn bloons
aircraftManager.Update(t)         // +0x108 0x4403dc   Monkey Ace / Heli Pilot aircraft
BloonAbilityList::Update(+0x1D0,t)//        0x3fdcd8   boss / special bloon abilities
weaponTaskManager.ClearDeadTargets()  //    0x446c58
```

So **weapon tasks (projectiles) update before towers**. A projectile a tower creates in tick N is
pushed straight onto the task list (the manager is not iterating then) and moves first in tick N+1.
Bloons spawned by a wave in tick N first move in tick N+1 (the bloon manager already ran).

## 4. `CWeaponTaskManager` (`+0xE8`)

Layout: `+0x08/+0x10/+0x18` task vector (begin/end/cap), `+0x20` set by vf7 (0x446fac),
`+0x28/+0x30/+0x38` pending vector, `+0x40` byte "iterating".

**`Update` (vf5, 0x4467a8):**
```
iterating = 1
for each task in list order (index walk, list may shrink):
    while task.dead (+0xD8 byte):
        if task.weapon (+0xC8): CWeapon::UntrackTask(weapon, task)   // 0x5320c8
        delete task (vf1); erase it from the list
    task.Update(t)                                                    // vf3 (+0x18); CProjectile 0x579dc4
iterating = 0
for each task in pending: ObjectManager<CWeaponTask*>::Add(task)       // 0x446890: push_back
pending.clear()
```
A task flagged dead in tick N is deleted (and leaves its weapon's live-task count) at the start of the
weapon-task update in tick N+1, before the next task in the list updates.

**`Add` (vf2, 0x4469a0):** if `task.weapon` is set, `CWeapon::TrackTask(weapon, task)` (0x531f48: push
onto the weapon's std::list at `+0x68`, count `+0x78`, the count `CWeapon::Fire` compares with the
max at `+0x80`). Then, if iterating, append to pending; otherwise push_back on the main list.

**`Remove` (vf3, 0x446aec):** if iterating, call `task->vf53` (+0x1a8) instead (deferred); otherwise
untrack from the weapon and erase the first matching entry.

**`ClearDeadTargets` (0x446c58):** for each task whose dead byte is 0: `ref = task->vf56()` (+0x1C0),
then `Bloon::ClearRefIfGone(ref)` (0x403450): if `ref` and `*ref` are non-null and the bloon is popped
(`+0x298`), has reached the end (`CBloon::HasReachedEnd`) or is marked removed (`+0x278 != 0`),
`*ref = 0`. vf56 returns `&this->+0x280` for `CProjectile`, `CRBELimitedProjectile` and `CHarpoon`
(0x573694; `+0x280` is the target bloon passed to `CProjectile::FireAt`), `&+0x1B8` for
`CMultiFireTask` (0x57643c), and null for most other tasks (0x5600f0). Overrides also exist for
`CBloonSpawnedEventWeaponTask` (0x566370), `CRandomFireTask` (0x57cbd4) and `CTimerFireTask` (0x5841ec)
(not read).

## 5. `CTowerManager` (`+0xF0`) and `CAircraftManager` (`+0x108`)

`CTowerManager` derives from `ObjectManager<CBaseTower*>`; towers live in the vector at `+0x08/+0x10`.
Other members used by the update: `+0x20` systems pointer, `+0x28` list (vf8 0x43f594 pushes),
`+0x40/+0x48` pending-add list, `+0x58/+0x60` delayed list of `{float time, tower}`,
`+0x78/+0x80` owned towers (refcounted), `+0xC8` byte "flush pending", `+0xD0` a tower pointer
cleared when that tower is freed.

**`Update` (vf5, 0x4403dc):**
```
changed = false
for each {time, tower} in delayed list (+0x58):
    if time < 0 or now < time:                       // now = double at [systems+0x188]+0x18
        if not tower.removed (+0x184): 0x4b7d88(tower)   // calls (tower+0x150)->vf3 if present
        else: fire CTowerRemovedEvent; detach tower+0x150; drop the tower's children
              (vector tower+0x118) from the aircraft manager's delayed list; tower->vf48; delete; erase
    else: this->Add(tower) (vf2); detach tower+0x150; for each child (tower+0x118):
              aircraftManager.Add(child), drop it from the aircraft manager's delayed list;
          erase; changed = true
for each tower in list order:
    if tower+0x1C8 (buffs dirty): CTowerManager::ApplyTowerBuffs(this, tower)   // 0x44026c
    tower.Update(t)                                     // vf3 = CBaseTower::Update 0x4b7da0
    if tower.removed (+0x184):
        fire CTowerRemovedEvent; CBaseTower::Release(tower) (0x4b67d8: +0xFC -= 1); tower->vf48; erase
for each owned tower (+0x78) with refcount +0xFC <= 0: delete it, erase (clear +0xD0 if it matches)
flush = +0xC8; +0xC8 = 0
for each tower in pending (+0x40): [if flush: this->Add(tower)]; if +0x1C8: ApplyTowerBuffs
if flush: pending.clear(); changed = true
for each tower in list +0x28: if +0x1C8: ApplyTowerBuffs
if changed: CTowerManager::SortTowers                      // std::sort, see below
```
`ApplyTowerBuffs` (0x44026c) rebuilds a tower's stat modifier (`tower+0x1A0`) from every live
`CApplyTowerModifierTask` in the weapon-task list that accepts the tower, then clears `+0x1C8`.

**`Add` (vf2, 0x43ed64):** push_back on the tower vector (0x392bf4), push_back on the owned list
(`+0x78`), 0x4b74f4(tower), dispatch `CTowerSpawnedEvent`. It does not sort.

**Tower order — `CTowerManager::SortTowers` (0x440a44).** `std::sort` (libc++ introsort, 0x4428b4:
n ≤ 5 sorting networks, n < 31 insertion sort 0x443a54, else introsort) of the tower vector with:
```
less(a, b):
    if a.typeFlag != b.typeFlag:                       // uint64 at tower+0x108
        if a.typeFlag in {0x10000000, 0x20000000, 0x40000000, 0x80000000}: return true
        if b.typeFlag in {same set}: return false
    return a.y < b.y                                   // vf35 -> &tower+0xB4 (position is +0xB0/+0xB4)
```
Called after a local placement (`CInGameTowerSelectionScreen::vf18`, call at 0x5df15c), after a
co-op partner builds a tower (`CGameScreen::vf53` 0x5d47a8, `SOpponentBuiltATower`, call at 0x5d4b30),
from 0x5c13d8 (call at 0x5c149c) and 0x5ee480 (call at 0x5ee7bc), and at the end of `Update` when
something was added. **Towers
therefore update in this order: the four special type flags first, then by ascending y (top of the
screen first), not in placement order.**

The type flag at `tower+0x108` is the tower `Type` (tower factory category 5, `1 << index`; the same
value `CTowerFactory` lookup 0x390d24 takes to find the `STowerInfo`). The comparator tests it with
`ror(type − 0x10000000, 28) ≤ 7` and bit mask `0x8b` (0x4429d0), i.e. exactly these four 64-bit values:

| flag | tower |
|---|---|
| 0x10000000 | PortableLakePro |
| 0x20000000 | PortableLake |
| 0x40000000 | PontoonPro |
| 0x80000000 | Pontoon |

So Portable Lakes and Pontoons (the water platforms other towers are placed on) always update before
every other tower. Among them, and among all other towers, order is by `y`. `std::sort` is not stable: towers with equal keys keep an order
that depends on the libc++ algorithm, so a bit-exact port has to use the same algorithm.

`CAircraftManager` uses the same vf5; its vf2 (0x3fcff4) adds the tower and then calls 0x4b4ba8 with
the tower position minus 15 in y.

## 6. Round manager (`+0xF8`)

`RoundManager::Update` (0x43142c): if the byte at `[systems+0x188]+0xF0` is 0 and the current
`CRound` (`+0x08`) is set, `CRound::Update` (0x4ab4c4): `CBloonWave::Update` (0x52cb1c) for each wave
in order. The current round number is `+0x28` (`bloons.md`). `CRound` objects come from
`CRoundFactory::Instantiate` (0x3cc554, constructor 0x4ab26c).

## 7. Bloon abilities (`+0x1D0`)

A plain vector (`+0x08/+0x10/+0x18`) of `CBloonAbility*`. `CBloonAbility` (constructor 0x5339f0):
`+0x08` owner bloon, `+0x10` systems, `+0x18` int type.
`CBloonFactory::CreateAbilities` (0x3b9a64), called from `CBloonFactory::Instantiate` when the
bloon's ability mask (`bloon+0x288`) is non-zero, creates one per bit and adds it with
`BloonAbilityList::Add` (0x3ba5ec):

| Bit / type | Class |
|---|---|
| 1 | `CSpawnBloonAbility` |
| 2 | `CStunTowersAbility` |
| 4 | `CSlowTowersAbility` |
| 8 | `CShieldAbility` |

Per tick `BloonAbilityList::Update` (0x3fdcd8) calls `ability->vf2(t)` for each entry (index walk).
`CGameScreen::vf19` (render) calls vf3 (0x3fdd2c) and vf4 (0x3fdd78) on each. `CBloon::~CBloon`
calls `BloonAbilityList::RemoveForBloon` (0x3fde40: delete and erase every entry whose owner is the
bloon). `BloonAbilityList::GetByType` (0x3fdecc) collects entries of one type (the boss health bar,
0x4cc280, asks for type 8 = shield). 0x3fddc4 deletes every entry (game reset).

## 8. Bloon speed: `CGameRules+0x20` = `SpeedModifier`

`systems+0x190` is the `CGameRules` instance of the current mode (`CGameRuleFactory::Instantiate`
0x3bf074 → constructor 0x4b1174, which copies `SGameRulesInfo+0x1C` to `+0x20`).
`CGameRuleFactory::Create` (0x3bc1d4) reads the `"SpeedModifier"` key of the mode's `"Rules"` into
`SGameRulesInfo+0x1C`. So

```
Game::RoundSpeedBonus(rules, round) = max(1, ((round - 85) / 115) * 6.6) * Rules.SpeedModifier
```
(float, operation order as in 0x4b19cc: `(float)round + -85`, `/ 115`, `* 6.6`, `fmax 1`, `* rules+0x20`).
Values in the game data: `Default.mode` 0.0, `Easy` 0, `Medium` 0.05, `Hard` 0.125, `Impoppable` 0.25.
With `SpeedModifier = 0` the bonus is 0 at every round.

## Open questions

- ~~Rule file merging~~: answered in [money-and-rules.md](money-and-rules.md) §6.
- ~~Sort type flags~~: answered above (Portable Lake / Pontoon, tower category 5).
- Meaning of the `[systems+0x188]+0xF0` byte that stops wave updates, and of the delayed tower list
  (`+0x58`; it compares against game time, probably co-op).
- `CGameRules+0` is 1.0, or 2.0 when a flag at `[[factory+0x38]+0x58]+0x2C` is clear (0x3bf074); use not
  traced.
