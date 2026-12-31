# The game's online service

How the app talks to the publisher's server: save games in the cloud, purchase checks, account links, push
registration, server time. Source: `tools/match/src/online/`. The keys and the server name are not written down here.

## A request
`NKModule::Request` (0x8012f8 for a full address, 0x80160c for a path) posts JSON text:

| Field | Meaning |
|---|---|
| `auth` | who asks: session, user, device, `appID`, `skuID` (`NKRequestAuth`, 0x7f7178) |
| `data` | the request itself, JSON written as a text |
| `sig` | signature of `data` with `nonce` and the app's secret |
| `nonce` | a number that changes |

- With the request go a callback, a user pointer, a timeout (-1 = default) and an attempt counter. They are kept in a
  `RequestContext` (0x7ff438 and up) until the answer comes.
- Paths: `/user/link/googleplay/ids`, `/payment/verify/android`, and others from `NKEndpoints` (0x7e1c70 to 0x7e1df4).

## An answer
`NKModule::ProcessResponse` (0x7ff6ac) reads `NKMessageResponse` (0x7fd1f4): `error` (type and details), `data`, `sig`.

| Case | Error type | Text |
|---|---|---|
| no answer from the server | 2 | `HTTP Error: ..` |
| HTTP status is not 200 | 3 | the server's reason, else `Request Error: Http Code N` |
| signature does not fit `data` | 8 | the server's reason, else `Invalid Payload` |

- If the reason is `ERR_API_IS_NOT_AVAILABLE` the same request is sent again, up to 10 times.
- Every error sends the statistics event `NKNetworkingError` with `type`, `info` and `url`.
- Otherwise the callback gets the error (or null) and the answer; the module of the call then parses `data`.

## Messages
`NKMessages.cpp` (0x7f7178 to 0x7fe8c4) has one struct for each request and answer, each with `Write` or `TryParse`:
server time, saving and loading storage, uploads, Google Play link, purchase check, errors, file lists, push.
`TryParse` returns false on a missing key and reports it with file and line; it never stops the game.

## Cross promotion
`NKCrossPromo` (0x7ddd20 to 0x7e0fe0) advertises the publisher's other games:
1. A file with `promotions` lists the games by app number: `[{startTime, appid}, ..]`. It is read from the end; at most three games whose
   start time has passed are taken, never the running game.
2. For each game, one after the other, `/appdocs/<app>/appdocs/cross_promotion` gives `links` (by platform, else `default`) and `assets`
   (`url`, `tags`, `name`). A picture is wanted if its tags name this platform and `appid-<running game>`.
3. `{{RES}}` in a picture's address is the texture size in capitals. If a download fails, the next smaller size is tried.
The first game with pictures ends the search.

## Files on the server
`NKFileClient` (0x7e22a0) hands everything to `NKFileClientImpl` (0x7e2ae0 to 0x7ea09c). A download or an upload is a small **behaviour tree**
(`BehaviourTree.cpp`, 0x7ea09c: sequences and choices of steps, each running, done or failed). One tree per file at a time: a second request
for the same file is refused, except that an upload during an upload waits in a queue.

- Download step `BA_DownloadFile` (0x7ebb48), header check `BA_DownloadFileHeader` (0x7eb210), request `BA_FileWebRequest` (0x7edd04), upload `BA_UploadFile` (0x7f2c78).
- A **conflict** (the server has a newer file) keeps both copies, ending in `.theirs` and `.mine`, and asks the game which one to use.
- `cache.files` holds an etag and a checksum for each file, as JSON `{path: {"Etag", "Data"}}`. It is read at start (0x7e5914); an entry counts only
  if the file is there and has that checksum. If the JSON cannot be read, the whole cache is dropped.
- With the option for it, a file is stored encrypted with the `DGDATA` header and checksum, like the game's own JSON files.

## Checksums and packing
- Every request carries a nonce `count:start time:boot time` (0x81999c) and a signature: MD5 of session + secret + data + nonce (0x819c54).
  Answers are checked with HMAC-SHA1 of the text, key = the secret, blocks of 64 bytes (0x819dc4, 0x81aaa8).
- File checksum (0x81a874): MD5("LOC_GENERIC_YES" + MD5(data) + "LOC_GENERIC_NO"), all as hexadecimal text.
- Files are packed with zlib and base 64. The packing buffer starts at 8 KB; when the result does not fit, the second try (0x81a038) uses the
  size that zlib reports, which is the same 8 KB, so data that packs to more than 8 KB is refused.

## Server settings (SKU settings)
- The build map `/appdocs/<app>/appdocs/skuBranch` picks the branch of settings for a game version (0x80f354).
- The settings file's name is the MD5 of a text made of the app, SKU and branch, plus `.json`. Up to three tries, then the copy on the device.

## Sign-in page (LiNK)
The page is a web view (`CLinkLogin`, 0x814e8c to 0x8167dc). Its links tell the game what happened:

| Link | Effect |
|---|---|
| `/loaded` | the page gets the app and SKU number, language, sign-in ways and session, then is shown |
| `/restored` | nothing |
| `/close` | closed |
| `/login?`, `/onlylogin?` | `provider=` starts a sign-in with that service, or `data=` and `new=` hold the account |
| `/linking?provider=` | links the account to that service |
| `/linked?data=` | the account changed |
| `/user/update?data=` | the account changed, and the page closes |
| `/logout` | signed out, and the page closes (the failure event is sent too) |

Services: cache, email, gamecenter, facebook, googleplay, steam, apple (0x811eb0). No class in this build makes the page: the pointer 0xbfcec0 is never set
by the matched code.

## Saves in the cloud (Android)
`CLinkCloud` (0x7cf814 to 0x7d16e0) keeps one file per player under the name `gp_` + the player's Google account id.
- Upload (0x7cfd14): zlib, then base 64, then the storage message. Refused while another upload runs or while the player is unknown.
- Download (0x7cfb60, answer 0x7d01b8): the reverse; the result is also written to the local copy of the cloud file.
- After a Google sign-in (0x7d04b8) the server gets the Google id and token, so the LiNK account knows them.

`CPlayServicesInterface` (0x822ce8) is the Google account. Only sign-in, player name, achievements and the achievement page do something on
Android; scores, medals, challenges and invitations are empty. The friend list has a receiver (0x823688) that Java is never told about.

## Notifications
`CNotificationManager` (0x81cc30 to 0x81d8e4) sends the phone's push token to the server and hands received notifications to the game.

## Where a player came from
- The device number (0x8a1f80) is Google's app set id, read by the Java class `com/ninjakiwi/NKAttribution` on a thread of its own (0x8a2670). The answer
  is the event `CNKUniqueDeviceIdEvent` (id, valid or not). The thread waits in a busy loop until Java has the number.
- `attribution` event (0x8a137c): advertisement id = MD5 of `AD` + app number + device number, attribution id = MD5 of `ATTR` + device number.
- `crosspromotion` event (0x8a1788): attribution id, action (`viewed`, `clicked`), type, source and target app. Neither is sent without a device number.

## Friends' scores (`CSocialLeaderboard`)

`ctor` 0x3a9a20. Scores are kept by map id, one entry per player (`player id`, `score`, `score / 1000`). A new score
for a known player replaces the old one only if it is higher (0x3aa038).

- The request tag picks the answer (0x3aa87c): `getscore` is one object `{score, fbid, map}` (0x3a9c58); a tag that
  contains `getMapsScores` is `{results: {map: {player id: score}}}` (0x3aa208); `postscore` is not read.
- An empty player id is reported as an error but still stored. Text that is not JSON is reported and ignored.
- A failed request is reported and only lowers the count of requests that wait (0x3aabb0).
