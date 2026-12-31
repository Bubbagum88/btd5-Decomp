# Monkey Lab (Android 4.8)

Sources: `tools/match/src/screen/MonkeyLabScreen.cpp`, `MonkeyLabItem.cpp`. Addresses are image offsets.

- **Cards.** `CMonkeyLabScreen::CreateItems` 0x692fbc reads `Assets/JSON/ScreenDefinitions/MainMenu/LabShop.json`: `LabItems`, a list
  of `{Type, DisplayOffset}`. The definition of an upgrade is `<Type>.json` of the lab factory. `DisplayOffset` is read and not used.
- **Points and levels.** The profile stores points per upgrade (`GetLabValue` 0x4756a4, a float cut to unsigned), not a level. The level is
  the number of leading entries of `LevelGateway` that are not above the points; past the end it is the size of the list.
- **Price.** `LevelGateway[level] - points` tokens (0x4f9664 shows it, `Buy` 0x69456c takes it). Buying adds the price to the points
  (`AddLabXP` 0x477a4c), so a purchase always gives exactly one level.
- **Highest level.** `8 + masteryPacks` (0x4a5ecc; `masteryPacks` = profile +0x4f0, 0 to 5), so 13 with all packs mastered. At that level
  the card shows a switch in place of the price; the next pack is announced on the card while `masteryPacks` is under 5.
- **Switch.** Each upgrade can be off (`HasLabItem` 0x4775b4, `SetLabItem` 0x4776b0, saved with the profile). Buying turns it on.
- After a purchase or a switch, `CTowerFactory` +0x11a is set and the profile is saved at once.
- **For a debug build:** the level of an upgrade is only `AddLabXP(points)` and the switch; the limit is only 0x4a5ecc.
