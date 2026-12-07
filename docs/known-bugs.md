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
| 11 | **Banana Research Facility gives 13 crates** if you upgrade from Banana Republic after the round starts | confirmed (code + data) | Republic takes `TotalAmmo` to 13; BRF `Replace`s it with 5 and swaps the drop for a $400 crate. `ApplyUpgrade` never resets `RemainingAmmo` (+0xf8), so the queued 13 drops fire as crates. The "pick up one banana first" condition depends on the round-start reload, not yet traced |
| 12 | **Sell and rebuy a 0/0 farm for 2 more bunches** (used with round stalling) | consistent | A new farm starts with a full `RemainingAmmo` |
| 13 | **Road spikes under MIB/village** (lead layer uses the whole pile, pierce = damage, Call to Arms stays on spikes placed during it, Popping Power doubling) | consistent | Spikes are one projectile, NumPersists 10, `Continual` collision. Modifiers are evaluated when the projectile is created, so a buff active at placement stays with the pile |
| 14 | **Explosions dealing >1 damage skip the late-round cash cut** (Default.mode: ×0.5 from round 51, ×0.2 from 61, ×0.1 from 86, ×0.02 from 101) | in progress | Excess damage carries into children inside `PopBloon` (0x401858) via a recursive `TakeDamage`. The cash path through the pop event isn't traced yet |
| 15 | **Big Bloon Sabotage removes Impoppable's double MOAB-class HP** | confirmed (data) | Impoppable sets `BloonInitialHealthModifier` MOAB/BFB/ZOMG = 2.0. The lab writes the same key with 0.98…, which replaces the 2.0 instead of multiplying (merge order to be traced). Ceramic ×1.5 is untouched |
| 16 | **Heli specialty level II is +10% attack speed, not range** | confirmed (data) | `HeloHangar.json` II: FireDelay/Cooldown ×0.909. III: helipad ×0.8. IV: AircraftSpeed ×2 |
| 17 | **Chinook (Support Chinook) can stack towers or place them on the track** (pick a drop spot, place a tower there; or press Escape during the move) | untested | UI/state bug; needs device or Steam |

## Bloons and rounds

| # | Bug / quirk | Status | Evidence |
|---|---|---|---|
| 18 | **Camo Zebra is drawn at 80% size** | confirmed (data) | `zebra_bloon.json` camo overlay scale 0.8; every other bloon uses 1.0. Hitbox (radius 10) is unaffected |
| 19 | **True freeplay (rounds 86+) is random: ceramics, MOABs, BFBs, ZOMGs** | confirmed (code) | `GenerateFreeplayRound` (0x3cb3a8), `minstd_rand` at +0xa4; see [towers-and-timing.md §6](mechanics/towers-and-timing.md) |
| 20 | **Retrying a failed freeplay round can give a different round** | consistent | Depends on whether the generator seed is saved; not traced |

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
| 30 | Keys no code reads, so they do nothing. A full-binary search found no string, inline chunk or literal: `TargetsManually` (59 towers), `FollowTarget` (18), `RequiresEmptyPriorityLevel` (7), `Specialities` (8), `Kill` (9 weapons incl. Ground Zero), `NumJumps` (Chain Lightning, Energy Beacon), `SpinRate`, `Proxied`, `StopAtEndOfCurves`, `TerminatePastCutoff`, `ResetWeaponToIdle`, `FireMode`, `FadeEase`, `NumLoops`, `ToEnable` | Probably leftovers from the Flash or earlier versions. The ChainTasks code doesn't read `NumJumps`, so how far Chain Lightning jumps isn't set by that key (not traced yet) |
| 31 | `IceTower.weapon` has its filter commented out as `_TargetingFilter` | intentional disable |
