# Byte-matching Monkey City (Android 1.13 libnative.so)

A one-to-one decomp of Monkey City is possible with the exact original compiler
and headers. Status 2026-12-22: 16 functions match byte for byte, and 5,198
library functions are identified. Tool: `tools/match/` (shared with BTD5, see
[`btd5/docs/matching.md`](../../btd5/docs/matching.md)).

## Toolchain (verified)
- `.comment` has only `Android clang version 3.8.256229` and `GCC 4.9.x 20150123`:
  both come from **NDK r12b**, still on `dl.google.com`
  (`android-ndk-r12b-linux-x86_64.zip`). Game code is clang, OpenSSL is GCC.
- That NDK also has the original libc++ (`std::__ndk1`), libc++abi, libgcc and
  bionic headers. BTD5 needs NDK r25b for the same.
- Boost is 1.63 (paths in assert strings), OpenSSL 1.0.2n, libcurl 7.57.0,
  libpng 1.6.17, zlib 1.2.8, Lua 5.3.2 (version strings).
- The NDK's clang needs `libncurses.so.5`/`libtinfo.so.5`. Symlinks to version 6 on
  `LD_LIBRARY_PATH` work.

## Compiler flags (`tools/match/flags-mc.txt`)
| Flag | Evidence |
|---|---|
| `-fstack-protector` (not `-strong`) | `CaptureXP` 0x68173c passes addresses of locals and has no canary; functions with char buffers (0x681d98) have one |
| `-O3` | 123 template instances found at -O3 against 108 at -O2; no matched game function tells them apart yet |
| no fp contraction | `CaptureCash` 0x6817e0 keeps `fmul` + `fadd` (this clang's default) |
| `-fvisibility=hidden` | calls between game functions are direct, not through the PLT |
| frame pointer kept | prologues set `x29` (default for this target) |

## Matched: `Game/BloonsMonkeyCityFixedFormulae.cpp`
Source: `tools/match/mc/BloonsMonkeyCityFixedFormulae.cpp`, run
`python3 tools/match/match.py --game mc`. The file name and the `CITY_FORMULA`
namespace are in the binary, function names are ours. It covers capture cash, XP,
Bloonstones, tier, the Bloonstone to cash price and a few constants.

`BloonstoneSkipCost` 0x6815d8 (5 words differ) and `DifficultyForTier` 0x681b14
do the same maths but are scheduled differently; they are marked `NEAR`.

Seen on the way:
- `CaptureXP` calls `Clamp(0, 5, tier)`, with the arguments in the wrong order. It
  returns `min(5, tier)`, which is the same for the tiers that exist (0 to 5).
- `CaptureBloontonium` 0x68184c returns 0 whatever it is given.
- `DifficultyForTier` 0x681b14 is the reverse of the capture tier: tier (at least 1; 3 at
  most if `d < 6`, 4 at most if `d < 10`) to difficulty, with `d = cityLevel * scale`. Tier 5
  gives `d * 1.8`, the others `d * (high + low) * 0.5` of the tier's band. Its callers
  are not traced.

## Library code
`tools/match/libfind.py` compiles nothing itself: it takes object files, masks the
relocated fields and looks for each function at the known function starts, then
follows calls to name more. `tools/match/build_libs_mc.sh <sources>` builds the
libraries and writes `symbols/android-1.13/library.csv`.

| Source | Functions found | Bytes |
|---|---|---|
| OpenSSL 1.0.2n (GCC 4.9, flags from its own `compiler:` string) | 3,710 | 608 KB |
| libc++, libc++abi, libgcc (prebuilt in the NDK) | 1,070 | 233 KB |
| libpng 1.6.17 (clang -O3), boost 1.63 (clang -O2) | 295 | 86 KB |
| STL/boost templates (`mc/lib/instances.cpp`) | 123 | 27 KB |

Template names can have the wrong type arguments: `map<string,int>` and
`map<string,float>` compile to the same bytes. zlib was tried and does not match with
these flags. Lua, curl, libjpeg and TinyXML++ are not done.

## What is left
| Part | Functions | Bytes |
|---|---|---|
| Static initialisers and import code, 0x1d6650-0x65c000 | 4,683 | 4.7 MB |
| Game, engine and template code, 0x65c000-0xcd0000 | 18,284 | 6.7 MB |
| Third-party code not identified yet, 0xcd0000+ | 3,174 | 1.4 MB |

Of the game part, 12,323 functions are under 256 bytes but hold only 0.8 MB. The
195 functions over 4 KB hold 1.6 MB. A full match is a long project; unit by unit,
starting with the rules the bot needs, is the useful order.
