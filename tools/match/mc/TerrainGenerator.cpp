// The city map generator. One file in the original: the steps only match when they can see
// that IsOrNextTo keeps no pointer to its arguments. Class names are in the binary.
// MATCH 0x86cd74 _ZN11TerrainGridC2ERKjS1_
// MATCH 0x86cf54 _ZNSt6__ndk16vectorI11TerrainTileNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x865b08 _ZNK11TerrainGrid10IsOrNextToERKjS1_RKi
// SYM 0x15bc790 g_around
// MATCH 0x865bfc _ZN21CTerrainGenStep_Grass3RunER11TerrainGridRK4Rect
// MATCH 0x865c80 _ZN21CTerrainGenStep_River3RunER11TerrainGridRK4Rect
// MATCH 0x865dc8 _ZN21CTerrainGenStep_River5CarveER11TerrainGridRK4RectRKi
// MATCH 0x866228 _ZN22CTerrainGenStep_Forest3RunER11TerrainGridRK4Rect
// MATCH 0x86646c _ZN21CTerrainGenStep_Hills3RunER11TerrainGridRK4Rect
// MATCH 0x8666d4 _ZN22CTerrainGenStep_Jungle3RunER11TerrainGridRK4Rect
// MATCH 0x867188 _ZN22CTerrainGenStep_Desert3RunER11TerrainGridRK4Rect
// MATCH 0x8674c0 _ZN20CTerrainGenStep_Snow3RunER11TerrainGridRK4Rect
#include "terrain_steps.h"

struct Offset {
  int x, y;
};
extern const Offset g_around[8];  // 0x15bc790, filled by a static constructor

TerrainGrid::TerrainGrid(const unsigned &w, const unsigned &h) : width(w), height(h) { tiles.resize(width * height); }

bool TerrainGrid::IsOrNextTo(const unsigned &x, const unsigned &y, const int &terrain) const {
  if (tiles.at(y * width + x).Terrain() == terrain) return true;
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
    tile.terrain = kRiver;
    x = nx;
    y = ny;
    last = step;
  }
}

// Takes the pointer by value.
static inline int Sample(PerlinPtr noise, unsigned x, unsigned y) { return noise->Sample(x, y); }

bool CTerrainGenStep_Forest::Run(TerrainGrid &grid, const Rect &village) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.At(x, y).terrain == kRiver) continue;
      int n = Sample(noise, x, y);
      TerrainTile &tile = grid.At(x, y);
      if (n > 160) tile.terrain = kHeavyForest;
      else if (n > 125) tile.terrain = kForest;
    }
  return true;
}

bool CTerrainGenStep_Hills::Run(TerrainGrid &grid, const Rect &village) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.At(x, y).terrain == kRiver) continue;
      int n = Sample(noise, x, y);
      TerrainTile &tile = grid.At(x, y);
      if (n > 172) tile.terrain = kVolcano;
      else if (n > 154) tile.terrain = kMountain;
      else if (n > 147) tile.terrain = kHills;
    }
  return true;
}

bool CTerrainGenStep_Jungle::Run(TerrainGrid &grid, const Rect &village) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.At(x, y).terrain == kRiver) continue;
      if (Sample(noise, x, y) > 158) grid.At(x, y).terrain = kJungle;
    }
  return true;
}

bool CTerrainGenStep_Desert::Run(TerrainGrid &grid, const Rect &village) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      int terrain = grid.At(x, y).Terrain();
      if (terrain == kRiver || terrain == kLake) continue;
      int main = Sample(mainNoise, x, y);
      if (main < 115) {
        int desert = Sample(desertNoise, x, y);
        if (desert > 149) grid.At(x, y).terrain = kDesert;
      }
    }
  return true;
}

template <class T> T Sqrt(const T &v);  // 0xc4c34c float
extern template float Sqrt<float>(const float &);

struct Point {
  Point() : x(0), y(0) {}
  int x, y;
};

static inline float Distance(const Point &p, int x, int y) {
  int dx = p.x - x, dy = p.y - y;
  return Sqrt((float)(dx * dx + dy * dy));
}

bool CTerrainGenStep_Snow::Run(TerrainGrid &grid, const Rect &village) {
  Point centres[4];
  centres[0].x = (10 + random->Below(grid.width / 2 - 10)) * random->Side();
  centres[0].y = (10 + random->Below(grid.height / 2 - 10)) * random->Side();
  centres[0].x += village.x;
  centres[0].y += village.y;
  for (int i = 1; i < 4; ++i) {
    centres[i].x = centres[0].x + (random->Next() % 3u + 1) * random->Side();
    centres[i].y = centres[0].y + (random->Next() % 3u + 1) * random->Side();
  }
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.IsOrNextTo(x, y, kRiver)) continue;
      for (int i = 0; i < 4; ++i) {
        if (Distance(centres[i], x, y) <= 3.f) {
          grid.At(x, y).terrain = kSnow;
          break;
        }
      }
    }
  return true;
}
