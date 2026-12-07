# Economy object (Android 4.8, arm64)

Verified 2026-12-06 from `Economy::AddCash` (0x4713a8) and `Economy::SpendCash` (0x4713f0).
Class name not yet known (no RTTI hit on this object); "Economy" is a placeholder.

| Offset | Type | Meaning |
|---|---|---|
| `+0x08` | pointer | game systems object (`CGameSystemPointers`?) |
| `+0x98` | double | **cash balance** |

- Event manager: `[[economy+0x08]+0xC8]`, passed as `this` to `CEventManager::Dispatch` (0x799920).
- `AddCash(this, double amount)`: `cash += amount`, then dispatches a new
  `CMoneyUpdatedEvent { vtable, double cash @+0x08 }` (16 bytes).
- `SpendCash(this, double amount)`: `cash = (cash < amount) ? 0 : cash - amount`, then the same event.
  Spending never goes negative; callers must check affordability first.
- Win32 4.8 (td5-modloader docs) has cash at `economy+0x90`; the +8 shift fits 64-bit pointers
  ahead of it.
