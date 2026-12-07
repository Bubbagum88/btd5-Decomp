# Gameplay functions (Android 4.8)

Where the game's key actions happen, found by which function **creates** each gameplay
event object (`symbols/android-4.8/creates_objects.csv`, from `tools/analyze_libnative.py`),
then checked by disassembly and callers. Full table with evidence and confidence:
`symbols/android-4.8/gameplay.csv`. These are the bot's hook points.

Confirmed by disassembly (high confidence): cash add / spend, event dispatch,
`CGameScreen::ProcessGame` (per-frame game processing; fires round-ended and lost).

Code-level confirmation of co-op cash gifting: `CCoopAllyInfoSlider` calls `SpendCash`.

How to confirm the medium/low rows: decompile each in Ghidra, check the event's fields
are filled from the expected object (bloon, tower, round number), and check it matches
the td5-modloader description of its Win32 counterpart.

## Decompiled mechanics
- Targeting & firing: `docs/mechanics/targeting-and-weapons.md` (First/Last/Close/Strong/anywhere/cone,
  range-to-edge rule, target filters, Fire with every-Nth-shot modifiers).
- Projectiles & collision: `docs/mechanics/projectiles.md` (movement, 24x16 grid broad phase,
  circle + swept hit test, camo/once rules, pierce, lead/frozen blocking).
- Bloons: `docs/mechanics/bloons.md` (update, speed, freeplay ramp, path movement, leak,
  damage, popping, children placement). Layout: `structs/CBloon.md`.
