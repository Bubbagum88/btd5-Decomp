# Co-op setup and result screens (Android 4.8)

How two players find each other, what they agree on before the battle, and what the screens after it do. The exact source of
all ten screens is `tools/match/src/coop/`. What goes over the network is in [coop-protocol.md](coop-protocol.md).

## Ways into a game
| Screen | Constructor | What it does |
|---|---|---|
| `CCoopFreeplayChoice` | 0x5a5304 | after a win: go on to freeplay or leave, both players choose |
| `CCoopGameSelectPopup` | 0x622294 | quick match, host or join. Checks the connection first |
| `CCoopHostPrivateGameScreen` | 0x624568 | invites a friend through each invite service, or shows a code to send |
| `CCoopJoinGameScreen` | 0x628ac4 | looks for games of friends, or takes a code |
| `CCoopQuickMatchScreen` | 0x62e18c | a stranger |
| `CCoopAvailableGameScreen` | 0x61c6f8 | a card for each game of a friend |
| `CCoopEnterCodeScreen` | 0x61e33c | types an invite code |

* Invite code: six letters. Only A-Z and a-z are kept. Ctrl or Cmd + V pastes.
* Join: searches again every 2 s, ten times. Time limits are 5 s and 20 s, and 60 s for a quick match.

## Quick match: which map and difficulty (0x631be8, 0x631f24)
* Each player ticks kinds of maps and difficulties. They are sent in `SSendingPlayerInfo` +0x54: difficulties (easy, medium, hard,
  impoppable) from bit 0, map difficulties from bit 16.
* Only the host picks. Difficulty: one at random of those that both ticked (`rand() % count`), easy if there is none.
* Map: one at random of `Assets/JSON/coop_tracklist.json` whose map difficulty both ticked. Element 7 of an entry lists towers that
  the map needs. Both players must have unlocked all of them.
* If no map is left it returns `z_factor`. The map's name is `z_factory`, so this is a typo in the game.

## Welcome pop-up
Map, difficulty and both players, the host on the left. The Monkey Money for a win is multiplied by 0.4 if the player's record of
`<track>_coop` already has a win on that difficulty.

## After a lost game (`CCoopGameOverScreen` 0x5a7348)
* Both players are asked. The game starts again only when both have answered and the own answer is yes.
* The profile's counter at +0x400 goes up by one and the profile is saved. The win screen does the same, so it counts co-op games
  that ended.

## After a won game (`CCoopWinScreen` 0x5abbc8)
Data: `SWinScreenData`, 0x58 bytes. Money +0x10, tokens +0x18, XP +0x20, medal +0x28, medals for the reverse and the classic co-op
game +0x2d and +0x2e, factors +0x48 (Preferred Monkey), +0x4c (a building) and +0x50 (Monkey Team).

* Event factor, the first that applies:
  1. Preferred Monkey factor above 1: `preferred * (building + 1)`
  2. else Monkey Team factor above 1: that factor
* Money, tokens and XP are each converted to a 32-bit float, multiplied and cut to an integer. Collectibles are left as they are.
  The screen shows the plain amount and the raised one. Whether the raised amount is also what is paid isn't decided here.
* Rewards appear one after the other, at most five of these six, in this order: medal, Monkey Money, XP, tokens, reverse co-op medal,
  classic co-op medal. A reward of 0 is left out.
* Medal by value: 1 bronze, 4 silver, 8 gold, 32 impoppable, 64 classic.
* Quit opens `CCoopFreeplayChoice` with the same data.

## For a debug build
* Any map: `SGameScreenPacket.track` is a plain string that the host sends. No screen checks it against the co-op list, only
  0x631f24 reads that list. That the ally's side accepts every map is not tested.
* The ally builds its own packet from the host's player info: a rule file for the difficulty and `Maps/<track>.mode`.

## Not exact
0x61c7ac, 0x624568, 0x628ac4, 0x62e18c, 0x62e3b4, 0x62f63c. Only the order of instructions or the clean-up code differs.

## The ally panel in a game (CCoopAllyInfoSlider, `src/coop/CoopAllyInfoSlider.cpp`)
- `SendCash` sends 500, or all of the cash if less; with 5,000 or more it sends 5,000. The same amount is then spent.
  It goes as network event 38. `RequestCash` is event 41, the ally's cash arrives as event 39.
