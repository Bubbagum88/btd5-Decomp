# Byte-matching feasibility (Android 4.8 libnative.so)

Status 2026-12-13: a matching setup works. 11 of 11 functions tried compile to
the same bytes as the original (relocated fields masked). Tool: `tools/match/`.

## Toolchain (verified from the binary)
- `.comment`: `Android (8490178, based on r450784d) clang version 14.0.6` and
  `Linker: LLD 14.0.6`. `.note.android.ident` says NDK **r25b** (build 8937393).
  So the game code was built with NDK r25b, LLD 14, target API from the NDK.
- Two more `.comment` entries come from static libraries: `Android clang 3.8.256229` (Boost) and
  `GCC 4.9.x 20150123` (zlib, libjpeg, Lua), both from NDK r13b. See "Third-party code" below.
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
| `-fvisibility=hidden` | Own vtables are `adrp+add`. Vtables and typeinfo of classes from other files go through the GOT; LLD 14 relaxes the pairs that sit next to each other to `adrp+add`, and the ones that do not still load from the GOT (CReturnToSenderMovement::Start 0x592694, CGoToTargetMovement::Clone 0x58f470). So declarations are not hidden, and there is no `#pragma GCC visibility push(hidden)`. |
| `-fstack-protector` | 198 functions with character arrays read TPIDR_EL0 (e.g. 0x465c08). `-strong` adds canaries that the original doesn't have. |
| `-g` | `CInput::Update` 0x7afb38 is exact only with it (found by the projectile thread). No matched function of the loaders, maps and towers breaks with it. |
| `-fomit-frame-pointer` | Non-leaf functions save `x30` without `x29` (`stp x30, x19`). |
| `-ffp-contract=on` (clang 14 default) | Collision::CircleCircle 0x70c380 uses `fmadd` inside one expression. |
| `-fPIC`, `-ffunction-sections` | Standard NDK flags; no counter-evidence. |

Constructor aliases (C1 = C2) are the clang default and match.

## Matched so far
`tools/match/src/*.cpp`, run `python3 tools/match/match.py`:
AABoundingBox2D ctor x2, Set, GetScaled (dynamic_cast + assert path, SLP
vectorised), Contains; Economy::AddCash, SpendCash (event dispatch, tail
call); Math::ClampFloat, RoundHalfUp, DegreesFromDir; Collision::CircleCircle (fmadd).

The compiler is the NDK r25b's own clang (`BTD5_NDK`, from dl.google.com), with its libc++, Boost 1.63.0,
json_spirit 4.06 and utf8cpp 2.3 (`BTD5_UTF8`, a folder with `utf8.h`; PyPI's libsass 0.13.7 source has it in `libsass/src`).

## File layout
- .text is in link order. Each file is: destructors of its constant arrays, `_GLOBAL__sub_I_<file>`, then its
  functions in source order, then the inline ones that no earlier file had.
- The start-up code shows which constant headers a file includes, and in which order. `tools/match/src/startup.txt`
  has that for 515 of 613 files; `tools/match/src/constants/` has the headers.

## Hand names are split by area

`btd5/symbols/android-4.8/manual/<area>.csv`, one file per folder of `tools/match/src` (`other.csv` for addresses no
source lists), so that pull requests from different areas do not conflict. Add a line to the file of your folder. A
script that writes `manual.csv` still works: run `python3 tools/split_manual.py` before committing. A branch that added
lines to the old `manual.csv` runs the same after merging main (in the conflict too), then `git add -A btd5/symbols`.
Duplicates: `cat btd5/symbols/android-4.8/manual/*.csv | grep -v '^addr' | cut -d, -f1 | sort | uniq -d` prints nothing.

## Bloons
`tools/match/src/bloon/`: CBloon and 24 status effects, from Monkey City's sources. All but 2 functions are exact:
TakeDamage 0x449754 (same code, other order) and
CRegenStatusEffect::Update 0x54cbfc (operands of one addition). Differences from Monkey City that change play:
- Cripple MOAB: ZOMG (0x8000) at most 0.5 s, BFB (0x4000) at most 2 s, MOABs the full time.
- Regrow: glue doesn't slow it. Losing the effect takes the regrow property away.
- Viral frost: gives its remaining time and `spreads - 1` to every ice and frost task (Monkey City has a bug here).
- The Bloonchipper has no DDT case: a MOAB takes 2 hits of 100, bigger ones 6.
- Foam and the signal flare share status bit 0x8000.

## Bloon manager, factories, rounds, paths, bosses
Same folder, plus `src/ability/` for the boss abilities, their effects and the health bar, and `src/transition/` for animated
values (`CTransitions`, 18 easing curves) and `src/spawner/` for the bloon spawner, `src/boss/` for the boss
event and `src/event/` for the seasonal events `src/quest/` for the daily quests, `src/online/` for the online service (rules in online-service.md) and `src/net/` for the co-op messages, matchmaking, message queue and sockets. 3,593 functions (1197 KB) are exact in these folders.
Not exact yet: those two, 0x400bf4 GetBloonsInRange, 0x5575e0, 0x5578e0 and 0x558044 of CPath,
0x53c104 CStunTowersAbility::Shoot, 0x40b290 (two branches) and 0x40d3a0 of CBossManager. TakeDamage 0x449754 and 0x5578e0 are further off, so match.py doesn't list them.
What the code does: `mechanics/bosses.md`, `mechanics/generated-rounds.md`, `mechanics/bloon-spawner.md`,
`mechanics/seasonal-events.md`, `mechanics/daily-quests.md`.

What the original source looks like, from what made functions exact:
- An argument passed by value has a stack slot of its own; one passed by reference to a temporary shares a slot with others.
  So a frame that is too small, or a temporary in the wrong slot, tells which strings a function takes by value.
- A cast such as `int x = f() * n` in its own local runs later than the same cast inside an argument.
- Unknown fields of a base class must not be one array when a second base has virtual functions: the thunks address
  their fields differently.
- One landing pad per scope that holds a variable or temporary. `T *p; Call(); p = ...` and `Call(); T *p = ...` differ.
- `std::max(0.f, x)` gives fmaxnm, `std::max(x, 0.f)` fmax; `std::min` the same way.
- Two statements never fuse: `float h = k*x; f(x - h)` gives fmul + fsub, `f(x - k*x)` gives fmsub.
- The key table of the masked numbers must be defined in the header (`MaskedCopy::kKeys`, `mc_min.h`). Only then does
  the compiler know its size, and that it can't overlap an object member, and loads all bytes before it stores.
- Texts from `__PRETTY_FUNCTION__` show the original's types: `int32`, `CVec2`, `const bool`.
- The game was built with `-g`: debug values change some branches and nops (found by the projectile work at 0x7afb38;
  `CBloon::Update` became exact with it).
- Variables of inlined functions get their stack slots before the caller's own.
- Macros are visible: every `throw` in one function shares one unreachable block. A `throw` from an inlined function has its own.
- `propagate.py --game btd5 --branches` follows the calls of exact functions and adds the templates they reach.

## Third-party code
`tools/match/build_libs.sh` rebuilds it from the public sources and `libfind.py` compares every function and writes
`symbols/android-4.8/library.csv`: 8,525 functions, 2.37 MB exact, about 98% of the library code.

| Library | Built with |
|---|---|
| OpenSSL 1.0.2n (`android`, engines included) | r25b clang, the game's flags without `-fvisibility=hidden` |
| curl 7.57.0 (configure defaults, with OpenSSL and zlib) | r25b clang `-Os`, without `-fomit-frame-pointer` |
| libpng 1.6.17, TinyXML++, minizip (older than zip64) | r25b clang, the game's flags |
| Lua 5.3.2 (`LUA_USE_POSIX`, `LUA_COMPAT_5_2`) | GCC 4.9 `-O2` |
| zlib 1.2.8, libjpeg 9a | GCC 4.9 `-O0` |
| Boost 1.63.0 libraries | r13b clang 3.8 `-O2`; thread, filesystem and system without `-fvisibility=hidden` |
| libc++, libc++abi, libunwind | prebuilt in r25b |

- The C libraries built with GCC have no unwind tables, so `functions.csv` doesn't list them. libfind uses exported names
  and searches the gaps.
- Not exact: three functions of minizip's `zip.c` (the game has more helper functions, so a changed copy; not traced),
  15 of Boost.Thread, and a few templates of libc++ and TinyXML++.

## How the compare works
`match.py` compiles a source with `flags.txt`, finds each `// MATCH <addr>
<symbol>` in the object, and compares it word by word with the original at
that image offset. Bits a relocation fills (adrp/add/ldst lo12/bl/b) are
masked. LLD 14 relaxes GOT `adrp+ldr` to `adrp+add`; a GOT slot accepts
either, and if both occur in one function they must agree. LLD also moves a load that follows an `adrp` at the end of a page into a patch
block (Cortex-A53 erratum 843419, two places); match.py puts it back before comparing. `--diff` prints both sides. Constants and calls to functions with a known address are checked too.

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
