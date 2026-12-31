# Matching notes: the in-battle interface

Sources: `tools/match/src/hud/` (Android 4.8). 616 functions exact, 15 `NEAR`. Files: screen, button and scroller
bases, tower placement, target reticule, tower shops for phones and tablets, upgrade panel, ability and special agent
bar, cash/lives/round display, borders, map props. A debug build that wants its own screens needs these classes.

## Rules found while matching
### Placing and moving towers (`TowerPlacementScreen.cpp`, `InGameTowerSelectionScreen.cpp`)
- Price = round(base x difficulty x (1 - discount), after modifiers, / 5) x 5. Free towers are used before cash.
- In co-op each player only places on their own half. The seed sent to the partner is taken modulo 0x7fffffff.
- Track-only towers snap to the nearest path point. Towers with `canStack`, or shift with a mouse, keep placing.
- The end of the round or a lost game cancels placing, except in one special mode (setup +0x80 = 1) and on map kind 5.
- Overclock picks the nearest tower that is no aircraft within 65 of a new touch. Redeploy also uses 65; it refuses some
  tower types, the partner's towers and aircraft. If nothing is picked the ability cooldown starts again.
### Tower shop (`TowerSelectionScreen_*.cpp`)
- The order comes from the JSON list "Items" (`Icon`, `FactoryName`, `KeyboardShortcut`).
- An entry is, in this order: locked by player level or unlock, not allowed by the rules (locked towers, white list,
  limits per type and in total, free towers only), too expensive (not in sandbox, not for a free tower).
- Debug flags `towersIgnoreLevel` and `towersIgnoreMoney` lift the locks: useful for a test build.
### Upgrade panel (`TowerUpgradeScreen_Phone.cpp`)
- It opens on the side away from the tower (tower x against half the screen width) and slides in 0.1 s.
- State of a path, first hit wins: no tower: locked. Nothing left: maxed. Tier 2 with the other path above 2, or the cap
  in the rules: path capped. Player level: needs level. Tower XP: needs XP. Cash, not in sandbox: too expensive.
- Debug flags `towerUpgradesIgnoreLevel` and `towerUpgradesIgnoreMoney`.
- A bank (weapon type 0x6b) shows its balance and a collect button. Aircraft cycle through 3 paths or their list of modes.
- If the rules have `roundsToLive`, the sell text shows the rounds left and selling is off.
- After an upgrade the tower gets a new seed from the clock, which is sent to the partner (message kind 21).
### Abilities and special agents (`AbilitiesSelectionScreen_Phone5.cpp`)
- One button per ability of all towers that have it. It fires the first one that is ready. Abilities and agents that are
  placed by tapping only work while a round runs.
- The dark circle is the smallest (cooldown - time left) / cooldown.
### Display (`GameHudScreen_Phone.cpp`)
- The start button starts a round only when the round is over, no bloons are left and it is no sandbox. Otherwise it
  toggles fast forward. In co-op it waits for the partner.
- A touch within 50 of one's own bananas that are ready collects them.
- Cash is shown rounded down.
### Lists (`DynamicScroller.cpp`)
- Tap: moved less than 20. Drag: more than 10. Fling: speed over 200, goes on to the offset after 0.25 s more, in 1 s.

## Source patterns that decide the bytes
- `Vec2(0, sprite->halfSize.y)` and `Vec2(0, sprite->GetHalfHeight())` differ: the by-value getter reads the member before
  later calls, and it keeps the null check of a pointer that is converted to its second base in the same argument list.
- A pad that starts in the middle of a function = a local variable was declared there, even a `float margin = 8.75f` whose
  value is folded away. Pads shared by two copies of the same code = an unrolled `for (i < 2)` loop.
- A constant kept in a saved register over calls (`fmov s11, #-0.25`) = both products were calculated earlier in one block
  and moved down to their uses by the compiler: write `first.x += width * -0.25f` for both before the calls.
- A pointer spilled to the stack for a whole function goes away once the pads and loops are right. Fix those first.
- `Vec2()` and `Vec2(0, 0)` differ: the second makes two temporaries.
- `string.find(" ")` and `find(' ')` differ: only the first is inlined as a loop over `memchr`.
- By-value string parameters have no lifetime markers and get stack slots of their own.
- Pointers and bools declared before a call and assigned after it share one pad.
- `bool changed = a != b;` before a `switch` keeps the comparison in the registers.
- Which of two `else if` branches comes first can be read from the order of compares in the tail that they share.

## Not exact
Order of instructions or layout of the clean-up code only, checked by hand against the disassembly:
0x5f1974, 0x756d94, 0x75df60, 0x75e260, 0x75e5c0, 0x5274ac, 0x7977a0, 0x798840, 0x72bc0c, 0x72f90c, 0x731978, 0x7328c4,
0x733460, 0x7334e0, 0x735e20.
