# Daily challenge (BTD5 Android 4.8)

`CDailyChallengeScreen`. Source that compiles to the same code: `tools/match/src/screen/DailyChallengeScreen.cpp`.

## Spin (`0x63a730`)
- `day = time(0)`; the screen's `boost::random::minstd_rand` is seeded with it.
- The spin count goes up by one. It and `day` are saved in the profile for the chosen difficulty.
- The profile's next challenge time (`+0x408`) is set to the next local midnight, and the profile is saved.

## Map (`0x638930`)
- The wheel has four lists of maps. Easy picks from list 0, medium from list 1, hard from lists 1 and 2 joined,
  impoppable from lists 2 and 3 joined.
- The index is the next random number modulo the list size.
- The frame's colour is the colour of the list the map came from.
- If the map is the one already shown, nothing is reloaded.

## Play (`0x63bfa0`) and re-spin
- The towers allowed are a bit mask: the cheap, camo, lead and other tower of the spin, plus `0xffffff180000`.
- The difficulty's challenge slot in the profile is marked (`+0x41c`, `+0x430`, `+0x444`, `+0x458`).
- A re-spin costs 150 Monkey Money. Nothing happens on the button once the day's challenge is done.

## Profile slots
Four of 0x14 bytes from `+0x414` (easy, medium, hard, impoppable): completed (bool), seed (`+4`),
locked (bool, `+8`), week count (`+0xc`), spins (`+0x10`). The names are guesses.

## Wheel (`0x638fe8`)
Tower types are bits 1 to 23. Left out: `0x80000` and `0x100000` always, `0x800000` until it has been seen, and
`0x200` and `0x800000` when the map's flag is off.

Four lists are built: towers whose price times the game's price modifier is at most 650 (`0x63d344`; `0x80` and `0x100`
never count), a camo list, a lead list, and every tower. The picks use the spin's random numbers, one from each list in
that order, redrawn until it differs from the earlier picks. The fourth pick is also redrawn when it is `0x2000` or
`0x4000` and the camo or lead pick is one of those two.

- Camo list: `2, 8, 0x20, 0x200, 0x400, 0x1000, 0x2000, 0x8000, 0x10000, 0x20000, 0x40000, 0x200000, 0x800000`.
- Lead list: `8, 0x10, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x8000, 0x10000, 0x20000, 0x40000,
  0x200000, 0x400000, 0x800000`.

## Game setup (`0x63cd04`)
Loads `Default/Default.mode`, `Maps/<map>.mode`, `Difficulty/<difficulty>.mode` and
`Modes/Challenge<difficulty>.mode`, in that order.

## Wheel data (`0x6380a0`)
`Assets/JSON/tracklist.json`: `Size` is the picture's width and height, `DifficultyColours` one colour per list, and
each entry of `Tracks` gives the list (0 to 4), the map and, as its sixth element, the map's flag. `ice_flow` and
`challenger_deep` are left out until tower `0x800000` has been seen.
