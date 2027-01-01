# Tip manager (CTipManager)

Source: `tools/match/src/menu/tip_manager.cpp`. Verified against the binary: Setup 0x416ba4, Text 0x417cc4, Title 0x417d04, Image 0x417d44 are byte-exact. Instance 0x416b44 is not yet exact (its static slot and field order differ).

- Singleton of 0xa0 bytes, made on first use by Instance 0x416b44.
- Setup 0x416ba4 keeps the systems pointer (+0x00) and copies `systems->loc` (CGameSystemPointers +0xb8) to +0x08.
- Three lists, each read by index (unsigned, valid when `index < size`):
  - +0x28 text keys: Text 0x417cc4 returns `loc->GetText(key, 0)`.
  - +0x40 title keys: Title 0x417d04 returns `loc->GetText(key, 0)`.
  - +0x58 image names: Image 0x417d44 returns the plain string.
  - Out of range: an empty string (`return "";`, which is what the binary does).
- Load 0x416bb4 (3948 bytes) fills the lists; not written yet.
- Tip ids used by CTipsScreen (0x5e7088 Init, 0x5e86c0 ChooseTip) are in `tools/match/src/menu/TipsScreen.cpp`.
