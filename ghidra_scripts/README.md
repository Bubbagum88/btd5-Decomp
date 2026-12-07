# Ghidra scripts

Java GhidraScripts: Ghidra compiles and runs them itself (no PyGhidra / Python setup).

- `ImportSymbols.java <symbols dir>` — imports `<game>/symbols/<build>/` CSVs (functions, vtables,
  typeinfo, manual names, gameplay comments, and `class_layout.csv`: unnamed functions placed in a
  class from code layout, named `<Class>::fn_<addr>` until a manual name replaces them). Checks the binary's SHA-256 against that folder's
  `binary.sha256` first and stops on a mismatch.
- `tools/class_from_layout.py <symbols dir>` makes `class_layout.csv`: an unnamed function whose
  nearest named neighbours are methods of the same class sits in that class's source file. The rule is
  checked on the already-named functions first (98.9% on Monkey City, 98.7% on BTD5) and the file is
  only written above 97%. Not usable for win-steam yet (its functions.csv has no unnamed entries).
- `ApplyExceptionTables.java <symbols dir>` — **pre-script** (runs before analysis). Applies the C++
  exception tables from `eh_callsites.csv` (made by `tools/eh_tables.py`): function bodies cover their
  catch handlers, handlers are disassembled and marked, and Ghidra's own "GCC Exception Handlers"
  analyzer is switched off for that program, because it mis-decodes 4-byte (`udata4`) call-site tables
  and reports `Failed to disassemble` / `Function body does not contain the landing pad`.
- `DumpDecompiled.java <out dir> <tokens>` — decompiles a selection, one `.c` file per class:
  class names, `0x…` image offsets, and `callsN` to also include everything the selection
  calls N levels deep (std/boost skipped), `all` for every non-third-party function, and
  `threadsN` (default: cores − 1) and `timeoutN` (seconds per function, default 120). Callees land in `<Class>__calls.c`; unnamed global functions
  under `all` land in `global_0xNNN00000.c` by 1 MB address range. Output is
  derived game code: write it to `decompiled/` (gitignored), never commit it.

## One-shot headless run (Windows, PowerShell)

```powershell
$G = "C:\path\to\ghidra_11.x_PUBLIC"          # your Ghidra folder
$R = "E:\Projects\btd5-decomp-bot"
& "$G\support\analyzeHeadless.bat" "$R\secrets\ghidra" btd5 `
   -import "$R\secrets\libnative.so" -overwrite `
   -scriptPath "$R\decomp\ghidra_scripts" `
   -postScript ImportSymbols.java "$R\decomp\btd5\symbols\android-4.8" `
   -postScript DumpDecompiled.java "$R\decomp\decompiled" "CBloon,CBloonManager,CBloonFactory,CPath,CPathManager,CProjectile,CWeapon,CBaseTower,CTowerManager,Economy,CRound,CGameScreen,CEventManager,calls2"
```

First run includes full auto-analysis (expect 10–30 min). Later dumps can reuse the project:
replace `-import ...` with `-process libnative.so -noanalysis`.

## Full dump (everything at once)

```powershell
& "$G\support\analyzeHeadless.bat" "$R\secrets\ghidra" btd5 `
   -process libnative.so -noanalysis -scriptPath "$R\decomp\ghidra_scripts" `
   -postScript ImportSymbols.java "$R\decomp\btd5\symbols\android-4.8" `
   -postScript DumpDecompiled.java "$R\decomp\decompiled-all" all
```

## Re-dump functions that timed out

The full dump ends with `DumpDecompiled: failed 0x… Name` lines and a ready-made
`retry with tokens …` line. Pass those tokens to a second run, with a longer timeout,
into its own folder so the full dump is left alone:

```powershell
& "$G\support\analyzeHeadless.bat" "$R\secrets\ghidra" btd5 `
   -process libnative.so -noanalysis -scriptPath "$R\decomp\ghidra_scripts" `
   -postScript DumpDecompiled.java "$R\decomp\decompiled-retry" 0x3ef814,0x47dbf0,0x48ab5c,timeout1800,payload1024
```

Two kinds of failure, two options:

- `process: timeout`: raise `timeoutN` (seconds). On 4.8, `CGameProfile::Load` (0x45fcd8) needs it.
- `Response buffer size exceeded`: raise `payloadN` (MB, Ghidra default 50). On 4.8 the weapon-task
  factory (0x3ef814), `CPlayerProfileV1::InternalLoad` (0x47dbf0) and 0x48ab5c need it.

## Monkey City (same scripts, its own Ghidra project)

```powershell
$G = "C:\path\to\ghidra_11.x_PUBLIC"
$R = "E:\Projects\btd5-decomp-bot"
& "$G\support\analyzeHeadless.bat" "$R\secrets\ghidra" monkeycity `
   -import "$R\secrets\bmc\libnative.so" -overwrite `
   -scriptPath "$R\decomp\ghidra_scripts" `
   -preScript ApplyExceptionTables.java "$R\decomp\monkey-city\symbols\android-1.13" `
   -postScript ImportSymbols.java "$R\decomp\monkey-city\symbols\android-1.13" `
   -postScript DumpDecompiled.java "$R\monkey-city\decomp\decompiled-all" all
```

Monkey City uses the 4-byte call-site encoding for all 7,728 of its exception tables, so without the
pre-script Ghidra finds none of its catch handlers (and prints thousands of exception-analyzer errors).
The same pre-script works for BTD5 (`btd5\symbols\android-4.8`), where only 173 tables are affected.

The binary is about twice BTD5's size (31,339 functions), so expect the analysis and the dump to take
roughly twice as long. Retries work the same way (`-process libnative.so -noanalysis`).
