// The tile grid of the terrain generator. Offsets from the disassembly, names ours.
#pragma once
#include <vector>
#include "mc_min.h"

const int kNoTerrain = 13;

struct TerrainTile {
  TerrainTile() : low(0), shape(0), pad(0), empty(true), terrain(kNoTerrain), variant(15), difficulty(0), special(0) {}
  int Terrain() const { return terrain == kNoTerrain ? -1 : terrain; }
  unsigned low : 3, shape : 3, pad : 2, empty : 1, terrain : 4, variant : 4, difficulty : 7, high : 8;
  unsigned word1;
  unsigned long special;       // +0x8
};

class TerrainGrid {
public:
  TerrainGrid(const unsigned &width, const unsigned &height);
  bool IsOrNextTo(const unsigned &x, const unsigned &y, const int &terrain) const;

  const TerrainTile &At(const int &x, const int &y) const { return tiles.at(y * width + x); }
  TerrainTile &At(unsigned x, unsigned y) { return tiles.at(y * width + x); }

  int pad0;
  unsigned width, height;           // +0x4
  std::vector<TerrainTile> tiles;  // +0x10
};
