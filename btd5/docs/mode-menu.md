# The difficulty and mode menu (CGameModeScreen)

Image 0x656c20-0x65cb08. Matching source: `tools/match/src/screen/GameModeScreen.cpp`; its base, the common menu, is in `menu.h`.
What this menu puts into `SGameScreenPacket` (see `game-screen.md`) is all the game screen knows about the session.

## Buttons
`Easy`, `Medium`, `Hard`, `Impoppable`, `Deflation`, `Apopalypse`, `Sandbox`. The last three are not made for extreme, co-op or
mastery games. Init 0x658034 locks them by rank: Apopalypse 32, Impoppable 35, Deflation 42. Sandbox is bought once for 1500 Monkey
Money. Profile +0x6f9 unlocks all of them. The first menu at exactly that rank plays the unlocking animation.

## The packet (BuildPacket 0x65b494, difficulty and mode as arguments)
| Packet | Value |
|---|---|
| +0x8 | difficulty, 0-3 |
| +0xc | kind: 0 plain, 1 Apopalypse, 2 Deflation, 3 Sandbox |
| +0x88 | track |
| +0xa4, +0xa8 | mastery, its level |
| +0xc8..+0x100 | Bloon hunt: agent, round, rewards |
| +0x188, +0x1a4 | seasonal event's id and day |
| +0x1a0 | collectibles for a win |

The rule files, in the order they are added: `Default/Default.mode`; `Modes/Coop.mode` in co-op; `Difficulty/Easy|Medium|Hard|Impoppable.mode`;
`Modes/Apopolypse|Deflation|Sandbox.mode` by kind (Deflation and Apopalypse play on Medium); `Modes/Mastery%d.mode` for mastery; last
`Maps/<track>.mode`.

A debug build needs no other door: any track name, any difficulty, kind and co-op flag can be put into this packet.

## The panel after it (CGameModeAddonScreen, 0x6502ec-0x6562c8, `GameModeAddonScreen.cpp`)
It gets the packet, adds the toggles and opens the game (`Play` 0x6549f4: the screen `GameScreen`, or `CoopHostPrivateGameScreen` in
co-op). An extreme map costs 50 Monkey Money each time.

| Toggle | Rule |
|---|---|
| Fast Track | bought once for 3000 Monkey Money. Not for Deflation, Sandbox, extreme, co-op or mastery. Adds `Modes/FastTrack.mode` to the rule files, packet +0xa1 |
| Reverse | rank 10, packet +0xa2 |
| Classic | rank 10, packet +0xa3. Only the towers with the bits 0xa408ee are allowed (packet +0x18) |

The last choice is kept in the profile: +0x19d Fast Track bought, +0x19e, +0x19f, +0x1a0 Fast Track, Reverse, Classic on.
`FinishPacket` 0x65537c then takes the towers that the rules lock out of packet +0x18; without Classic all bits are set before that.
What a win pays (0x655980): (int)(event multiplier 101 * (unsigned)(multiplier * reward scale * mode multiplier * Monkey Money)).
When a track has the medal of that difficulty already, it is 0.4 of that (0.2 for the XP of an extreme map).

A mistake of the game: a button text that isn't in the language file is shown as the button's name (0x650468).
