# Aircraft (`CAircraft`, Android 1.13)

Matched in `tools/match/mc/Aircraft.cpp`. Read from the binary, not checked in the game. An aircraft is a tower
([base-tower.md](base-tower.md)) that a base tower made. Its base picks the target mode, and its pops count for both.

## Modes (`Fly` 0x87636c, once per tick)
| Mode | What it does |
|---|---|
| 1 path | flies its loop, see below |
| 2 patrol | between two points; turns to the other one within 20 px |
| 4 stays, 8 follows | flies to its home point |
| 0x10 carries | the Chinook with a tower |
| 0x20 hunts | flies to the strongest bloon on the screen that isn't hidden (no camo if it can't see camo) |

In every mode except 1, the step of a tick is `min(distance², speed) * direction * dt`. Note the square: it slows down only
when `distance²`, not `distance`, is below the speed. The place is kept inside the map. Only a hunting aircraft uses the
aircraft speed modifiers.

- **Hunting** aims beside the bloon: both x and y of the difference get `4.8 / clamp(40 - distance, 0.1, 0.5)` added, that is
  48 px from afar and 9.6 px from closer than 39.5 px. When the bloon pops, the target becomes its first child; when it
  grows back a layer, the new bloon.
- **Keeping apart** (`KeepApart` 0x877768), not on a path or patrol: for all others with a squared distance under 7000, the mean of
  `direction / distance * 100`; the aircraft moves by that mean `* 35 * dt`.
- **Turning** (`Turn` 0x8778e8): at most 4.25 radians per second. It doesn't turn while the goal is nearer than sqrt(7000) px.

## The loop (mode 1)
- **On it** (`FlyOnPath` 0x87712c): `along += speed / pathScale * dt`, position `path(along) * pathScale + centre`. Aircraft
  that leave are removed at the end, the others start again.
- **Back to it** (`FlyToPath` 0x877308), after the base was moved: it looks for the closest point of the loop with a direction
  within 45 degrees of its own. The angle to fly is `there + (along - there) * max(0.6, 1 - min(distance / 75, 1))`, where `there` points at that
  place and `along` is the direction of the loop. It turns by at most 0.05333 radians **per tick**, whatever `dt` is.
  It is back on the loop when the squared distance is under 1.5 and the angle is off by less than 0.05.
- **Homing** aircraft fly a Bezier curve from the base's muzzle to the prey and another one back. The control points are
  200 px to the right (the first also 50 px up) and 200 px to the left. Then they look again and are removed if there is
  no bloon. First and strongest search the screen, last and closest search 1000 px around the base.

## The Chinook
It flies to the tower, picks it up within 20 px and waits 0.3 s. From then on the tower is inactive, and the new place is
blocked with a mask modifier ([placement.md](placement.md)): a circle or the tower's rectangle. Within 20 px of
the new place it puts the tower down and goes back to its earlier mode. The loops of aircraft made by that tower move too.
If the Chinook is removed on the way, the tower becomes active where it is.
