# Hack detection (Android 4.8)

BTD5 mobile has the engine's memory-tamper check but **no hacker flag**. A failed check posts a
`CEvent_HackDetected`, and nothing in this build subscribes to it. Nothing is written to the profile and
nothing is sent to a server. Compare Monkey City, which stores and syncs a flag:
[`monkey-city/docs/hacker-flag.md`](../../monkey-city/docs/hacker-flag.md).

Addresses are image offsets (Ghidra shows image + 0x100000).

## Protected values

A protected value is stored twice, each copy XOR-masked with a key picked by `rand() % 16` from a
16-entry key table. Every read decodes both copies and compares them.

| Kind | Layout | Key table | Getter |
|---|---|---|---|
| int32 / float bits | `u32 enc_a; u8 key_a; pad[3]; u32 enc_b; u8 key_b; pad[3]` | 4 bytes per entry at `DAT_00c8d8e1` (image `0xb8d8e1`) | `ProtectedInt::Get` `0x414c3c` |
| uint64 | `u64 enc_a; u8 key_a; pad[7]; u64 enc_b; u8 key_b; pad[7]` | 8 bytes per entry at `DAT_00c8d922` | `ProtectedU64::Get` `0x414d44` |
| float | same as int32 | 4 bytes per entry at `DAT_00c99b20` | `ProtectedFloat::Get` `0x4cc3dc` |

`ProtectedInt::Init` (`0x4146bc`) seeds the int key table once: `seed = time(NULL) mod (2^31 - 1)`
(0 becomes 1), then MINSTD steps `x = x * 48271 mod (2^31 - 1)`, one per byte, each byte
`x % 192 + 64` (so keys are 0x40..0xFF). Writes re-pick both key indices with `rand()` and re-mask
(see `0x414218`).

If the two copies differ, the getter calls `HackDetect::Report("unknown")` and returns copy A.

`ProtectedFloat::Get`: Ghidra renders the result as an int-to-float conversion of the decoded bits. A
bit reinterpretation is more likely; the disassembly was not checked.

### Callers

- `ProtectedInt::Get` / `ProtectedU64::Get`: `0x4140bc`, `0x414218`, `0x41450c`. These guard a profile
  item (looked up with `0x4a9438` on the object at `*this + 0x180`, slots 0 and 1) holding a protected
  count at `+4` and a protected millisecond timestamp at `+0x18`. `0x4140bc` returns true when the
  count is positive, the item type is 1 and at least 24 h (`> 86399999` ms) passed since the timestamp;
  `0x414218` decrements the count and stamps the time. Which game feature this item is was not
  identified.
- `ProtectedFloat::Get`: `CShieldAbility` (ctor `0x534ed0`, `vf2`, `vf5`, `vf6`, `OnBloonSpark`) and
  `0x4cc280`, `0x536c00`, `0x536dec`, `0x537370`.

## HackDetect::Report (`0x76f9e4`)

```
if reports_sent < 3 and event_manager != null:          # DAT_00ce3f58, DAT_00ce3f50
    queue CEvent_HackDetected { type = 8, reason, detail = "unknown" }   # CEventManager queue 0x799ca4
    reports_sent += 1
```

`CEvent_HackDetected` is 0x40 bytes: vtable, `int type` at `+8`, two `std::string`s at `+0x10` and
`+0x28`.

## Nobody listens

- There is no `CObserver<CEvent_HackDetected>` RTTI in this build (Monkey City has one).
- No function references `typeinfo_CEvent_HackDetected` (`0xb2ef50`) apart from the class's own
  vtable, so nothing calls `CEventManager::Subscribe` for it.
- The binary has no `HackCheck` profile key and no `NK_ACCDATA` bank key.

Assumption: `CEventManager` only delivers to subscribers registered by typeinfo. A catch-all listener
(for example analytics logging every event) was not ruled out by reading the dispatcher.

## Other checks searched for

Binary strings for `hack`, `cheat`, `tamper`, `flagged`, `banned`, `jailbreak`, `rooted`, `pirate`,
`integrity`, `suspicious`, `modded`: only `19CEvent_HackDetected` matched. No flag-dependent version
string format was found. The Flash BTD5 leaderboard bans described on fan wikis were server-side and
have no counterpart in this client.
