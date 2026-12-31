# Track selection screen (`CTrackSelectionScreen`, 0x6dd050-0x6f6070)

Source: `tools/match/src/screen/TrackSelectionScreen.cpp`. Addresses are image offsets. Names of members are guesses unless noted.

## Setting the screen up (`Init`, 0x6de544)
- With no data it is the single-player list. `SCoopTrackSelectData` switches to co-op and `coop_tracklist.json`. `CTrackSelectData`
  says which map to start on, which medals were just won and which event reward to animate.
- Of Crucible, Mix N Match and Bloonvasion only one entry is added, in that order of preference, and never in co-op. The list still
  starts on the first normal map when no map was asked for, unless profile +0x198 (seen tips) has bit 0x1000.
- Coming from the Preferred Monkey or Monkey Team buttons, it starts on that event's map if it isn't done, and turns mastery off.
- Not in co-op either: the mastery switch (locked until profile `masteryPacks` isn't 0) and the boss, hunt, Preferred Monkey and Monkey Team buttons.
- The collectibles button shows in co-op only when the event has `canShowInCoop`.
- The bloon hunt button also needs profile rank >= the event's `rankUnlock`.

For the debug app: the `!coop` tests here are the only thing that keeps the event entries and buttons out of the co-op list.

## Which seasonal buttons are live (`UpdateTimers`, 0x6ea79c)
It runs every 60 s, or every 1 s once any shown time is under an hour. "Now" is the server time (`CServerTime::Now`).
- **Boss**: while `CBossManager::IsWaiting` the button counts down to profile +0x560; otherwise to that time + the attack's length
  (manager +0xd8). Both are cut to the end of the event.
- **Collectibles**: on while the event runs. Without daily maps it shows the time to profile +0x510 (seconds).
- **Bloon hunt**: usable when profile +0x650 (seconds) has passed. The button goes away when the event ends before that.
- **Crucible, Mix N Match, Bloonvasion**: on while their event runs.
- **Preferred Monkey, Monkey Team**: once the current map is done, the button shows the time to the next map, or goes away when the
  current one ends with the event.

## Which maps are in the list (`LoadJsonTrackList`, 0x6e5f38)
- The list comes from the systems' `CTrackList` +0x220 (`tracklist.json`), or +0x228 (`coop_tracklist.json`) for co-op.
- A map with the optional flag at `STrack` +0x42 is left out until `IsUnlocked` (0x6f36a0) says yes. Every other map gets an entry,
  with a lock when it isn't unlocked.
- Its number inside its pack counts the entries made so far, so a hidden map doesn't use one. `IsUnlocked` gets that number.
- Results are kept under `<track>`, `<track>_coop` in co-op or `<track>_mastery` in mastery mode. A map marked new shows its mark
  until it has a best round.
- `<track>_fade` in the seen pop-ups says whether the unlock animation of a hidden map was played.

The running event's own map goes to the front of the list, one entry each:
- **Crucible** (0x6e74dc): only when both the event and the running cycle use `the_crucible`.
- **Mix N Match** (0x6e8248): when the current cycle's map is in `tracklist.json`. The Halloween flag of the event (`SMixNMatchInfo`
  +0x18) and the Christmas flag (+0x19) only change its frame, bar, icon, colour and texts.
- **Bloonvasion** (0x6e910c): when the event's map is `bloonvasion`.
- These entries have pack -2 and index -1, and `button` holds the name of the event's button.

For the debug app: unusual co-op maps only need `LoadJsonTrackList` to read +0x220 with the co-op flag set on the screen, plus
an `IsUnlocked` that says yes.

## Pop-ups on entry (`ShowPopups`, 0x6ef2b0)
One at a time, none while another screen is on top: mastery mode unlocked (not in co-op), then a new collectibles event (its id is
kept in profile +0x518 and the collected count is reset), then event maps that were unlocked (`pack > 0`, not in co-op).

## Buttons (`OnButton`, 0x6f0f48)
- Previous/next arrows repeat no faster than every 0.15 s.
- `TheCrucibleEvent` and `MixNMatchEvent` start the game right away: the packet comes from `BuildGamePacket` (0x43cb2c, 0x41d784) and
  goes to `GameScreen` through a `CTransitionScreen`. When the current map is done they show an alert instead.
- `BloonHuntEvent`, `PreferredMonkeyEvent` and `MonkeyTeamEvent` only scroll to the first map that fits. If the list is already
  there, or the map is done, the last two show their info box.
- Every event button first turns the mastery mode off.

For the debug app: every check goes through `CSpecialEvents::FindRunning`/`IsRunning`, so an own event list is enough to light them all.
