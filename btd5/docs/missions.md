# Random and special missions

Source: `CMissionInfoPanel` (0x4f3a60 to 0x4f784c), the card that both mission screens show. It reads the mission's file and
fills in the packet that starts the game.

- **Files:** random mission *n* is `GameModeDefinitions/missions/<n>.txt`, a special mission is
  `GameModeDefinitions/special_missions/<name>.mode`. Read for the card: `nk_id`, `nk_title`, `nk_description`, `nk_mode`, `nk_track`,
  `nk_rank_required`, `Setup.Inventory`, `Rules.Reward` (`MonkeyMoney` or else `XP`), `Rules.LockedTowers` (0x4f44f8).
- **`nk_mode`:** 0 Easy, 1 Medium, 2 Hard, 4 Deflation, 5 Apopalypse. The last two are played on Medium difficulty; the mode file
  for 5 is spelled `Modes/Apopolypse.mode` (0x4f6d00).
- **The game** is built from these files in this order: `Default/Default.mode`, `Difficulty/<difficulty>.mode`, `Modes/<mode>.mode` (only
  for 4 and 5), `Maps/<track>.mode`, then the mission's own file.
- **Reward shown:** Monkey Money times the running multiplier (kind 101), doubled when the platform has no shop. A mission that was
  won before shows 40% of the money or 20% of the XP, except `moab_madness` ($5) and `fast_upgrades` ($30). This is what the card
  shows; what the win screen pays is not traced here.
- **Rank:** a special mission below `nk_rank_required` is shown grey with a padlock.
- **Towers:** the card shows the locked towers with a cross, or the allowed ones when there are fewer of those. A random mission where
  the player has seen none of the allowed towers and that gives none (`Inventory`) counts as unavailable.

## Random mission menu (`CMissionSelectionScreen`, 0x68c8a8-0x690e34)
- The profile has a "seen" flag for each of the 250 random missions (`CountQuestsSeen` 0x4a6fb8, `ClearQuestsSeen` 0x4a6fc8).
- **Next mission** (`PickNext` 0x68fd7c): the pool is every mission 0..249 not seen yet. Up to `500 - 2 * seen` tries: take a random
  entry out of the pool, build its card, and accept it when the player's rank is at least the mission's rank (or the debug setting
  `missionsIgnoreLevel` is on) and the mission is not unavailable (towers rule above). Nothing accepted = the empty text.
- **Reset** button: confirm pop-up (texts 0x84/0x85), then `ClearQuestsSeen` and a profile save.
- **Texts:** counter "n of 250" (0xe0); empty list 0xdf, or 0xde once all 250 are seen; Random button 0xdc.
- **Unlock pop-up** (`ShowUnlock` 0x68f20c): the "RandomMission" map-unlock pop-up, shown once.
- The Random button's icon turns 0..360 degrees in 0.5 s while the list moves to the picked card.
- Debug build: `missionsIgnoreLevel` is the switch that offers every mission whatever the rank.

## Special mission menu (`CSpecialMissionSelectionScreen`, 0x6c6064-0x6c9b28)
- **List order** (set in `Init` 0x6c6578): full_house, moab_madness, protect_monkey_town, there_can_be_only_one, special_agents_only,
  covert_pops, wizard_lord, fast_upgrades, short_lived, no_escape. One card each (`CreateMapThumbnails` 0x6c7828).
- **Start** (`OnTap` 0x6c9608): only the card in the middle, and only when the list stands still. A mission whose rank is above the
  player's does not start, unless the debug setting `missionsIgnoreLevel` is on or the profile's "all unlocked" flag (+0x6f9) is set.
- If `Game.save` exists, the confirm pop-up (texts 0x60/0x61) comes first; "ConfirmYes" starts the mission (`Play` 0x6c92b4).
- **Coming back from a mission:** the game hands back the mission's name and whether it was won (`CSpecialMissionSelectData`); the
  list jumps to that card, and a win plays the "completed" stamp once the loading screen is gone.
- **Unlock pop-up** (`ShowUnlocks` 0x6c881c): every mission whose rank the player has reached and that wasn't announced yet is marked
  as viewed and listed in one `MapUnlockPopupScreen` (kind 1).
- **Moving:** arrows (shown with a mouse only), swipes faster than 500 px/s, keys 0x105/0x106; 0x109 or 0x10b starts the card.
  An arrow press is ignored within 0.15 s of the last one.
