# Where a tower fits (Android 1.13)

Read from the binary, most of it matched byte for byte (`tools/match/mc/Map.cpp`, `MapMask.cpp`,
`MapMaskLoader.cpp`, `TowerManager.cpp`). Not checked in the game. The names of the grounds are ours.

## The mask (`LoadMapMask` 0x90a3ec)
The `.mask` file of a track:
- width and height, 4 bytes each;
- then runs of two bytes until `width * height / 2` bytes are filled: a count, and the byte to repeat.

One byte holds two points, the even x in the low four bits. Point (x, y) is number `x + y * width`. Bits of a point:
1 = blocked, 2 = track, 4 = water. The map has an origin that is subtracted from positions first.

## Tests on the mask
- `IsAll` (0x908fd4 rectangle, 0x9091e8 circle): every point has one of the asked grounds.
- `IsAny` (0x90942c, 0x90963c): at least one point has.

Left, top, right and bottom are cut to whole numbers after the subtraction, both ends count. In a circle, a point counts if
its distance to the centre is at most the radius.

Ice, contraptions and the like add **modifiers** (circle or area) that carry a ground of their own. They go before the
mask: if one with the asked ground covers the whole place, `IsAll` is true; if one only touches the place, `IsAll` is false.
Original bug: the rectangle test of an area modifier compares with (0, 0) in place of its own position.

## The rule (`CMap::Fits` 0x7b9e80, circle 0x7b9f78, rectangle 0x7ba130)
Position and size are divided by the scale of the screen first. Then:
1. A tower for the **track** fits if any point is track. Nothing else is asked.
2. A tower for **land and water** fits if no point is blocked. The edge of the map isn't tested.
3. Otherwise the place has to be inside the bounds of the map, and
   - a **water** tower needs water everywhere,
   - a **land** tower needs no water at all,
   - and no point may be blocked.
4. Last, `CTowerManager::IsTaken` (0x76d900): it may not overlap another tower. Round towers use their radius (with the tower's
   footprint modifiers), the others a rectangle. Towers with +0x1bc set are skipped.

## Buying and placing (`CTowerPlacementScreen`, `tools/match/mc/TowerPlacementScreen.cpp`)
- A tower can be picked if its price (`GetTowerPrice`) is at most the money. In game mode 3 towers cost nothing.
- A free tower is used up first, then one from the pool of the battle. Money never goes below 0.
- Red hot spikes cost Bloonstones when none are stored.
- Spikes and pineapples dropped next to the track move to the closest point of a path.
- A tower starts as its Pro version only if its XP reaches the XP of the first upgrade level (0x7f3954).
- After placing, another copy follows if the tower has `CanBePlacedMultipleTimes`, or with mouse and shift.
- Dragging moves the tower by a quarter of the finger's movement.
