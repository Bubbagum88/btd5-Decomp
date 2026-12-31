# Smaller menus and pop-ups (Android 4.8)

The exact source is in `tools/match/src/menu/`. Class names come from the binary, most member names are ours.

## Splash screen (`CDGSplashScreen` 0x701cf4-0x7025b4)
What the app loads before the main menu, and in which order:
1. 0.5 s black.
2. `FullSpriteInfo.xml`, and `ExtraSpriteInfo.xml` if it exists. Then all bloons, the specialty buildings, the multipliers of the
   running events, and the input gets the textures.
3. The logo plays. The sound `SCHWING` starts at 0.8 s.
4. When the logo has stopped: all towers, then the tower caching thread, the music (`main.mp3`) and the tips (0x416b44).
5. After 0.5 s and 3 more frames it opens `MainMenuScreen`, with a flag for "right after the start".

A debug app can open any other screen in step 5. Everything a battle needs is loaded by then.

## Loading transition (`CTransitionScreen` 0x6f65bc-0x6f6ee4)
* Gets a loader (`ITransitionLoader`), a longest time and the screen to show next.
* It goes on once the loader is done, or the longest time is over (0 = no limit), and at least 0.25 s have passed.

## Invite codes (0x7054dc-0x706ef4)
* A code is 3 letters A-J and 3 random letters K-Z. The first three are the digits of `(seconds of the day + 10101) % 1000`.
* The service gets the code with `nk_` in front.
* `CPrivateGameInterface` is the co-op invite service of `src/coop/matchmaking.h`.

## Abilities panel on phones (`CAbilitiesSelectionScreen_Phone` 0x70d248-0x7127f0)
The same as the tablet's panel (`src/hud`) except for its layout.
