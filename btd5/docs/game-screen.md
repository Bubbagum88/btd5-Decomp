# The game screen (CGameScreen)

Source: `Game/Screens/Generic/Game/GameScreen.cpp`, image 0x5b8e30-0x5d9970, 489 functions.
Matching source: `tools/match/src/screen/GameScreen.cpp` and `game_screen.h` (whole layout, size 0x938).

## What a session is made of
The menus fill an `SGameScreenPacket` (0x280 bytes, constructor 0x41dba4), kept at screen +0x538:

| Packet | Meaning |
|---|---|
| +0xc | kind; 3 = no real game: no money, no lives lost, never saved |
| +0x10 | mode; 5, 7 and 8 are never saved |
| +0x1a8 | this player's side, 0 = host |
| +0x1ac | co-op |
| +0x1b0 | number of the friend played with |

`CanSave` 0x5c04cc: not kind 3, not co-op, not mode 5, 7 or 8. `Save` 0x5c4abc also wants +0x4c4 to be off.

## Opening the screen (Init 0x5b9848)
In order, for the packet that the menus hand over (session fields above):
1. The packet is copied to screen +0x538 and deleted. The phone may only sleep when the game isn't co-op. Kind 3 and co-op clear +0x4c5.
2. Textures: the track's own sheet (the sheet has the track's name), InGame, in_game_hud, upgrade_icons, upgrades_popup, shared_sheet.
   Mode 5 (boss) takes the boss type from packet +0xac: 0x10000 Bloonarius, 0x20000 Blastapopoulos, 0x40000 Vortex, 0x80000 Dreadbloon,
   loads that boss's sheet, boss_death and boss_defeat.
3. Co-op clones the weapon factory, so each player has their own weapons (systems +0x140 and +0x148). Skins go on each player's factories.
4. Packet +0xe4 other than 1 = a Bloon hunt: its sheet and two animations.
5. "Continue" (packet +0xa0) loads the saved game (0x5be81c), otherwise the round is reset (0x5bf6b0). Modes 4 and 6 never continue.
6. The screen subscribes to 43 events. Tip 0x1000 is queued, and tip 0x80 when agents are owned and it isn't Sandbox.
7. Co-op: the guest's tower ids start at INT_MAX, the host's at 0 (0xb97728).
8. Boss mode: the boss's intro sprites are put at the start of the boss path (Dreadbloon 30 left and 67 up of it).

Names of `CGameData` +0x80 (0xb1d358): 0 Standard, 1 Apopolypse, 2 Deflation, 3 Sandbox. Of +0x78, the mode (0xb1cac0): Standard, Random,
Special, Challenge, Odyssey, Boss, Bloonvasion, TheCrucible, MixNMatch. Of +0x84 (0xb1cb08): Easy, Medium, Hard, Impoppable.

For a debug build: any mode, kind, difficulty, track or co-op map can be opened by filling this packet; Init checks none of them against
what the profile has unlocked.

## Starting a game (0x5be81c)
Resets the screen, deletes the save of this mode (not for mode 4), then in order: map (LoadMap 0x5c0510), rules
(SetupGameRules 0x5c0978), co-op partner profile (0x5c13d8), starting setup (SetupGameSetup 0x5c1a54), game data, the dummy
hero tower at (-200, 0), the Crucible (mode 7) or Mix N Match (mode 8) event if it is active, HUD, round, music, snow.
- Double Cash (either product) adds the starting cash once more.
- The round counter starts at max(start round - 1, 0). With packet +0xa1 set, the end-of-round bonuses of rounds 1 up to the
  start round (not included) are paid.
- Map flag 2 turns on snow (0x5c2a20), which is simulated for 60 s in advance.
ResetRound 0x5bf6b0 does the same with the saved data: starting towers are not placed again and no starting cash or bonus is given.

## Rules and labs of a session
Each name in `packet.modes` is applied over the one before; `packet.extraRules` (JSON, "AdditionalRules") goes last.
Labs are JSON adjustments applied to every file the factory reads: level -> `levels[level - 1].factoryData`.
- A lab counts only if the mode allows it (`IsLabAllowed`, asked on the rules without labs) and its level is within the file.
  The level is taken through the lab's level gateway first.
- Co-op: BigBloonSabotage and StartingLives use the higher of both players' levels. Other labs are each player's own.
- StartingLives does nothing when packet +0x8 is 3.
- Mode 5 also locks tower bits 32 and 33. `packet.allowedTowers` locks every tower not in it.
- Mode 4 (hunt) takes lives and track from the hunt.

## Update (UpdateFixedStep 0x5ce0a8)
    left = min(dt * speed + left, step * 6)
    while left >= step:
        if not coop and paused: stop
        ProcessGame(); left -= step
    if coop and the connection is dead: LostConnection()
    if left < 0.001: left = 0
`step` (+0x7d0) is 1/60. At most 6 ticks run in one frame. A co-op game never pauses.
Fast forward 0x5c49b8 switches `speed` between 1 and 3. The co-op guest asks the host for it instead (message 15),
and what the host sends back (16) sets the guest to 1 or 4.

## Rounds in co-op (0x5ca25c, 0x5d45c8)
The guest asks for a round (13). The host starts it and sends 14 with the seed of the round factory, `time(0)` as the seed
for every tower and its clock. The guest seeds the round factory only at round 0.

## Continue after a loss (0x5c3c8c)
Continuing after a loss gives $5000, and 100 lives unless the mode is 4 or packet +0x8 is 3.

## One tick (ProcessGame 0x5c54cc)
Order: `CGameSystemPointers`, map, player data, hero, then bosses, the hunted bloon, effects, fireworks, lives, the round.
- A boss comes when its wait (+0x4d4) is over. The wait only runs while a round is on.
- The hunted bloon comes when its own wait (+0x52c) is over, from the round `packet +0xe8` on.
- Lives going by themselves: only while there are bloons. Every time the wait ends, lives -= `loseLivesAmount` and the wait
  is `loseLivesTimer`. At 0 the game is lost (reason 0).
- The code that removes finished snow emitters deletes the wrong ones: a delete macro names `i--` three times.

## Lives and losing
- Escape (0x5d0cf0): a bloon takes its RBE from the lives if its health is above 0. The hunted bloon takes none. A boss sets
  the lives to 0. The guest of a co-op game doesn't count, the host sends the lives (message 9). Bloons below type flag 0x2000
  also fire the hero's escape slots.
- At 0 lives: the best round saved is `round - 1` (0 stays 0), then the lost event. In mode 4 the hunt's health becomes 0.
- At the start of a round the wait for lives going by themselves is `loseLivesGracePeriod + loseLivesTimer`.

## Pops (0x5cf40c)
    pops = bloon.RBE if the pop left nothing, else 1
    cash = 1                                  (rules.CanEarnMoney and bloon.givesCash)
    in a boss battle with boss 0x80000: cash = 1.5; if level >= 10: cash = max((20 - level / 2) / 10, 1)
    outside boss battles: cash = bloon.cashWithBonus * pops * CashRoundModifier(round), twice with Double Cash
    cash *= rules.cashPerPopModifier * (0.5 in co-op)
    player XP = pops * (0.3 from round 70 on, else 1)
A pop of the hunted bloon turns its trail off and puts the hero's mark where it was.

## Rounds
Start (0x5cefb4):
1. With fast forward on, the speed goes to 4 (alone: only if rounds don't start by themselves). The host sends it.
2. The game is saved (not in co-op, not in modes 5, 7 and 8), and the profile too.
3. `GiveRoundBonuses(round)`.
4. In mode 0, tips by round: 17, 20, 24, 28, 40, 46, 85 and the round after the target round.

End (0x5ce354), in this order:
1. Best round saved (0x5ccccc). It is kept per track and only replaced by a harder difficulty or a later round, and only from
   the rules' target round on.
2. Speed 1, unless rounds start by themselves (alone, auto start on, rules kind +0x80 not 3).
3. `TowerLifespan`: every tower gets one round older and goes at that age.
4. `ConsumeMostExpensiveTowerRounds`: every n-th round the tower with the highest worth (+0x19c) goes, not the Wizard Lord and
   not towers with +0x2d8 set. No tower left = game lost (reason 1).
5. Free towers of the round.
6. `TowersAutoUpgraded`: every tower that wasn't free gets one upgrade: the higher path, or the lower one once a path is at 4;
   not above 4, and not a third one on both paths.
7. Healthy Bananas (premium, not on Impoppable): lives += both upgrade levels + 1 for every Banana Farm (type 0x4000).
8. Money: `MoneyPerRound + round + 99`, twice with Double Cash.
9. In co-op the finished round is sent (17).

## What winning pays (0x5cc19c, 0x5c75a4)
    monkey money = MonkeyMoneyMultiplier * scale at the start * ModeMonkeyMoneyMultiplier * MonkeyMoney
    XP           = XPMultiplier * ModeXPMultiplier * XP
- Mode 0: the first medal of a difficulty (easy 1, medium 4, hard 8, impoppable 32) pays all and the tokens of the difficulty
  times ModeTokensMultiplier. After that it is money * 0.4 and XP * 0.2, no tokens. Medals 16 and 64 are extra ones.
- Mode 2 (Special): the first win gives the rules' tokens, repeats money * 0.4 and XP * 0.2, with two exceptions by name.
- Mode 3 (Challenge): repeats money * 0.4. Mode 5 asks the boss manager. Modes 7 and 8 pay the event's rewards, no money.
- Preferred Monkey and Monkey Team scale the result.

## Building in co-op (message 18, 0x5d47a8)
Positions are sent from the middle of the map. The host checks the place and answers (19) with
`time + ping * 0.5 * speed + 0.2`, when the tower starts to work on both sides.

## Drawing order (0x5c516c)
Border, map bottom, boss effect, bloons in tunnels (layer 8), map layer 2, bloons 1, map layer 4, bloons 2, projectiles 1,
towers, projectiles 2, map layer 8, abilities, bloons 4, hits, aircraft, projectiles 4 and 8, effects, screen effects.

## Not known
Functions marked NEAR in `GameScreen.cpp` have the right size and content but differ in the order of a few instructions.
Names marked "is a guess" there are ours.

## Achievements (ReportProgress 0x5c7e88)
Runs every 5th round, after the target round and at the end of a game. Counts go to the online service as a percentage:
pops (50 million), other pop counts (5000, 2000, 1000, 250000 three times, 50), labs at their last level, special missions,
tracks of the first 22, all 16 buildings at level 4, Impoppable medals (25), challenges (100), rank 20 and 50.
Special missions won are divided as whole numbers (`won / 10`), so that these five achievements show 0% until they are done.

## Pop-ups (ProcessPopUps 0x5ca8bc)
One at a time, lowest kind first, only while no other pop-up is open:
0 co-op welcome, 1 tower unlocked, 2 towers levelled up (all of them at once), 3 achievement, 4 partner gone, 6 won, 7 lost,
9 Bloon hunt info, 10 hint of the round, 11 tip. Kinds 1, 2, 3 and 11 pause the game. A tower unlock is only shown at exactly the
rank that gives it; otherwise it is marked as seen. Tips 0x800, 0x10000 and 0x40000 are shown even with tips turned off.
At the start of a game of mode 0 the hints pop-up shows the difficulty or the rules for 12 seconds.
