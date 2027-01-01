# Ghidra tooling benchmark (2026-12-31)

Question: does a community Ghidra extension beat the current recipe
(`ghidra_scripts/README.md`: `ApplyExceptionTables` pre-script + `ImportSymbols`) for
BTD5 Android 4.8 `libnative.so`? Decision: **no tool clearly wins; the recipe stays as it is.**

## What this project decompiles

- AArch64 (ARM64) Android `libnative.so`, C++ with libc++, RTTI present (577 game classes).
- Target is a **readable, named decomp** first. The long-term goal is a byte-for-byte match, which
  is built per function with NDK r25b clang and diffed in our own `tools/match/` harness.
  Ghidra is only used for reading, naming and class/vtable recovery.
- Only one BTD5 build is available locally (4.8), so version diffing has no second input yet.

## Baseline binary

- `secrets/libnative.so` (not committed), SHA-256 `1bcd20a7…230a`, matches `btd5/symbols/android-4.8/binary.sha256`.
- Ghidra 11.4.2 PUBLIC, headless, OpenJDK 21, 4 cores, 15 GB RAM, one run at a time per project.
- `BenchStats.java` (this folder) counts functions, default-named functions (`FUN_*`), functions
  inside a non-global namespace, and distinct namespaces. Output lines start `STATS`.

## Measured results

| Run | Functions | Default-named (`FUN_*`) | Named | In a namespace | Distinct namespaces | Wall time |
|---|---|---|---|---|---|---|
| A. stock import, Ghidra auto-analysis | 27,000 | 16,269 | 10,731 | 3,082 | 296 | 391 s |
| B. recipe: `ApplyExceptionTables` + `ImportSymbols` | 26,996 | 5,924 | 21,072 | 13,253 | 1,603 | 517 s |
| C. B + built-in `RecoverClassesFromRTTIScript` | 26,996 | 5,924 | 21,072 | 13,253 | 1,603 | 12 s extra |

- "Named" includes demangled names from the stock import, so A already has 7,362 exports named.
- C: the built-in RTTI recovery reported **"No new classes recovered"** on top of B. `ImportSymbols`
  already created the class namespaces from `vtables.csv` / `typeinfo.csv`.
- Control: RTTI recovery on A (stock import, no `ImportSymbols`) logged many
  `No class for vtable : <name>-in-Global` errors and then stalled. Killed with no result after several minutes.
  Not counted.
- Known metric gap: `class_symbols` (count of symbols of type `CLASS`) is 0 in every run, and the
  per-function `CLASS` parent count (2,059 in A, 1,579 in B) does not agree with the namespace count.
  Treat the namespace numbers as the reliable ones until `BenchStats` is fixed.

## Tool-by-tool

Status of each tool is from release notes and web search only, unless marked "benchmarked".

| Tool | License | Ghidra 11.x | Fit for us | Status |
|---|---|---|---|---|
| Built-in `RecoverClassesFromRTTIScript` | Apache-2.0 (Ghidra) | yes | RTTI present, so this is the first thing to try | **benchmarked: no gain after `ImportSymbols`** |
| Built-in FunctionID (FID) | Apache-2.0 (Ghidra) | yes | Stock libraries are x86/Windows/Linux only (`vs20xx_*.fidbf`); none for AArch64 Android | Not run. Would need our own FID DB built from our rebuilt third-party libs (`btd5-matching-libs.md`) |
| BinExport + BinDiff | Apache-2.0 (BinExport); BinDiff is free-to-use, closed source | BinExport release tagged for Ghidra 11.0.3 (`v12-20240417`); 11.4.2 not checked | Only useful with two builds of the same binary; we have one BTD5 build | Not run: no second input |
| Ghidra C++ Class Analyzer (astrelsky) | see repo | not verified | Overlaps with built-in RTTI recovery | Not run; compatibility unverified |
| CERT OOAnalyzer (via Kaiju / Pharos) | BSD-style (CERT / Carnegie Mellon) | not verified | Overlaps with RTTI recovery; heavier install | Not run |
| Ghidrathon | Apache-2.0 | v4.0.0 release exists; compatibility with 11.4.2 not verified | Python 3 scripting. Our scripts are Java and already work | Not run; low priority |
| objdiff | MIT/Apache-2.0 | aarch64 support in its core crate, unverified for our flags | Diffs compiled objects against the target, same job as `tools/match/` | Not run. Could replace our diff step later |
| decomp.me | AGPL (site) | not verified | Web matching; ARM64 with NDK r25b clang unverified | Not run |

## Recommendation

1. Keep the recipe in `ghidra_scripts/README.md`. It roughly doubles named functions and
   namespaces, and it costs about 9 minutes per run.
2. Do not add the built-in RTTI recovery to the recipe. It adds nothing once `ImportSymbols` has run.
3. Next worth benchmarking: FunctionID built from our rebuilt third-party libraries. It is built into
   Ghidra and could mark the library code we skip. Build it, then compare `library.csv` coverage.
4. objdiff is worth a look for the matching loop (it is not a Ghidra tool). Measure it against `tools/match/match.py` on one matched function before changing anything.

## Not done

- BinDiff/BinExport, OOAnalyzer, the C++ Class Analyzer, Ghidrathon and decomp.me were not installed or run.
- The baseline is a single binary (BTD5 4.8). Results may differ on Monkey City (`libnative.so`, 31k functions).
- Ghidra's own run times were measured on one run each, on a shared 4-core container.

## Reproduce

```sh
GHIDRA_HEADLESS_MAXMEM=5G analyzeHeadless <proj> <name> -import libnative.so \
  -scriptPath <dir with BenchStats.java> -postScript BenchStats.java           # run A
# run B: add -preScript ApplyExceptionTables.java <symbols dir> -postScript ImportSymbols.java <symbols dir>
```

Scripts for runs A and B: `ghidra_scripts/` in this repo. `BenchStats.java` is in this folder.
