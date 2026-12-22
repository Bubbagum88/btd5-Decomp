// Terrain steps 1 and 2: grass everywhere, then the river. Class names are in the
// binary, the rest is ours.
// MATCH 0x865bfc _ZN21CTerrainGenStep_Grass3RunER11TerrainGridRK4Rect
// MATCH 0x865c80 _ZN21CTerrainGenStep_River3RunER11TerrainGridRK4Rect
// MATCH 0x865dc8 _ZN21CTerrainGenStep_River5CarveER11TerrainGridRK4RectRKi
#include <boost/shared_ptr.hpp>
#include "rndm.h"
#include "terrain_grid.h"

const int kWater = 8;

struct Rect {
  int x, y, w, h;
};

class CTerrainGenStep_Grass {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
};

class CTerrainGenStep_River {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  void Carve(TerrainGrid &grid, const Rect &village, const int &down);

  bool InVillage(const Rect &v, const unsigned &x, const unsigned &y) const {
    if (x < v.x - margin) return false;
    if (x >= v.x + margin * 2 + v.w) return false;
    if (y < v.y - margin) return false;
    return y < v.y + margin * 2 + v.h;
  }

  unsigned margin;                 // +0x8
  unsigned column;                 // +0xc
  boost::shared_ptr<CRndm> random; // +0x10
};

bool CTerrainGenStep_Grass::Run(TerrainGrid &grid, const Rect &) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) grid.tiles.at(y * grid.width + x).terrain = 0;
  return true;
}

bool CTerrainGenStep_River::Run(TerrainGrid &grid, const Rect &village) {
  bool right = random->Next() & 1;
  int off = random->Next() & 3;
  column = right ? off + village.x + village.w + 1 : village.x - 2 - off;
  Carve(grid, village, 1);
  Carve(grid, village, 0);
  return true;
}

void CTerrainGenStep_River::Carve(TerrainGrid &grid, const Rect &village, const int &down) {
  int y = village.y - (down == 0);
  unsigned x = column;
  int last = 0;
  while (y > 0 && y < (int)grid.height - 1) {
    int step = last;
    switch (last) {
      case -1: step = (int)(random->Next() & 1) - 1; break;
      case 0: step = (int)(random->Next() % 3u) - 1; break;
      case 1: step = random->Next() & 1; break;
    }
    // Both directions look at row y + 1.
    if (step == 0 && InVillage(village, x, y + 1)) step = last ? last : -1;
    if (step != 0 && InVillage(village, x + step, y)) step = 0;

    unsigned nx = x + step;
    int ny = y;
    int shape = 0;
    if (nx == 0) {
      nx = 1;
      goto straight;
    }
    if (nx > grid.width - 2) {
      nx = grid.width - 2;
      goto straight;
    }
    switch (step) {
      case 0:
      straight:
        step = 0;
        ny = y + (down == 1 ? 1 : -1);
        switch (last) {
          case 1: shape = down == 0 ? 3 : 5; break;
          case -1: shape = down == 0 ? 6 : 2; break;
        }
        break;
      case -1:
        switch (last) {
          case -1: shape = down == 0 ? 4 : 1; break;
          case 0: shape = down == 0 ? 5 : 3; break;
        }
        break;
      case 1:
        switch (last) {
          case 0: shape = down == 0 ? 2 : 6; break;
          case 1: shape = down == 0 ? 1 : 4; break;
        }
        break;
    }
    TerrainTile &tile = grid.tiles.at(y * grid.width + x);
    tile.shape = shape;
    tile.terrain = kWater;
    x = nx;
    y = ny;
    last = step;
  }
}
