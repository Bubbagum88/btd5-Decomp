# Windows (Steam) build

| | Steam, Windows | Android 1.13 |
|---|---|---|
| Binary | `MonkeyCity-Win.exe`, 32-bit x86 PE, MSVC, linked 2024-08-07 | `libnative.so`, arm64 ELF, clang |
| SHA-256 | `12f6e553751a06a2102707801e2641ed9e6ed4185e941ba0bad5c3069b9a0dec` | `e2eae793…6b10` |
| Code | `.text` 11.9 MB | 14.2 MB |
| RTTI | 3,141 MSVC type descriptors, 3,761 vtables | 2,135 classes, 2,857 vtables |
| Debug info | none shipped (the build's `.pdb` path, `D:\BuildAgent\…\MonkeyCity-Win.pdb`, is referenced only) | none |

Same game code (same class names: `CTerrainGenStep_*`, `CCityManager`, `NKDLCManagerImpl` …). The Steam install
also ships the track bundles (`AssetBundles/*.jet`, see tracks.md), which makes it the source for battle tracks,
and the build the bot can run and drive on a PC.

## Names carried over from Android (`symbols/win-steam/`)

`tools/transfer_names.py` matches each class's vtables between the two builds (RTTI gives the class in both;
virtual functions keep their declaration order). Rules and checks are in the script's docstring; in short:

* Itanium's two destructor slots (complete D1, deleting D0) become MSVC's one scalar deleting destructor. A pair
  is collapsed when named as a destructor, or, when exactly one is unaccounted for, when exactly one adjacent pair
  has D0 calling `operator delete` and D1 not (D0 inlines D1, so "D0 calls D1" does not work: tried, 6 hits).
* Secondary vtables are paired in order (their offsets halve on 32-bit).
* A class is used only if the slot counts then match exactly. A Windows function reached from several Android
  functions (MSVC folds identical functions) stays unnamed.

Result: 1,568 vtables matched (1,104 destructor pairs found in the code), **3,025 Windows functions named**;
328 vtables skipped on count, 828 classes exist only on Android (JNI, Android screens), 200 folded functions left
unnamed.

**Check:** for matched pairs where both builds reference string literals, 132 of 146 (90%) share at least one.
Most of the 14 others are compiler artefacts: MSVC adds its own strings (`vector<T> too long`, source paths) and
the Android linker merges string tails, so a pointer lands mid-string.

## Ghidra

```powershell
& "$G\support\analyzeHeadless.bat" "$R\secrets\ghidra" monkeycity-win `
   -import "$R\secrets\bmc\steam\MonkeyCity-Win.exe" -overwrite `
   -log "$R\monkey-city\decomp\ghidra-win-analysis.log" `
   -scriptPath "$R\decomp\ghidra_scripts" `
   -postScript ImportSymbols.java "$R\decomp\monkey-city\symbols\win-steam" `
   -postScript DumpDecompiled.java "$R\monkey-city\decomp\decompiled-win" all
```

(For an already analysed project: `-process MonkeyCity-Win.exe -noanalysis` instead of `-import … -overwrite`.)
Ghidra's own MSVC RTTI analyzer also names classes and vtables; `ImportSymbols` adds the carried-over names.
