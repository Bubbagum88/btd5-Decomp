# Tower definitions and placement (Android 4.8)

Source: Ghidra decompile + disassembly, 2026-12-08. Image offsets.
Ported: BTD5-bot `btd5/sim/src/{tower,placement}.rs` (circle footprints only).

## `.tower` placement fields (`CTowerFactory::vf5` 0x3d4a9c)

| JSON | tower field | notes |
|---|---|---|
| `CanBePlacedInWater` | +0x1c9 | bool |
| `CanBePlacedOnLand` | +0x1ca | bool |
| `CanBePlacedOnPath` | +0x1cb | bool (road items) |
| `CanBeOverlapped` | +0x1cc | others may be placed over it (Portable Lake, Pontoons) |
| `CanBePlacedMultipleTimes` | +0x1cd | bool |
| `UseRadiusPlacement` | +0x1ce | circle footprint; else rectangle |
| `PlacementRadius` | +0x1d0 | read only when +0x1ce; not scaled |
| `PlacementW`, `PlacementH` | +0x1d4, +0x1d8 | read only when +0x1ce is false; not scaled |
| `TargetingMode` | +0x1fc | category-1 flag (First 1, Last 2, Close 4, Strong 8, AnyInRange 0x10, Any 0x20, ...) |
| `CanTargetCamo` | +0x218 | |
| `RotatesToTarget` | +0x219 | |

Instances copy all of these from the prototype (vf6 0x3d9b40).

## `CMap::CanPlace` (0x4563b4)
```
if tower.UseRadiusPlacement:
    ok = CMap::CanPlaceTower(r = +0x1d0, pos, land +0x1ca, water +0x1c9, path +0x1cb)   // 0x456480
else:
    ok = rect variant 0x456700 (box from 0x4b9190 plus W/H; same structure, rect mask tests 0x5554c4 / 0x555098; not written up)
return ok && !CTowerManager::Overlaps(tower)                                            // 0x43f4ac
```

## `CMap::CanPlaceTower` (0x456480), circle footprint
Position and radius are first divided by the screen singleton's scale (0x7a4e2c, +0x2c).
```
if path:               return mask.AnyCell(pos, r, 2)              // nothing else checked
if !(land && water):
    if x − r < minX(+0x48) || y − r < minY(+0x50) || maxX(+0x4c) <= r + x || !(r + y < maxY(+0x54)): return false
    if rules.WaterToCrucible (+0x3a): ... plinth branch (maps.md, Over-Throne)
    elif water:  if !mask.AllCells(pos, r, 4): return false
    elif land:   if  mask.AnyCell(pos, r, 4): return false
    else return false
return !mask.AnyCell(pos, r, 1)
```
Towers allowed on both land and water skip the play-area test. The play area is set by 0x456e60
after the map loads: `x ∈ [w/2 − 240, w/2 + 240)`, `y ∈ [0, 320)` with `w` the screen width
(a 480-wide logical screen gives `[0, 480)`); wide screens (`w/scale >= screen+0x4c`) take a branch
that uses a HUD sprite's width and the mask offset.

## `CMapMask` circle tests (0x55571c any, 0x555294 all)
```
fx = x − mask.offX(+0x14); cx = (float)(int)fx; x0 = (int)(cx − r); if x0 < 0: return false
fy = y − mask.offY(+0x18); cy = (float)(int)fy; y0 = (int)(cy − r); if y0 < 0: return false
x1 = (int)(r + cx); y1 = (int)(r + cy); unless x1 < width && y1 < height: return false
dynamic modifiers (+0x20 vector): may answer first (circle/area modifiers)
for y in y0..=y1: for x in x0..=x1:
    if fma(x − fx, x − fx, (y − fy)²) <= r² (fmadd 0x5558e4):
        any: cell(x, y) & bits → true          all: !(cell & bits) → false
any: false; all: true
```
Cells are integer coordinates (no half-cell offset); the box is built from the truncated centre.
A circle that leaves the mask fails both tests.

## Tower overlap (`CTowerManager` 0x43f4ac, pair test 0x43f294)
Skipped entirely for path towers. Otherwise against every other tower in the manager lists
(+0x8 vector, then the +0x58 list) that is not `CanBeOverlapped`:
- both circles: `sqrtf(fma(dx, dx, dy²)) < rA + rB` (0x76122c, strict `<`, `d = other − new`);
- circle vs rectangle: 0x760da8 (AABB vs circle); both rectangles: 0x745d38 (AABB vs AABB).
