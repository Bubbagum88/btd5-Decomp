# btd5-Decomp

## Decomp progress

![total](docs/progress/badge-total.svg) ![named code](docs/progress/badge-named.svg) ![documented](docs/progress/badge-documented.svg) ![functions named](docs/progress/badge-functions.svg)

![Decomp progress treemap](docs/progress/progress.svg)

Area = code size; colour = progress (red: unknown, amber: located in a class, green:
named / documented / decompiled). Grey is third-party code (std, boost, TinyXML, …), out of scope.
**Total** weights each function by size: decompiled 1.0 (verified reconstruction),
documented 0.8 (behaviour written up in `docs/mechanics/`), named 0.6, located 0.25.
Regenerate with `python3 -I tools/progress.py symbols/android-4.8 docs/progress`.
Hand-made progress goes in `symbols/android-4.8/manual.csv` (`addr,name,level`; level =
`named`, `documented` or `decompiled`).


Targeted decompilation of **Bloons TD 5 (multiplatform)** to support
[BTD5-bot](https://github.com/Bubbagum88/BTD5-bot): game-state layouts and the
functions a bot needs to read and drive the game, plus the simulation logic the bot's
simulator must match exactly.

This is **not** a full 1:1 decomp. Scope is set by the bot (see BTD5-bot `docs/design.md` §3).

## Reference binary

| | |
|---|---|
| Platform | Android arm64 (`split_config.arm64_v8a.apk`) |
| Game version | 4.8 (versionCode 1022593), `com.ninjakiwi.bloonstd5` |
| Library | `lib/arm64-v8a/libnative.so`, 12,016,952 bytes |
| Build ID | `b77ff25b0b85415b` |
| SHA-256 | `1bcd20a71877ab25c0a05f0bebfd0ed6addd27c224c2f4b012865f58eb98230a` |

Always check the hash before applying offsets or labels from this repo.

## What this repo contains / never contains

Contains: notes, struct layouts, names/labels, Ghidra scripts, hand-written
reconstructions.
Never contains: game binaries, APKs, extracted game data, the asset-archive password,
or Ghidra project databases (all gitignored; keep them in the local `secrets/`).

## Layout

| Folder | Purpose |
|---|---|
| `docs/` | Findings, per-subsystem notes, open questions |
| `symbols/` | Recovered names: RTTI class list, function/global labels (importable) |
| `structs/` | C/C++ headers for game structures, with offsets |
| `ghidra_scripts/` | Scripts to apply `symbols/` and `structs/` to a Ghidra project |
| `tools/` | Offline analysis scripts (no Ghidra needed) |

## Priorities (from the bot)

1. Game-state structures: towers, bloons, projectiles, cash, lives, round.
2. Action entry points: place, upgrade, sell, set targeting, start round.
3. Simulation: projectile movement/collision, pierce, damage, bloon children/regrow/camo/lead,
   MOAB layers, targeting, RNG, tick rate.
4. Co-op: zone split, cash, round start, the 38 network event types, disconnect handover.

## Status (2026-12-06)

| | |
|---|---|
| Functions (from `.eh_frame`) | 22,251 — 18,676 in scope, 3,575 third-party |
| Decompiled with Ghidra (full dump, local only) | 20,272 (all; 5 needed `timeout1800 payload1024`) |
| RTTI classes / vtables | 1,357 / 1,675 |
| Named automatically | 494 from `__PRETTY_FUNCTION__` strings, 1,425 ctors/dtors (rule checked 14/14), 165 event handlers (`CObserver<E>` overrides), 6,023 vtable slots (885 attributed to the base class that defines them) |
| Named by hand (`manual.csv`) | 104, of which **80 documented** |
| Score / named code | 15.22% / 18.26% |

### Mechanics written up (`docs/mechanics/`)
- **Bloons** — update, speed, freeplay speed ramp `max(1, (round−85)/115·6.6)`, path movement
  with per-segment speed, underground, leak, damage and immunity, popping and child placement.
- **Projectiles & collision** — forward movement (rebound, cutoff, per-update acceleration),
  24×16 grid broad phase, circle **and swept** hit test, camo/once rules, pierce, lead/frozen block.
- **Targeting & firing** — First/Last/Close/Strong/map-wide/cone, range measured to the bloon's
  edge, RBE tie-breaks, target filters, `Fire` with every-Nth-shot modifiers.
- **Towers & timing** (`towers-and-timing.md`): **units** (JSON ranges/speeds × 0.625, bloon speed × 9/14, radii unscaled), fixed 60 Hz step (fast-forward = 4 ticks/frame),
  weapon fire cycle and its tick rounding (min. 2 ticks per shot), weapon JSON field map,
  stat-modifier stack (`add + mult·v`, ints truncated each step), `std::minstd_rand` per tower,
  co-op seed sync in `SHostStartingARound`, and the freeplay (86+) round generator.
- **Cash, overkill & ammo** (`economy-and-ammo.md`): pop-cash formula (round modifier, co-op ×0.5,
  double cash), checked against community round totals (Easy/Medium exact); overkill carry-over
  (every child gets the full excess) and whole-destroy paying RBE; Bloon Trap cash; ammo refill
  on round start / tower placed; MultiFire, AreaOfEffect, ChainTasks; what `Game.save` holds.

### Other docs
- **Co-op protocol** (`docs/coop-protocol.md`): lockstep on player inputs with host-chosen seeds and
  host-scheduled tower activation; framing, all 43 event types and their wire layouts
- **Bloon types** (`docs/mechanics/bloon-types.md`): type/damage/status bit tables, per-bloon damage
  immunities, how bonus damage works (Juggernaut, MOAB Mauler, Foam), status apply rules, camo, regrow
  (3 s per layer, back through the bloon's own history; RBE can grow)
- **Flag tables** (`docs/flag-tables.md`): every JSON name list the factories register (bloon, tower,
  weapon, task, movement...), generated by `tools/flag_tables.py`
- **Maps** (`docs/maps.md`): mask/path/map file formats, mask cell bits (blocked/path/water), path graph
  flags and spawn patterns, the Over-Throne throne boost (5× attack speed, +15% range via the Crucible
  plinth system), the DGDATA wrapper (encrypted Battle Knot / Brick Wall paths), and a table of all 112 maps. Decoder: `tools/maps.py` (renders with `--png`)
- **Known game bugs** (documented, not fixed; the sim must reproduce them): `docs/known-bugs.md`,
  47 entries checked against 4.8. Re-run the data checks (8 classes: Type mismatches, duplicate keys, unparseable files, explosives without ForcePersists, keys the binary never reads, ignored modifier keys, upgrade edits that can never apply, undefined names) with `tools/audit_data.py`
  (output: `docs/data-audit-android-4.8.md`)
- Hook points and gameplay events: `docs/gameplay-functions.md`, `symbols/android-4.8/gameplay.csv`
- Structures: `structs/CBloon.md`, `structs/SBloonInfo.md`, `structs/economy.md`
- Co-op message set (from RTTI): `docs/coop-protocol.md`
- Binary notes: `docs/binary-notes.md`; prior work and reuse rules: `docs/prior-work.md`

### Next
Remaining weapon tasks (MultiFire, AreaOfEffect, status effects), other projectile movements,
bloon type-flag table,
co-op networking.
Toolchain for a byte-matching rebuild: Android NDK r25b (clang 14.0.6, LLD), see `docs/binary-notes.md`.

## Ghidra quick start
- Headless (recommended): see `ghidra_scripts/README.md` — one command imports the names and
  dumps decompiled C for classes, call trees, or everything (`all`, multi-threaded, ~6 min).
- GUI: import `libnative.so` (from `split_config.arm64_v8a.apk`), auto-analyse, then run
  **ImportBTD5Symbols.java** from the Script Manager with `symbols/android-4.8/`.
- Decompiler output is derived game code: it stays in `decompiled*/` (gitignored).
