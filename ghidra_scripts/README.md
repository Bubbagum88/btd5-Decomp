# Ghidra scripts

- `ImportBTD5Symbols.py <symbols dir>` — imports `symbols/<build>/` CSVs (functions, vtables,
  typeinfo, manual names, gameplay comments). Checks the binary's SHA-256 first.
- `DumpDecompiled.py <out dir> <classes>` — decompiles every function in the listed classes
  (comma-separated; `re:<regex>` also accepted outside Windows), one `.c` file per class. Output is derived game code: write it to `decompiled/`
  (gitignored), never commit it.

## One-shot headless run (Windows, PowerShell)

```powershell
$G = "C:\path\to\ghidra_11.x_PUBLIC"          # your Ghidra folder
$R = "E:\Projects\btd5-decomp-bot"
& "$G\support\analyzeHeadless.bat" "$R\secrets\ghidra" btd5 `
   -import "$R\secrets\libnative.so" -overwrite `
   -scriptPath "$R\decomp\ghidra_scripts" `
   -postScript ImportBTD5Symbols.py "$R\decomp\symbols\android-4.8" `
   -postScript DumpDecompiled.py "$R\decomp\decompiled" "CBloon,CBloonManager,CBloonFactory,CPath,CPathManager,CProjectile,CWeapon,CBaseTower,CTowerManager,Economy,CRound,CGameScreen,CEventManager"
```

First run includes full auto-analysis (expect 10–30 min). Later dumps can reuse the project:
replace `-import ...` with `-process libnative.so -noanalysis`.
