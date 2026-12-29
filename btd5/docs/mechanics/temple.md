# Temple of the Monkey God — `CSacrificeTask` (Android 4.8)

Addresses are image offsets. Read from the Ghidra decompile and checked against the disassembly where
floats matter.

## Where it runs

The 4/x upgrade ("Temple Of The Monkey God", `UpgradeDefinitions/SuperMonkey.upgrades`) puts
`Temple.weapon` in slot 7, `EvilTemple.weapon` in 8, `TempleSacrifice.weapon` in 9 and the tier weapons
in 10–34, and replaces `PlacementFiringSequence` with `[9]`. Step 7 of the upgrade commit
(`towers-and-timing.md`, 0x4b7320) refires the placement sequence, so slot 9 fires once, right after the
upgrade. Its single task is `Sacrifice` (task factory 0x3ef814, case 0x3efa90: 0x1b8 bytes, reads
`SpriteFile` → a compound sprite at +0x1b0, here `SuperMonkeyTempleSpawn.json`).

| tier slots | weapons | sacrificed tower types (`tower+0x108`) | task total |
|---|---|---|---|
| 10–14 | `templeExplosion1..5` | BombTower 0x40, MortarTower 0x8000 | +0x19c |
| 15–19 | `templeFreeze1..5` | IceTower 0x80 | +0x1a0 |
| 20–24 | `templeGlue1..5` | GlueGunner 0x100 | +0x1a4 |
| 25–29 | `templeSharp1..5` | any other type | +0x1a8 |
| 30–34 | `templeWind1..5` | MonkeyApprentice 0x1000, WizardLord 0x1000000000000 | +0x1ac |

## Fire (vf51 0x581634), args (x, y) = the tower position

```
task.vf 0x58()                                        // sprite placement (vf55 0x5815d8)
weapon = task+0xc8 ; temple = task+0xd0
if !weapon or !temple or !temple+0x148: Terminate (vf 0x1a8); return
for every weapon slot of temple (+0x1e0 vector): slot.active(+0x10) = 0
r = temple.ModifierStack.TargetRange(weapon.TargetRange +0x170)      // stack vf 0x28
list = CTowerManager::FindTowersInCircle(x, y, r, towerManager, out)   // 0x440e48
for t in list (manager order), skipping temple itself:
    if t+0x135 and !t+0x136 and t.owner(+0x2f4) == temple.owner:
        task[category(t.type)] += t.spent(+0x19c)                       // table above, u32 adds
        fire the task's subtasks (GetSubtasks 0x3eebdc) at t's position // Effect only: shockwave, lightning
        t.removed(+0x184) = 1                                           // no sell cash
SkipSpawnAnimation(task)                                                 // 0x581960, always
```
`FindTowersInCircle` (0x440e48): for each tower of the manager's +0x8 vector,
`fmadd(px − x, px − x, (py − y)²) < r*r` (strict, r squared first with `fmul`), then the manager's
targeting filter at +0x90 (`CTargetingFilter::Matches` 0x43920c). The sacrificed towers' own children die
through the parent-removed rule (`create-tower.md`).

`SkipSpawnAnimation` (0x581960): every actor of type 2 in the compound sprite, then the sprite's own
timeline, is reset (0x84bcf4) and seeked to `duration − 0.005` (0x84c83c).

## Update (vf3 0x581df8)

```
if sprite: sprite.Update ; if sprite.timeline(+0x178) and timeline+0x70 != 0: return  // still playing
ApplySacrifice(task) ; Terminate
```
**Assumed:** since the timeline was seeked to 0.005 s before its end, it ends on the first `Update`
(dt = 1/60), so the tiers switch on in the tick after the upgrade. The timeline's finished flag (+0x70)
was not traced.

## ApplySacrifice (0x581a34)

```
tier(v) = v == 0 ? none : v <= 1500 ? 0 : v <= 4000 ? 1 : v <= 10000 ? 2 : v <= 30000 ? 3 : 4
count = 0
for (total, base) in (+0x19c,10), (+0x1a0,15), (+0x1a4,20), (+0x1a8,25), (+0x1ac,30):
    if tier(total) != none: slots[base + tier].active = 1 ; count += tier + 1
slots[7].active = 1                                     // Temple.weapon
if slots[19].active: slots[18].active = 1               // Freeze 5 also turns on Freeze 4
w7 = slots[7].weapon
if w7:
    m = CTowerStatModifier() ; m.Damage = [1.0, (float)count]        // +0x68 / +0x6c
    CWeapon::SetShotModifier(w7, every = 1, m)                       // 0x532240, map +0x128
    w7+0x168 = count
if task's modifier stack (+0x170) says ActiveWeapon slot 8 (vf 0xd8, default false):
    slots[8].active = 1 ; dispatch CTowerAddedManualWeaponEvent{tower, weapon}   // Evil Temple
for s in 9 .. slotCount−1: if !slots[s].active: CWeaponSlot::ClearWeapon (0x4bef08)
```
* The boundaries are inclusive: $1500 spent is tier 0 (slot +0), $1501 is tier 1.
* Only one tier weapon per category is on: the highest reached. The one exception is Freeze, where tier 5
  also keeps tier 4 on.
* `count` is the sum of `tier + 1` over the categories sacrificed (0..25). The Temple's main weapon gets
  `Damage + count` on every shot: `SetShotModifier` with N = 1 puts the modifier in the weapon's
  "every N shots" map, which `CWeapon::Fire` (0x53228c) applies when `shotCount % N == 0`.
* Slot 8 (`EvilTemple`, an ability) is on only when a modifier enables it: the Super Monkey Lair specialty
  (`SpecialtyDefinitions/SuperMonkeyLair.json`, `ActiveWeapon [[8, true]]`).
* Slots 0–6 keep their weapons but stay inactive. Slot 9 (the sacrifice) and every tier not reached are
  deleted, so later upgrades cannot sacrifice again (their placement refire finds no weapon in slot 9).
* The totals live on the cloned task and start at 0 on every fire.

## Shot modifiers in `CWeapon::Fire` (0x53228c)

Before the shot count (+0x120) goes up, `Fire` copies the tower's modifier stack (tower +0x1a8,
+0x1c0) and, for each entry of the weapon's shot-modifier map (+0x128, `std::map<u32,
CTowerStatModifier>`, so ascending N), adds the modifier to group 0 of the copy
(`AddModifier` 0x4bc0f0) when `count == (count / N) · N` (N = 0: only at count 0). Every task
of that shot gets the copy (task +0x170). `SetShotModifier` (0x532240) assigns `map[N]`. The
Temple's N = 1 entry therefore adds `Damage + count` to every shot.

Ported in BTD5-bot (`Sim::sacrifice`, `Tower::apply_sacrifice`, `Weapon::shot_modifiers`). Task type
17 is `Sacrifice` ([flag-tables.md](../flag-tables.md)).

## Not traced
The tower manager filter at +0x90; whether `+0x135`/`+0x136` are exactly "placed" / "being dragged"
(they gate the sacrifice, the lake tower list and `CChangeTerrainTask`).
