# Tower buffs — `CApplyTowerModifierTask` (Monkey Village and others)

Task type 15 (`TowerModifier`). It is fired like any weapon task, finds towers, and changes their
`CModifierStack` (tower +0x1a0, see `modifiers.md`). Port: `btd5/sim/src/tower_modifier.rs` and
the `Sim` methods it names in BTD5-bot.

## Fields (0x378 bytes; ctor 0x56292c, copy ctor 0x564038; factory 0x3ef814 case 0x4efee4)

| JSON | Offset | Read / default |
|---|---|---|
| `Range` | +0x1f0 | float, reader scales 0.625 (base and adjust); 0 |
| `Area` `[w, h]` | +0x1f4/+0x1f8 | doubles → float, scale 1, read only when `Range` is absent |
| rect flag | +0x1fc | 1 when `Area` was read, 0 when `Range` was; unchanged otherwise |
| `PriorityLevel` | +0x318 | int; 0 |
| `TerminateOnUserUpgrade` | +0x1fd | bool; 0 |
| `TerminateOnUserTargetChange` | +0x1fe | bool; 0 (target mode kept at +0x200) |
| `Duration` | +0x1e0 | float; −1 (timer +0x1e4) |
| `ApplyToUserTower` | +0x1ec | bool; 0 |
| `NumPersists` | +0x1e8 | int; −1 = unlimited towers |
| `ModifyNewlySpawnedTowers` | +0x1ed | bool; 1 |
| `ModifyMovingTowers` | +0x1ee | bool; 1 |
| `TargetIsWeaponTaskOrigin` | +0x370 | bool; 0 |
| `CanApplyToUserTower` | +0x371 | bool; no reader found |
| `ReplacesPriorityLevel` | +0x372 | bool; 0 |
| `Modifier` | +0x208 | `CTowerStatModifier::FromJSON` (0x3dbe94), with `TargetingFilter` → +0x320 |
| applied | +0x358 | `std::map<tower*, vector<(group, key)>>` |

`RequiresEmptyPriorityLevel` (in the Village data) is never read. In `Replace` mode (8) the
modifier is reset to a fresh one first. `FromJSON` only writes the keys present, so an `Adjust`
step (Monkey Beacon `TargetRange`, Jungle Drums `FireDelay`/`Cooldown`, …) replaces those pairs
and keeps the rest.

## How it starts: the placement fire

The Village weapon has `SelfTargetMode` None, cooldown 0 and the default `RequiresTargetToFire`,
so `TryEngage` (0x5318fc) never engages it. It starts from the tower's
`PlacementFiringSequence` (tower +0x230, int vector, read by the tower factory):

* `CTowerManager::Add` (0x43ed64) → **0x4b74f4** (`CBaseTower::OnAdded`). After its event
  subscriptions and the slot-enable refresh (0x4b7650), it goes over each slot index in +0x230 that is below
  the slot count. The slot needs a weapon (`CWeaponSlot::GetWeapon` 0x4befc4), and that weapon's
  `DisabledOnTargetModes` (+0x180) must be 0 or miss the tower's target mode (+0x1fc). Then
  `weapon+0xc0 = 0` and **`CWeapon::Fire`** (vf13, 0x53228c). Then `CTowerSpawnedEvent` goes out.
* After an upgrade (`towers-and-timing.md`, step 7): **0x4b7320** does the same loop.
* `SetTargetMode` (0x4b72a0, mode, refire) stores the mode and, with refire, does the same loop.

Shipped towers with a sequence: Monkey Village, Meerkat Spy (+Pro), Bloonberry Bush (+Pro), Portable
Lake (+Pro), Pontoon (+Pro). `CWeapon::Fire` still checks `TaskLimit` (+0x80, −1 = none) against
the live-task count (+0x78), and +0x11c/+0x120.

## Start (vf51 0x563b58)

1. Store the tower's target mode when `TerminateOnUserTargetChange`; set the position (vf 0x58)
   to the tower's (vf 0x108) unless `TargetIsWeaponTaskOrigin` (then the fire position).
2. Subscribe to `CTowerUpgradedEvent` (if +0x1fd), `CTowerSpawnedEvent` (if +0x1ed),
   `CTowerMovedEvent`, `CTowerRemovedEvent`.
3. `ApplyToUserTower`: Apply(own tower).
4. Search the tower manager's list, in list order, through the task's filter:
   * circle (0x440e48): `fma(dx, dx, dy·dy) < r²`, **strict**, with `r = taskStack.TargetRange(Range)`;
     the task's stack (+0x170) is the tower's, copied when the weapon fired;
   * rect (0x440c94): `|dx| <= (w·0.5)` and `|dy| <= (h·0.5)`, compared in double.
5. For each found tower other than its own: Apply(tower), then Apply on each of its aircraft
   (+0x118). Stop once the count (+0x1e8) is 0.

## Apply (0x562c1c), Remove (0x5634c0), Terminate (0x56319c)

* **Apply:** nothing when the count is 0.
  * Level 0: set the tower's dirty flag (+0x1c8) and its aircraft's, and record `(0, 0)`.
  * Level > 0: with `ReplacesPriorityLevel`, `ClearGroup(level)` (0x4bc348) first. Then
    `key = AddModifier(stack, modifier, level)` (0x4bc0f0), and record `(level, key)`.
  * Then fire the task's subtasks at the tower (0x563074), and decrement a positive count.
* **Remove:** only if the tower is recorded. Level 0 sets the dirty flags again. Level > 0 runs
  `RemoveModifier(stack, group, key)` (0x4bc210) for each record. Then the tower is erased from the map.
* **Terminate:** Remove for every recorded tower, then clear the map. Every terminate is followed by
  Finish (vf 0x1a8, which sets +0xd8).

## Range test (0x56337c)

The own tower always passes when `ApplyToUserTower` is set. Otherwise:

* circle: `fma(dx, dx, dy·dy) <= r²` (inclusive, unlike the search);
* rect: the same test as the search.

`dx`, `dy` = tower − task position.

## Update and events

* **vf3 (0x563edc):** if `Duration > 0`: `timer += dt`; at `Duration <= timer`, Terminate and
  Finish. With `TerminateOnUserTargetChange`, a tower target mode different from +0x200 also ends it.
* **Upgraded (vf58 0x56315c):** the event's tower is its own and +0x1fd is set → Terminate and Finish.
  The upgrade's weapon refresh then fires the new task. The Village data sets this flag, so every
  upgrade swaps the task, and the new one goes to the end of the task list.
* **Spawned (vf59 0x563308):** for a tower that is not its own, test it with the range test
  (an aircraft uses its pad, +0x3d0) and with the filter (on the tower itself). If both pass:
  Remove, then Apply. Aircraft go through the same `Add` (`CAircraftManager::vf2` 0x3fcff4).
* **Removed (vf60 0x56369c):** its own tower → Terminate and Finish. The tower is erased from
  the map without being undone. If the map is now empty and `TargetIsWeaponTaskOrigin` is set,
  Terminate and Finish.
* **Moved (vf61 0x5637d8):** with +0x1ee, Apply if the range test and the filter pass, else Remove
  (Crucible plinth logic on the other branch).

## `ApplyTowerBuffs` (0x44026c) and the merge (0x43fc84)

`CTowerManager::Update` calls this for a dirty tower before its `Update` (`game-loop.md` §5):

```
ClearGroup(stack, 0)
acc = CTowerStatModifier()                       // ctor 0x4bb528
p = tower.isAircraft (+0xf8) ? tower.parent (+0x3d0) : tower
for task in weaponTaskList:                      // all tasks, in list order
    if task is CApplyTowerModifierTask and not finished (+0xd8)
       and RangeTest(task, p) and task.PriorityLevel == 0:
        acc = Merge(acc, task.modifier)
if weaponTaskList not empty: AddModifier(stack, acc, 0)
tower.dirty = 0
```

The filter is not checked here. A trivial modifier is added whenever any weapon task exists.
For each stat, `Merge(a, b)` takes `a`'s pair when `|a.f(100) − 100| > 0.01` (float), else
`b`'s when that holds, else the default. Only these stats are merged:

| Stat | Field | Getter |
|---|---|---|
| Cost | +0x08 | vt+0x20 |
| TargetRange | +0x10 | +0x28 |
| FireDelay | +0x18 | +0x30 |
| Cooldown | +0x20 | +0x38 |
| AbilityCooldown | +0x30 | +0x48 |
| CashPerPop | +0x28 | +0x78 |
| PoppingPower | +0x58 | +0x80, `fcvtzu`, then `(float)(int − 100)` |

For `CanTargetCamo` (+0x9c/+0x9d) and `CanPopAllBloons` (+0x9e/+0x9f), the first one whose override
byte is set wins. **Buffs never stack:** for each stat, the earliest live task in the
list that changes it wins.

Upgrade prices read the tower's stack (`GetUpgradePrice` 0x4b1b84), which is how the Village's
`Cost [0.9, 0]` gives 10% off upgrades in its radius.
