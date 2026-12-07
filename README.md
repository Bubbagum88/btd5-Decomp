# btd5-Decomp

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

## Priorities (from the bot)

1. Game-state structures: towers, bloons, projectiles, cash, lives, round.
2. Action entry points: place, upgrade, sell, set targeting, start round.
3. Simulation: projectile movement/collision, pierce, damage, bloon children/regrow/camo/lead,
   MOAB layers, targeting, RNG, tick rate.
4. Co-op: zone split, cash, round start, the 38 network event types, disconnect handover.
