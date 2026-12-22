# Known game bugs and quirks (Android 4.8)

We **document** these and don't fix them. A 1:1 simulator has to reproduce them, or bot
strategies learned in the sim won't transfer to the real game.

Status:

* **confirmed (data)**: visible in the shipped JSON.
* **confirmed (code)**: traced in the decompiled `libnative.so`.
* **consistent**: the data or code matches the reported behaviour, but the full path isn't traced yet.
* **untested**: needs a device test.

Sources for the reports are community videos (Phenomix's BTD5 fact videos and their comments).
Every entry below was checked against our build, not just repeated.

Re-run the data checks with `python3 -I tools/audit_data.py <Assets/JSON> [libnative.so] [decompiled-all]`.
The 4.8 output is in [data-audit-android-4.8.md](data-audit-android-4.8.md).

## Towers and weapons

| # | Bug / quirk | Status | Evidence |
|---|---|---|---|
| 1 | **Temple sacrifices cap below level 5.** Bomb and mortar rockets use level 3; misc (blade volley) uses level 4; wind (tornado) uses level 3 | confirmed (data) | `templeExplosion4/5.weapon` say `Type: templeExplosion3`; `templeSharp5` says `templeSharp4`; `templeWind5` says `templeWind3`. The level-5 files hold unused data, e.g. a 4th rocket. The lookup-by-Type code isn't traced yet |
| 2 | **Temple level-5 ice blast is tiny.** Radius = base Ice Monkey range, capped at 40 bloons | confirmed (data) | `templeFreeze5`: AreaOfEffect Range 60, MaxTargets 40. A 0/0 Ice Monkey also has range 60 |
| 3 | **Extra pierce duplicates explosions.** A Monkey Fort, Call to Arms or Popping Power adds whole extra explosions to explosive projectiles that lack `ForcePersists` | confirmed (data) | Only Bomb Tower, Cluster Bombs, MOAB Mauler, Sub Ballistic and First Strike set `ForcePersists`. 29 weapon files have explosive projectiles without it (Hydra Rocket Pods, Flash Bomb, Spectre bomb, Glue, Rocket Storm, BADS, Heli rocket arrays, fireballs, Cannon Ship, temple projectiles). See audit §4 |
| 4 | **Glaive Ricochet doubles with extra pierce.** The primary glaive survives and spawns another | consistent | Same missing-`ForcePersists` class; GlaiveRiccochet has 2 once-collision projectiles |
| 5 | **No weapon fires faster than every 2 ticks; cooldowns round up to whole ticks.** Ray of Doom fires every 3 ticks; Overclock gets it to 2; Jungle Drums alone does nothing | confirmed (code) | [towers-and-timing.md §3](mechanics/towers-and-timing.md) |
| 6 | **Laser Vision out-damages Plasma Vision on single targets** | confirmed (data + code) | Laser: FireCount 2, cooldown 0.058 s, a 5-tick cycle = 24 projectiles/s. Plasma: FireCount 1, cooldown 0.0294 s, a 3-tick cycle = 20/s |
| 7 | **MIB doesn't let Bloonchipper or Beekeeper attack leads.** MIB grants `CanPopAllBloons`, which only affects damage; targeting filters still exclude lead | confirmed (data) | Chipper uses a BloonType include list; Beekeeper and Beekeeper Pro exclude `Lead` |
| 8 | **Beekeeper Pro's Swarm bees pop leads under MIB** | confirmed (data) | `Swarm.weapon` has no TargetingFilter, so only the damage check applies |
| 9 | **Fast Engineering doesn't speed up super sentries** | confirmed (data) | It adjusts slot 0 (SpawnTurret 10 s) only. Engineer specialty level IV enables slot 5 (SpawnTurretTier4, 20 s) via `EnabledSubtasks` |
| 10 | **Bloon Trap overfills.** Capacity is 250 RBE, not 250 pierce, and the last bloon is taken whole | confirmed (code) | `CRBELimitedProjectile::vf60` (0x57b428) checks `filled <= MaxRBE`, then adds the bloon's full RBE uncapped. MOAB-class bloons and type 0x1000 are excluded |
| 11 | **Banana Research Facility gives 13 crates** if you upgrade from Banana Republic after the round starts | confirmed (code + data) | `CWeapon::OnRoundStarted` (0x530f38) loads `Remaining = TotalAmmo` (13 for Republic). BRF `Replace`s `TotalAmmo` with 5 and swaps the drop for a $400 crate, but `ApplyUpgrade` never touches `Remaining`, so the 13 queued drops come out as crates. The "pick up one banana first" condition reported in a comment is not explained by this code |
| 12 | **A farm placed mid-round always drops its base 2 bunches**: sell and rebuy for 2 more (used with round stalling). Upgrading it to Republic before the first drop still gives 2; upgrading to Research Facility gives 2 crates | confirmed (code) | `CWeapon::OnTowerSpawned` (0x5310d4) refills `Remaining = TotalAmmo` (2) when the tower is placed during a round. Later upgrades change `TotalAmmo` but not `Remaining` (same cause as #11) |
| 13 | **Road spikes under MIB/village** (lead layer uses the whole pile, pierce = damage, Call to Arms stays on spikes placed during it, Popping Power doubling) | consistent | Spikes are one projectile, NumPersists 10, `Continual` collision. Modifiers are evaluated when the projectile is created, so a buff active at placement stays with the pile |
| 14 | **Huge hits (First Strike, Ground Zero) earn more cash than popping normally.** Reported as "explosions skip the late-round income cut" | confirmed (code) | The cut *is* applied. But (a) each child gets the **full** leftover damage, not a share, and (b) a bloon whose leftover damage exceeds its RBE is destroyed whole and pays **RBE** instead of one per pop. RBE includes layer health (ZOMG RBE 16,656 vs 6,101 pops). Model: First Strike on a ZOMG = ×1.62 normal cash; video measured ×1.64. See [economy-and-ammo.md §2](mechanics/economy-and-ammo.md) |
| 15 | **Big Bloon Sabotage removes Impoppable's double MOAB-class HP** | confirmed (traced) | Impoppable sets `BloonInitialHealthModifier` MOAB/BFB/ZOMG = 2.0. The lab writes the same key with 0.98…, which replaces the 2.0 instead of multiplying: `CGameRuleFactory::ApplyAdjustment` 0x3bc18c does insert-or-assign on that map (see modifiers.md §7). Ceramic ×1.5 is untouched |
| 16 | **Heli specialty level II is +10% attack speed, not range** | confirmed (data) | `HeloHangar.json` II: FireDelay/Cooldown ×0.909. III: helipad ×0.8. IV: AircraftSpeed ×2 |
| 32 | **Bloon Trap ignores the late-round cash cut** | confirmed (code) | The round modifier is applied only to normal pop cash (`OnBloonPopped`). The trap turns pop cash off for caught bloons and pays as a collectable |
| 33 | **Submerged-sub ability cooldown reduction stacks without limit.** The game says it can't stack; 50 subs take First Strike from 60 s to well under a second | consistent | `MonkeySubSupport.weapon`: `AbilityCooldown ×0.85` with `"RequiresEmptyPriorityLevel": true`. That key is never read (audit §5), so every sub in range multiplies another ×0.85. Further stacking after right-path upgrades is not traced |
| 34 | **Village buffs apply village-to-village** (a 1/0 village applies its range buff to itself once a 0/0 is near; it keeps it after the 0/0 is sold) | consistent | The village `TowerModifier` has no TargetingFilter and also relies on the unread `RequiresEmptyPriorityLevel`. The self-application path isn't traced |
| 35 | **Dart specialty level IV breaks "Precision Pineapples"** (no lead poppers allowed) | confirmed (data) | `DartTrainingFacility` IV enables Dart Monkey subtasks [0,1] and [0,2], the explosive-dart AreaOfEffect. That's why the audit lists `DartMonkey.weapon` as an explosive without `ForcePersists` |
| 36 | **Ace specialty level IV breaks "Bad Aim"** | confirmed (data) | `AcePrivateHangar` IV sets `WeaponTargetingArc` to 2π: the Ace's guns can target in every direction |
| 37 | **Mortar specialty level IV auto-aims** | confirmed (data) | `MortarEmplacement` IV: `TargetMode: First` |
| 38 | **Boomerang and Engineer have Bomb Tower-sized footprints**; Tack and Ice are smaller than they look | confirmed (data) | `PlacementRadius` 10 for Boomerang, Engineer and Bomb (Bomb and Ice also have a 20×20 rect); 8 for Dart, Tack, Ice, Sniper, Ninja, Glue and Wizard |
| 39 | **MIB makes Juggernaut's ceramic bonus also hit MOABs** | untested | |
| 43 | **Angry Squirrel's "angry" pierce bonus does nothing** (Angry Squirrel and Pro) | confirmed (code + data) | The angry buff's Modifier has `"NumPersists": [1, 1]`, but `CTowerStatModifier::FromJSON` (0x3dbe94) reads pierce as `PoppingPower` and never reads `NumPersists`. Only the range, attack speed, camo and lead parts apply. Audit §6 |
| 44 | **Larger Service Area doesn't enlarge where sentries spawn** | confirmed (data) | For the sentry spawner (slot 0) the upgrade edits a `Projectile` that `SpawnTurret.weapon` doesn't have. Its `RandomFire` placement range stays 130, and the super-sentry spawner (slot 5) isn't touched at all. Slots 1–3 get +65 as intended. Audit §7 |
| 45 | **Super Range / Epic Range don't reach the temple's level-5 ice blast** | confirmed (data) | They edit a `Projectile` in slot 19 (`templeFreeze5.weapon`), which is a bare AreaOfEffect. Adds to #2 |
| 46 | **Airburst Darts leaves an effect sprite the upgrade meant to blank** | confirmed (data) | Selects an `Effect` that `MonkeySub.weapon` doesn't have. Cosmetic |
| 47 | **Leftover "DDT" bloon type** in six weapon filters (Bloonchipper MOAB variants, boss weapons), years before DDTs appeared in BTD6 | confirmed (data) | No `DDT.bloon` and no `DDT` string in the binary; the filter entry matches nothing |
| 48 | **`SlotsToFireEveryNShots` reads the wrong list.** After `NumberOfShotsToFire` weapon shots, `CBaseTower::Update` (0x4b7da0, loop at 0x4b8340) counts entries of `SlotsToFireEveryNShots` (+0x2b8) but takes each slot index from `SlotsToFireOnBloonEscape` (+0x2a0) | confirmed (code) | `ldr x8, [x19, #0x2a0]` indexed by a counter bounded by `(+0x2c0 − +0x2b8) >> 2`. Latent: Angry Squirrel Pro, the only user, has `[1]` in both lists |
| 17 | **Chinook (Support Chinook) can stack towers or place them on the track** (pick a drop spot, place a tower there; or press Escape during the move) | untested | UI/state bug; needs device or Steam |

## Bloons and rounds

| # | Bug / quirk | Status | Evidence |
|---|---|---|---|
| 18 | **Camo Zebra is drawn at 80% size** | confirmed (data) | `zebra_bloon.json` camo overlay scale 0.8; every other bloon uses 1.0. Hitbox (radius 10) is unaffected |
| 19 | **True freeplay (rounds 86+) is random: ceramics, MOABs, BFBs, ZOMGs** | confirmed (code) | `GenerateFreeplayRound` (0x3cb3a8), `minstd_rand` at +0xa4; see [towers-and-timing.md §6](mechanics/towers-and-timing.md) |
| 20 | **Retrying a failed freeplay round can give a different round** | confirmed (code) | `CRoundFactory::CRoundFactory` (0x3cabe0) seeds the freeplay generator from `clock()`. `CGameProfile::Load` (0x45fcd8) restores the round, towers and money but no seed, so after a reload the round is re-rolled. Co-op is different: the host's seed arrives in `SHostStartingARound` |
| 40 | **Round 24 is the lowest-RBE round** (one camo Green = 3) | confirmed (data) | Next lowest: round 1 (20), rounds 2 and 3 (30). Camo doesn't change RBE in BTD5 |
| 41 | **ZOMG has 4,000 health** (a video says 2,000) | confirmed (data) | `ZOMG.bloon` InitialHealth 4000; RBE 16,656 = 4,000 + 4 × 3,164 |
| 42 | **Regrow bloons on Wizard Lord's map end up on one path**; Express Shipping has blocked placement spots near a crate | untested | |

## Modes and saves

| # | Bug / quirk | Status | Evidence |
|---|---|---|---|
| 21 | **Special missions save and can be resumed after winning** | consistent | Only Sandbox, Boss, Deflation and Apopalypse set `CanSave: false`. None of the 12 `special_missions/*.mode` files do, so they inherit Default's `true` |
| 22 | **Fast Track / Deflation: quit and reload starts one round later** | untested | Save stores the last completed round; Fast Track starts at 26 without completing 25 |
| 23 | **Losing doesn't wipe the save**; quit and reload to retry | untested | |
| 24 | **Mass Lightning Wizards can crash the game** | untested | Chain Lightning logic is cheap (3 jumps, 4 hits), so it's probably rendering or memory |

## Data defects found by the audit

| # | Defect | Effect |
|---|---|---|
| 25 | `MonkeySubPulse.weapon` has `"Type"` twice (both `Effect`) | none |
| 26 | `BeeKeeper.tower` has `DefaultSprite` twice (same value) | none |
| 27 | `special_missions/fast_upgrades.mode` has `nk_rank_required` = 40 then 38 | one value silently wins (json_spirit map) |
| 28 | `battle_knot.path` and `brick_wall.path` aren't JSON like the other `.path` files | leftover/unused maps (BTD Battles names) |
| 29 | `TestAircraft.weapon` claims `Type: DartMonkey` | test data |
| 30 | Keys no code reads, so they do nothing. Checked against the full decompile, the retry dumps and the machine code itself: `TargetsManually` (59 towers), `FollowTarget` (18), `RequiresEmptyPriorityLevel` (7; behind #33/#34), `StopAtEndOfCurves`, `TerminatePastCutoff`, `FadeEase`, `nk_is_new` and two TestTower keys | Probably leftovers from the Flash or earlier versions. An earlier version of this list also named `NumJumps`, `Kill`, `SpinRate`, `Proxied`, `Specialities`, `FireMode`, `NumLoops`, `ToEnable` and `ResetWeaponToIdle`: those are read by functions that were missing from the first dump |
| 31 | `IceTower.weapon` has its filter commented out as `_TargetingFilter` | intentional disable |
