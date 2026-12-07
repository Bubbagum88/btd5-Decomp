# Binary notes — Android 4.8 `libnative.so`

Recorded 2026-12-06.

## Toolchain (for a byte-matching rebuild)
- `.comment`: `Android (8490178, based on r450784d) clang version 14.0.6` and `Linker: LLD 14.0.6`.
  Build 8490178 is the clang shipped in **Android NDK r25b**, which is public. Game code was compiled with it.
- `.note.android.ident`: NDK `r25b`, build `8937393`.
- Two older tags come from prebuilt static libraries linked in: `Android clang version 3.8.256229`
  and `GCC: (GNU) 4.9.x 20150123`. Those functions can't be matched with r25b. Treat them as
  third-party and leave them as data.
- C++ runtime: libc++ (`std::__ndk1`), statically linked, with libc++abi (RTTI, exceptions).
- A matching decomp would compile one function at a time with r25b clang++ (`-O2`/`-Os` and
  flags still to be found, aarch64, `-fPIC`) and diff its object code against the original
  bytes (objdiff-style).

## Symbols
- Stripped: no `.symtab`, no debug sections.
- 7,362 exported (`.dynsym`) definitions, almost all `std::` / `boost::` templates.
  Game functions are not exported.
- **RTTI is present**: 577 game class names (`symbols/rtti-classes-android-4.8.txt`),
  including 38 `CGameNetworkEvent<eNetworkEventType N>` instantiations (N = 1..38) —
  the co-op message set.
- With RTTI, vtables can be located and named, which names every virtual method slot
  and gives class sizes/hierarchies. Ghidra's RTTI class-recovery script
  (`RecoverClassesFromRTTIScript`) is the first thing to run.

## Strings worth knowing
- Build path leak: `/Users/sheldon/Documents/Development/buildAgent/...` (macOS CI).
  Check whether the macOS build of BTD5 ships with symbols — the NK framework decomp
  (DisabledMallis/NKFrameworkDecomp) was sourced from symbol-rich macOS builds of
  another NK game.
- `__PRETTY_FUNCTION__`-style strings survive in asserts/logs, e.g.
  `virtual InfoType *CBaseDataList<SProjectileSkinInfo>::GetInfo(std::string, bool)`.
  Each one names the function that references it → cheap function naming.
- `Assets/BTD5.jet`: the encrypted data archive. Its password is a string in this
  library (not recorded here; see local `secrets/secrets.env`).

## Other native libs in the split
`libcrashlytics*.so`, `libapplovin-native-crash-reporter.so` — telemetry, ignore.

## Protection
The APK uses Google Play Automatic Integrity Protection (`com.pairip.*`): modified or
re-signed APKs refuse to run. Hooking must attach to the running process (root:
Zygisk / Frida server), not repack the APK.

## Prior work (reference only, do not copy code)
- NKHook/BTD5-Decomp — Steam exe, mostly framework/UI, gameplay files are stubs.
  Useful: `CProjectile` field offsets (Windows x86 layout, will differ on arm64).
- DisabledMallis/NKFrameworkDecomp — NK engine ("NewFramework").
