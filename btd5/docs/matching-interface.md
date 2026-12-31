# Matching notes: the in-battle interface

Sources: `tools/match/src/hud/` (Android 4.8). 679 functions exact with the start-up code (276 KB), 16 `NEAR`. Files: screen, button and scroller
bases, the base of the game's screens, text on the screen, tower placement, target reticule, tower shops for phones and tablets, upgrade panel, ability and special agent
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

### Base of the game's screens (`BloonsBaseScreen.cpp`)
- It has the helpers that all menus use: buttons, sprites and texts by their place on the screen, the pop-up boxes, the
  currency buttons. A new menu in a debug build only needs `Init` and these helpers.
### Text (`TextObject.cpp`)
- A letter is as wide as (kerning with the letter before + advance) x font scale x quality scale + spacing.x. A tab counts
  as `tabWidth` spaces where the letters are placed. The line breaker replaces tabs by spaces first, so there it counts as 1.
- A line breaks before the last space or after the last break letter. A single word that is too wide breaks where it stands.
  Spaces around the break are dropped. With `isOneLine` the text is cut and an end text (three dots) is added.
- `FitWidth` first makes the text smaller. Below the smallest scale it wraps instead, if the text has a space.
- A text that is not valid UTF-8 is logged and replaced; it does not stop the game.

## Source patterns that decide the bytes
- `utf8::advance(i, 1, end)` is inlined where `utf8::next(i, end)` stays a call.
- Order of `float a = X, b = Y;` before a loop: it only changes registers. Try all orders, 24 variants found an exact one.
- `p.x += q.x; p.y += q.y` on two floats and `p += q` on a vector give another order of the loads.
- `if (a == b) {x} ` and `if (a != b) {} else {x}` give `csel eq` and `csel ne`.
- `if (isOne && !end.empty()) w += f(); if (sum + w > max) { if (isOne) ... }`: the compiler copies the compare into both
  arms by itself. Two written compares do not give the same code.
- Static objects of a file are laid out by size, then in the order in which the compiler reaches them. A wrong offset to a
  guard variable means that a constant belongs further down in the file, or that a counter is not `static`.
- A class whose fields are copied as 4 bytes and then as groups of 4, 4, 4, 2, 1 floats has a written `operator=`.
- Masked diffs hide offsets of virtual functions: `SetScale(Vec2)` and `SetScale(float, float)` look the same in them.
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
- `if (!x) continue; ...` at the end of a loop body and `if (x) { ... }` give another merge of the clean-up code.
- The order of the zero stores of a constructor follows its body: `left = 0;` in the body against `left(0)` in the list, and the
  order of the lines. A random search over both finds it fast (60 variants in about a minute).
- `a * b + c * d` in one expression: the first product is the one that is fused. `-100 * m + i * 100` and `i * 100 - m * 100` differ.
- `count < unsigned(N)` and `i != count` tell the compiler that a counter isn't negative (`b.ls` and `cbz` instead of `b.le`).
- A function that returns `const std::string` makes the caller copy the text, one that returns `std::string` makes it move.
- `const std::string &x = f();` and `std::string x = f();` have other landing pads.
- By-value string parameters with default values: the last one evaluated has the highest stack slot.
- `delete p` without a null check = an inline member that does `delete this`.
- A thunk that adds offsets in one step or in two = the member lies in another part of the padding. Type the padding.

## Not exact
Order of instructions or layout of the clean-up code only, checked by hand against the disassembly:
0x5f1974, 0x756d94, 0x75df60, 0x75e260, 0x75e5c0, 0x5274ac, 0x7977a0, 0x798840, 0x72bc0c, 0x72f90c, 0x731978, 0x7328c4,
0x733460, 0x7334e0, 0x735e20, 0x842b14.
