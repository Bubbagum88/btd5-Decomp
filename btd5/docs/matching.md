# Byte-matching feasibility (Android 4.8 libnative.so)

Status 2026-12-13: a matching setup works. 11 of 11 functions tried compile to
the same bytes as the original (relocated fields masked). Tool: `tools/match/`.

## Toolchain (verified from the binary)
- `.comment`: `Android (8490178, based on r450784d) clang version 14.0.6` and
  `Linker: LLD 14.0.6`. `.note.android.ident` says NDK **r25b** (build 8937393).
  So the game code was built with NDK r25b, LLD 14, target API from the NDK.
- Two more `.comment` entries come from prebuilt static libraries:
  `Android clang 3.8.256229` and `GCC 4.9.x 20150123`. Candidates: the
  third-party libs linked after the game code (zlib 0x8c10ec+, libjpeg
  0x8ccae0+, Lua 0x8f9734+, OpenSSL 0x91af34-0xa69718). Which lib uses which
  compiler is not checked yet. These do not need to be rewritten: they can be
  linked as prebuilt objects (or rebuilt from their public source versions).
- libc++ (`std::__ndk1`, 0xa780dc+) is the NDK r25b `libc++_static`; it is
  built with PAC/BTI (`paciasp`), the game code is not.
- Game code is image 0x3608b0-0x8c10ec: 14,339 functions, 5.6 MB. This count
  includes boost and libc++ template instances that the game TUs emit; they
  match for free once the headers match.

## Compiler flags (each one proven by a function)
See `tools/match/flags.txt`.

| Flag | Evidence |
|---|---|
| `-O3` | GetScaled 0x745b2c: return blocks are tail-duplicated (3-insn epilogue copied into each path). -O2 shares one epilogue. |
| `-fno-strict-aliasing` | AABoundingBox2D(const CRect&) 0x745ae0: every load stays after the previous store, vptr store first. With TBAA clang hoists all loads. |
| `-fvisibility=hidden` + hidden declarations | vtables and typeinfo of classes from other TUs are `adrp+add`, never GOT loads. `-fvisibility=hidden` alone still uses the GOT for undeclared-here typeinfo, so the build must hide declarations too (e.g. `#pragma GCC visibility push(hidden)` in a common header, or `-fvisibility` plus attributes). Assumption: the exact mechanism is unknown; the pragma reproduces it. |
| `-fomit-frame-pointer` | Non-leaf functions save `x30` without `x29` (`stp x30, x19`). |
| `-ffp-contract=on` (clang 14 default) | Collision::CircleCircle 0x70c380 uses `fmadd` inside one expression. |
| `-fPIC`, `-ffunction-sections` | Standard NDK flags; no counter-evidence. |

Constructor aliases (C1 = C2) are the clang default and match.

## Matched so far
`tools/match/src/*.cpp`, run `python3 tools/match/match.py`:
AABoundingBox2D ctor x2, Set, GetScaled (dynamic_cast + assert path, SLP
vectorised), Contains; Economy::AddCash, SpendCash (event dispatch, tail
call); Math::ClampFloat, RoundHalfUp, DegreesFromDir; Collision::CircleCircle (fmadd).

The compiler here is **upstream LLVM 14.0.6** (GitHub release), not the NDK
build: `dl.google.com` is blocked in cloud sessions. All 11 matched anyway.
The Android build carries a few cherry-picks, so some functions may need the
real NDK. To get it: download `android-ndk-r25b-linux.zip` on the PC, put it
in the gitignored `secrets/` folder, stage it, and set
`MATCH_CC=<ndk>/toolchains/llvm/prebuilt/linux-x86_64/bin/clang++`.

## How the compare works
`match.py` compiles a source with `flags.txt`, finds each `// MATCH <addr>
<symbol>` in the object, and compares it word by word with the original at
that image offset. Bits a relocation fills (adrp/add/ldst lo12/bl/b) are
masked. LLD 14 relaxes GOT `adrp+ldr` to `adrp+add`; a GOT slot accepts
either. `--diff` prints both sides. Not checked yet: that each relocation
points at the right target symbol (needs the symbol map; next step).

## What is still missing for a full matching build
1. NDK r25b sysroot and libc++ headers. Most game code uses `std::string`,
   `std::vector`, `std::map`, boost; those need the exact NDK headers.
2. Class layouts and headers for ~1,580 classes (`class_layout.csv` and the
   RTTI give a start).
3. Relocation target checks, then a progress score in bytes matched.
4. Whole-binary match: object order (.text order = link order), .rodata,
   .data, .eh_frame, .gcc_except_table, and the prebuilt libs. This only
   becomes possible once every TU of the game matches.

## Effort estimate (assumption, from 11 small functions)
| Size | Functions | Bytes | Notes |
|---|---|---|---|
| < 64 B | 4,783 | 0.10 MB | minutes each once headers exist; good for an automated loop |
| 64-256 B | 3,961 | 0.54 MB | ~15-30 min each |
| 256 B-1 KB | 4,392 | 1.98 MB | 1-3 h each, STL inlining and EH tables |
| 1-4 KB | 1,078 | 1.89 MB | several hours each |
| > 4 KB | 125 | 1.12 MB | days each (large switch / factory code) |

Small functions are about 8,700 of 14,300 but only 12% of the bytes. Function
level matching of all game code is many months of agent time; a byte-identical
`.so` comes after that. A realistic first goal: headers for the gameplay
classes the sim uses, plus an automated agent loop over functions under 256 B.
