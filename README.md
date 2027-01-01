# btd5-Decomp

Decompilation work for two Ninja Kiwi games built on the same engine, to support
[BTD5-bot](https://github.com/Bubbagum88/BTD5-bot): game-state layouts, the functions a bot needs to read
and drive the game, and the simulation logic the bot's simulator must match exactly. The long-term goal
is a 1:1 (byte-matching) decomp.

| Game | Folder | Status |
|---|---|---|
| Bloons TD 5 (Android 4.8) | [`btd5/`](btd5/README.md) | ![total](btd5/docs/progress/badge-total.svg) ![named code](btd5/docs/progress/badge-named.svg) ![documented](btd5/docs/progress/badge-documented.svg) |
| Bloons Monkey City (Android 1.13) | [`monkey-city/`](monkey-city/README.md) | ![total](monkey-city/docs/progress/badge-total.svg) ![named code](monkey-city/docs/progress/badge-named.svg) |

<!-- matched:start -->
## Byte-matching progress

Code that compiles to the same bytes as the original game. Written by `python3 -I tools/progress.py matched` (last change 2027-01-01); history in [`progress/history.csv`](progress/history.csv).

| Game | Bytes matched | Functions matched | Without start-up code | Close, not exact | Third-party code rebuilt |
|---|---|---|---|---|---|
| Bloons TD 5 (Android 4.8) | **81.2%** (4.57 MB of 5.64 MB) | 13,110 of 14,339 | 76.7% | 203 | 98.1% |
| Bloons Monkey City (Android 1.13) | **45.9%** (5.29 MB of 11.51 MB) | 9,797 of 23,204 | 20.5% | 96 | 50.4% |

![Bloons TD 5 (Android 4.8) progress by area](progress/btd5.svg)

![Bloons Monkey City (Android 1.13) progress by area](progress/mc.svg)

![Matched code over time](progress/trend.svg)

<!-- matched:end -->

## Layout

| Folder | Purpose |
|---|---|
| `btd5/` | BTD5: docs, symbols, structure layouts, progress |
| `monkey-city/` | Monkey City: same structure |
| `tools/` | Shared offline analysis scripts (no Ghidra needed): binary analyzer, progress, map decoder, flag tables, data audit, string xrefs |
| `ghidra_scripts/` | Shared Ghidra scripts: import a game's `symbols/` and dump decompiled C |

The tools take the game's folders as arguments, e.g.
`python3 -I tools/progress.py btd5/symbols/android-4.8 btd5/docs/progress`.

## What this repo contains / never contains

Contains: notes, struct layouts, names/labels, scripts, hand-written reconstructions.
Never contains: game binaries, APKs, extracted game data, archive passwords, Ghidra project databases or
decompiler output (all gitignored; keep them in the local `secrets/` and `decompiled*/`).

## Ghidra quick start
- Headless (recommended): see `ghidra_scripts/README.md` — one command imports the names and
  dumps decompiled C for classes, call trees, or everything (`all`, multi-threaded, ~6 min).
- GUI: import `libnative.so` (from `split_config.arm64_v8a.apk`), auto-analyse, then run
  **ImportSymbols.java** from the Script Manager with `btd5/symbols/android-4.8/` (or the Monkey City equivalent).
- Decompiler output is derived game code: it stays in `decompiled*/` (gitignored).
