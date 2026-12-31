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
