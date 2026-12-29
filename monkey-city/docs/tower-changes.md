# Tower, weapon and mode changes from BTD5 (Monkey City Android 1.13)

Monkey City ships its own copy of the BTD5 tower data. It is **not** the BTD5 4.8 data: 104 tower, weapon
and upgrade files differ and 27 are new. This page lists the gameplay changes in plain words. The full
value-by-value list is generated in [data-diff-android-1.13.md](data-diff-android-1.13.md) by
`tools/mc_data_diff.py`; rerun it after any data change:

```
python3 -I tools/mc_data_diff.py <btd5 4.8 Assets/JSON> <mc 1.13 Assets/JSON> [mc libnative.so] [btd5 libnative.so]
```

Source data: the decrypted 1.13 `Assets/JSON` (owner's PC, `monkey-city/data/android-1.13`). A second
unencrypted copy of the same build has identical content (only CRLF line endings differ).

Status: the values below are read straight from the JSON. Section 4 traces what the new damage, multi-fire
and area keys do. `AngleSpread`, `CeramicModifier` and `BlimpModifier` are
ported in BTD5-bot (`btd5/sim`); the modifier lists aren't.

## 1. Balance changes to BTD5 towers

| Tower | Change (BTD5 4.8 → MC 1.13) |
|---|---|
| Boomerang Thrower | Base cost 400 → 350. The Glaive Ricochet upgrade gets `ForcePersists`. |
| Spike Factory | Base cost 750 → 825. Spike Ball: the extra `Juggernaut` 2-damage task is removed and the hit gets `CeramicModifier: 3`. MOAB-SHREDR: the extra `MOABMauler` 3-damage task is removed and the hit gets `BlimpModifier: 4`. Spike Mines lose `OnlyFireTerminateTasksOnZeroPersists`. |
| Tack Shooter | Ring of Fire: cooldown 1.3243 → 1.4243 s, damage 1 → 2. Path 1 tier 4 price 2500 → 3500. |
| Monkey Sub | Base cooldown 0.628571 → 0.76 s; the twin-guided spread uses `AngleSpread: 44` instead of `InitialOffset -22 / AngleIncrement 22`. Twin Guns cooldown 0.3142855 → 0.38. First Strike `BossDamageMod` 0.46 → 0.5. Sonar Pulse and Radioactive get `UseRangeModifier`. Unlock pops 250 000 → 2 000 000. |
| Monkey Ace | Strafe (`MonkeyAceStrafe`) range 180 → 140. |
| Bomb Tower | MOAB Assassin: 350 → 375 damage; its boss filter also covers Dreadbloon and Blastapopoulos. `DoubleRange.weapon`: `PriorityLevel` 8 → 1 and `ReplacesPriorityLevel` removed. |
| Monkey Buccaneer | Grape Shot: two `MultiFire`s of 2 (offset ±45/22.5) → one `MultiFire` of 4 with `AngleSpread: 90`. MOAB Takedown also skips Dreadbloon and Blastapopoulos. |
| Ninja Monkey | Double Shot uses `AngleSpread: 10` (old offset keys commented out with `_`). Bloonjitsu: `AngleSpread: 45` and 7 offsets instead of 5. |
| Mortar Tower | Base shot restructured: the projectile now only removes Regen (`UsePierceModifier`), and the blast is a separate `AreaOfEffect` (range 75, max 40) followed by the effect. Burny Stuff / Signal Flare upgrades select `Location [0,1,n]` instead of `[0,0,n]` to match. |
| Ice Tower | The ice-exclusion targeting filter is live (`_TargetingFilter` → `TargetingFilter`), so the base Ice Tower skips frozen bloons. Viral Frost: the "remove Camo" task is gone; only the `ViralFrost` status is applied. Ice Shards sets `NumPersists: -1`. |
| Monkey Apprentice | Lightning Bolt gets a disabled `RemoveStatusEffect: Regen` task. Whirlwind's inner damage/blow-back task and radius are removed. Summon Phoenix sets `TowerDuration: 20` on the weapon (the Phoenix tower loses its own `Duration`). Tempest Tornado's last two task edits (`SelectByLocation [0,2,0]`, `Adjust 1`) are removed. |
| Glue Gunner | Glue and Glue Strike can't target Golden bloons (MC has no Golden). Glue projectile gets `UsePierceModifier`. |
| Bloonchipper | Supa-Vac and MOAB chipper filters drop Golden. |
| Monkey Engineer | Rank to unlock 21 → 20. Only 2 weapon slots (BTD5 had 6); the first upgrade uses `EnableSlot: 0` instead of `EnableSlots [0,5]`. Spawn Turret gets a disabled `RandomFire` (range 130) placement task. Bloon Trap loses `AllowMagnetCollection: false`. |
| Super Monkey | Only one default weapon slot (BTD5 had 9 with `ActiveWeaponSlots`). |
| Pontoon / Pontoon Pro | `MaxShots: 1` removed. Unreachable in MC (see note below). |
| Banana Farm | Banana fade-out keys removed (cosmetic). |
| 21 weapons | New `IsBaseWeapon: true` on each tower's base weapons (Dart, Tack, Ace, Boomerang, Sniper, Buccaneer, Apprentice, Mortar …). |

Unchanged: the other 10 tower files, 27 of 35 upgrade files, 138 weapon files, all bloons (MC adds DDT and has
no Golden; see [battle.md](battle.md)), bloon abilities and premiums.

## 2. Towers only in Monkey City

All have base cost 0 and rank 1 except Red Hot Spikes (cost 5). `IsAgent: true` marks the ones placed as agents.

| Tower | Weapons | What the data says |
|---|---|---|
| SupplyCrate | SupplyCrate (`LaunchAircraft`), EggScrambler, GoldenEggScrambler | The crate launches SupplyCratePlane. Egg Scramblers: cooldown 720 000 s (once per battle), `TowerBoost`; the golden one also damages and applies a status. |
| SupplyCratePlane | SupplyCratePlane (`RandomFire`, range 320, cooldown 1000) | Drops the crate. |
| SupplyCrate boss weapons | BossBane (30 s), BossBlast (40 s), BossChill (30 s), BossWeaken (60 s), TowerBoost (45 s) | Range 1000 status/damage weapons against bosses; TowerBoost is a `TowerModifier`. |
| Whirlpool (agent) | Whirlpool (projectile, range 110, 0.27 s), WhirlpoolEnable (30 s: `EnableWeaponSlot`, `TimerFire`, `TowerModifier`) | |
| PhaseCrystal (agent) | PhaseCrystal (range 230, cooldown 60 s, `AreaOfEffect` + effect) | |
| StickySapPlant (agent) | StickySapPlant (45 s, `AreaOfEffect`), StickySapOnGround (range 110, 0.1 s) | |
| RedHotSpikes | RedHotSpikes (projectile, range 20) | Road item, cost 5. |
| DamagedHelicopter / DamagedSubmarine (agents) | RepairHeli / RepairSub (`CreateTower`) | Tile-map wrecks that become a tower. |
| MonkeyEngineerCage (agent) | ReleaseEngineer (`CreateTower`) | Ported in the bot (`battle/cage.rs`, decomp #76). |

MonkeyEngineerSentry gains `IsAgent: true`.

## 3. Game modes and profile

- `Default.mode`: no `CashPerPopModifier` / `CashRoundModifiers` (BTD5's round-51+ cash-per-pop falloff is gone
  from the data), no `RoundStep`; Monkey Money and token rewards become `CityCash` / `CityCashMultiplier`
  (Easy 0.75, Medium 1.25, Hard 2.0; map rewards 0–300 by track).
- `Apopolypse.mode`: adds `CanEarnMoney: true` and `SellPriceModifier: 0.8`.
- `BonusTokenRound` removed from difficulties and modes.
- `RankGateway.json`: the Monkey City XP table plus `RewardCash` / `RewardBloonstones` per level (ported in
  `level.rs`, decomp #140).

The BTD5 falloff isn't applied from code either. Pop cash (0xae3968) has its own tiers, from `RoundGenerator.xml`:
[battle-setup.md](battle-setup.md).

## 4. New keys: what they do

The Monkey City task loader is the 30 KB function at **0x6f8854** (BTD5's `CreateTask` is 0x3ef814). Every
new key below is read there into the task object itself (offsets are on the task), with the shared JSON readers
(float 0x66e8bc, bool 0x66f7bc). All of this is traced in the decompile and checked in the disassembly for
float order (no fused ops anywhere on these paths).

### Weapon modifier lists

Monkey City tasks carry a list of tower modifiers at task **+0x168** (a vector of vectors of 0x1b0-byte
`TowerModifier` entries, the same struct the Monkey Knowledge parser 0x6e9448 fills, see
[knowledge.md](knowledge.md)). The weapon (task +0xc8) passes its slot index (weapon +0x50). One helper per
stat walks every entry in order and, when the entry matches, does

```
v = v * entry.mult + entry.add        // fmul then fadd, f32
```

An entry matches when bit `slot` of its slot mask (+0x150) is set **and** either it has no tower (+0x1a8 = 0)
and bit 0 of its upgrade mask (+0x14c) is set, or bit `path1*5 + path2` of the upgrade mask is set, using that
tower's upgrade levels (+0x178, +0x17c).

| Helper | Stat (`Modifier` key) | Entry mult/add |
|---|---|---|
| 0x87e6a8 | range (`TargetRange`) | +0x0c / +0x10 |
| 0x87ee8c | ceramic scale (`CeramicDamageScale` a) | +0x54 / +0x58 |
| 0x87ef68 | ceramic damage (`CeramicDamageScale` b) | +0x5c / +0x60 |
| 0x87f044 | MOAB scale (`MOABDamageScale`) | +0x64 / +0x68 |
| 0x87f7f0 | max targets (`MaxTargets`) | +0x84 / +0x88 |
| 0x87fa5c | damage (`Damage`) | +0x94 / +0x98; tests bit **0** of the slot mask, not the weapon's slot |
| 0x87fc40 | fire count (`FireCount`) | +0xa4 / +0xa8 |
| 0x87ff20 | `CanPopAllBloons` (+0x13a/+0x13b) | bool: OR of matching entries |

With no Monkey Knowledge the list is empty and every helper returns its input.

### `CApplyDamageTask` (type 2, ctor 0xa2cc74, apply = vf51 0xa2cce8)

Fields: `DamageType` +0x18c, `Amount` +0x190 (u32), `CeramicModifier` +0x194 (f32, default **1.0**),
`BlimpModifier` +0x198 (f32, default **1.0**). Apply to bloon `b`:

```
force  = CanPopAllBloons(mods)                                   // 0x87ff20
d      = Damage(mods, weapon.carry198 + (f32)Amount)             // 0x87fa5c; carry = 0 without a weapon
di     = (f32)(i32)d                                             // fcvtzs, scvtf
weapon.carry198 = d - di                                         // fractional damage carries to the next hit
if b.type == 0x800 (Ceramic, exact):   di = CeramicDamage(mods, di * CeramicScale(mods, CeramicModifier))
if b.type >= 0x1000 (MOAB class, bosses included): di = di * MOABScale(mods, BlimpModifier)
CBloon::TakeDamage(b, di, DamageType, force)                     // 0x77a6d0
```

So `CeramicModifier: 3` is ×3 damage to ceramics (BTD5's Spike Ball did +2 through a second `Juggernaut` damage
task); `BlimpModifier: 4` is ×4 to every MOAB-class bloon (BTD5's MOAB-SHREDR did +3 through a `MOABMauler` task).
The ceramic result is not truncated again before `TakeDamage`.

### `CMultiFireTask` (type 1, ctor 0xa3a644, fire = vf51 0xa3ac44)

Fields: `AngleSpread` +0x18c (default **−1**), `InitialOffset` +0x190, `AngleIncrement` +0x194, `FireCount`
+0x198 (u32). The loader reads `AngleIncrement`/`InitialOffset` **only when `AngleSpread` is absent**. On fire:

```
n = (u32)FireCount(mods, weapon.carry19c + (f32)FireCount)       // fcvtzu; fraction carries in weapon +0x19c
if n != FireCount:
    if n >= 2: AngleIncrement = (f32)FireCount * AngleIncrement / (f32)(n - 1)
    FireCount = n
if AngleSpread >= 0:
    InitialOffset  = AngleSpread * -0.5
    AngleIncrement = n == 0 ? 0 : AngleSpread / (f32)(n - 1)
```

The shots then fan from `InitialOffset` in steps of `AngleIncrement`, so `AngleSpread` is the total fan width
(Grape Shot 90° over 4 shots = 30° steps). With `n == 1` the division is by 0.0 (increment +inf) and the single
shot goes out at −spread/2. The data never has a one-shot `AngleSpread` unless a modifier lowers `FireCount`.
Assumed: the fire edits a per-shot clone of the task (vf48 is a clone), so the stored `FireCount` does not compound.

### `CAreaOfEffectTask` (type 5, ctor 0xa303a8, fire = vf51 0xa303f8)

Fields: `Range` +0x18c, `MaxTargets` +0x198, `UseRangeModifier` +0x19c (default false), `UsePierceModifier`
+0x19d (default false), `CanHitLead` +0x19e (default true). On fire:

- range = `UseRangeModifier` ? `Range(mods, Range)` (0x87e6a8) : `Range`;
- max targets = `UsePierceModifier` ? `(i32)MaxTargets(mods, (f32)MaxTargets)` (0x87f7f0) : `MaxTargets`;
- `CanHitLead` false adds a Lead (0x200) exclusion to the targeting filter.

So `UsePierceModifier` (Mortar, Glue) and `UseRangeModifier` (Sub pulse/radioactive) only matter with a Monkey
Knowledge modifier on the tower.

### Still not traced

- `TowerDuration` (+0x1a8 on the task types at loader lines for types 3/6/0xe; Summon Phoenix) and the
  TowerModifier reader's `TowerDuration` (0x6ea148).
- `IsBaseWeapon` (weapon info +0x190, `CWeaponFactory::vf5` 0x6f5494): no reader found yet.
- Other new keys: `AllowSpecialBetweenRounds`, `BloonKillRadius`, `DestroyParent`, `ForceAnimationOnFire`,
  `FractionOfStartingCash`, `GoToHUD`, `KillOnBloonContact`, `ShouldAnimateOnFire`, `UpgradesOnPath1/2`.

**Special Agents are dead data in MC.** Pontoon, Meerkat Spy, Tribal Turtle, Portable Lake, Bloonsday
Device, Angry Squirrel, Super Monkey Storm and Bee Keeper (and their Pro versions) keep their `.tower`,
`.weapon` and sprite files, and their names stay in the binary's tower-type table (strings near
0xf651c6). No other 1.13 JSON references them (no research building, store or special item, game mode),
except Bee Keeper in the unused `Challenges/ExampleChallenge.mode`. Their diffs above never apply in play.
