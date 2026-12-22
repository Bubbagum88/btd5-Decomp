// The city's tile grid. Names are ours.
// MATCH 0x8f324c _ZNK9CTileGrid7GetTileERK9GridPoint
// MATCH 0x8f3638 _ZNK9CTileGrid17HasOwnedNeighbourERK5CTile
// SYM 0x15f0840 g_neighbours
#include "tile_grid.h"

// The eight neighbour offsets. In .bss: filled by a static constructor.
extern const GridPoint g_neighbours[8];

CTile *CTileGrid::GetTile(const GridPoint &p) const { return At(p); }

bool CTileGrid::HasOwnedNeighbour(const CTile &tile) const {
  for (size_t i = 0; i < 8; ++i) {
    const CTile *t = At(tile.Position() + g_neighbours[i]);
    if (t && t->owned && !t->IsEdge()) return true;
  }
  return false;
}
