# Tile attacks (Monkey City Android 1.13)

Which tiles a city can attack, and when it can win without playing. Rust: `monkey-city/sim/src/attack.rs`
in BTD5-bot. Related: [city-economy.md](city-economy.md) (attacks cost no cash), [rewards.md](rewards.md),
[city-generation.md](city-generation.md). Addresses are image offsets. Read from the code, not checked in
the running game.

## The rule

A tile can be attacked when all of these hold:

* it is on the map and its terrain isn't 12 (edge);
* the city doesn't own it;
* one of its 8 neighbours, diagonals included, is owned and isn't an edge tile (0x8f3638; the offset
  table is at 0x15f0840).

Two kinds of tile skip the neighbour rule: the Bloon Beacon tile (0x706790) and Monkey vs Monkey tiles
(0x7456f8, a map keyed by `y * width + x`).

The tile tap (0xa5d8dc) and hover (0xa5d134) handlers of `CCityScreen` both use this test. On a tile that
passes, the first tap shows a pin and the second sends `CCityAttackPopupEvent`, which opens
`CAttackTileInfoPanel`. On any other tile the second tap only shows a notice.

The panel (`ButtonPressed` 0x9207ac) has no level, power or cash check. If the city has no usable tower
for the tile (0x921ff8) it warns, and the player can attack anyway.

## Tile state

| `CTile` | Meaning | Written by |
|---|---|---|
| +0x180 | owned | new city 0xacd858; `OnBattleEnd` 0xa6ad00 after a win |
| +0x182 | visible; a tap on a tile without it does nothing | 0x8f3974 on load, 0x8f3c3c after a capture |

* Each capture also adds `y * width + x` to the world's owned list (0x714f30; read by 0x715124).
* A new city owns the 3×3 village: x from `(w >> 1) - 1`, y from `(h >> 1) - 1`, so 29..31 and 25..27 on
  the 60×52 map.
* Every tile within 5 of an owned tile (an 11×11 square) is visible, so visibility never limits what can
  be attacked by the neighbour rule.

## Skipping the battle

The panel offers an instant win (its state 2) when 0x921e54 passes:

* city level is 10 or more;
* the capture tier is 0. The code reads it as `CaptureTierOne` 0x6819c4 < 2, which is the tier of
  [rewards.md](rewards.md) plus 1. That means tile difficulty 0 or 1, or `D * track / level <= 0.55`
  with `level - D * track >= 10`;
* the tile has no special mission (+0x178);
* it isn't a Monkey vs Monkey tile, a Bloon attack on the city, or the Bloon Beacon tile (manager +0x154).

The panel's difficulty (0x922c90) and capture tier (0x91cd70) come from the tile. A Monkey vs Monkey tile uses
the city level instead, plus `(int)min(level * 0.2, 2)` while the tile is marked (0x6822dc, cap set at 0x1e82b4; mark = +8 of the match
tile, meaning not traced). Its tier is `CaptureTierOne(level, D, D, 1)`. The Beacon tile asks its own manager (0x74ef04).

Accepting sends `CStartAttackEvent` with +9 = 1. 0xa69908 then fills `SAttackResults` (screen +0x828) with
+0 = 1 (skipped) and +1 = 1 (won), and opens the results panel without loading a map.

**A skipped battle pays no XP.** The rest of the reward is the same as for a played win: the tile is captured
and pays its cash, Bloonstones, Bloontonium and item. `OnBattleEnd` (0xa6a738) handles both cases. It copies the
reward built by 0xa5b3d0, and when `SAttackResults` +0 is set it writes 0 to the XP field (+0x10 of the reward,
0xa6a7d4..0xa6a868) before `ApplyReward` 0xa6c158. The same byte picks the text `Skipped` instead of `Succeeded`
for its log event. A played battle (0xa625d4) leaves the byte at 0.

## Tiles that attack the city

`CCityManager::GetTileForIncomingAttack` 0x71c3e0 picks a tile for a Bloon attack from the unowned tiles
around the city (0x71bb4c). If there are none it uses the map's border tiles (0x71c19c). It drops tiles
with a special mission, a non-zero value in bits 1..2 of the tile word, or volcano terrain, the Beacon tile,
Monkey vs Monkey tiles, and the tile of the last battle. The rest is a `rand()` pick, or the lowest
difficulty sum D (0x71ca84) when its argument is true. Not ported.
