# Co-op network protocol (Android 4.8)

Sources: `NetworkMessageTranslator` (0x3b022c, `Game/Events/NetworkEvents.cpp`), `SendNetworkEvent`
(0x3b2e48), each message struct's read (vtable slot 2) and write (slot 4) functions, and the senders in
`CGameScreen`. Field offsets are offsets in the in-memory struct; the wire carries the same fields in the
same order with no padding.

## Model: lockstep on inputs, host-authoritative

Both phones run the full simulation. They exchange **player actions**, not bloon or tower state, and stay in
step through shared RNG seeds and scheduled action times:

* **Seeds:** the host starts every round. It takes a seed from `time(NULL)` and sends
  `SHostStartingARound`; receivers seed the round generator and every tower's RNG from it (see
  towers-and-timing.md §5). Upgrades carry a fresh per-tower seed.
* **Scheduled actions:** a tower build is not applied on arrival. The host answers with
  `SOpponentConfirmBuiltATower`, which carries a **game time slightly in the future** (current game time plus a
  small lead that scales with game speed; the full formula is not transcribed yet); both sides schedule the tower to go live at that time
  (0x53f7b4). This absorbs network latency without rolling back.
* **Host decides speed and round start:** a client only *requests* (`SRequestStartRound`,
  `SRequestFastForward`); the host applies it and broadcasts (`SHostStartingARound`, `SFastForward`).
  `CGameScreen+0x6E4` = co-op game, `+0x6E0` = 0 on the host.
* **Periodic tick (`SGameNetTick`):** only for things players move continuously (tower target points and
  aircraft), and only for towers the local player owns (`tower+0x2F4` = local player id), only when changed.

No message carries bloon or tower state, and none is a checksum. The one shared value that is synced is
**lives**: whenever a player's lives change (`CGameScreen::OnGiveLives` and the leak handler) the new total
goes out as type 9, and the receiver overwrites its own total with it (last writer wins). For a bot this means the simulator must match the game exactly, and a bot partner that runs
its own simulation will see the same bloons as the human only if every input and seed is applied the same way.

## Finding a partner

`CLegacyMatchmakingClient_BTD5` (0x7b6d78). Exact source: `tools/match/src/net/LegacyMatchmakingClient.cpp`.
Server: `battles-mobile.ninjakiwi.com` port 1337 (platform 0), `live.btd5mobile.ninjakiwi.com` port 2337 (platform 1).

Every message is a sequence of raw little-endian values. Strings and lists have a 4-byte count first. The first string is the tag.

| Tag | Message | After the tag |
|---|---|---|
| `PLZ` | looking for a game | int rating, float spread, int platform (7 or 3), int version (37 or 8), string player, string match (both empty in a quick match) |
| `CPM` | create a private match | int platform, int version, string player |
| `IPM` | invite players | string match, strings players |
| `FIG` / `NIG` | find my invitations / the answer | string player / strings games |
| `NUP` | your version is not supported | |
| `REQ` | here is your partner | string host, int port, u64 ticket |
| `ACC` | sent along with `REQ` | int |
| `TKT` | show the ticket to the partner | int ticket, int 0, double 0, double 0, int 0, string "" |
| `THX` | connected to the partner (to the server) | |
| `LFT` / `RGT` | you are the left / right side | |
| `ECHO` | latency test | u64 time in ms, int side (1 = left), int, int (the last may be missing) |
| `RDY` | ready to play | |

1. Connect to the server, send `PLZ` or `CPM`, wait. `LFT` or `RGT` sets the side, `REQ` gives the partner's address.
2. Connect to the partner, send `TKT` (only if the ticket isn't 0), send `THX` to the server.
3. Each phone sends `ECHO` with its own side. A phone that gets the other side's `ECHO` sends it back. When its own comes back it is
   ready and sends `RDY`. The game starts when it is ready and has the partner's `RDY`.

Retries, three each: server every 4 s, search every 1 s, partner every 5 s. The first of each is immediate.

## The message queue

`CLegacyNetworkQueueImpl` (0x7cb654). Exact source: `LegacyNetworkQueueImpl.cpp`.

* Sends what is queued on every update while connected. A message that fails to send stays first in the queue.
* **Ping:** sends an `ECHO` (side 0) every ping interval. When one comes back it keeps the latency (the last ten, in seconds) and sends
  `ECHR` with u64 milliseconds.
* **Receive timeout:** any message resets the timer. It grows by at most 0.05 s per update, so a phone that was suspended doesn't time
  out at once. At the limit the phone closes the connection itself.
* **Network change:** can also disconnect when the phone moves between WiFi and mobile data, if that option is on.
* Ping interval, timeout and the option come from the caller's settings (0x750a44); their values are not read yet.

## Framing

* A message is `LegacyNet::CGameEventNetworkMessage` whose payload is the struct's bytes as written by its
  slot-4 function into a `std::stringstream` (raw little-endian `int32`, `float`, `double`, `int16`, `bool`).
* The first `int32` is the **event type** (also stored at struct +0x08). The receiver peeks it, rewinds, and
  lets the matching struct read itself, then posts `CGameNetworkEvent<type>` to the event manager.
* Vectors are written as an `int32` count followed by the elements.

## Event types

Types 0 to 42. The ones with no struct (`SNetworkEventData` only) carry nothing but the type.

**Handled vs dead.** Receivers are `CObserver<CGameNetworkEvent<N>>` overrides, now named by the analyzer
(`<Class>::OnGameNetworkEvent<N>`). Types **0, 2–7, 10–12, 22–26, 36 and 37 have no observer anywhere in
the binary**: they are sent by nothing or ignored on arrival in this build (lobby selection/map/mode,
bloon-wave sending and the boosts are leftovers). Handled: 1 (lobby screens), 8, 9, 13–21, 27–35 and 42
(`CGameScreen`), 14 also `CGameHudScreen_Phone`, 38, 39 and 41 (`CCoopAllyInfoSlider`), 40
(`CDecisionObject`).

| Type | Struct | Payload after the type (offset: size) | Meaning (where known) |
|---|---|---|---|
| 1 | `SSendingPlayerInfo` | see "Player info" below | the sender's profile, exchanged when joining |
| 2 | — | — | |
| 3 | `SOpponentSelectedTower` | +0x0C:4 tower id, +0x10:8 | partner selected a tower (UI highlight) |
| 4 | `SOpponentDeselectedTower` | +0x0C:4 tower id | |
| 5 | — | — | |
| 6 | `SChangeGameMode` | +0x0C:4 mode | lobby: game mode |
| 7 | `SChangeMap` | (type only in the fixed part) | lobby: map |
| 8 | — | — | sets game screen +0x538 = 1, +0x53C = 0 (no reader found) |
| 9 | `SOpponentSyncRetrieved` | +0x0C:4 lives | **shared lives**: the sender's new lives total; the receiver overwrites its own (game +0x90) and loses the game if it is below 1 |
| 10–12 | — | — | |
| 13 | `SRequestStartRound` | +0x0C:4 current round | client asks the host to start the next round |
| 14 | `SHostStartingARound` | +0x0C:4 round-generator seed, +0x10:4 tower seed, +0x18:8 game time (double) | host starts the round; both sides seed |
| 15 | `SRequestFastForward` | +0x0C:1 wants fast | client asks to toggle fast-forward |
| 16 | `SFastForward` | +0x0C:1 fast on, +0x0D:1 | host sets speed |
| 17 | `SOpponentRoundComplete` | +0x0C:4 round | partner's highest finished round; the HUD shows a waiting indicator while it is behind yours |
| 18 | `SOpponentBuiltATower` | +0x0C:4 tower id, +0x10:8 tower type, +0x18:4, +0x1C:4, +0x20:4 (position/owner data), +0x28:8 time, then `int32` count + `int32` list | a player placed a tower |
| 19 | `SOpponentConfirmBuiltATower` | +0x0C:4 tower id, +0x10:8 activation game time (double), +0x18:1 placement valid | host confirms; tower goes live at that time on both phones |
| 20 | `SOpponentSoldATower` | +0x0C:4 tower id | |
| 21 | `SOpponentUpgradedATower` | +0x0C:4 tower id, +0x10:2 path-1 level, +0x12:2 path-2 level, +0x14:4 new tower seed | |
| 22 | `SOpponentSentBloonWave` | +0x0C:4, +0x10:4, +0x14:1, +0x15:1 | not traced |
| 23 | `SOpponentRemovedBloonWave` | +0x0C:4 | |
| 24–26 | — | — | |
| 27 | `SOpponentTowerTargetModeChanged` | +0x0C:4 tower id, +0x10:4 target mode | |
| 28 | `SOpponentFlightPathChanged` | +0x0C:4 tower id, +0x10:4 path | aircraft flight path |
| 29 | `SOpponentUsedAbility` | +0x0C:4, +0x10:4, +0x14:1 | |
| 30 | `SOpponentTargetPositionChanged` | +0x0C:4 tower id, +0x10:4 x, +0x14:4 y | |
| 31 | `SOpponentMovementPositionChanged` | +0x0C:4, +0x10:4, +0x14:4 | |
| 32 | `SOpponentPatrolPositionChanged` | +0x0C..+0x1C: five `int32`/`float` | |
| 33 | `SOpponentRedeploy` | +0x0C..+0x18: four fields | |
| 34 | `SOpponentOverclock` | +0x0C, +0x10, +0x14 | |
| 35 | `SOpponentCollectedCollectable` | +0x0C, +0x10, +0x14, +0x18:1 | e.g. banana pickup |
| 36 | `SOpponentActivatedTowerBoost` | — | |
| 37 | `SOpponentActivatedBloonBoost` | — | |
| 38 | `SAllyGaveMoney` | +0x10:8 amount (double) | sender pays it (`Economy::SpendCash`); the UI offers a fixed $5000 step or a typed amount |
| 39 | `SAllySentMoneyUpdate` | +0x10:8 (double) | |
| 40 | `SAllyFreeplayDecision` | +0x0C:4 choice | continue into freeplay or not |
| 41 | — | — | |
| 42 | `SGameNetTick` | +0x10:8 game time/tick, then two lists of `(int32 id, float dx, float dy)`: tower target points (relative to the tower), aircraft positions | sent only when something changed |

"Tower id" is `tower+0x100`, assigned by the tower manager; both phones assign ids in the same order, so
the same id names the same tower on both sides.

## Player info (type 1)

Fields are written and read in this order. The source of each field is from the sender 0x626a4c
("user" = the signed-in user object at screen +0x410, "profile" = `CGameProfile`).

| Order | Offset | Kind | Filled from |
|---|---|---|---|
| 1 | +0x10 | string | text returned by 0x5c4e30 (meaning not traced) |
| 2 | +0x28 | string | user +0x88 |
| 3 | +0x40 | int32 | user +8 |
| 4, 5 | +0x44, +0x45 | bool | user +0xa2, +0xa3 |
| 6 | +0x48 | 8 bytes | user +0x20 if user +0x18 is set, else -1 |
| 7, 8 | +0x50, +0x54 | int32 | not set by this sender. +0x54 = what a quick match may be, see [coop-setup.md](coop-setup.md) |
| 9 | +0x58 | 8 bytes | bit mask: bit n (n from 1) set when 0x48a834(profile, 1 << n) is true, a flag in the map at profile +0x140 |
| 10 | +0x60 | bool | always 1 |
| 11 | +0x68 | string list | `CGameProfile::GetSpecialtyList` |
| 12 | +0x80 | int32 list | `GetSpecialtyLevel` of each, same order |
| 13 | +0x98 | string list | `GetPremiumUpgrades` |
| 14 | +0xb0 | string list | lab names, profile +0x300 |
| 15 | +0xc8 | int32 list | `GetLabValue` of each, truncated to unsigned |
| 16 | +0xe0 | 8 bytes | profile +0x298 |
| 17 | +0xe8 | string | user +0x108 |
| 18 | +0x100 | int32 | user +0x120 |
| 19 | +0x108 | string | user +0x168 |
| 20 | +0x120 | int32 | user +0x180 |

How the receiver uses the lists is not traced yet.

## Sockets (`CNetMgrImpl`, 0x7bf064-0x7cab40)

Plain TCP through Boost.Asio. `CLegacyNetConnectionManager` (0x7bdbb4-0x7be510) is a thin front for it and `Update` 0x7c0f80 drives
all of it once per frame:

* Each listening port accepts at most 32 connections per update (0x7c1430). No-delay and keep-alive are on for every connection.
* A connection that is disconnected or failed tells its delegate, then is closed and deleted. A connected one reads once (up to 0x1000
  bytes, 0x7c1e88), then sends what waits (0x7c27a4).
* Reading: end of file, reset, not connected and any error but would-block disconnect. Data goes to a buffer of 0xa000 bytes. A read
  that would fill it drops the whole buffer.
* Old protocol: a packet is `KIWI`, the data, `FN` (0x7b697c packs it). Data that holds `FN` isn't escaped, so it cuts the packet
  short. Garbage without either mark is dropped; with only an end mark it is dropped up to the mark; with an end mark before
  the start mark it is dropped up to the start mark. The other protocol (1) is `NKMulti::V1` (0x808c48, 0x807d58).
* Sending: a list of packed messages per connection, tried again after 0.01 s. The wait doubles each time. More than 9 tries in
  a row without an empty list disconnects ("client will not ack"). Sending all of it resets both.

Connecting runs on its own thread (0x7c2ef0): look up the host, collect all addresses, take number `attempt % count`, open
the socket without blocking, connect (0x7c4ce8). `network.use_custom_connect` (default true) in the SKU settings makes the
game wait for the socket itself, for `network.custom_connect_timeout` seconds (default 5). An interrupt is checked before and after.

## Framing and JSON

* A message is the tag string `GE`, then the payload string; each string is a 4-byte length and its bytes.
* Some events can also be read from JSON (`ReadFromJSON`): keys `TowerID`, `TowerType`, `Position.x`, `Position.y`, `RandSeed`,
  `BuildTime`, `Levels[0]`, `Levels[1]`, `BloonSetType`, `WaveID`, `IsCamo`, `IsRegen`.
* The exact source is `tools/match/src/net/`.

## Packets of the newer network code

All three read from one ring buffer of 65,535 bytes per connection (`CRingBuffer`: last, first and next index, 0x10000 bytes, a
recursive mutex). A packet that isn't complete yet puts the read position back and waits. Sources: `net/KIWI.cpp`, `net/NKMulti.cpp`.

* `KIWI` (0x7b6350, 0x7b697c): `KIWI`, the data, `FN`. As in the old code the data isn't escaped.
* `NKMulti::V1` (0x808320, 0x808c48): `NKMlt`, version byte 1, u16 length, the data, `Fn`. A wrong version, a length of 0 or above
  0x8000, or a missing `Fn` drops everything in the buffer.
* `NKMulti::V2` (0x8090e4): `NKMlt`, a flags byte, then by its low two bits:

| Kind | Bits | After the flags byte | Packed by |
|---|---|---|---|
| Handshake | 0 | version byte 2, u16 length, session (at most 0x200 bytes), then sequence and acknowledged unless bit 0x10 is set (coming back after a lost connection) | 0x809980 |
| Hang up | 1 | u32 sequence, u32 acknowledged | 0x809c2c |
| Message | 2 | sequence and acknowledged unless bit 0x10 is set (unreliable), u16 length (1 to 0x8000), the data | 0x809e64, 0x809fbc |
| Acknowledge | 3 | u32 acknowledged | 0x809d4c |

Numbers are little endian. There is no end mark and no checksum in V2.

## Connections of the newer network code (`CConnection` 0x76bb30-0x76d280, `CDeliveryQueue` 0x77a5e4-0x77bd10)

Only V2 has a handshake. A KIWI or V1 connection sends as soon as something waits.

| State | Name in the binary | Left when |
|---|---|---|
| 0 | Created | V2: at once, a server goes to 1, a client to 2 and sends its handshake |
| 1 | WaitClientHandshake | handshake came: normal one to 3 and answer, one with bit 0x10 to 4 |
| 2 | WaitServerHandshake | handshake came: 5. The handshake is sent again after 1 s |
| 3 | WaitHandshakeAck | a message or an acknowledge came: 5. The handshake is sent again after 1 s |
| 4 | WaitAdopt | the manager gives it the delivery queue of the lost connection (`Adopt` 0x76cf18): 3 and answer |
| 5 | Active | |
| 6 | WaitHangupAck | an acknowledge with the number of the hang-up came: 8. The hang-up is sent again after 1 s |
| 7 | WaitSendHangupAck | |
| 8 | HungUp | |
| 9 | HungUpSaturated | set when the send ring (1024 packets) is full |

* States 6 to 9 count as hung up. A client whose connection broke goes back to 2 with bit 0x10 set (`SendReconnectHandshake` 0x76c018),
  only after a first handshake worked.
* Numbers count bytes: a message's number is the number before it plus its length. The first one is `rand()`.
* A sent message stays in the queue (1024 entries) until a number at or above its own is acknowledged. If nothing is acknowledged for
  0.5 s (0x77b9bc), all of them are sent again.
* A message whose number is not above the last one received is dropped and only acknowledged again. One that comes too early waits in a
  second queue of 1024 until the ones before it are there (0x77b1f8).
* Every message carries the last number received. An acknowledge of its own goes out only if nothing else waits (0x76c4a8).
* A connection without numbers (unreliable) sends each message once and takes them in any order.
* Received messages wait in a queue per connection until the game thread takes them (`CMessageQueue` 0x7db678-0x7dd494).
* Close reasons that the manager counts (`CConnectionStats` 0x77bf70): 0 closed, 1 connecting failed, 2 accepted on a port nobody listens
  to any more, 3 no delegate, 4 read error, 7 no answer.

## Connection manager (`CConnectionManager` 0x764ff0-0x769c90)

A thread of its own ("Network Transport", thread id 5) does everything. Three timers run on it:

| Timer | Every | What |
|---|---|---|
| Garbage (0x767778) | 1 s | closes lost transports and listeners, deletes closed connections, counts the close reasons |
| Delegates (0x767a80) | 12.5 ms | sends what waits (0x767d68), then hands received messages to the game (0x766ec8) |
| Async (0x767b08) | 12.5 ms | opens the pending connections and listeners, runs timed tasks |

* A connection sends only while no write is under way. If the number of sends without an answer passes a limit from the settings
  (0x81c668), it is closed with reason 7.
* A client that lost its V2 connection and comes back gets a new connection on the host. The host moves the queues of the old one over
  (0x769068, state 4) and closes the old one. Without an old one it is closed with reason 3.
* The host accepts V2 with numbers on a port that it doesn't know, then closes it at once with reason 2.
* When tracking a connection to read, only the last entry of the list is compared (0x765d38), so entries can occur twice. Harmless.

## Transport (`Transport::Context` 0x862ef0)

One context for TCP and one for UDP, both through Boost.Asio and on one `io_service`. V2 packets go through UDP.
Both sides share the `io_service` and the handle counters (connections, listeners, timers: each counts up from 1). Data behind a handle
starts with 0xbaadf00d and a reference count, and every callback checks the number first.

TCP (0x86387c-0x867770): sets no-delay and keep-alive on every connection, reads up to 1,024 bytes at a time into the 65,535-byte
receive buffer. A read of 0 bytes ("Disconnected"), an error or a full buffer ("Receive buffer overflowed") ends the connection. An
accept that fails closes the listener, unless the process or the system is out of file handles (errors 23, 24).

UDP (0x86eff4-0x873424): an outgoing connection has its own socket and drops packets from any other address. Incoming ones share the
listener's socket and are told apart by address and port: the first packet from a new address makes a connection, calls the accept
callback and is then delivered. There is no handshake at this layer. Bytes that don't fit in the receive buffer are lost silently.
- A check runs every 30 s (0x870f64) and lowers a counter on each connection, any packet sets it back to 2. At 0 the read callback gets
  "UDP connection timed out". So a silent connection dies after 30 to 60 s.

## The game's queue on the newer connections (`CTransitionalNetworkQueueImpl` 0x860344-0x86153c)
`CLegacyNetworkQueue` is a front for this one or for the old `CLegacyNetworkQueueImpl`. Both send the same game messages, this one
through `CConnectionManager`.
- `Update` sends the waiting messages while connected, then a ping ("ECHO") once the ping timer is below 0. The answer time of the last
  ping goes out with the next one, and the last ten are kept.
- After a reconnect the first ping waits 6 s and answers don't count as latency until it is out.
- Nothing received for the receive timeout: disconnect. Each frame counts for at most 0.05 s, so a phone that slept doesn't time out.
- A change between WiFi and cellular, or to unknown, disconnects if the queue was made with `watchReachability`.
- A dropped connection keeps both queues. Only `Disconnect(0, reason)` clears them and gives up the session.
- Close reasons as text (0x861678): 1 Could Not Establish, 2 Could Not Accept, 3 Local, 4 Read Error, 5 Write Error, 6 Receive Timeout,
  7 Saturated, 8 Session Expired, 9 Other.

## Open

* Type 41 (type only; the ally slider drops a pending entry) and the remaining field meanings.
* `SSendingPlayerInfo` +0x50 (0 in the senders read so far) and the names of the user fields behind +0x40..+0x48.
* Which of the two managers runs is a flag (0xbe87a1). Who sets it is not known.
* What happens on the receiving side for a build the host rejects (+0x18 false).

## Connection settings
The server can send the co-op connection's settings (0x81b768 to 0x81c66c). Defaults: factor 0.75, 15 s, 30 tries, 10 flushes, 24 s, 20 s, latency
steps at 200, 500 and 1000 ms. What each one is for is a guess from its name in the file.
