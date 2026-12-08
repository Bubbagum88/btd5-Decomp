# Maps — formats, cell codes, path graphs, Over-Throne

Build: Android 4.8. Decoder: `python3 -I tools/maps.py <Assets/JSON> <out> [--png]` writes
`maps.json` (every map) and optional renders. It works on derived game data, so keep the output local
(`data/` is gitignored).

## Files per map (`Assets/JSON/LevelDefinitions/<map>/`)

| file | format | read by |
|---|---|---|
| `<map>.mask` | `uint32 width, uint32 height` (480 × 320), then RLE pairs `(count, value)` filling `w*h/2` bytes. Each byte holds **two 4-bit cells: even x = low nibble**, odd x = high nibble | `CMapMaskHelper::Load` 0x556418 → `CMapMask` at `CMap+0x40` (+0 buffer, +8 size, +0xc width, +0x10 height, +0x14/+0x18 offset, +0x20 dynamic modifiers) |
| `<map>.path` | JSON graph `{Nodes: [{Points, Flags, SpeedMult?}], Links: [{Start, End, Flags}]}` | `CPathManager`, `CPath` (sampler 0x557cb8) |
| `<map>.map` | JSON `{Modifiers, Music, entryMarkers, reverseEntryMarkers}` | `CMap::LoadModifiers` 0x4575b8 |
| `<map>.props` + sprites | scenery only (sprite actors) | `CPropManager` |
| `GameModeDefinitions/Maps/<map>.mode` | per-map rules (reward; special mechanics) | `CGameRuleFactory::Create` |
| `tracklist.json`, `coop_tracklist.json` | `[difficulty 0–4, name, loc key, ?, ?, ?, ?]` in menu order | track select screens |

Mask and path coordinates share one space (480 × 320 logical units). There's no offset between them;
path points may lie just off screen at entrances.

### DGDATA wrapper (Battle Knot and Brick Wall paths)

Any JSON file can be shipped wrapped; the loader (image 0x7b3110) unwraps it when present:

| Bytes | Content |
|---|---|
| 0–5 | `DGDATA` |
| 6–13 | checksum of the plain text, 8 hex digits |
| 14– | `CStephenEncryption` ciphertext: `cipher[i] = plain[i] + 0x15 + (i mod 6)` (mod 256) |

The checksum (image 0x878bc0) uses the CRC-32 polynomial 0xEDB88320, starting at 0 with no final XOR, but
seven of the eight shifts per byte are signed (arithmetic) shifts, so the result is **not** standard CRC-32
and `zlib.crc32` will not match. A mismatch makes the load fail. `tools/maps.py` (`read_dgdata`, `ng_crc`)
reproduces both and checks every file.

In the shipped data only `battle_knot.path` and `brick_wall.path` use it (plain JSON inside, same schema as
the other maps). Two `SKUCache/*.json` store files also start with `DGDATA` but use a different cipher
(their checksums do not match after this decryption); they are store data, not maps, and are not decoded here.

### Mask cells (bit flags)

| bit | meaning | evidence |
|---|---|---|
| 1 | blocked: no towers | obstacles, track |
| 2 | path: road items (spikes, pineapples) need it | `CMap` placement 0x456480 tests bit 2 for `CanBePlacedOnPath` towers |
| 4 | water: land towers fail on any water cell; water towers need every cell to be water | same function, flag 4 with "any" (0x55571c) vs "all" (0x555294) tests |
| 8 | set on every non-plain cell | |

Codes that occur: `0` land, `9` obstacle, `a` open path (under tunnels), `b` track, `c` water,
`d` water obstacle, `e`/`f` water path/track. The tests check every cell under the tower's circle.
The circle test also consults dynamic mask modifiers (`CCircleMapMaskModifier`, `CAreaMapMaskModifier`).

### Path graph

* Node `Flags`: 1 entrance, 2 exit, 4 underground, 8 hidden, 16 node has `SpeedMult`. `CPath::Advance`
  (0x557cb8) turns them into the bloon's path-state bits:

  | JSON flag | State bit | Effect |
  |---|---|---|
  | 4 underground | 0x08 and 0x10 | drawn on layer 8 (under the track) and untargetable |
  | 8 hidden | 0x10 | untargetable, drawn normally (Fast Track's two covered stretches, a Forgotten Garden segment) |
  | 16 speed | 0x20 + `SpeedMult` | bloon speed × `SpeedMult` there (Fast Track's 2× straights) |

  `CBloon::IsHidden` (0x4496e8) is `state & (0x08 | 0x10)`, but it always returns false for Golden and
  anything above it (type ≥ 0x1000): Golden, MOAB-class and bosses can be targeted anywhere. Targeting
  filters, ray tasks and homing movement all check it.

  Details (BTD5-bot `path_state_at`, `Bloon::is_hidden`, `Bloon::is_underground`):
  * **Which node.** `CPath::Advance` locates the pair `A → B` with 0x558044: `B` is the first point at
    or past the distance, `A` the point before it (the previous node's last point across a link gap).
    The flags come from **B's node**, so the gap before a flagged node already counts as that node.
    At a single point (`A == B`: distance 0, or past the end) it is that point's node. Flag 4 sets
    0x08, flag 4 or 8 sets 0x10, flag 16 sets 0x20 and the speed multiplier. Advance also sets 0x01
    (route end, no onward link) and 0x04 (A and B in different nodes); those only steer the sprite.
  * **Where it lives.** `MoveAlongPath` (0x449408) copies the result into the bloon: +0x334 (state),
    +0x344 (speed multiplier), and the state again into **+0x360**, which is what the checks read.
    Then it sets sprite visibility (+0x18) and the draw layer (+0x28c), which do not affect play.
  * **Underground** (0x4496c8): `type < 0x2000` (not MOAB-class) and `+0x360 & 0x08`.
    **Hidden** (`IsHidden`): `type <= 0xfff` and `+0x360 & 0x18`. So Golden (0x1000) in a tunnel is
    underground but not hidden.
  * **Who checks.** `CBloonTargetingFilter::GetProperty` (0x4390bc): property 0x40 = underground,
    0x80 = hidden (0/1). A weapon without `CanTargetUnderground` gets the two exclude rules, so its
    tower never picks such a bloon. Heli Pursuit (in `CAircraft::Move` 0x4b3268) builds the same two
    exclude rules (plus camo) for `FindFirstAnywhere`. `TestProjectileHit` (0x403268) skips hidden
    bloons for **every** projectile, whatever the weapon's `CanTargetUnderground`. `IsHidden` is also
    checked by `CGoToTargetMovement` OnHit (0x58f4fc), `CTargetMovement::AcquireTarget` (0x594b88,
    each mode), the Bee Swarm target pick (0x58d724) and `CRayIntersectionTask` vf51. Nothing else
    reads 0x4496c8.
* Link `Flags`: 1 normal join, 4 jump (crypt-to-crypt on Crypt Keeper, the Dark Dungeon gap).
* `Modifiers` choose spawn nodes. `pattern` (56 maps) is a list per round, cycled with
  `round % len`; within a round, successive bloons rotate through that entry's nodes
  (`CPatternedPathModifier`, 0x55c20c). `random` (1 map) picks at random.

### Route layout and sampling

* **Load** (`CSparseGraphHelper::Load` 0x589be8): node points are read as doubles, converted to
  float and multiplied by a load scale (`[x0+0x2c]`, 1 for gameplay paths).
  `AddNode` (0x587824) stores each point's cumulative length; `AddLink` (0x587a90) stores the gap from
  the start node's last point to the end node's first point. Both use `sqrtf(dx·dx + dy·dy)`, compiled
  as `fmadd(dx, dx, dy·dy)` (0x5879e4, 0x587b94).
* **Spawn nodes** (0x559cf8, from `CPathManager::Load` 0x55a188): every node with the entrance flag
  (bit 1), in node order, goes into the list at `+0x98`. In reverse mode, the exit-flagged (bit 2) nodes
  of a second graph that is loaded reversed (`+0x68`, list `+0xb0`) are used instead. A spawn index (map `Modifiers`, `SetSpawnNode`)
  indexes this list. `SetSpawnNode` (0x55a72c) with an index `< 0` or `>= len` only logs
  "Node index %d is not a registered spawn node" and keeps the current node. Six Feet's pattern
  `[0, 1]` has one entrance, so the 1 is ignored and every bloon uses node 0.
* **Route** (`CPathManager::GetPath` 0x5598a0, cached per spawn node in the `std::map` at +0xd0 →
  `CDepthFirstPathFinder::FindRoute` 0x58a950 with target −1 → recursion 0x58ac74). The finder marks the node
  visited; with target −1, a node **ends the route when it has no links, or when its first link
  leads back to itself**. Node flags (exit) are never read. Otherwise the node's links are tried in
  order; a link is followed only when its `Flags` bit 1 is set (`SGraphLink` = {Start, End, Flags,
  -, DrawLayer}, `JSONToLink` 0x58a3b0; GetLink 0x5875ac returns it, +8 tested) and its end is not
  visited; the first success records `next[node]`. The route is `start, next[start], …`. On
  failure `GetPath` deletes the path and returns null. Every shipped link has bit 1 (flags 1 or 5),
  no node branches, and exit nodes have no links, so this equals "follow the links to the exit"
  except on No Escape.
* **Layout** (`CPath` build, 0x5583c4): `dist[k][i] = offset + node_k.cum[i]`; after each node
  `offset += node_k.total`, then `+= link.length`, or `+= -0.0` for a jump link (flag 4).
* **Sampling** (`CPath::SampleAtDistance` 0x5578e0): the first point whose distance is ≥ d, and the
  point before it (the previous node's last point when it's a node's first point, so link gaps are
  walked), interpolated `p0 + (p1 − p0)·t`, `t = (d − d0)/(d1 − d0)`; no fused multiply-add there.
  Past `GetTotalLength` (last distance) the bloon has leaked.
* **Closest point** (`CPath::ClosestPoint` 0x557328, args: point, out distance, out route
  distance, out segment, `skip`): every segment of the route, a node's consecutive points and its
  last point to the next node's first. With `skip`, nodes with flags 0xc (underground/hidden) are
  left out, and so is the cross-node segment when the link is a jump (4) or the next node has 0xc.
  The closest point on a segment is 0x761400 (clamped: direction normalised when its length is not
  0, `proj = fma(ux, px − ax, (py − ay)·uy)`, `< 0` gives a, `> length` gives b). A segment wins
  when `d² = fma(dx, dx, dy·dy) <= best` (start `FLT_MAX`); then distance = `sqrt(d²)` and route
  distance = `Lerp(dist[a], dist[b], |c − a| / |b − a|)` (`fma(b − a, t, a)`).
* **Nearest path point** (`CPathManager::FindNearestPathPoint` 0x559758, radius r, skip): walks the
  path cache (`std::map` at +0xd0, keyed by spawn node, ascending), calls `ClosestPoint` with outputs
  preset to (1e8, 0), and keeps a path when its distance is strictly `< best` (best starts at r).
  Returns whether a path was found. `CRandomFireTask` calls it with r = 15, skip = true.
* **No Escape** has no exit: its second node links to itself. The route finder stops there, so the
  route is nodes [0, 1] (length 761.6). The bot sim treats the end of node 1 as a leak. Not traced: whether
  `CPath::Advance` wraps bloons around with the 1→1 link at runtime.

Port: `engine/src/path.rs` in the bot repo; it reproduces every route length above.

### Units check

A red bloon (BaseSpeed 70 × 9/14 = 45 units/s, see towers-and-timing §0) needs 3,484.6 / 45 = 77.4 s
for Express Shipping's route. A video measured 1:18.37 on Easy. Both the path decoding and the speed
scale hold.

## Over-Throne (`throne_room`): the throne boost

`GameModeDefinitions/Maps/throne_room.mode` is the only map rule file with mechanics:

```json
"WaterToCrucible": true, "CrucibleLimit": 1, "CrucibleRangeCheck": 20,
"LockedTowers": ["PortableLake", "PortableLakePro", "Pontoon", "PontoonPro"]
```

* The two thrones are mask code `c` (water). `WaterToCrucible` (rules +0x3a) turns water cells into
  Crucible-style plinths. A **land** tower may be placed there if its whole footprint is on the plinth and
  fewer than `CrucibleLimit` (rules +0x3c) boosted towers stand within `CrucibleRangeCheck` (rules +0x40).
* The tower gets `+0x2ee = 1` (on a plinth) and fires the boost weapon: `GenericCrucibleBoost`
  (weapon type 0xc5) on normal maps, `CrucibleBoost` in The Crucible event (game type 7). The selection is
  in `CTowerManager::ApplyPlinthBoost` (0x43cf48).
* `GenericCrucibleBoost` modifier: **Cooldown × 0.2, FireDelay × 0.2 (5× attack speed), TargetRange
  × 1.15**, priority 7 (replaces its level), duration 30,000 s. `CrucibleBoost` adds camo detection.
* When a boosted tower leaves its plinth, `CApplyTowerModifierTask` clears the flag on it and its sub-towers.
  Portable Lake and Pontoon are locked so players can't make new "water" plinths.

Interaction worth noting for the bot: the boost multiplies cooldown by 0.2 before the tick rounding in
towers-and-timing §3. A tower already at a 2–3 tick period gains far less than 5×.

## All maps

Route length = shortest entrance-to-exit route in units (bloon time = length / speed).
Land / water = % of the 480 × 320 mask that is buildable land / water.

| map | difficulty | entrances/exits | shortest route | land % | water % | path modifier | special rules |
|---|---|---|---|---|---|---|---|
| `3_times_around` | Beginner | 1/1 | 1693.5 | 79.8 | 8.5 |  |  |
| `against_the_clock` | Expert | 12/12 | 697.3 | 87.4 | 0.0 | pattern |  |
| `alpine_lake` | Beginner | 2/2 | 848.8 | 64.1 | 8.5 | pattern |  |
| `ancient_tomb` | Intermediate | 2/2 | 1059.8 | 72.4 | 0.0 | pattern |  |
| `archipelago` | Intermediate | 1/1 | 1042.9 | 22.2 | 77.8 |  |  |
| `autumn_leaves` | Intermediate | 1/1 | 1582.0 | 56.5 | 0.0 |  |  |
| `battle_knot` | Advanced | 3/3 | 715.0 | 75.9 | 0.0 | pattern |  |
| `benguela` | Expert | 3/3 | 430.9 | 11.9 | 88.1 | pattern |  |
| `bigfoot` | Advanced | 2/2 | 659.0 | 64.9 | 2.5 | pattern |  |
| `bloom` | Beginner | 1/1 | 1589.5 | 79.1 | 9.0 |  |  |
| `bloon_of_clubs` | Intermediate | 1/1 | 1188.2 | 90.7 | 0.0 |  |  |
| `bloonvasion` | — | 6/6 | 370.0 | 29.0 | 0.0 | random |  |
| `bobsleigh_run` | Beginner | 1/1 | 1947.6 | 54.7 | 0.0 |  |  |
| `brick_wall` | Beginner | 1/1 | 2110.9 | 76.8 | 2.7 |  |  |
| `campfire` | Extreme | 3/3 | 400.8 | 60.7 | 0.0 | pattern |  |
| `candyland` | Advanced | 4/4 | 686.5 | 55.3 | 3.6 | pattern |  |
| `canyon` | Expert | 2/2 | 372.7 | 61.4 | 0.0 | pattern |  |
| `carpark` | Beginner | 1/1 | 1465.2 | 37.2 | 0.0 |  |  |
| `castle` | Expert | 2/2 | 695.4 | 68.2 | 15.8 | pattern |  |
| `challenger_deep` | Advanced | 1/1 | 1195.1 | 13.6 | 86.4 |  |  |
| `checkers` | Beginner | 1/1 | 1882.2 | 68.7 | 15.2 |  |  |
| `country_road` | Intermediate | 4/4 | 951.9 | 74.1 | 1.2 | pattern |  |
| `crop_circles` | Intermediate | 2/2 | 1024.6 | 88.4 | 0.0 | pattern |  |
| `crypt_keeper` | Advanced | 10/10 | 392.3 | 76.6 | 2.4 | pattern |  |
| `daffodils` | Beginner | 1/1 | 1406.1 | 79.1 | 2.0 |  |  |
| `dancefloor` | Beginner | 1/1 | 2005.1 | 72.6 | 0.0 |  |  |
| `dark_dungeon` | Intermediate | 1/1 | 1310.1 | 67.7 | 3.4 |  |  |
| `day_of_the_undead` | Advanced | 1/1 | 961.7 | 84.9 | 0.0 |  |  |
| `dock_side` | Intermediate | 1/1 | 1269.3 | 40.2 | 47.7 |  |  |
| `dollar` | Advanced | 2/2 | 505.5 | 90.3 | 2.8 | pattern |  |
| `double_double_crossover` | Expert | 4/4 | 608.4 | 72.4 | 3.6 | pattern |  |
| `down_the_drain` | Expert | 4/4 | 502.1 | 75.3 | 4.4 | pattern |  |
| `drag_strip` | Expert | 2/2 | 676.9 | 47.9 | 0.0 | pattern |  |
| `dune_sea` | Intermediate | 2/2 | 986.6 | 62.0 | 21.8 | pattern |  |
| `egg_hunt` | Advanced | 2/2 | 878.1 | 52.4 | 5.0 | pattern |  |
| `express_shipping` | Beginner | 1/1 | 3484.6 | 80.4 | 0.0 |  |  |
| `fast_track` | Intermediate | 1/1 | 1869.4 | 75.0 | 0.0 |  |  |
| `fireworks` | Beginner | 1/1 | 2027.3 | 75.2 | 0.0 |  |  |
| `flooded_lane` | Intermediate | 1/1 | 1686.0 | 13.8 | 77.4 |  |  |
| `forestpath` | Expert | 2/2 | 480.9 | 57.3 | 10.6 | pattern |  |
| `forgotten_garden` | Intermediate | 1/1 | 2437.1 | 41.1 | 3.5 |  |  |
| `frozen_lake` | Beginner | 1/1 | 1844.3 | 80.4 | 1.3 |  |  |
| `go_with_the_flow` | Advanced | 2/2 | 765.7 | 67.9 | 0.0 | pattern |  |
| `grotto` | Beginner | 1/1 | 1549.2 | 75.9 | 2.1 |  |  |
| `haunted_swamp` | co-op | 1/1 | 1394.1 | 66.9 | 2.2 |  |  |
| `head_in_the_clouds` | Intermediate | 1/1 | 1387.6 | 63.7 | 0.0 |  |  |
| `hearthside` | Intermediate | 1/1 | 1363.5 | 57.0 | 3.2 |  |  |
| `hedge_maze` | Beginner | 3/3 | 2282.2 | 69.8 | 0.9 | pattern |  |
| `ice_flow` | Intermediate | 1/1 | 1125.0 | 21.6 | 77.9 |  |  |
| `igloos` | Advanced | 2/2 | 833.0 | 61.2 | 6.2 | pattern |  |
| `jungle` | Intermediate | 2/2 | 972.5 | 71.2 | 0.0 | pattern |  |
| `lava_fields` | Intermediate | 2/2 | 1400.7 | 74.3 | 0.0 | pattern |  |
| `level_crossings` | Advanced | 3/3 | 607.9 | 59.0 | 6.1 | pattern |  |
| `lightning_scar` | Advanced | 2/2 | 902.2 | 88.6 | 0.0 | pattern |  |
| `lobby` | Beginner | 1/1 | 1907.5 | 80.8 | 3.9 |  |  |
| `lonely_heart` | Intermediate | 1/1 | 1958.2 | 56.7 | 20.9 |  |  |
| `long_range` | Advanced | 1/1 | 860.4 | 34.1 | 0.0 |  |  |
| `main_street` | Extreme | 2/2 | 414.0 | 78.2 | 7.3 | pattern |  |
| `maze` | Beginner | 1/1 | 1709.7 | 67.1 | 6.0 |  |  |
| `monkey_lane` | Beginner | 1/1 | 1686.0 | 75.0 | 0.0 |  |  |
| `monkey_town` | — | 2/2 | 804.3 | 64.9 | 0.0 | pattern |  |
| `mosaic` | Beginner | 1/1 | 1808.3 | 81.5 | 4.3 |  |  |
| `mount_magma` | Advanced | 4/4 | 798.9 | 78.1 | 0.0 | pattern |  |
| `nazca_lines` | Beginner | 2/2 | 1529.3 | 66.9 | 0.0 | pattern |  |
| `no_escape` | — | 1/0 | — | 67.9 | 4.9 |  |  |
| `oasis` | Beginner | 1/1 | 1862.9 | 68.7 | 5.8 |  |  |
| `one_direction` | Advanced | 1/1 | 1395.0 | 79.3 | 0.0 |  |  |
| `patch` | Beginner | 1/1 | 1906.5 | 73.3 | 1.6 |  |  |
| `present_delivery` | Beginner | 1/1 | 1522.2 | 69.7 | 0.0 |  |  |
| `promontory` | Advanced | 1/1 | 1089.0 | 28.7 | 41.6 |  |  |
| `pyramids` | Intermediate | 2/2 | 834.4 | 78.7 | 7.4 | pattern |  |
| `rabbit_holes` | Beginner | 1/1 | 1546.0 | 74.5 | 0.0 |  |  |
| `radioactive` | Extreme | 3/3 | 409.6 | 89.0 | 0.0 | pattern |  |
| `rink_revenge` | Advanced | 2/2 | 813.7 | 77.9 | 3.0 | pattern |  |
| `river_logging` | Beginner | 1/1 | 1418.5 | 42.6 | 53.3 |  |  |
| `river_rapids` | Intermediate | 2/2 | 831.2 | 26.9 | 56.3 | pattern |  |
| `roswell` | Beginner | 1/1 | 1658.1 | 85.8 | 0.0 |  |  |
| `runway` | Expert | 2/2 | 684.5 | 85.3 | 0.0 | pattern |  |
| `sandstorm` | Intermediate | 2/2 | 840.9 | 73.2 | 4.8 | pattern |  |
| `scorched_earth` | Advanced | 3/3 | 972.7 | 76.9 | 0.0 | pattern |  |
| `siege` | Advanced | 4/4 | 482.1 | 52.8 | 6.1 | pattern |  |
| `six_feet` | Intermediate | 1/1 | 1023.7 | 19.7 | 0.0 | pattern |  |
| `skull_peak` | Beginner | 1/1 | 1579.1 | 55.1 | 9.2 |  |  |
| `slalom` | Intermediate | 1/1 | 1455.4 | 75.9 | 4.9 |  |  |
| `snowman` | Beginner | 1/1 | 2090.7 | 70.4 | 0.0 |  |  |
| `snowy_backyard` | Beginner | 1/1 | 1434.6 | 73.5 | 4.2 |  |  |
| `south_coast` | co-op | 2/2 | 895.1 | 39.8 | 43.5 | pattern |  |
| `space_truckin` | Beginner | 1/1 | 2238.0 | 16.3 | 6.4 |  |  |
| `spidermap` | co-op | 4/4 | 415.1 | 55.9 | 0.0 | pattern |  |
| `sprint_track` | Beginner | 1/1 | 2803.1 | 49.3 | 4.5 |  |  |
| `stream` | Intermediate | 2/2 | 1043.1 | 70.3 | 27.8 | pattern |  |
| `tar_pit` | Extreme | 5/5 | 347.0 | 56.1 | 5.9 | pattern |  |
| `the_crucible` | — | 1/1 | 1228.2 | 67.6 | 3.1 |  |  |
| `the_eye` | Advanced | 4/4 | 526.9 | 74.9 | 0.0 | pattern |  |
| `the_great_divide` | Advanced | 2/2 | 821.0 | 56.3 | 0.0 | pattern |  |
| `throne_room` | Intermediate | 2/2 | 936.0 | 60.4 | 1.0 | pattern | WaterToCrucible, CrucibleLimit, CrucibleRangeCheck, LockedTowers |
| `tidal_pools` | Advanced | 1/1 | 1077.3 | 43.2 | 14.5 |  |  |
| `toxic_waste` | Extreme | 4/4 | 483.8 | 45.1 | 5.2 | pattern |  |
| `toyland` | Beginner | 1/1 | 1630.2 | 58.9 | 0.0 |  |  |
| `treetops` | Expert | 2/2 | 611.3 | 37.5 | 0.0 | pattern |  |
| `tributaries` | Expert | 5/5 | 439.8 | 70.8 | 0.0 | pattern |  |
| `trick_or_treat` | Intermediate | 1/1 | 1362.9 | 56.6 | 8.8 |  |  |
| `tunnels` | Expert | 1/1 | 1426.5 | 77.6 | 0.0 |  |  |
| `u_turn` | Advanced | 2/2 | 971.5 | 71.2 | 0.0 | pattern |  |
| `unfairshare` | co-op | 2/2 | 776.4 | 79.1 | 0.0 | pattern |  |
| `villageshore` | Intermediate | 1/1 | 1388.5 | 64.6 | 11.3 |  |  |
| `walk_in_the_park` | Intermediate | 2/2 | 801.1 | 69.8 | 4.3 | pattern |  |
| `water_hazard` | Advanced | 2/2 | 1116.4 | 39.1 | 45.6 | pattern |  |
| `wattle_trees` | Intermediate | 1/1 | 1663.8 | 62.7 | 7.2 |  |  |
| `web` | Expert | 1/1 | 1315.2 | 25.0 | 72.3 |  |  |
| `workshop` | Intermediate | 2/2 | 860.2 | 83.1 | 0.0 | pattern |  |
| `z_factor` | Beginner | 2/2 | 1937.8 | 78.0 | 0.0 | pattern |  |
## Spawn entrances — path modifiers

Spawn nodes = entrance nodes (flag 1) in node order (`FUN_00559cf8` → `CPathManager+0x98`).
`CPathManager::SetSpawnNode` (0x55a72c) stores the index (+200) and the bloon manager's spawn path
(`+0x30b0`). `+0x30b8` is the reverse-entrance path (spawn variant 0x40154c), `+0x30c0` the boss path
(map entry `BossSpawn`, else default), used when the bloon's +0x2ac flag is set.

`.map` `Modifiers[0]` (`CPathModifierFactory`):
- `pattern`: array of node lists, one per round, a bare number meaning a one-node list. On
  `CRoundEndedEvent`/`CRoundSetEvent` (`OnRoundEnd` 0x55c284): list = `pattern[(eventRound + 1) mod n]`,
  index 0. The round-set event carries start round − 1, so round r uses `pattern[r mod n]`
  (round numbers are 1-based; `Default.rounds[0]` is empty). On every `CBloonSpawnedEvent`
  (`CPathManager` handler 0x559b8c → vf2 0x55c20c): if the list has ≥ 2 nodes, index = (index + 1)
  mod len, set that node. Pop children do not fire the event.
- `random` (only bloonvasion): `CRandomisedPathModifier` (0x55cad0) = libc++ `mt19937` seeded with
  `time(NULL)`; per spawn `uniform_int_distribution(0, n − 1)` picks the node.

A new bloon gets the current spawn path, distance 0, and `MoveAlongPath(dt = 0)` to place it
(`CBloonManager::vf2` 0x4013ac). Ported: BTD5-bot `btd5/sim/src/spawn.rs`.
