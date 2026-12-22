// The tile grid of the terrain generator. Offsets from the disassembly, names ours.
#pragma once
#include <vector>
#include <boost/shared_ptr.hpp>
#include "mc_min.h"

const int kNoTerrain = 13, kNoGround = 4, kNoSpecial = 15;

struct Point {
  Point() : x(0), y(0) {}
  Point(int x_, int y_) : x(x_), y(y_) {}
  Point &operator=(const Point &o) {
    x = o.x;
    y = o.y;
    return *this;
  }
  int x, y;
};

// Set by the Difficulty step.
struct TileRolls {
  TileRolls() { memset(this, 0, sizeof(*this)); }
  float offset, order;
};

struct Vec2 {
  Vec2() {}
  Vec2(float x_, float y_) : x(x_), y(y_) {}
  float x, y;
};

struct TerrainTile {
  TerrainTile() : fixed(false), chest(0), picture(0), ground(kNoGround), terrain(kNoTerrain), special(kNoSpecial), difficulty(0), rolls() {}
  int Terrain() const { return terrain == kNoTerrain ? -1 : terrain; }
  int Ground() const { return ground == kNoGround ? -1 : ground; }
  int Special() const { return special == kNoSpecial ? -1 : special; }
  void SetSpecial(const int &s) { special = s == -1 ? kNoSpecial : s; }
  void SetGround(int g) { ground = g == -1 ? kNoGround : g; }
  unsigned fixed : 1, chest : 2, picture : 3, ground : 3, terrain : 4, special : 4, difficulty : 7, pad : 8;
  int hint;                         // +0x4
  TileRolls rolls;                  // +0x8
};

class CTile;
class CTileGrid;
class CTileSprites;
struct TileDefinitions;

class TerrainGrid {
public:
  TerrainGrid(const unsigned &width, const unsigned &height);
  std::vector<std::vector<Point> > TilesByTerrain() const;
  bool CreateTiles(const boost::shared_ptr<CTileGrid> &grid, const boost::shared_ptr<CTileSprites> &sprites,
                   const TileDefinitions &definitions);
  void SetOverlays(CTile *tile, boost::shared_ptr<CTileSprites> sprites);
  bool IsOrNextTo(const unsigned &x, const unsigned &y, const int &terrain) const;

  const TerrainTile &Get(const int &x, const int &y) const { return tiles.at(y * width + x); }
  TerrainTile &At(unsigned x, unsigned y) { return tiles.at(y * width + x); }

  int seed;
  unsigned width, height;           // +0x4
  std::vector<TerrainTile> tiles;  // +0x10
};
