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

## Tips pop-up (`tools/match/src/menu/TipsScreen.cpp`)

- The profile keeps one bit for each tip already shown at +0x198. `HasTips` (`0x5e9e00`) looks at the first 20 bits and is false when the game data's flag at +0xf4 is set.
- `ChooseTip` (`0x5e86c0`) returns the lowest tip asked for that hasn't been shown. Tips 11, 16 and 18 come up every time.
- `Dismiss` (`0x5e939c`) marks the tip as shown, except tip 17. Tip 16 first plays the rest of its animation.
- Not written yet: `Init` (`0x5e7088`) and `Update` (`0x5e9470`). NEAR: the constructor and `ChooseTip`.

## Game over screen (`tools/match/src/menu/GameOverScreen.cpp`)

- A `CPopupScreenBase` that is also a transition loader. The list of hints at +0x478 moves on to the next hint (+0x484) when it is swiped, and wraps round.
- `OnBack` presses the close button, unless a child screen is open or the pop-up is closing.
- `0x5b7174` (name is ours) hides the screen, and the buy pop-up inside it, when the mode at +0x410 is 2.
- `Update` (`0x5b4ff4`) pulses the four glows with `(sin(2t) + 1) / 2`. The next hint comes after 3.5 s. It scrolls there by itself (`0x5b5268`), at 5 times the remaining distance per second.
- `Uninit` (`0x5b5348`) goes on by the mode: 1 opens the special agent screen, 2 continues the game after a loss, 3 and above go back with a transition over the game screen. Mode 0 does nothing.
- `OnButton` (`0x5b5674`): closing deletes the saved game (not in modes 5 and 6 of the map field at +0x78) and saves the profile. "Continue" costs 500 Monkey Money, an "Extreme Map Retry" costs 50. Without enough money the buy pop-up offers to get more. "Advert" deletes the save and sets the screen's mode to 1.
- Leaving a Bloonvasion game (mode 6) opens the track selection. It is told whether the prize for the reached round is above the profile's value at +0x5b4.
- Not written yet: `Init` (`0x5b1d98`).

## Map select item (`tools/match/src/screen/MapSelectItem.cpp`)

- The medals are two sets of six sprites (+0x1e0, the set at +0x4b0). The medal number picks the slot: 16, 1, 4, 8, 32, 64.
- `Rock` swings each shown medal's ribbon by the given angle, kept within -45 to 45 degrees.
- `SetCrucible` (`0x4f1644`) and `SetMixNMatch` (`0x4f1c9c`) put the event's banner on the card and clear the other events' banners. A finished event shows text 3233, a running one text 3230 with the cycle's time left and the rewards below.
- Not written yet: the constructor, destructor, `SetPreferredMonkey` and `SetMonkeyTeam`. NEAR: `Rock`.

## Specialty building cards (`tools/match/src/menu/SpecialtyBuildingItem.cpp`, `SpecialtyBuildingUpgradeItem.cpp`)

- A building card shows up to four level marks. A mark that has just been earned flips in: 0.35 s apart, 0.25 s each, then a burst of sparks.
- `SpecialtyLand.json` is the land itself. It only has a buy button, shown while its level is 0. The other buildings are greyed out until it is owned.
- An upgrade card of level n can be bought when the building's level is n (and the land is owned). Below that it is locked, above it is marked as owned.
- NEAR: the building card's refresh (`vf49`, two registers swapped). Not written: both constructors.

## Mastery levels (`tools/match/src/screen/MasteryManager.cpp`)

- Level n (1 to 5) is tested only if n is at most one above the level already reached. At least 56 maps must have a record of any kind.
- It also needs a goal: over the maps of difficulty n - 1 that have all four single player medals, the count of co-op reverse medals must be at least 17, 13, 14, 9 or 3 for level 1 to 5.
- A new level resets the lab's per item activity and saves the profile.
- Flag names in the map records are guesses, so which medal is which is not confirmed.

## Game system pointers (`tools/match/src/screen/GameSystemPointers.cpp`)

- The destructor, `Clear`, `Connect` and `Update`. A frame updates bloons, weapon tasks, towers, rounds, aircraft and bloon abilities, in that order, then drops targets that are gone.
- Not written: the constructor. NEAR: the track list's destructor.
