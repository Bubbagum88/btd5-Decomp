# Languages
Source: `CLoc`, `Loc/Loc.cpp` in the game (0x7d20f0 to 0x7d8e58). Matched code: `tools/match/src/online/Loc.cpp`.

## Files
- `Assets/Loc/Languages.xml`: `<Languages>` with one `<L lang="code" file="name">Shown name</L>` per language. The texts are in `Assets/Loc/<name>.xml`.
- Language file: `<LocData><Language>` with `<T id="LOC_.." l="maximum length">text</T>`, either directly or inside `<IDS>` groups. `\n` in a text
  becomes a line break. Afterwards `<FontDefinitions>` with `Low`, `High`, `Tablet` or `Ultra` (the texture size; if missing, the next smaller one).
  Fonts have `id`, `scale` (1), `gray`, `outline`, `out_colour` (black) and `out_thickness` (0.04); the list has `reverseLineSplit`.
- English is loaded first. Every other language starts as a copy of it (0x7d2b70), so a missing or empty text stays English.

## Looking up
- Language codes (0x7d3b1c): lower case, `_` becomes `-`. First the same code or a code without its country, then, if allowed, any language with the
  same first part (`pt` finds `pt_BR`).
- A text is found by key (0x7d532c, keys under 5 characters are never found) or by number (0x7d5a1c). Numbers are the order in the file, so callers use keys.
- Test switches: +0x50 shows `LocID:` and the key instead of the text, +0x51 puts marks around it (language code in front), +0x52 always uses English.

## Times
- 0x7d5ecc: the two biggest units of days, hours, minutes, seconds, with the texts `LOC_TIMEFORMAT_D_H`, `_H_M`, `_M_S`, `_S`.
- 0x7d6094: the biggest unit only, `LOC_DURATIONFORMAT` + `SHORT` if short + `_Second`, `_Seconds`, `_Minute`, .. `_Days`. Rounded down.
- 0x7d6854: up to a given number of units, joined with spaces.
