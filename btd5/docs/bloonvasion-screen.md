# The Bloonvasion screen (CBloonvasionScreen, tools/match/src/screen/BloonvasionScreen.cpp)

- Days (0x606d08): seven cells, four in the first row and three in the second, 70 apart, numbered 5 to 35. Each shows
  the prize of its day (the last prize repeats when there are fewer) and a hidden tick.
- Towers (0x607458): twelve boxes in two columns, 30 apart. An owned allowed tower shows its picture and, once the
  profile has a count for it, that number (999+ above 999); a tower not yet seen shows a lock.
- Play (0x6093d4): needs one allowed tower the profile has seen, else AlertScreen with texts 2999 and 3000. It tracks
  "BloonvasionStart" (event id, day index) and opens GameScreen.
