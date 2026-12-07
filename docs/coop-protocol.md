# Co-op protocol (from RTTI, Android 4.8)

Event payload structs derived from `SNetworkEventData` (names recovered from RTTI;
fields and wire format still to be decompiled). Many are shared with Bloons TD Battles,
hence "Opponent" naming even in co-op.

## Strongly co-op relevant
| Struct | Meaning (inferred from name) |
|---|---|
| `SHostStartingARound` | Host announces round start |
| `SRequestStartRound` | Non-host asks host to start the round |
| `SRequestFastForward`, `SFastForward` | Fast-forward request / apply |
| `SGameNetTick` | Per-tick sync message → likely lockstep simulation |
| `SOpponentSyncRetrieved` | State resync |
| `SAllyGaveMoney`, `SAllySentMoneyUpdate` | **Cash can be sent to the partner** |
| `SAllyFreeplayDecision` | Continue-to-freeplay vote |
| `SSendingPlayerInfo` | Player info exchange at match start |
| `SChangeMap`, `SChangeGameMode` | Lobby setup |
| `SOpponentRoundComplete` | Partner finished round |

## Partner actions
`SOpponentBuiltATower`, `SOpponentConfirmBuiltATower`, `SOpponentSoldATower`,
`SOpponentUpgradedATower`, `SOpponentSelectedTower`, `SOpponentDeselectedTower`,
`SOpponentTowerTargetModeChanged`, `SOpponentTargetPositionChanged`,
`SOpponentFlightPathChanged`, `SOpponentPatrolPositionChanged`,
`SOpponentMovementPositionChanged`, `SOpponentActivatedTowerBoost`, `SOpponentUsedAbility`,
`SOpponentOverclock`, `SOpponentRedeploy`, `SOpponentCollectedCollectable`.

## Battles-only (expected unused in co-op)
`SOpponentSentBloonWave`, `SOpponentRemovedBloonWave`, `SOpponentActivatedBloonBoost`.

## Transport
`CConnectionManager` (network thread, read/write/connect/listen callbacks),
`CNetMgrImpl` (`Connect(eRealtimeProtocol, SNetworkHost, ...)`, TCP via boost::asio),
`KIWI::DecodeNextMessage`, `CNetworkMessage`. Functions are named in
`symbols/android-4.8/functions.csv`.

## Answers to bot design open questions (pending confirmation in code)
- Round start: host-authoritative (`SRequestStartRound` → `SHostStartingARound`).
- Cash transfer between players: exists.
- Sync: per-tick messages suggest lockstep; partner placements arrive as
  build → confirm pairs (`SOpponentBuiltATower` / `SOpponentConfirmBuiltATower`).
