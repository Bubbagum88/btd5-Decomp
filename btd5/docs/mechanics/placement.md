# Tower definitions and placement (Android 4.8)

Source: Ghidra decompile + disassembly, 2026-12-08. Image offsets.
Ported: BTD5-bot `btd5/sim/src/{tower,placement}.rs` (circle and rectangle footprints; `PlacementRect` modifier fold not wired yet).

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
    ok = CMap::CanPlaceTowerRect(box = GetPlacementRect(tower), land, water, path)       // 0x456700, below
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
dynamic modifiers (+0x20 vector) answer first: see terrain.md (Portable Lake, Pontoon)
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
- circle vs rectangle: 0x760da8 (AABB vs circle); both rectangles: 0x745d38 (AABB vs AABB). Both
  are given exactly in "Rectangle footprints" below.

## Rectangle footprints (`UseRadiusPlacement: false`)

These towers use a rectangle: Banana Farm 42×42, Heli Pilot 38×38, Monkey Ace 50×21, Mortar
40×20, Pontoon 50×50, and Bloonsday Device 50×50. The plane sub-towers are 0×0, and so is
TestTower. Every other tower uses a circle. `PlacementW/H` on circle towers is ignored.

### `CBaseTower::GetPlacementRect` (0x4b9190)
```
W = PlacementRect(+0x1d4)   H = PlacementRect(+0x1d8)        // modifier fold 0x4bda84: v = fmadd(v, mul, add) per modifier
left = x - W * 0.5          top = y - H * 0.5                // pos from vf 0x108; fmul then fsub
return (left, top, W, H)
```
Both callers then build `box = {left, left + W, top, top + H}` (fadd).
That means `right` is `left + W`, which is not the same as `x + W*0.5`.
Without modifiers, W and H are the JSON values, unscaled.

### `CMap::CanPlaceTowerRect` (0x456700)
Same shape as the circle version. Each box edge is first divided by the screen scale
(+0x2c).
```
if path:               return mask.AnyCellRect(box, 2)
if !(land && water):
    if left < minX(+0x48) || top < minY(+0x50) || maxX(+0x4c) <= right || maxY(+0x54) <= bottom: return false
    if rules.WaterToCrucible (+0x3a): plinth branch (as the circle version, using the box centre)
    elif water:  if !mask.AllCellsRect(box, 4): return false
    elif land:   if  mask.AnyCellRect(box, 4): return false
    else return false
return !mask.AnyCellRect(box, 1)
```

### `CMapMask` rectangle tests (0x5554c4 any, 0x555098 all)
```
x0 = (int)((float)(int)left  - offX(+0x14))     y0 = (int)((float)(int)top    - offY(+0x18))
x1 = (int)((float)(int)right - offX)            y1 = (int)((float)(int)bottom - offY)
if x0 < 0 or y0 < 0: return false
if !((uint)x1 < width(+0xc) and (uint)y1 < height(+0x10)): return false
dynamic modifiers (+0x20 vector) answer first: see terrain.md
for y in y0..=y1: for x in x0..=x1:                       // inclusive, rows outer
    nibble = cell(x, y)                                   // 2 cells per byte, odd index = high nibble
    any: nibble & bits → true        all: !(nibble & bits) → false
any: false; all: true
```
Each corner is truncated toward zero, then the mask offset is subtracted, then it is truncated
again. The circle tests work differently: they truncate the centre and then step out by the
radius. A box that leaves the mask fails both tests.

### Overlap pair test (`CTowerManager::TowersOverlap` 0x43f294)
* **Both rectangles:** `AABoundingBox2D::Intersects` (0x745d38). Every comparison is strict:
  `b.left < a.right && a.left < b.right && b.top < a.bottom && a.top < b.bottom`.
  Boxes that only touch don't overlap.
* **Rectangle vs circle** (0x760da8): the circle is (vf 0x110, vf 0x118, radius +0x1d0).
  ```
  w = right − left; h = bottom − top
  d = sqrtf(fmadd(cx − (left + w*0.5), same, (cy − (top + h*0.5))²))
  if !(d <= max(w, h)*0.5 + r): return false
  if d < min(w, h)*0.5 + r:     return true
  return SegCircle(TL, TR) || SegCircle(TL, BL) || SegCircle(TR, BR) || SegCircle(BL, BR)
  ```
  `SegCircle(p0, p1)` (0x760f40, clamped) solves `|p0 + t(p1 − p0) − c|² = r²` and is true if a
  root has `t ∈ [0, 1]`:
  ```
  dx, dy = p1 − p0;  fx, fy = p0 − c
  a = fmadd(dx, dx, dy*dy);  b = 2 * fmadd(fx, dx, dy*fy);  cc = fmsub(r, r, fmadd(fx, fx, fy*fy))
  disc = fmadd(b, b, (a * -4) * cc)
  if disc < 0: false            // disc = 0 (a tangent edge) still hits
  t1 = (sqrtf(disc) − b) / (a + a);  hit if 0 <= t1 <= 1
  if disc > 0: t2 = (−b − sqrtf(disc)) / (a + a);  hit if 0 <= t2 <= 1
  ```
  **Quirk:** this test can miss a small circle that sits entirely inside a long, narrow box
  without touching an edge. That happens when the circle's centre is farther than
  `min(w, h)/2 + r` from the box centre, for example near the ends of the Ace's 50×21 box.
  Such placements count as not overlapping.
