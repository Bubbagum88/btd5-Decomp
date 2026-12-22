# Byte-matching Monkey City (Android 1.13 libnative.so)

A one-to-one decomp of Monkey City is possible with the exact original compiler
and headers. Status 2026-12-22: 82 functions (15.9 KB) match byte for byte, and 5,586
library functions are identified. Tool: `tools/match/` (shared with BTD5, see
[`btd5/docs/matching.md`](../../btd5/docs/matching.md)).

## Toolchain (verified)
- `.comment` has only `Android clang version 3.8.256229` and `GCC 4.9.x 20150123`.
  Two NDKs have both: r12b and **r13b**. The game was built with **r13b**
  (`android-ndk-r13b-linux-x86_64.zip` on `dl.google.com`); r14b already has clang
  3.8.275480. Game code is clang, OpenSSL is GCC.
- What tells r13b from r12b is libc++. Code in the game zeroes a `std::string` before
  filling it from a literal, which only r13b's headers do (`_LIBCPP_VERSION` 3900). Its
  prebuilt libc++ also explains 1,118 functions, against 904 for r12b's.
- That NDK also has the original libc++abi, libgcc and bionic headers. BTD5 needs
  NDK r25b for the same.
- Boost is 1.63 (paths in assert strings), OpenSSL 1.0.2n, libcurl 7.57.0,
  libpng 1.6.17, zlib 1.2.8, Lua 5.3.2 (version strings).
- The NDK's clang needs `libncurses.so.5`/`libtinfo.so.5`. Symlinks to version 6 on
  `LD_LIBRARY_PATH` work.

## Compiler flags (`tools/match/flags-mc.txt`)
| Flag | Evidence |
|---|---|
| `-fstack-protector` (not `-strong`) | `CaptureXP` 0x68173c passes addresses of locals and has no canary; functions with char buffers (0x681d98) have one |
| `-O3` | more template instances found at -O3 than at -O2 (123 against 108 with the r12b headers) |
| no fp contraction | `CaptureCash` 0x6817e0 keeps `fmul` + `fadd` (this clang's default) |
| `-fvisibility=hidden` | calls between game functions are direct, not through the PLT |
| `-DNDEBUG` | `boost::shared_ptr::operator->` has no null check (`OwnsTile` 0x715124) |
| `-fno-strict-aliasing` | `vector::push_back` reloads the end pointer after storing the element (`AddOwnedTile` 0x714f30) |
| frame pointer kept | prologues set `x29` (default for this target) |

## Matched units (`tools/match/mc/`)
Run `python3 tools/match/match.py --game mc`. `MC_NDK` and `MC_BOOST` point to NDK r13b
and the Boost 1.63.0 headers. The file name `BloonsMonkeyCityFixedFormulae.cpp`, the
`CITY_FORMULA` namespace and the event classes are in the binary; other names are ours.

| Unit | Matched | Covers |
|---|---|---|
| `BloonsMonkeyCityFixedFormulae.cpp` | 16 | capture cash, XP, Bloonstones, tiers, Bloonstone prices |
| `Tile.cpp`, `TileSort.cpp`, `TileDefinition.cpp`, `TileGrid.cpp`, `OwnedTiles.cpp` | 13 | tile difficulty and rewards, tracks, neighbours, owned tiles |
| `CityManager.cpp`, `Buildings.cpp`, `Currency.cpp` | 24 | building counts and limits, build blockers, collecting cash, building timers, cash and Bloonstone changes, owned upgrades |
| `GameRules.cpp`, `Knowledge.cpp`, `UpgradeMask.cpp` | 13 | tower and upgrade prices in a battle, upgrade masks, knowledge ranks |
| `RoundGenerator.cpp`, `RoundManager.cpp`, `RoundSpawner.cpp` | 9 | round count, budgets and affordable bloons of a tile, round counter |
| `Obfuscated.cpp` | 7 | the anti-tamper values |

Same logic, not the same bytes yet (`NEAR`):

| Function | Words that differ |
|---|---|
| `BloonstoneSkipCost` 0x6815d8 | 5 of 72, scheduling |
| `DifficultyForTier` 0x681b14 | 26 of 34, scheduling |
| `CanResearchTowerUpgrade` 0x8e29cc | 4 of 182, order of four setup instructions |
| `PickTheme` 0x843e4c | 17 of 47, the original converts the roll to float before the first loop |

Seen on the way:
- `CountBuiltBuildings` 0x715648 has a bug. In its second list (city state +0x128) it compares
  the id there, but adds the "built" flag of the building at the same index in the
  first list (+0x110). The simulator does not model this.
- `CaptureXP` calls `Clamp(0, 5, tier)`, with the arguments in the wrong order. It
  returns `min(5, tier)`, which is the same for the tiers that exist (0 to 5).
- `CaptureBloontonium` 0x68184c returns 0 whatever it is given.
- `DifficultyForTier` 0x681b14 is the reverse of the capture tier: tier (at least 1; 3 at
  most if `d < 6`, 4 at most if `d < 10`) to difficulty, with `d = cityLevel * scale`. Tier 5
  gives `d * 1.8`, the others `d * (high + low) * 0.5` of the tier's band. Its callers
  are not traced.

## How to get a match
What usually decided the last differing words:
- **Getters.** Fields read through a by-value getter get their own copy on the stack.
- **Small helpers.** Code that was in an inlined member function branches differently from
  the same code written out in place.
- **What the unit can see.** Bodies that were in another file must stay there, or this clang
  inlines them. `Obfuscated` has to be visible, or callers of `Set` do not tail-call.
- **Declaration order** of locals sets stack slots. A named `std::string` and a temporary
  are destroyed at different points.
- **Ternary or `if`.** `it == end ? 0 : x` and `it != end ? x : 0` pick opposite `csel`s.
- **Types.** Pointers to a derived class differ from pointers to the base (`GetCaptureXP`).
- Virtual destructors are inline, so that the unit emits the vtable. Globals reached through
  the GOT need default visibility.

## Library code
`tools/match/libfind.py` compiles nothing itself: it takes object files, masks the
relocated fields and looks for each function at the known function starts, then
follows calls to name more. `tools/match/build_libs_mc.sh <sources>` builds the
libraries and writes `symbols/android-1.13/library.csv`.

| Source | Functions found | Bytes |
|---|---|---|
| OpenSSL 1.0.2n (GCC 4.9, flags from its own `compiler:` string) | 3,710 | 608 KB |
| libc++, libc++abi, libgcc (prebuilt in the NDK) | 1,311 | 426 KB |
| libpng 1.6.17 (clang -O3), boost 1.63 (clang -O2) | 357 | 114 KB |
| STL/boost templates (`mc/lib/instances.cpp`) | 208 | 70 KB |

Template names can have the wrong type arguments: `map<string,int>` and
`map<string,float>` compile to the same bytes. zlib was tried and does not match with
these flags. Lua, curl, libjpeg and TinyXML++ are not done.

## What is left
| Part | Functions | Bytes |
|---|---|---|
| Static initialisers and import code, 0x1d6650-0x65c000 | 4,682 | 4.7 MB |
| Game, engine and template code, 0x65c000-0xcd0000 | 18,171 | 6.7 MB |
| Third-party code not identified yet, 0xcd0000+ | 2,900 | 1.2 MB |

Of the game part, 12,303 functions are under 256 bytes but hold only 0.8 MB. The
195 functions over 4 KB hold 1.6 MB. A full match is a long project; unit by unit,
starting with the rules the bot needs, is the useful order.
