// The tile grid of the terrain generator. Names are ours.
// MATCH 0x86cd74 _ZN11TerrainGridC2ERKjS1_
// MATCH 0x86cf54 _ZNSt6__ndk16vectorI11TerrainTileNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x865b08 _ZNK11TerrainGrid10IsOrNextToERKiS1_S1_
// SYM 0x15bc790 g_around
#include "terrain_grid.h"

struct Offset {
  int x, y;
};
extern const Offset g_around[8];  // 0x15bc790, filled by a static constructor

TerrainGrid::TerrainGrid(const unsigned &w, const unsigned &h) : width(w), height(h) { tiles.resize(width * height); }

bool TerrainGrid::IsOrNextTo(const int &x, const int &y, const int &terrain) const {
  if (At(x, y).Terrain() == terrain) return true;
  const int w = width, h = height;
  for (size_t i = 0; i < 8; ++i) {
    int nx = x + g_around[i].x;
    if (nx < 0) continue;
    int ny = y + g_around[i].y;
    if (ny < 0) continue;
    if (nx < w && ny < h && At(nx, ny).Terrain() == terrain) return true;
  }
  return false;
}
