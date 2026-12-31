# Main menu (`CMainMenuScreen`, 0x67a984-0x6877c8)

Source: `tools/match/src/screen/MainMenuScreen.cpp`. Addresses are image offsets. Names of members are guesses unless noted.

## What pops up on the menu (`ShowPopUps`, 0x680a58)
The minimum version check runs first. After that, the first line that applies wins and nothing else shows. "Seen" is a flag in the profile
under the event's id, set just before the pop-up is made.

1. A subscription award is waiting: `FakeSubscriptionAwardScreen`.
2. The profile has not seen `WelcomePopup4.8`: the welcome pop-up. See below.
3. The profile was last used by a newer version than this one: `MoreGames` with a link to the store.
4. The bloon hunt moved and that was not shown yet: `AlertScreen`.
5. The Preferred Monkey event the profile remembers is over: an offer for that tower's skin, if there is one and it isn't bought. When
   there is nothing to offer, the function calls itself again.
6. A collectible event other than the profile's: the profile's collected items are reset.
7. The Crucible.
8. Mix N Match (own text and picture for its Halloween and Christmas forms), but not while the Crucible runs.
9. Bloonvasion, but not while the Crucible or Mix N Match runs.
10. A boss: rank over 24, and `CBossManager::IsWaiting` says no. It also sets the profile's boss id and start time (+0x548).
11. The bloon hunt: rank at least the event's `rankUnlock`. It also sets the profile's hunt id.
12. Preferred Monkey.
13. Monkey Team.
14. The prompt to save to the cloud: unless the caller said no adverts; `ShouldAskToSave(10, 30, "CloudPrompt")` (rank and days, a guess).
15. After 4 or more games since the last one, an advert: the server's cross promotion for `landscape`, or without one the BTD6 advert.
    Each advert shows at most twice.

Lines 8 to 13 are one `else if` chain that starts with "an unseen Mix N Match". An unseen Mix N Match during the Crucible therefore also
hides an unseen Bloonvasion, boss, hunt, Preferred Monkey and Monkey Team pop-up, and the function goes on with line 14. The same holds
for an unseen Bloonvasion during either of the two. It matters because lines 10 to 12 also write the event's id to the profile.

The welcome pop-up has two texts, chosen by the profile's flag +0x404. Players without that flag, and without `SnowyBackyardTokenFix`,
get tokens for their medals on `snowy_backyard`: 1 for easy, 2 for medium, 3 for hard and 5 for impoppable, added up.

## Minimum version (`CheckMinimumVersion`, 0x67db20)
The server's `versions.minimum` is compared with the app's version number. An older app gets a `MoreGames` screen with the store's link
(picture `update_monkey`; probably without a close button), and the menu's offers and scores are not refreshed. Without server settings the check passes.

## The offer sticker (`ShowOffer`, 0x6863d4)
Offers come from `CMultipliers`. The menu takes the first that can show. Kinds 150 to 153 need their event to be running:

| Kind | Event | What the button opens |
|---|---|---|
| 101 | | a multiplier; the sticker says `x<n>` |
| 112 | | Special Agents |
| 113 | | premium shop sale; hidden when there is no shop or everything in it is bought |
| 150 | Preferred Monkey | the map list, at that event's map |
| 151 | Monkey Team | the map list, at that event's map |
| 152 | Crucible | the map list, at the Crucible |
| 153 | Mix N Match | the map list, at Mix N Match |
| 203 | | Monkey City's page |
| 206 | | Bloons TD 6's page |

## Other rules
- **Christmas look** (`IsChristmas`, 0x67e938): from December 2 to January 7 by the phone's own clock, worked out once per start.
- **Version number**: major * 10000 + minor * 100 + patch.
- **Event managers**: bosses, Bloonvasion, Preferred Monkey, Crucible, Mix N Match and Monkey Team are updated by the menu's own tick
  (`UpdateFixedStep`, 0x67b864).
- **Co-op invites**: a friend's message opens `CoopJoinGameScreen` only when no pop-up is open. Messages with the flag at +0x34 wait
  until then, the others are thrown away.

## Left over from the developers' build
The menu still handles three buttons (+0x308, +0x310, +0x318) for a screen called `FrontendDebug`: one opens and closes its panel, the
other two and the mouse wheel scroll it. No function of this class makes the buttons. The mode menu and the add-on panel have
the same kind of leftover (a button that gives Monkey Money). A debug app can use them as they are.

## News feed (`CNewsFeed`)

The news and the event news are two lists (+0x38, +0x50) under one mutex, each sorted by `NewsID`, highest first
(0x3a5f24, 0x3a6bf8). Event data adds an item (0x3a5220) from `Title`, `Text`, `URL`, `Image`, `ImageContent` and
`NewsID`, with the event's name and type; one without `Image` is reported and dropped.
Before anything is downloaded the game reads `Assets/JSON/NewsFeed/localfeed_android_google.json` from its own files
(0x3a3fcc), and remembers the highest `NewsID` of the event list as the last one seen.
An item's picture (0x3a5594) is the file named after the last `/` of the address. It is taken from the cache folder if it
is there, else from the game's own `Assets/Textures/<quality>/`, else downloaded if the address starts with `http://` or
`https://`.

The server's news (0x3a42dc) is JSON with `count`, `hash` and `items`; nothing is added when `count` is 0, and `hash` is
not used. Each item has `title`, `content`, `image-content` (optional), `app_id`, `link`, `image`, `id` and `version`;
one whose `version` is below the lowest the game asks for is skipped. `id` is the item's news number.

News for events (0x3a4b3c) is rebuilt from the running special events: each running `btd5_news` event adds an item from
its metadata, each running `btd5_boss` event one from its `newsData`. The highest number in the event list then counts
as seen.

## Daily quest panel (`CDailyQuestInfoPanel`)

Claiming a finished quest (0x4de5fc) gives the reward at once, then plays four bounces; the particle effects set how long
the claim takes (`(effects + 1) * 0.4 + 0.001` seconds). A panel that has faded out and has a next quest takes it over and
fades back in (0x4dd5b4). The texts appear 0.1, 0.2 and 0.4 seconds after the given delay (0x4dd43c).

Filling in a quest (0x4dc6f8): the name is shrunk to 240 wide; the description wraps at 210 at 0.9 size, or at 250 at
0.8 size if that takes three lines or more. The bar shows `min(progress, target) / target`. A five-day quest shows the
gold cup, the others the silver cup, at half opacity until complete. The claim button (0x4dcefc) is greyed out until the
quest is complete and again once claimed; a padlock marks an unfinished quest and a stamp a claimed one.
