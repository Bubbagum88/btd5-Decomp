# The Bloonvasion screen (CBloonvasionScreen, tools/match/src/screen/BloonvasionScreen.cpp)

- Days (0x606d08): seven cells, four in the first row and three in the second, 70 apart, numbered 5 to 35. Each shows
  the prize of its day (the last prize repeats when there are fewer) and a hidden tick.
- Towers (0x607458): twelve boxes in two columns, 30 apart. An owned allowed tower shows its picture and, once the
  profile has a count for it, that number (999+ above 999); a tower not yet seen shows a lock.
- Play (0x6093d4): needs one allowed tower the profile has seen, else AlertScreen with texts 2999 and 3000. It tracks
  "BloonvasionStart" (event id, day index) and opens GameScreen.

## Setup (Init 0x6061ac)
- A panel with panel_back_gold.json and a cross. The title is text 2991 at (0, -135), scale 1.2, colour
  255 179 1, with a bloonvasion_icon (scale 0.9) at x -110 and 110, 5 above the title's y.
- The time left label is at (0, -120). bloonvasion_progress.json stands at (-37, 0), with the today label at y 98.
- The play button (gold_title_bar) is at (0, 135), its text at (0, -3). The day rows sit at x -37 and the
  rewards at x 145. Then it listens for the event changed and day changed events.
