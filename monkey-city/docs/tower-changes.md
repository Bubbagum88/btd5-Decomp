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

Status: **data only.** The values below are read straight from the JSON. What the new keys *do* is only
partly traced (section 4); the Monkey City sim has no towers yet, so none of this is ported.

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
| Pontoon / Pontoon Pro | `MaxShots: 1` removed. |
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

Whether the MC binary still applies the BTD5 cash-per-pop round falloff from code defaults when the keys are
missing is **not traced**.

## 4. New keys: where they are read

The Monkey City task loader is the 30 KB function at **0x6f8854** (BTD5's `CreateTask` is 0x3ef814). It reads
each key into the task info struct (`x25`) with the shared JSON readers (float 0x66e8bc, bool 0x66f7bc).

| Key | Read at | Info offset | Reader | BTD5 |
|---|---|---|---|---|
| `AngleSpread` | 0x6faac0 | +0x18c | float | not in the binary |
| `InitialOffset` | 0x6fab90 | +0x190 | | in BTD5 too |
| `CeramicModifier` | 0x6fb1f4 | +0x194 | float | not in the binary |
| `BlimpModifier` | 0x6fb1b0 | +0x198 | float | not in the binary |
| `UsePierceModifier` | 0x6f9cd0 | +0x19d | bool | not in the binary |
| `TowerDuration` | 0x6fc144 | +0x1a8 | float | not in the binary |
| `TowerDuration` | 0x6ea148 | | | in the TowerModifier reader 0x6e9448 |
| `IsBaseWeapon` | 0x6f5f74 | weapon info +0x190 | bool (0x66f7bc) | read in `CWeaponFactory::vf5` 0x6f5494; not in the BTD5 binary |

Other keys new to the MC data (strings present in the MC binary, absent in BTD5): `AllowSpecialBetweenRounds`,
`BloonKillRadius`, `DestroyParent`, `ForceAnimationOnFire`, `FractionOfStartingCash`, `GoToHUD`,
`KillOnBloonContact`, `ShouldAnimateOnFire`, `UpgradesOnPath1/2`, `UI_Icon`.

**Not traced (next step):** how the task code uses these fields. The names suggest `AngleSpread` replaces the
offset/increment pair with a total spread split across `FireCount`, and `CeramicModifier`/`BlimpModifier` scale
damage against ceramics/blimps instead of an extra typed damage task. These are guesses until the consumers
are read; do not port from this table.
