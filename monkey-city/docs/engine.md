# Monkey City engine: first look (Android 1.13)

* **Same engine as BTD5 mobile.** `libnative.so` carries the classes the BTD5 work is built on:
  `CBloonFactory`, `CTowerFactory`, `CWeaponFactory`, `CFlagStringConvertor`, `CGameScreen`,
  `CBloonManager`, `CStephenEncryption` and the `DGDATA` file wrapper. The shared tools should apply as-is.
* **Size:** 22.4 MB of arm64 code versus BTD5's 12.0 MB, which fits the added city layer.
* **Toolchain tags:** the same prebuilt-library tags as BTD5 (`GCC 4.9 20150123`, `Android clang 3.8.256229`);
  the main compiler version still has to be pinned like BTD5's (`docs/binary-notes.md` there).
* **Game data** ships unpacked in the APK under `assets/Assets` (about 46 MB). BTD5 kept its data in a
  password-protected archive.
* **Extra library `libd4df6a.so`** (38 KB, NDK r21b, exports `JNI_OnLoad`, uses `pipe2`/`read`/`write`). Not in
  BTD5; probably an integrity/anti-tamper helper. To identify before anything runs or hooks the game.
  SHA-256 `7e294518c5af326cf6990cf8039d08130b7ed301fab28c35d9dc45ff2a37ef62`.

## Exception tables and Ghidra

All 7,728 of Monkey City's C++ exception tables (LSDAs) encode call sites as 4-byte values (`udata4`,
0x03), with a type table (`0x9C`). Ghidra's GCC exception analyzer mis-decodes that encoding: it computes
landing pads inside the exception tables themselves, logs `Failed to disassemble at 011xxxxx` and
`Function body does not contain the landing pad`, and finds none of the catch handlers. BTD5 4.8 mostly
uses ULEB128 call sites (only 173 of 5,107 tables are 4-byte), which is why it was quiet there.

`tools/eh_tables.py` parses the tables itself and checks that every landing pad lies inside its
function: 62,966 call sites, 39,324 landing pads, all inside (spot-checked: pads start with
`mov x20, x0`, the usual save of the exception object). `ghidra_scripts/ApplyExceptionTables.java`
applies the result as a pre-script and turns Ghidra's analyzer off for the program.

## Analyzer pass (`symbols/android-1.13/`)

| | Monkey City 1.13 | BTD5 4.8 |
|---|---|---|
| Functions (`.eh_frame`) | 31,339 | 22,251 |
| RTTI classes / vtables | 2,135 / 2,857 | 1,357 / 1,675 |
| Named from `__PRETTY_FUNCTION__` | 510 | 494 |
| Constructors/destructors (rule checked) | 2,688 (27/27) | 1,425 (14/14) |
| Event handlers (`CObserver<E>`) | 486 | 197 |
| Vtable slots | 9,115 (1,526 inherited) | 6,023 (885) |

**Classes:** 900 shared with BTD5, 1,235 new, 457 BTD5-only (mostly BTD5 screens and the co-op lobby).
The new ones map the city layer:

* City and tiles: `CCityScreen`, `CTile`, `CCityInputManager`, city edit mode, deadzones, friend-city visits.
* Buildings and resources: `CBuildingDefinitionFactory`, `CResourceBuildingUpgradeDefinitionFactory`,
  build/demolish/repair/move events, `CPlayerTaskData*` (timed tasks: building, upgrade, resource, move).
* **Procedural terrain:** `CTerrainGenStep_*` (Grass, Hills, Forest, Jungle, Desert, Snow, Lakes, River,
  Edges, Specials, Treasure, Difficulty, Beautify, Corrections, GroundTypes, VariantHints), so city maps are
  generated from a seed rather than stored. Decoding this gives the bot every tile's terrain and difficulty.
* Progression: quests, Monkey Knowledge (factory, bounties, rank up), XP and city level, crates, Bloonstones.
* Online: Contested Territory and Monkey-vs-Monkey attack events (out of scope for the bot).

## Next
1. Full Ghidra dump (`ghidra_scripts/README.md`, "Monkey City").
2. Asset extraction and an index of the data (towers, bloons, buildings, tiles, quests).
3. Diff the battle data and code against BTD5 to list what the simulator must change.
4. Terrain generator and tile difficulty.
