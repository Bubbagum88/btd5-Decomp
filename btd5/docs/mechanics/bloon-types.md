# Bloon types, damage types, statuses, camo and regrow (Android 4.8)

Sources: the flag tables (`docs/flag-tables.md`, from `tools/flag_tables.py`), `CBloon::TakeDamage`
(0x449754), `CBloon::ApplyStatus` (0x448c9c), `CRegenStatusEffect` / `CCamoStatusEffect`,
`CBloonManager::Update` (0x402278), `CBloonManager::RegrowBloon` (0x402560), and the `.bloon` / `.rounds` data.

## Name → bit tables

JSON names become bits through `CFlagStringConvertor` (`1 << index`). An unknown name becomes 0 with no error;
all names in the shipped `.bloon` files are valid.

**Bloon type** (`GetTypeFlag`, `SBloonInfo+0x38`): TestBloon `0x1`, Red `0x2`, Blue `0x4`, Green `0x8`,
Yellow `0x10`, Pink `0x20`, Black `0x40`, White `0x80`, Lead `0x100`, Zebra `0x200`, Rainbow `0x400`,
Ceramic `0x800`, Golden `0x1000`, MOAB `0x2000`, BFB `0x4000`, ZOMG `0x8000`, Bloonarius `0x10000`,
Blastapopoulos `0x20000`, Vortex `0x40000`, Dreadbloon `0x80000`. "MOAB-class" in code = `type >> 13 != 0`
(also picks the MOAB pop sound in `CBloonManager::Update`).

**Damage type** (weapon `Damage` task `DamageType`, bloon `DamageImmunity` → `CBloon+0x284`):
Piercing `0x1`, Fire `0x2`, Explosive `0x4`, Plasma `0x8`, Juggernaut `0x10`, MOABMauler `0x20`,
Ice `0x40`, Foam `0x80`.

**Status** (`StatusImmunity` → `CBloon+0x280`; active statuses in `CBloon+0x27C`): Ice `0x1`, Glue `0x2`,
GlueOnTrack `0x4`, Napalm `0x8`, MoveToPath `0x10`, Stun `0x20`, CrippleMOAB `0x40`, ViralFrost `0x80`,
IceShards `0x100`, Regen `0x200`, Camo `0x400`, MultiLayerDamage `0x800`, Permafrost `0x1000`,
Slow `0x2000`, Sabotage `0x4000`, SignalFlare `0x8000`, BeeTarget `0x10000`, BeeSting `0x20000`,
AbsoluteZero `0x40000`, AbsoluteZeroPermafrost `0x80000`, Foam `0x100000`, ShredBloon `0x200000`,
MoveOnCurve `0x400000`, DazeEffect `0x800000`, VacStatus `0x1000000`, Freeplay `0x2000000`,
BloonChipperSuck `0x4000000`, DamageOverTime `0x8000000`, DamageMultiplier `0x10000000`.

**DrawLayer**: Ground `0x1`, OverMidlay `0x2`, Air `0x4`. **BloonAbility** (bosses): BloonariusAbility `0x1`,
StunTowersAbility `0x2`, SlowTowersAbility `0x4`, ShieldAbility `0x8`.

## Immunity is "any bit", and bonus damage is a second damage task

`TakeDamage` blocks the hit when `immunity & damageType != 0` (unless the caller passes the bypass flag, bit 0
of the last argument). Almost every bloon lists `Juggernaut` and `MOABMauler` as immunities, because those
types are only used for **bonus damage in a second `Damage` task**. A projectile carries several damage
tasks, and each one is checked against the immunity on its own:

* Juggernaut (`DartMonkey/Juggernaut.weapon`): 1 `Plasma` (hits everything) **+ 4 `Juggernaut`**, which only
  Ceramic, Golden and the test bloon take (Lead is immune to the type).
* MOAB Mauler: `Explosive` + `MOABMauler` bonus, taken by MOAB-class bloons and bosses only.
* `Foam` (Cleansing Foam) damage only lands on Lead; every other bloon is immune to it.
* `Ice` damage: White and Zebra are immune.
* Nothing is immune to `Plasma`.

So "can this tower pop X" is: does at least one of its damage tasks have a type that X is not immune to.

## Per-bloon table (from the `.bloon` files)

"Takes damage from" = damage types not in the bloon's `DamageImmunity`. Speed × is `SpeedMultiplier`
(the base speed is 70 × 9/14 for every bloon; see towers-and-timing.md §0).

| Bloon | Type flag | HP | RBE | Speed × | Children | Takes damage from | Immune statuses (selected) | Layer / ability |
|---|---|---|---|---|---|---|---|---|
| TestBloon | `0x1` | 1 | 23 | 81 | Black, White | Piercing, Fire, Plasma, Juggernaut, MOABMauler, Ice, Foam | Ice | — |
| Red | `0x2` | 1 | 1 | 1 | — | Piercing, Fire, Explosive, Plasma, Ice | CrippleMOAB | — |
| Blue | `0x4` | 1 | 2 | 1.4 | Red | Piercing, Fire, Explosive, Plasma, Ice | CrippleMOAB | — |
| Green | `0x8` | 1 | 3 | 1.8 | Blue | Piercing, Fire, Explosive, Plasma, Ice | CrippleMOAB | — |
| Yellow | `0x10` | 1 | 4 | 3.2 | Green | Piercing, Fire, Explosive, Plasma, Ice | CrippleMOAB | — |
| Pink | `0x20` | 1 | 5 | 3.5 | Yellow | Piercing, Fire, Explosive, Plasma, Ice | CrippleMOAB | — |
| Black | `0x40` | 1 | 11 | 1.8 | 2× Pink | Piercing, Fire, Plasma, Ice | CrippleMOAB | — |
| White | `0x80` | 1 | 11 | 2.0 | 2× Pink | Piercing, Fire, Explosive, Plasma | Ice, CrippleMOAB | — |
| Lead | `0x100` | 1 | 23 | 1 | 2× Black | Explosive, Plasma, Ice, Foam | CrippleMOAB, MoveToPath | — |
| Zebra | `0x200` | 1 | 23 | 1.8 | Black, White | Piercing, Fire, Plasma | Ice, CrippleMOAB | — |
| Rainbow | `0x400` | 1 | 47 | 2.2 | 2× Zebra | Piercing, Fire, Explosive, Plasma, Ice | CrippleMOAB | — |
| Ceramic | `0x800` | 10 | 104 | 2.5 | 2× Rainbow | Piercing, Fire, Explosive, Plasma, Juggernaut, Ice | CrippleMOAB | — |
| Golden | `0x1000` | 100 | 300 | 3.5 | — | Explosive, Plasma, Juggernaut, Ice | CrippleMOAB, MoveToPath | Air |
| MOAB | `0x2000` | 200 | 616 | 1 | 4× Ceramic | Piercing, Fire, Explosive, Plasma, MOABMauler, Ice | Slow, Ice, Glue, Napalm, Regen, Camo, MoveToPath, Stun | Air |
| BFB | `0x4000` | 700 | 3164 | 0.25 | 4× MOAB | Piercing, Fire, Explosive, Plasma, MOABMauler, Ice | Slow, Ice, Glue, Napalm, Regen, Camo, MoveToPath, Stun | Air |
| ZOMG | `0x8000` | 4000 | 16656 | 0.18 | 4× BFB | Piercing, Fire, Explosive, Plasma, MOABMauler, Ice | Slow, Ice, Glue, Napalm, Regen, Camo, MoveToPath, Stun | Air |
| Bloonarius | `0x10000` | 1500 | 30000 | 0.1 | — | Piercing, Fire, Explosive, Plasma, MOABMauler, Ice | Slow, Ice, Glue, Napalm, Regen, Camo, MoveToPath, Stun, CrippleMOAB | Air BloonariusAbility |
| Blastapopoulos | `0x20000` | 2000 | 30000 | 0.14 | — | Piercing, Fire, Explosive, Plasma, MOABMauler, Ice | Slow, Ice, Glue, Napalm, Regen, Camo, MoveToPath, Stun, CrippleMOAB | Air StunTowersAbility |
| Vortex | `0x40000` | 900 | 30000 | 0.18 | — | Piercing, Fire, Explosive, Plasma, MOABMauler, Ice | Slow, Ice, Glue, Napalm, Regen, Camo, MoveToPath, Stun, CrippleMOAB | Air SlowTowersAbility |
| Dreadbloon | `0x80000` | 2000 | 30000 | 0.14 | — | Explosive, Plasma, MOABMauler, Ice | Slow, Ice, Glue, Napalm, Regen, Camo, MoveToPath, Stun, CrippleMOAB | Air ShieldAbility |

Bosses list RBE 30000 as a placeholder (their health is the real value). Ceramic's 10 HP plus two Rainbows
(47 each) gives its 104 RBE; MOAB-class RBE sums the same way.

## Statuses: one per type, immunity checked on apply

`CBloon::ApplyStatus` (0x448c9c) drops the new effect when:
1. the bloon **already has a status of the same type** (the old one stays, so re-applying does not refresh
   its duration), or
2. the type is in the bloon's `StatusImmunity` and the caller did not pass the force flag.

When a bloon pops, its statuses are cloned onto the children (`PopBloon`, see bloons.md).

## Camo

* A wave entry with `"IsCamo": true` (or a mode's `BloonsForcedCamo` list) gives the bloon the `Camo` status.
  `CCamoStatusEffect` has no timer (duration −1): it sets render bit 1 (`CBloon+0x290`) on apply and clears it
  on remove.
* Towers and projectiles skip bloons with status `0x400` unless they can see camo
  (`CanTargetCamo` / `CanSelfTargetCamo`, `CProjectile::CanSeeCamo` 0x5869c8; see projectiles.md).
* Children inherit camo (statuses are cloned on pop). MOAB-class bloons and bosses are immune to the `Camo`
  status, so camo MOABs cannot exist.
* Camo only goes away through a `RemoveStatusEffect` task with `"Status": "Camo"` (`CRemoveStatusEffectTask`,
  ctor 0x57ed6c; factory case 0x3f1634 reads `Status` with the enum reader 0x3ba95c, category 1, into +0x19c;
  Fire vf51 0x57ed90 = `CBloon::RemoveStatus(bloon, mask)`). In the data:
  `MonkeySub/MonkeySubPulse.weapon` (the Submerge and Support pulse; it also removes `Regen`),
  `IceTower/ViralFrost.weapon`, and the base `IceTower.weapon`, where it is task 4 of the freeze AoE and
  listed in `DisabledTasks`. No Ice Tower upgrade enables it; the **Ice Fortress specialty building, tier IV**
  does (`EnabledSubtasks [0, [0, 4], true]` plus `CanTargetCamo`), so with it every Ice Tower freeze
  strips camo.
* Mortar's Signal Flare gives the tower `CanTargetCamo` and applies the `SignalFlare` status. That status
  (`CSignalFlareStatusEffect`) does one thing on apply: `CBloon::RemoveStatus(bloon, Camo)` (0x448e6c). It is
  cloned to children on pop like any status, so their camo is stripped as they spawn.

## Regrow (`CRegenStatusEffect`, status `Regen` 0x200)

* Given by `"IsRegen": true` on a wave entry. MOAB-class and bosses are immune.
* The effect keeps a **history of the bloon types this bloon has been** (a deque at +0x38). On apply it pushes
  the current type if it differs from the last entry, and sets render bit 2 (`CBloon+0x290`).
* Timer (+0x6C) runs at 1.0 per second of game time; interval (+0x70) is **3.0 s**. The timer pauses while the
  bloon has any of statuses `0x1600001` (Ice, ShredBloon, MoveOnCurve, VacStatus).
* Every 3.0 s, if the history has more than one entry, the last entry is popped and the bloon's pending type
  (`CBloon+0x278`) is set to the new last entry. `CBloonManager::Update` then calls `RegrowBloon` (0x402560),
  which builds a **fresh bloon** of that type (`<Type>.bloon`, so full health), copies path progress, speed
  state and the recently-hit histories, re-applies statuses, and fires `CBloonUpgradedEvent`.
* So a regrow bloon grows back **only through the layers it actually had**, one layer per 3 s, up to the type it
  spawned as.
* On pop the effect is cloned into each child with the same history and the timer reset to 0. Each child
  therefore regrows independently toward the parent's type: a regrow Rainbow popped into two Zebras becomes
  two Rainbows 3 s later if left alone. **A regrow bloon's RBE can grow** this way.
* **Regrown layers give no cash.** The effect also keeps a cap (+0x68): the lowest type this bloon's line has
  reached. Whenever the status is applied (spawn, pop into children, regrow) it compares: if the bloon's type
  is at or below the cap, the cap moves down to it; if it is above (a regrown layer), the effect clears
  `CBloon+0x299`, the "gives cash" flag that the pop-cash code checks (economy-and-ammo.md). Children of a
  regrown bloon are fresh bloons at or below the cap, so they pay again. A regrow farm therefore still pays
  for the lower layers each cycle, never for the regrown ones.

### Exact rules (simulator port)

* Factory (`ApplyStatusEffect` 0x3b9238, used per set bit in bit order): Regen (0x200) before Camo
  (0x400), force 0.
* Constructor 0x54c960: cap (+0x68) = 0x8000, timer (+0x6c) = 0, interval (+0x70) = 3.0, base duration −1
  (never expires on its own).
* `OnApply` 0x54c9f8: `if cap < type: bloon+0x299 = 0 else cap = type`; then push the type unless the
  history's last entry already equals it; render bit 2 on.
* `Update` 0x54cbfc: `if !(status & 0x1600001): timer = dt + timer`; then
  `if 0 <= interval && interval <= timer: timer -= interval; if len > 1: pop_back; bloon+0x278 = back`.
  The pause test reads the live status bits, after any earlier effect (Ice) was removed this tick.
* `Clone` 0x54caf4: history and cap copied, timer 0, interval 3.0. `PopBloon` gives the **first** child's
  clone the parent's timer (`+0x6c`); the others start at 0.
* `CBloonManager::Update` 0x402278: per bloon, after its `Update` and the popped check, `+0x278 != 0` →
  `RegrowBloon` 0x402560: type name = `BloonType` enum entry `log2(flag)` + `.bloon`, `Instantiate` (full
  health with the round multiplier, new ID), `CBloonUpgradedEvent`, distance (+0x320) and path (+0x318)
  copied, position sampled, `MoveAlongPath(0)`, `+0x278 = 0`, path state +0x324..+0x35c and +0x310
  copied, MOAB-class ancestor push, ancestor and hit rings copied, each effect `Clone`d and applied
  (map order, force 0). The new bloon goes on the new-bloon list (appended after the walk) and the old
  one is removed. Time alive (+0x2a8) and cash multiplier are not copied.

## For the simulator

* Pop check per damage task: `if bloon.immunity & task.type: skip` (unless bypass).
* Status apply: skip if already present or immune (unless forced).
* Regrow: per-bloon type history, 3.0 s timer, paused by `0x1600001`, children inherit history.
* Camo: status bit `0x400`, inherited, removed only by status removal.
