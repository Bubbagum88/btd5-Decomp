# Portable Lake and Pontoon — `CChangeTerrainTask` and map-mask modifiers (Android 4.8)

Addresses are image offsets. The placement tests these hook into are in `placement.md`.

## JSON (task factory 0x3ef814, case at 0x3f2bf8; 0x1f0 bytes, ctor 0x5691e0)

| key | field | reader |
|---|---|---|
| `Radius` | +0x1c0 float | `TryReadFloat` 0x37b370, unscaled; when present, +0x1d0 = 0 (circle) |
| `Area` `[w, h]` | +0x1c8 / +0x1cc floats | pair reader 0x3dd668 (doubles → float); when present, +0x1d0 = 1 (rectangle) |
| `Mask` | +0x1c4 bits | weapon-factory flag category 7: BlockTower 0x1, PathTower 0x2, Water 0x4 (replaces) |

Shipped: Portable Lake (+Pro) `Radius 25, Mask [Water]`; Pontoon (+Pro) `Area [50, 50], Mask []`.
The weapons have `MaxShots 1` and fire from the tower's `PlacementFiringSequence`.

## Fire (vf51 0x5693a0), args (x, y) = the tower position

```
subscribe CTowerRemovedEvent (observer at +0x1a0) and CTowerSpawnedEvent (observer at +0x1b0)
task+0x1e8 = tower+0x135 && !tower+0x136
task+0x1d8 = map (systems+0x198)
mod = +0x1d0 ? CAreaMapMaskModifier(pos, (w, h), Mask)       // 0x555d10
             : CCircleMapMaskModifier(Radius, pos, Mask)       // 0x555aa0
task+0x1e0 = mod ; CMap::AddMaskModifier(map, mod)             // 0x4563a0 → CMapMask::AddModifier 0x554f68 (push_back on mask +0x20)
```
`CMapMaskModifier` (0x38 bytes): +0x8 centre (x, y), +0x10 mask bits, +0x18 vector of towers standing on
it, +0x30 radius (circle) or (w, h) (area).

* **Update (vf3 0x569844):** `tower+0x136 = (mod.towers not empty)`.
* **A tower is removed (vf58 0x5694e4, thunk 0x5695bc):** if it is this task's tower: Terminate, then
  every tower in `mod.towers` gets `+0x184 = 1` (**selling the lake or pontoon destroys what stands on it**,
  with no cash). Otherwise the removed tower is erased from `mod.towers` (first match, `memmove`).
* **A tower is spawned (vf59 0x569694, thunk 0x5697f8):** if it is in `mod.towers`, the task's subtasks
  (`GetSubtasks` 0x3eebdc) are fired at that tower (0x5696dc). None in shipped data.
* **Terminate (vf53 0x569864):** +0xd8 = 1, `CMap::RemoveMaskModifier` (0x4574cc → `CMapMask::RemoveModifier`
  0x555a30, first match).

Towers join `mod.towers` in `CTowerPlacementScreen::TryPlaceTower(bool, CMapMaskModifier*)` (0x5ef818):
the placement screen passes the modifier that `CMap::CanPlace` (0x4563b4, 7th argument) reported, and
`TryPlaceTower` appends the new tower to its +0x18 vector before paying.

## How modifiers change the mask tests

Each `CMapMask` test (`placement.md`) first checks the bounds, then walks the modifier vector (+0x20) in
insertion order. Slot +0x18 is "shape fully inside the modifier", slot +0x28 is "shape overlaps the
modifier". `bits` is the test's mask (1 blocked, 2 path, 4 water). `out` is the optional reported modifier.

`AnyCellInCircle` (0x55571c) and `AnyCellRect` (0x5554c4):
```
for m in modifiers:
    if m.bits & bits and m.Overlaps(shape): out = m; return true
    if m.Inside(shape):                     out = m; return false      // cells under it ignored
grid test
```
`AllCellsInCircle` (0x555294) and `AllCellsRect` (0x555098):
```
for m in modifiers:
    if m.bits & bits and m.Inside(shape):   out = m; return true
    if m.Overlaps(shape):                   out = m; return false      // any partial overlap fails
grid test
```
So inside a lake (bits 4) a circle counts as all water and as free of blocked and path cells. Inside a pontoon
(bits 0) nothing matches: land tests see no water, the final `AnyCell(1)` sees no blocked cells, and water
towers fail `AllCells(4)`. A tower that only partly overlaps a modifier fails every "all" test and passes an
"any" test only when the bits match.

### Which test reports the modifier
`CMap::CanPlaceTower` (0x456480) passes its out pointer (x5) only to the path test `AnyCell(2)`, the
water test `AllCells(4)` and the land test `AnyCell(4)`. The final blocked test `AnyCell(1)` and the
land-and-water branch pass null. The rectangle twin (0x456700) does the same, except that its land
test uses a local out and copies it to the caller's only when the caller's is still null.

### Circle modifier (`CCircleMapMaskModifier`, centre c, radius R)
* Circle inside, vf3 0x555b3c: `R >= r` and `fmadd(px − cx, px − cx, (py − cy)²) <= (R − r)²`.
* Circle overlaps, vf5 0x555ce0: `fmadd(px − cx, px − cx, (py − cy)²) <= (R + r)²`.
* Rect inside, vf2 0x555ad0: all four corners within R. With `dx0 = minX − cx`, `dx1 = maxX − cx`
  (same for y): `fmadd(dx0, dx0, dy0²)` is checked first, then `fmadd(dx1, dx1, dy0²)`,
  `fmadd(dx0, dx0, dy1²)` and `fmadd(dx1, dx1, dy1²)`, each `<= R²`.
* Rect overlaps, vf4 0x555b7c: the modifier's centre strictly inside the rect (0x7612f0:
  `minX < px < maxX` and `minY < py < maxY`), or an edge meets the circle (0x760f40, segment mode,
  edges in the order top, left, right, bottom).

### Area modifier (`CAreaMapMaskModifier`, centre c, size (W, H))
* Circle inside, vf3 0x555e1c: `r <= W/2` and `!(H/2 < r)`, then `|px − cx| <= W/2 − r` and
  `|py − cy| <= H/2 − r` (`Math::FabsD` 0x821e20 on doubles; the right side is a float difference widened).
* Circle overlaps, vf5 0x555f94: the area box is `min = fmsub(W, 0.5, cx)`, `max = W + min` (same for y).
  True when the circle's centre is strictly inside it (0x7612f0), or a box edge meets the circle
  (0x760f40, top, left, right, bottom).
* Rect overlaps, vf4 0x555ed4: `|(min + max)·0.5 − c| <= (max − min)·0.5 + W·0.5` on x, then the same on y
  (the abs on the widened double, the right side a float sum widened).
* **Rect inside, vf2 0x555d44, game bug:** it checks the rect half sizes against `W/2`, `H/2`, then
  `|0 − cx| <= W/2 − w/2` and `|0 − cy| <= H/2 − h/2`. It uses 0, not the rect's centre
  (`movi d12, #0` at 0x555da0, then `fsub s0, s12, s0`). So a rectangle-footprint tower is never "inside"
  a pontoon unless the pontoon sits near the origin.

Ported in BTD5-bot (`placement::MaskModifier`, `can_place_with`, `Sim::mask_mods`; `Tower::carrying`
is +0x136, which the Temple's sacrifice skips). The segment test 0x760f40 was already ported for
tower overlaps.

## Not traced
The +0x1e8 flag's reader. `OnTowerSpawned` subtasks are not ported (no shipped `ChangeTerrain` task has
any).
