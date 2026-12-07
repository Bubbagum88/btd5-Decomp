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

## Next
1. Asset extraction and an index of the data (towers, bloons, buildings, tiles, quests).
2. `tools/analyze_libnative.py` on the binary → `symbols/android-1.13/`.
3. Full Ghidra dump (`ghidra_scripts/README.md`).
4. Diff the battle data and code against BTD5 to list what the simulator must change.
