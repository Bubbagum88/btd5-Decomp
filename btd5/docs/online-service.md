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
