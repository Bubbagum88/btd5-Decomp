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
