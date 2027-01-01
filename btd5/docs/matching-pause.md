# Matching: pause screen

`tools/match/src/menu/PauseScreen.cpp`, CPauseScreen (0x5e23d0-0x5e6230).

Not exact: `Uninit` 0x5e42f4 (21 words), `OnButton` 0x5e49ec (11), `AskToQuit` 0x5e5dc0 (66, stack frame 0x20 smaller than the
original's), `Init` 0x5e25f0 (same size but 4 bytes: where the lock condition of the restart button branches).

## What the buttons do
- Resume closes the pop-up; `Uninit` then tells the game screen to go on.
- Restart (not in sandbox, Odyssey or Bloonvasion) asks first. In Extreme maps it sells the retry for 50 Monkey Money
  ("Extreme Map Retry"); otherwise it is a plain yes/no.
- Quit opens `ConfirmationScreen`. "ConfirmYes" goes to `MainMenuScreen`; in a running Bloonvasion it first ends the event and
  sends `BloonvasionEnd` to analytics.
- The video button opens Everyplay behind the transition screen.
