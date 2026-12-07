# Ghidra scripts

Java GhidraScripts: Ghidra compiles and runs them itself (no PyGhidra / Python setup).

- `ImportBTD5Symbols.java <symbols dir>` — imports `symbols/<build>/` CSVs (functions, vtables,
  typeinfo, manual names, gameplay comments). Checks the binary's SHA-256 first.
- `DumpDecompiled.java <out dir> <classes>` — decompiles every function in the listed classes
  (comma- or space-separated; on Windows cmd.exe splits on commas anyway, both work;
  `re:<regex>` also accepted outside Windows), one `.c` file per class. Output is derived game code: write it to `decompiled/`
  (gitignored), never commit it.

## One-shot headless run (Windows, PowerShell)

```powershell
$G = "C:\path\to\ghidra_11.x_PUBLIC"          # your Ghidra folder
$R = "E:\Projects\btd5-decomp-bot"
& "$G\support\analyzeHeadless.bat" "$R\secrets\ghidra" btd5 `
   -import "$R\secrets\libnative.so" -overwrite `
   -scriptPath "$R\decomp\ghidra_scripts" `
   -postScript ImportBTD5Symbols.java "$R\decomp\symbols\android-4.8" `
   -postScript DumpDecompiled.java "$R\decomp\decompiled" "CBloon,CBloonManager,CBloonFactory,CPath,CPathManager,CProjectile,CWeapon,CBaseTower,CTowerManager,Economy,CRound,CGameScreen,CEventManager"
```

First run includes full auto-analysis (expect 10–30 min). Later dumps can reuse the project:
replace `-import ...` with `-process libnative.so -noanalysis`.
