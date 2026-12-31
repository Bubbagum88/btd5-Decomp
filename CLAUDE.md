# btd5-Decomp — notes for Claude

Decomp of Bloons TD 5 (Android 4.8 `libnative.so`) and Bloons Monkey City (Android 1.13 and the Steam Windows build). It holds docs, symbol names and tools only. The simulators that port these docs are in **Bubbagum88/BTD5-bot**. The long-term goal is a 1:1 matching decomp.

## Layout
- `btd5/docs/`, `monkey-city/docs/`: mechanics written as simulator rules, with exact formulas and addresses. Start with `btd5/docs/mechanics/game-loop.md`, `bloons.md`, `projectiles.md`, `targeting-and-weapons.md`, `towers-and-timing.md`, `maps.md`, `flag-tables.md`, and `monkey-city/docs/city-generation.md`.
- `*/symbols/<build>/`: `functions.csv`, `vtables.csv`, `typeinfo.csv` (generated) and `manual.csv` (hand names; levels named/documented/ported). For BTD5 Android the hand names are `manual/<area>.csv`, see `btd5/docs/matching.md`.
- `tools/`: `progress.py` (coverage score), `flag_tables.py`, `class_from_layout.py`, `xref_strings.py`, `maps.py` (reads DGDATA/JSON and paths), and others. `ghidra_scripts/` has `ImportSymbols.java`.
- Addresses are **image offsets**. Ghidra shows image + 0x100000 for BTD5 Android.

## Local working copies (container)
- BTD5 decompile (C per class): `/home/claude/all/decompiled-all/*.c`. Disassembly: `/tmp/dis_full.txt`; regenerate it with `objdump -d --no-show-raw-insn <libnative.so>`.
- Monkey City: `/home/claude/bmc/{apk,dec,win,work}` and `/home/claude/bmc_data`.
- None of these may be committed.

## Rules (apply to every session and every agent)
- **Secrets / game data:** never commit or print passwords, APKs, `.jet`/`.so` files, decrypted game data, Ghidra projects or decompiled C. They stay in gitignored dirs (`secrets/`, `*/data/`, `decompiled*/`) or in the container. The Monkey City passwords are in `secrets/bmc/bmc.env` on the owner's PC (container copies: `/home/claude/bmc/work/.jetpw`, `.profilepw`). Read them from a file or env var only and never echo them. Addresses, formulas, names and short facts are fine.
- **Branches / PRs:** one branch per task, opened with `gh api repos/Bubbagum88/<repo>/pulls`. **Never merge**; the owner merges. Don't wait for merges: stack branches on unmerged work, say so in the PR body, and list the merge order.
- **Attribution:** commits end with
  `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>` and `Claude-Session: <session URL>`.
  PR bodies end with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`, a blank line, and the session URL.
- **Bot ↔ decomp pairing:** every simulator port (BTD5-bot) gets a companion btd5-Decomp PR. It documents the mechanic in `*/docs/` and adds names to `*/symbols/<build>/manual.csv` (`addr,name,level`; image offsets; level named/documented/ported). `cut -d, -f1 manual.csv | sort | uniq -d` must print nothing (BTD5 Android: over `manual/*.csv`).
- **Bit-exact, root cause:** never guess a formula. Read the decompile, and the disassembly for float order. Use `mul_add` exactly where the ARM build emits `fmadd`/`fmsub`, nowhere else. Write any assumption you can't verify into code comments and the PR body. Fix root causes; no workarounds.
- **Owner's machine:** no recursive find/search loops. List folders one level at a time.
- **Reports to the owner:** short. Give PR numbers, what was verified vs assumed, and the merge order.

## Coordinator workflow
The work is split into parallel tracks. Each track gets its own clones so git never collides: `/home/claude/work/{sim,docs,mc,ml}/{btd5-bot,btd5-decomp}`.

| Track | Owns | Next work |
|---|---|---|
| A. BTD5 battle sim | `btd5/sim/src` | Tick order fix (projectiles before towers, sorted tower order), immunities, tower defs + placement, targeting modes, upgrades, economy |
| B. BTD5 decomp docs | btd5-Decomp `btd5/docs`, `manual.csv` | Name and document what the sim touches; `tools/progress.py` after each batch |
| C. Monkey City | `monkey-city/` in both repos | Tile round generator (`CRoundGeneratorV2`, `RoundGenerator.xml`), MOAB rules, tick order, then a city planner |
| D. ML bot | `btd5/env` | Training env + baselines; needs cash, placement and upgrades from track A |

- Spawn one worker per track. Each worker gets a self-contained prompt: these rules, its clone paths, its file ownership and its task list.
- Pass findings between tracks; for example, B's tick-order finding goes to A, and A's new APIs go to D.
- When a worker finishes, check its PRs (`gh api .../pulls/<n> -q .mergeable_state`), then hand it the next tasks.
- Spawning workers needs the Agent tool. A subagent without it can only set up clones and report back.
