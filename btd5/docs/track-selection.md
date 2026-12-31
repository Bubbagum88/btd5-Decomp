# Track selection screen (`CTrackSelectionScreen`, 0x6dd050-0x6f6070)

Source: `tools/match/src/screen/TrackSelectionScreen.cpp`. Addresses are image offsets. Names of members are guesses unless noted.

## Which seasonal buttons are live (`UpdateTimers`, 0x6ea79c)
It runs every 60 s, or every 1 s once any shown time is under an hour. "Now" is the server time (`CServerTime::Now`).
- **Boss**: while `CBossManager::IsWaiting` the button counts down to profile +0x560; otherwise to that time + the attack's length
  (manager +0xd8). Both are cut to the end of the event.
- **Collectibles**: on while the event runs. Without daily maps it shows the time to profile +0x510 (seconds).
- **Bloon hunt**: usable when profile +0x650 (seconds) has passed. The button goes away when the event ends before that.
- **Crucible, Mix N Match, Bloonvasion**: on while their event runs.
- **Preferred Monkey, Monkey Team**: once the current map is done, the button shows the time to the next map, or goes away when the
  current one ends with the event.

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
