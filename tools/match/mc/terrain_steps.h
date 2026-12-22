// The steps that build a city map, in the order they run. Class names are in the
// binary; offsets from the disassembly, other names ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "perlin.h"
#include "terrain_grid.h"

enum Terrain {
  kGrass, kForest, kHeavyForest, kHills, kMountain, kVolcano, kSnow, kDesert, kRiver, kJungle, kLake = 11, kEdge = 12
};

struct Rect {
  bool Contains(const unsigned &px, const unsigned &py) const {
    return px >= (unsigned)x && px < (unsigned)(x + w) && py >= (unsigned)y && py < (unsigned)(y + h);
  }
  int x, y, w, h;
};

// The village is the rectangle that every step leaves alone.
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

  unsigned margin;                  // +0x8
  unsigned column;                  // +0xc
  boost::shared_ptr<CRndm> random;  // +0x10
};

typedef boost::shared_ptr<Perlin> PerlinPtr;

class CTerrainGenStep_Forest {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  PerlinPtr noise;                  // +0x8
};

class CTerrainGenStep_Hills {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  PerlinPtr noise;                  // +0x8
};

class CTerrainGenStep_Jungle {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  PerlinPtr noise;                  // +0x8
};

class CTerrainGenStep_Desert {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  PerlinPtr mainNoise;              // +0x8
  PerlinPtr desertNoise;            // +0x18
};

class CTerrainGenStep_Snow {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  boost::shared_ptr<CRndm> random;  // +0x8
};
