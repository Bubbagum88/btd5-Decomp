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

## Co-op track list (`CTrackListPopup` 0x6d8018-0x6dc1cc)
* Reads `coop_tracklist.json`: `Size`, `DifficultyColours`, and `Tracks`, each with its pack, track, name key, requirement,
  rank, two flags and the towers it needs.
* A locked map is shown only when all of its towers are unlocked. Besides that, pack 1 needs `requirement` maps of pack 0 with
  a medal, pack 2 the same of pack 1, and packs 3 and 4 need the player's rank to be at least the track's rank.
* Medals come from the profile's track `<track>_coop`: +0x18 impoppable, +0x19 hard, +0x1a medium, +0x1b easy, +0x1c reverse,
  +0x1d classic. The names of the last two are guesses.
* The medals swing when the list moves: `dt * (moved * 0.25) * 100` degrees, clamped to ±45, times 0.65 each frame.
* `GetCoopTrackName` 0x6d86a4 adds `_coop`, `GetMasteryTrackName` 0x6d8778 adds `_mastery`.
* Not exact: `IsUnlocked` 0x6da9cc (two registers swapped).

## Small pop-ups
All derive from `CPopupScreenBase` (`src/coop/popup.h`) and pass every button on to the delegate of their data.
* `CProcessingScreen` 0x6aa780: one sprite in the middle that turns 360° per second. It takes all input.
* `CAlertScreen` 0x60110c: title (if not empty), text, close button, an optional object on top.
* `CConfirmationScreen` 0x61b480: kind 0 = "no" (text 0x106) and "yes" (0x105), kind 1 = "OK" (0x107). Back = OK, else no.
* `CGenericConfirmationScreen` 0x665c70: two buttons whose texts and names the caller gives, text scaled 0.85, an optional
  second line. Back = the "no" button.
* `CToggleUnlockPopup` 0x6d2d6c: one on/off button (texts 0xa2 / 0xa3). With an icon it shows a label and an amount beside it,
  else a text. The button can be shown disabled.
* `CLicenseScreen` 0x67851c: stays open until the checker at screen +0x70 says the game is licensed. While it has an answer
  that says no, it asks again every 30 s with the key from 0x39daa8. The checker's function names are guesses.
* `CLanguageScreen` 0x676a0c: a vertical list of flag buttons, one for each language of `CLoc` (0x7d5970). Picking one
  unloads the old language unless it is `en`, loads and sets the new one, saves it in the profile and opens `MainMenuScreen`
  again; the fonts are set again when the screen closes. Flags: `GetFlagName` 0x675ccc (17 codes, `pt-br`, `zh_hans`, `zh_hant`).

## Unlock pop-ups
* `CBaseUnlockPopup` 0x601e90: a list (`CDynamicScroller`) that only the two arrows move, one entry at a time in 0.3 s
  (curve 11). An arrow is at alpha 125 and disabled at its end of the list.
* `CObjectScrollerItem` 0x4fe570: a list entry that owns one object and can clip it to the list. Its clip uses the x margin
  for y as well (0x4fe6b0).
* `CMasteryUnlockPopup` 0x68b060: one page for each mastery level from `before + 1` to `level`, with the texts
  `LOC_MASTERY_LEVEL_%d` and `LOC_MASTERY_LEVEL_%d_UNLOCKED`. Arrows only when more than one level was reached.
* `CMapUnlockPopup` 0x6886a4: one page for each unlocked map of the bundle (`SMapUnlock`: kind, name). Init 0x688778 loads
  `random_mission_map_thumbs` for kind 0 and `special_mission_map_thumbs` for kind 1 (it stops looking once it has both)
  and adds the arrows for two or more maps. AddMaps 0x688a34 builds a page:
  * kind 0 (track): picture `random_<map>_thumb`, title text 0xa4 with the track's name, then the difficulty text in the
    difficulty's colour and the pack name `LOC_PACK_<Beginner|Intermediate|Advanced|Expert|Extreme>_CAPS` in white.
  * kind 1 (special mission): picture `special_<map>_thumb`, title and description from the mission file.
  * kind 2: picture `random_icon_shared`, texts 0x94 and 0x96, red title, no scroll picture.
  Kinds 0 and 1 get `map_unlock_scroll_layout.json` behind; every page spins `spinning_flare.json`.
* GetTrackTexts 0x689b38 reads `Assets/JSON/tracklist.json`: in `Tracks`, entry `[1]` is the id, `[2]` the name key and
  `[0]` the pack; `DifficultyDescriptions` and `DifficultyColours` are indexed by the pack. GetMissionTexts 0x68a318 reads
  `nk_title` and `nk_description` of `special_missions/<map>.mode`.
* `CTowerUnlockScreen` 0x5f56ec: pop-up for a newly unlocked tower (level below 3) or fourth tier (level 3 and above).
  The data is the tower's type flag and the level. It loads `upgrades_popup`, `InGame` and three fonts. Init 0x5f5958:
  * sign with text 0x156, "Level %lu" text 0x1a0 with the player's level, the tower's avatar (`<type name>_avatar`) over
    `spinning_flare.json`, and a sparkle emitter (3 particles, upwards, 0.8 ± 0.3 s, speed 75 ± 20).
  * level below 3 shows the tower's name and description; 3 and above shows text 0x159.
  * it unlocks the tower (profile 0x4a5f68) or its fourth tier (0x4a6064), saves the profile and clears the input.
  SetState(1) 0x5f6a64 plays sound 10, shows the sign and runs the sparkles 0.4 s ahead. Uninit 0x5f6974 resumes the
  game screen.
* `CFakeSubscriptionAwardScreen` 0x6484bc: hands out a subscription's rewards. AddRewards 0x6488b4 (not exact yet) shows
  the title 0x54a, the `monkey_money_saver_icon` of `premium_store_building` at 0.7 scale, the icons of
  `CFakeSubscriptions` GetRewards (0x413ec0, name read from the symbol) and a button with text 0xb98. The button, the
  "Close" button and Back all confirm the rewards (0x4141b8), close the pop-up and clear the input. Back does nothing
  while a child screen is open.
* `CEveryplayPopup` 0x6475b8: swaps textures around the Everyplay video overlay. Show 0x6475e4 pauses the music. Update
  0x6475fc: a touch hides and stops a busy overlay. Once it is not busy and Show was called, it first unloads the listed
  textures, prepares and opens the overlay and clears the input; on later updates it loads the textures again, and when all
  are in (state 3) it marks itself done and resumes the music.

## Parcel pop-up (`CPresentPopUp`, 0x6a7f64-0x6a9c20)

The pop-up for the tower that is earned by pops (type flag 0x800000). `tools/match/src/menu/PresentPopUp.cpp`.

- `have` = the profile's pops of that tower (`CPlayerProfile::GetTowerPops` 0x4a6b2c), `need` = the tower info's +0x40.
- While `need > have` it shows a tag: "N to go" (N = `need - have`; text 0x3c for 1, else text 0x3b with the number
  formatted), scaled to 0.6 of the tag's width, turned 5 degrees.
- Once `have >= need` it shows the parcel. When the pop-up has opened, the parcel plays to its end; touches are ignored
  from then until the last fade is over.
- At 1.2 s (`>= 1.199999`) of the parcel's animation: a white flash of 0.3 s, then two upgrade thumbs grow in, then the
  tower. The tower is unlocked at that moment (`UnlockTower`), `CTowerUnlockedEvent` is sent, the profile is saved and
  the event "OpenParcel" is reported with the tower's name.

## "More games" pop-up (`CMoreGamesScreen`, 0x696fe4-0x698640)

`tools/match/src/menu/MoreGamesScreen.cpp` (`Init` 0x6971e8 isn't written yet).

- Data (`CMoreGamesData`): title, text, the link to open, a cross-promotion number (-1 = none), the picture, and two
  flags: close when the close button is pressed, and close after the link is opened.
- The picture is a button. It opens the link and, with a promotion number, reports a "clicked" cross-promotion event
  ("more_games_screen", app, SKU, number).
- While it is shown the main menu is paused (slots 26 and 27 of the main menu; what they do isn't traced).

## Promo pop-up (`CPromoScreen`, 0x6ab858-0x6ace80)

`tools/match/src/menu/PromoScreen.cpp` (touches, pausing the main menu and the buttons; the constructor, `Init` and the
update aren't written yet). The "yes" button reports a "clicked" cross-promotion event ("promo_screen"), opens the link
and closes; "no" and the close button only close.

## Bloon Hunt information pop-up (`CBloonHuntInfoScreen`, 0x6034dc-0x604d24)

`tools/match/src/menu/BloonHuntInfoScreen.cpp` (`Init` 0x603690 isn't written yet). Loads the sheets
"bloonhunt_sheet" and "map_select"; the back button does nothing.

## Daily reward pop-up (`CDailyRewardPopup`, `src/menu/DailyRewardPopup.cpp`)
- Profile: `+0x318` is when the next daily reward is due, in seconds of the server's clock. `+0x324` is the count of days.
- The server's clock in milliseconds is at `0xbd88c8`.
- The title is the reward's text when a new reward is being given. Otherwise it is text `0x34` with the time left
  (`CLoc::FormatTime` of due time minus now, never below 0), rewritten every frame (`0x646254`).
- The names under the boxes: today's is text `0x37` when a new reward is given and `0x38` when not. The later boxes are
  text `0x35` with the day number, `count + i` (`0x646518`).
- While the reward's transition runs, its value scales today's box. When it ends, it is paused and the check mark is shown.
- A new reward sends `CCheckAchievementsEvent` when the pop-up shows (`0x646840`).
- `Init` (`0x644a40`), which builds the five boxes, is not matched yet.

## A friend's challenge (`CChallengeScoreReceivedScreen`, `CChallengeAchievementReceivedScreen`)
- Both are a panel, two buttons and four texts. Pressing either button closes the pop-up (`0x617584`, `0x615aa4`).
- Their `Init` functions (`0x616950`, `0x614ef4`) are not matched yet.
- Init (0x614ef4 and 0x616950, both NEAR) loads `icloud_popup` and the fonts `oetztype_30_black_stroke` and
  `oetztype_22_black_stroke`, puts the `planks` panel in the middle of the screen, the accept button
  (`AcceptChallenge`) at a quarter of the panel right and down and the `Later` button a quarter left and down, and
  four white text lines at -1/3, -1/4, 0 and 1/6 of the panel's height, wrapped to its width. The score pop-up
  writes its number as the second line.

## Daily quests pop-up (`CDailyQuestsPopup`, `src/menu/DailyQuestsPopup.cpp`)
- Three panels, one for each active quest (`CDailyQuestManager::GetActiveQuest(0..2)`). The panels' times are updated once
  in 60 s (`0x6434f4`).
- Opening it clears the quest manager's flag at `+0x58`. Closing it saves the profile, clears the flag at `+0x59` and
  redraws the monkey hut on the main menu (`0x643454`).
- `Init` (`0x642968`) is not matched yet.

## Saved game choice (`CSaveDataScreen`, `src/menu/SaveDataScreen.cpp`)
- It opens a download when the cloud save is not ready (signed in, player known, local copy written, no error).
- Each of the two cards can be dragged onto the other side. A drop within one card width of the target presses that
  side's button (`0x6aff7c`). The buttons ask for a yes first, with texts `0x7c`/`0x7d` and `0x7e`/`0x7f`.
- Keeping the cloud's save loads it (`CPlayerProfileV1::LoadFromCloud`) and reloads the daily quests. Keeping the
  device's save uploads it (`SaveToCloud`). The move takes 0.5 s before it starts (`0x6b02a8`).
- Two more buttons restore one side from nothing (texts `0x80`/`0x81` for the cloud, `0x82`/`0x83` for the device).
  Restoring the device writes an empty profile to `Profile.save`, resets the daily quests and loads it (`0x6b0bb8`).
- `Init` (`0x6adcdc`) and the functions that fill the cards (`0x6ae848`, `0x6afcac`) are not matched yet.

## Game choice after "Play" (`CGameSelectPopup`, `src/menu/GameSelectPopup.cpp`)
- The bloons of the quick game (`CQuickPlayBloons`) sit over the pop-up. They take touches only while the pop-up is open
  and they are neither held nor popping (`0x662314`), and the back button does nothing while they are (`0x663f40`).
- Popping them starts the quick game. If `Game.save` exists, it first asks about the saved game (texts 96 and 97,
  `0x660a58`); otherwise it starts a new game and closes (`0x6608fc`).
- Other yes/no and OK boxes: texts 96/98 (`0x661714`), 336/337 (`0x6618fc`) and 319/320 (`0x66206c`, both OK only).
- While the Odyssey is about to end, its button gets a "new" sash with "!" at (25, -25), at 0.65 scale (`0x6623ac`).
- `Init` (`0x65db10`), the button handler (`0x662668`), `0x660450`, `0x660c40` and `0x661aec` are not matched yet.

## Friends' challenges (`CChallengeSelectionScreen`, `src/menu/ChallengeSelectionScreen.cpp`)
- One card at a time, in a list that scrolls sideways. The arrows are hidden and disabled on the first and last card
  (`0x61a1c8`).
- A swipe changes the card when its speed is 500 per second or more (`0x619f20`).
- A move by arrow or swipe steps the list each frame by `offset * -5 * dt`, held within the card's distance (`0x61a0e4`).
- Pictures of cards that are seen are marked as used each frame (`0x619958`). Closing releases the other loaded textures
  when the screen was opened with its flag set (`0x6182b4`).
- A tap on a card (`0x61a328`), only when the pop-up is fully open: a card with the flag at +0x98 of its challenge
  opens the hall of fame on that achievement (its first string); else it opens the friends' leaderboards. A screen that
  is already open underneath is reused; else the transition screen loads it (delay 5 for the hall of fame).
- After the marked pictures (`0x619a24`): a card's picture with a count above 0 is loaded if needed and the count is
  cleared; one with 0 is unloaded, unless it is `shared_sheet` or the player's own (DJB2 of the player's id).
- Filling the list (`0x61858c`) is not matched yet.

## Win screen (`CWinScreen`, `src/menu/WinScreen.cpp`)
- The buttons stay hidden while the rewards fly in. They come in when every reward has landed, or at once on a touch or a
  key (`0x5fd2a4`, `0x5fd358`).
- A button comes in by scaling from 0 to 0 for 0.25 s, then from 0 to 1 for 0.2 s (curve 6), and takes touches when
  that ends (`0x5fd6f8`, `0x5fd580`).
- Rewards start one after another, each when the one before it is done (`0x5fd358`).
- `Init` (`0x5f95f0`), the functions that add the rewards (`0x5face8`, `0x5fc348`, `0x5ff440`, `0x6001a0`), the button
  handler (`0x5fd980`) and the reward's picture and text (`0x5fe874`, `0x5ff028`) are not matched yet.

## Specialty buildings pop-up (CSpecialtiesScreen, 0x488 bytes)

Source: `tools/match/src/menu/SpecialtiesScreen.cpp`. CreateItems 0x6cbe50 isn't written; Init 0x6cb51c is NEAR.

- Init loads the fonts `oetztype_20`, `oetztype_24_black_stroke` and `oetztype_36`, puts `newshared_vines` and two
  `corner_dirt` pictures in the corners, adds title text 281 and the Monkey Money button, then CreateItems. A red
  warning text and `warning_icon` sit below the cards, hidden.

- Two decks of cards: one card per building (+0x420) and the tier cards of the chosen one (+0x428). The Monkey Money button
  is at +0x478.
- Opening it pauses the main menu (MainMenuScreen slot 26); closing resumes it (slot 27).
- A tap on the middle building card (0x6cdf54): nothing for the card named "SpecialtyLand.json" or a busy card. Else the card
  is turned away, tier cards 0 to 3 are filled from the building's data (0x519428) and spread, and the text under them is the
  last entry of the building's list of texts.
- A tap on a tier card goes back to the buildings.
- A drag that ends while the deck still moves sets a flag that eats the next tap (+0x481).
- The help box (texts 90 and 91, picture "specialty_pop_up_icon") is shown once, when the screen first reaches state 6, and
  the profile is saved as having seen it (0x6cce44).

Buying (0x6cd0f8, 0x6cd6c0):

- "BuyFront" buys the first tier of the middle building (only while it is at level 0), "BuyBack" the next one from the middle
  tier card (only a tier at or above the level). Levels stop at 4. The price is in the building's list, one for each level.
- Without "SpecialtyLand.json" owned, only the land itself can be bought. Too little Monkey Money opens the usual pop-up.
- The money is spent as "<name>:Tier <level + 1>" in "in_frontend". A first purchase of a building other than the land also
  turns its premium upgrade on when no other one is on.
- Then the profile is saved, the main menu refreshes (slot 25), the money event and SSpecialityBuildingPurchasedEvent
  (building id, new level) are sent and sound 15 plays.
- "State" turns the premium upgrade of the chosen building on or off; only one can be on.

## Text input box (CTextInputScreen, 0x2f0 bytes)

Source: `tools/match/src/menu/TextInputScreen.cpp`. Init 0x6cf9bc isn't written.

- Send does nothing but shake the text red while it is shorter than the smallest length (+0x2bc). Else the keyboard closes,
  the delegate gets the text (slot 1) and the box closes.
- The close button, a button at +0x228 and the back key close without sending. "Input" opens the keyboard again.
- Paste is only offered where text can be copied (Android). Pasted text goes through the same filter as typed text.
- Backspaces are counted as they come (+0x2e8) and applied once in the next update. They remove whole UTF-8 characters.
- Keys (0x6d1ab8): with key 259 or 260 held (the modifier keys), "v", "V" or "^V" paste and every other key is ignored.
  Newline closes the box if the text is still the hint; else it sends like Send. With no forced case, exactly one of
  keys 256 and 257 upper-cases the key and both together lower-case it.
- Filter (0x6cef50): a character is kept if the font has it and it is not in the list at +0x2c8.
- Append (0x6d0b10): an empty or blank text shows the hint and disables Send. Else +0x2e0 forces the case (1 upper,
  2 lower), +0x2e4 keeps only letters (1), digits (2) or both (3) (ASCII), and the text is cut to the width (+0x2b4)
  and the greatest length (+0x2b8); a cut shakes the text. The delegate hears every change (slot 0).
- Keyboard (0x6d0f38, 0x6d1a0c): the box moves up by the drawn keyboard's height over 0.25 s, unless the height is more
  than the screen's. When the drawn keyboard closes, the box closes.

## Special agents' hut (CSpecialAgentScreen, object size 0x578)

A deck of cards, one per agent (CAgentItem). Source: `tools/match/src/menu/SpecialAgentScreen.cpp`.

- Init (0x6c3018, NEAR) adds the vines and front desk corners, title text 62, the glow from
  `unlock_rotating_glow_compoundsprite.json`, the Monkey Money button, the cards (CreateAgents) and the Info button.
  If its data says so, the screen's flags get 0xc. An open GameScreen is paused (byte +0x7dc).

- Loads the textures `shared_sheet`, `newshared`, `special_agent_hut`, `special_agent_hut_avatars_icons` and
  `map_select`, and the fonts `oetztype_24` and `oetztype_24_black_stroke`.
- Hiring (`CardButton`, `ConfirmYes` or `BuyYes`): if Monkey Money >= the card's price, action 2 is queued for the
  next update. Otherwise the not-enough-money pop-up opens. `ConfirmNo`, `BuyNo` and the close button are handled
  as action 1 or a close.
- The purchase adds the agent to the profile, spends the price (recorded with the agent's English name and
  `in_frontend`), saves, refreshes the money label (sending CMonkeyMoneyUpdated), updates the card's count, plays
  sound 0xf, sends CTowerPurchaseAgentEvent and the tracking event `Purchase Agent` (`Agent` = English name).
- The first time the screen is fully open, it marks its help as seen, saves and shows the help pop-up.
- The mark on the middle card fades with the card's distance from the middle: alpha = 1 - min(distance / 60, 1).
- A tap on the middle card turns it. A tap right after a button press or a scroll touch is ignored once.
- A card coming to the middle that is new gets its mark and is recorded as viewed in the profile.
- The help pop-up shows `Assets/JSON/UILayout/special_agent_lineup.json` at (0, 130), scale 0.95, with texts 0x55
  (title) and 0x56.
- On closing: the game screen, if open, resumes. If an agent was hired, tip popup 128 is sent.

## Upgrade shop (CUpgradeShopScreen, object size 0x520)

Sells tower upgrades for real money. Source: `tools/match/src/menu/UpgradeShopScreen.cpp`.

- Bases: CFlagStringConvertor, CPopupScreenBase, CDynamicScrollerDelegate, ITransitionLoader,
  CStoreInterfaceDelegate, and observers of CTowerUnlockedEvent, CMonkeyMoneyUpdated and CFakeSubPurchasedEvent.
- When a purchase starts, a TransitionScreen covers the shop (time 25 in the field at +0x30 of its data) until the
  store says the purchase ended, failed or was cancelled. Then `IsReady` is true.
- On CTowerUnlockedEvent: if the event's tier is not 0, the profile unlocks the tower's level 4, else the tower.
- On CFakeSubPurchasedEvent: the shop closes and FakeSubscriptionAwardScreen opens.
- The back button presses the close button, unless a child screen or the loading screen is up.
- Loads the textures `shared_sheet` and `premium_store_building` and the fonts `oetztype_24`, `oetztype_36` and
  `oetztype_44`. The pop-up stops input to the screens under it.
- Turning the middle card sends the tracking event `shopCardInfo` with the card's name as `itemId`.
- Buttons (OnButton 0x6fdba0) include Help, CardButton (on the card "Restore" it restores purchases), Buy,
  ConfirmYes, BuyYes, BuyNo, BuyPopUpOk, Toggle, ConfirmNo, MonkeyMoney and Tokens. Toggle turns a bought upgrade
  on or off in the profile.
- After a purchase (ProductPurchased 0x6ff324) the sound 15 plays for every known product. An unknown product is
  reported as an error and plays no sound. The double cash, healthy bananas and bigger beacons cards switch their
  toggle on. Then each card is marked owned if the profile has its product or its sku (UpdateOwned 0x6ffa88);
  `btd5monkeymoneysaver` asks for the fake subscription 1 instead. Money and token changes are sent as events.

### Agent card (CAgentItem)

Source: `tools/match/src/menu/AgentItem.cpp`.

- The number owned shows as `x<n>`. After a purchase the label pulses from scale 1 to 0.8 over 0.2 s, then to 1.8
  over 0.2 s, and takes the new number at the top of the pulse.
- The mark of a new agent sits at the icon's position, on the front of the card.
- Each update clamps the step: a time step over 0.5 s counts as 0. The first time the screen is fully open it shows
  its help pop-up (picture `premium_everything_pack`, texts 0x4d and 0x4e).
- When idle (open, deck still, and no TransitionScreen, InfoBoxPopUp, FakeSubscriptionAwardScreen, ShopPopUp or
  ConfirmationScreen up), it calls 0x6fed68 (not traced).
- A failed restore makes the next update end the restore, rebuild the deck and show the buttons again.
- Bought products wait in a list in the store (+0x78). While the shop is free of pop-ups, the card of the first one is
  found by either of its two ids (or its id without `_sale`) and brought to the middle; a card reached by its own id, not
  yet owned and not flagged at +0x243, is then shown as bought (`0x6fed68`, `0x6fda64`). The list is then cleared.
