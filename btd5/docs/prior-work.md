# Prior work (surveyed 2026-12-06)

Reuse rule for this repo: **reference only.** Facts (that a function exists, what a field
means, a type-flag value) can guide our own analysis, but every address, layout and
behaviour we record must be re-derived and verified against our own binary
(Android 4.8 `libnative.so`). No code is copied from any project below.

## NKHook/BTD5-Decomp
- Steam exe, hand-written, last commit 2024-11-04, no license file.
- Mostly NK engine ("NewFramework") and menu screens; gameplay files are empty stubs.
- **Forks:** 9, none with commits after upstream's last push (checked via GitHub API).
  Nobody has continued this decomp, with AI or otherwise.

## ThePotato456/td5-modloader — most useful
- Lua 5.4 mod loader for **Steam Win32 4.8**, the same game version as our Android build.
  Active (public source 2026-10-23). License **GPL-3.0-only**. No stated AI use.
- `symbols/btd5-steam-4.8.json`: 70 signature-located functions/sites with names, e.g.
  `round.lifecycle.start`, `cash.add`, `cash.spend`, `tower.manager.place`,
  `tower.upgrade.commit`, `tower.sale.commit`, `bloon.manager.spawn.*`,
  `bloon.pop.decision`, `bloon.health.damage.commit`, `bloon.leak.commit`,
  `player.lives.{gain,loss}.*`, `attack.constructor`, `projectile.constructor.*`,
  `tower.factory.constructor`, `weapon.factory.constructor`, event vtables
  (round started/ended, money updated, tower spawned/upgraded/sold, bloon
  spawned/popped/escaped).
- `docs/native-internals.md` (Win32 x86 layouts, differ on arm64 but field order is a lead):
  tower type flag `+0xD0` (uint64), upgrade tiers `+0x138/+0x13C`, sale value `+0x144`;
  bloon definition ptr `+0x1FC` → type flag `+0x28`, popping byte `+0x220`,
  health float `+0x224`; round number `+0x14`; economy at `screen+0x53C`, cash
  double at `economy+0x90`. Tower/bloon type flags are bit flags
  (DartMonkey = 0x2, MonkeySub = 0x800000, Red = 0x2, Golden = 0x1000, MOAB = 0x2000).
- How we use it: each named Win32 function is a target to find in arm64 by behaviour,
  strings and call graph; then record our own address. Its event list maps directly
  onto what the bot's hook needs.

## NKHook/BTD5-Rewritten
- Godot/C# reimplementation, 142 commits, last 2025-05-17 ("Bloon Chipper task stuff").
  No license file. No stated AI use.
- Reimplements the data model: `TaskType`, `MovementType`, `CollisionType`,
  `DamageType`, `FireMode`, `TargetingMode`, `BloonType`, status effects
  (speed modify, damage over time, daze, multi-layer damage, chipper suck),
  `WeaponFactory`, `TowerFactory`, `BloonFactory`, `BloonManager`, `TowerManager`.
- How we use it: a checklist of the JSON schema's enums and task types for the bot's
  data parser and simulator. Behaviour still comes from the binary, not from this
  rewrite (it's a reconstruction, not ground truth).

## NKHook/NKHook5
- Steam modding framework (GPL-3.0): signature scanning, game class layouts, tower
  factory and projectile hooks. Not yet surveyed in detail.

## DisabledMallis/NKFrameworkDecomp
- NK engine decomp from symbol-rich macOS builds of SAS: Zombie Assault 4.
