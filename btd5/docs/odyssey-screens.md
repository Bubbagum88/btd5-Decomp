# Odyssey screens (Android 4.8)

Addresses are image offsets. Sources: `tools/match/src/screen/`. The event data and rules are in COdysseyManager
(`tools/match/src/event/OdysseyManager.cpp`).

## One map on the path (COdysseyTrackInfoScrollerItem, `Init` 0x50a6c8)
- Layouts are in `Assets/JSON/UILayout/Odyssey Mode/`.
- The last entry of the list is the end island: its picture moves to (80, -y). Every other entry gets the island
  `odyssey_map_island` and a trail to the next one (`odyssey_island_trail.json`, `..._trail_end.json` before the end),
  flipped when the entry stands above the middle (y < 0).
- The ship is `odyssey_ship_start.json` on the first map, `odyssey_ship_move_end.json` on the last and
  `odyssey_ship_move_2.json` between, flipped when y > 0.
- On the current map the glow (`odyssey_map_glow.json`) and the ship show once the ship's animation is over and the
  end island's is more than half done (`Draw` 0x50b23c, `Update` 0x50b58c).

## A prize on the results screen (COdysseyRewardItem, constructor 0x508c38)
- The picture pops up to 1.5 in 0.4 s; the number under it pulses between 1.35 and 1.45.
- When a fly target is set (0x5092ac) it takes 0.5 s along a cubic Bezier curve: start, (+-10 towards the middle,
  start y - 60), (target x, target y - 30), target.
- The number counts up after the flight, per frame by 1 (under 20 left), 5 (under 100), 10 (under 500) or 100
  (`Update` 0x5096e4).

## The path list (COdysseyPathDisplay)
- It draws the maps, then their name and prize labels, then, when dimmed, a shade and the end island above it
  (`Draw` 0x504b4c). While the maps appear, each one's scale follows its own transition (`Update` 0x504bd8).
- Tapping a map stops the list and sends CPressedMapEvent with the map's index (0x504e50).

## The results panel (COdysseyResultsPanel, constructor 0x505fe4)
- A prize is added at the middle and flies to x = at.x + (-120 * prizes / 2 + 60) + 120 * index,
  y = at.y + screen height / 3 (0x5070b8).
- Prizes pop up one after another: the next starts when the one before has counted up. A tap after that sends them all
  away (0x5076a8).

## Starting and carrying on a run (path screen)
- Carry on (0x69dd84): adds one to the manager's counter at +0x2c0 unless the screen was told not to, then opens
  GameScreen with the manager's game packet (0x427db8), mode 4.
- New run (0x69e2c8): tracks "OdysseyStart" and "OdysseySelection" (path changes, whether the list was scrolled), calls
  the manager's 0x427cf8, saves the profile, then opens GameScreen the same way.
- Start (0x69ded8) asks first, with the OdysseyConfirmationScreen pop-up (texts 311 and 312).
- Reset (0x69e12c): tracks "OdysseyReset", resets (0x42859c) and starts (0x42641c) the odyssey, then reopens the screen.

## The info panel (COdysseyInfoPanel)
- While its items appear, each takes its scale from its own transition, then the last part (+0x158) from the fade at
  +0x248; the panel is busy until both are over (`Update` 0x501a64).
- The "locked" text fades in over 0.5 s, 1 s late when asked to (0x502648).
- Dragging (0x501d68): once the list may slide and nothing else is moving, a drag of 10 or more moves it sideways,
  kept between (0 or 150) minus its height at +0x210 and (0 or -150); past -300 counts as scrolled.
- The time left (0x501184) is text 302 with the manager's time string (0x429fd4); a flag at +0x21f also writes text 310 across the panel.
- Show (0x501fb4) grows the maps in one after another (0.15 s each, 0.1 s apart), then the end island from UILayout/Odyssey Mode (one layout per difficulty) at (W/2 - 100, 0.4 H). Replay (0x50236c) shrinks them away.
- Building (0x4ffe6c): under way (manager state +4 above 1) it writes text 308 and, below state 3, text 309 in the
  locked line; otherwise three empty lines and two odyssey_lives pictures 90 either side. The time left is bottom right.
- The panel's pictures (0x4ff294), from Assets/JSON/UILayout/Odyssey Mode: odyssey_sea at (190, -0.13 H),
  odyssey_header at the top, two mirrored odyssey_sundail halves top right, odyssey_border at 0.3 H,
  odyssey_ship_icon at (100 - W/2, 0.4 H) and the difficulty's end island at (W/2 - 100, 0.4 H).
- Filling (0x500730): the title is text LOC_ODYSSEY_PATH_n. Before a run it shows the lives (text 305) with a
  odyssey_lives picture either side, and "x of n maps" (texts 307 and 306). The list sits at -width/2, moved left by
  one spacing for each map reached beyond the first. Manager: lives +0x40, maps reached per way +0x44, ways +0xe8.

## Results panel (CreateDisplay 0x506180)
- The manager holds what was earned at +0x50 (money, tokens, trophies, agents, towers; the field names are
  guesses) and one reward per difficulty at +0x190 (agent and tower counts at +0x20 and +0x38 of each).
- One prize is counted for money, one for tokens, and one per agent and tower type.
- Trophies make the title: the number with the thousands separator (text 2) and text 3160, at half the screen
  height + 26, scale 1.4, shown after 0.3 s.
- Prizes are added in this order: agents (avatar pictures, "x%d", through the pro agent when unlocked), towers
  ("<name>_avatar" in basic_avatars), tokens ("%d"), money ("$%d", times reward multiplier 101).
