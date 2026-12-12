# Hacker flag (Android 1.13)

Monkey City keeps a per-save "hacker" flag. It is set when the game's memory-tamper checks fail, it is
saved in the profile, it is mirrored to Ninja Kiwi's server, and it puts the player in a separate
Contested Territory pool and changes ad eligibility. BTD5 has the same tamper checks but no flag; see
[`btd5/docs/hack-detection.md`](../../btd5/docs/hack-detection.md).

Addresses are image offsets (Ghidra shows image + 0x100000).

## Where it lives

| Place | What | Evidence |
|---|---|---|
| `CPlayerProfile + 0xc08` | `int HackCheck`, a bit mask of reason codes | `0x804a0c` ORs into it, `0x804a1c` zeroes it |
| Profile JSON key `"HackCheck"` | Same int, written by the profile writer `0x804aa0`, read back by `0x80b03c` | key is an inline 9-char SSO string |
| NK bank `"NK_ACCDATA"`, key `"0x0A"` | Server copy, an int in `CBankData` (the client cache of NK "bank" balances, filled by `CBankData::BankBalancesResponse` `0x6aeed8`) | `CBankData` lives at `context + 0x1f0` |

The profile is also uploaded by the cloud save (`CProfileControl`), so `HackCheck` travels with the
cloud save as well as through the bank key.

### Reason bits

| Bit | Set by |
|---|---|
| `0x08` | A protected value failed its self-check (`HackDetect::Report`, below) |
| `0x40` | The server copy says flagged (`SyncHackFlagWithBank`, below) |

No other values are passed to `CEvent_HackDetected` in this build.

## Detection: protected values

Values the game wants to protect are stored twice, each copy XOR-masked with a 4-byte key picked at
random (`rand() % 16`) from a 16-entry key table (`DAT_01672d11..14`, 4 bytes per entry). Layout:
`u32 enc_a; u8 key_a; pad[3]; u32 enc_b; u8 key_b; pad[3]`. Every read decodes both copies; if they
differ, the getter calls `HackDetect::Report("unknown")` and returns copy A. A memory editor that
changes only one copy, or changes a copy without re-masking it, trips the check.

In BTD5 the key table is seeded from `time(NULL)` with the MINSTD (48271) generator, each byte kept in
0x40..0xFF (`0x4146bc`). The Monkey City seeding function was not re-read; the getter layout matches.

`HackDetect::Report` (`0xb7de28`): if the event manager exists and fewer than 3 reports were sent this
session (`DAT_017a0ff0 <= 2`), queue a `CEvent_HackDetected { type = 8, reason, detail = "unknown" }`.
Every caller passes `"unknown"` as the reason.

Callers (10 sites):

| Caller | Protected value |
|---|---|
| `CTutorialManager::vf7` `0x77438c` | current city `+0x30` (city array at profile `+0x1f8`, stride `0x2e8`, index profile `+0x210`) |
| `0x6814c0`, `0x681300` | getters of a protected int; `0x6814c0` reads city `+0x30`, which `C_AdHandler` compares with 4 (probably city level; not verified) |
| `0x676464` | profile `+0xbf8`, saved as `"BossAttempt"` |
| `0x69db80`, `0x7ea3f0` | not identified |
| `0xb09338`, `0xb09340`, `0xb09348`, `0xb09350` | four protected ints at `+0x298`, `+0x2a8`, `+0x2b8`, `+0x2c8` of one object (owner not identified) |

## Setting the flag

`CBloonsTD5Game` subscribes to `CEvent_HackDetected` during `LoadContent`
(`CEventManager::Subscribe(..., &typeinfo_CEvent_HackDetected)`). The handler
`CBloonsTD5Game::OnEvent_HackDetected` (`0x695304`) calls `FlagHacker` (`0x6951d8`, vtable slot 40):

1. `profile.HackCheck |= event.type`; then `CPlayerProfile::RequestSave(profile, 0)` (`0x7fe564`, marks
   the profile dirty).
2. If `CBankData` exists and the LiNK session state is 1 (`0xc3d0bc` reads `+0x78` of the singleton at
   `DAT_017b74d0`; "1 = logged in" is an assumption), `CBankData::SetValue("NK_ACCDATA", "0x0A", 1)`
   (`0x6aa76c`).
3. If `IsHacker()`, clear byte 0 of the NK session singleton (`0xb7e248`, default 1). What that byte
   controls was not traced.

## Reading the flag

`CBloonsTD5Game::IsHacker` (`0x69530c`, vtable slot 23, offset `0xb8`):

```
if bank exists:
    v, found = bank.GetValue("NK_ACCDATA", "0x0A")      # 0x6adfc8, per NK user id or "LOCAL"
    if found and v < 1: profile.HackCheck = 0; RequestSave; return false
    if v > 0: return true
return profile.HackCheck > 0
```

So the server copy wins in both directions: a server value of 0 (or less) clears a local flag, a
positive one flags a clean save.

## Sync on load

`SyncHackFlagWithBank` (`0x694eac`) runs from `LoadPlayerProfile` and from `CBloonsTD5Game::vf44`
(the bank-data-available path):

```
v, found = bank.GetValue("NK_ACCDATA", "0x0A")
if found and v < 0:
    bank.SetValue("NK_ACCDATA", "0x0A", 1); profile.HackCheck = 0; RequestSave
elif not found or v < 1:
    if profile.HackCheck > 0: bank.SetValue("NK_ACCDATA", "0x0A", 1)    # push the local flag up
else:                                                                    # found and v >= 1
    post CEvent_HackDetected { type = 0x40, "unknown", "unknown" }       # adopt the server flag
if IsHacker(): NK session byte 0 = 0
```

`CBankData::SetValue` stores the int as given (`*(int*)(entry + 0x38) = value` in `0x6aae78`). The
first branch, which writes 1 while clearing the local flag, reads oddly; if the bank sends deltas to
the server rather than absolute values it would turn a negative server value into 0, but how the
bank uploads was not traced. Treat that branch's intent as open.

## What the flag changes

All uses found go through `IsHacker` (`context->game->vf23`). Nine call sites:

- **Contested Territory pool.** `CContestedTerritoriesManager::DoInitialSetup` (`0x72f9d0`), `0x731168`
  and `0x7317a8` build the CT group key with the format `"CT:%s%s:%i:%i"` (helper `0x7362a8`). The
  first `%s` is `"x:"` when flagged and `""` otherwise, so flagged players land in their own groups.
- **Ads.** Five `C_AdHandler` functions (`0x6a6b84`, `0x6a77a8`, `0x6a7a70`, `0x6a7cd4`, `0x6a832c`)
  consult `IsHacker`. They only apply when the protected city `+0x30` value is at least 4 and a
  setting float at `(+0x38)->+0x7d8` is above 2.9. In `0x6a77a8` the "interstitial" path checks
  `IsHacker` next to game vtable slot 16 (offset `0x80`); the exact meaning of slot 16 was not traced,
  so the claim that a flag forces ads after a no-ads purchase is consistent with this code but not
  proven here.
- No flag-dependent version string was found (searched for `v %s`-style formats; not exhaustive).

## Debug menu

The string table has a `CCityDebug` screen with buttons `"Flag Hacker"`, `"Allow Capture Any Tile"`,
`give_cash`, `reset_world` and others. `CCityDebug` has RTTI, but no code referencing these strings was
found in this build; it looks compiled out or unreachable.
