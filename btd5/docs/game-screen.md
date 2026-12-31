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

## Continue (0x5c3c8c)
Continuing after a loss gives $5000, and 100 lives unless the mode is 4 or packet +0x8 is 3.
