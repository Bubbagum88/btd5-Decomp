// The city's tile grid. Names are ours.
// MATCH 0x8f324c _ZNK9CTileGrid7GetTileERK9GridPoint
// MATCH 0x8f3638 _ZNK9CTileGrid17HasOwnedNeighbourERK5CTile
// MATCH 0x8f3294 _ZNK9CTileGrid7GetTileEii
// MATCH 0x8f32d4 _ZNK9CTileGrid7GetTileEi
// SYM 0x15f0840 g_neighbours
#include "tile_grid.h"

// The eight neighbour offsets. In .bss: filled by a static constructor.
extern const GridPoint g_neighbours[8];

CTile *CTileGrid::GetTile(const GridPoint &p) const { return At(p); }

CTile *CTileGrid::GetTile(int x, int y) const {
  return At(GridPoint(x, y));
}

CTile *CTileGrid::GetTile(int index) const {
  if (index < 0) return 0;
  if (index >= tiles.size()) return 0;
  return tiles[index];
}

bool CTileGrid::HasOwnedNeighbour(const CTile &tile) const {
  for (size_t i = 0; i < 8; ++i) {
    const CTile *t = At(tile.Position() + g_neighbours[i]);
    if (t && t->owned && !t->IsEdge()) return true;
  }
  return false;
}
