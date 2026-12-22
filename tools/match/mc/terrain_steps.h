// The steps that build a city map, in the order they run. Class names are in the
// binary; offsets from the disassembly, other names ours.
#pragma once
#include <string>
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

struct CTerrainDefinition {
  struct Track {
    std::string name;
    long pad;
  };
  char pad0[0x10];
  int levelModifier;                // +0x10
  char pad14[4];
  std::vector<std::string> pictures;  // +0x18
  std::vector<Track> tracks;        // +0x30
  char pad48[0x84];
  int ground;                       // +0xcc
  char padd0[0x20];
  int perMap;                       // +0xf0, how many of this special tile a map gets
};

struct CTerrainDefinitionManager {
  const CTerrainDefinition *Get(int terrain) const { return terrain == -1 ? 0 : definitions[terrain]; }
  const CTerrainDefinition *GetSpecial(int special) const { return special == -1 ? 0 : specials[special]; }
  char pad0[8];
  CTerrainDefinition *definitions[13];  // +0x8
  CTerrainDefinition *specials[15];  // +0x70
  std::vector<int> difficulty;      // +0xe8, by distance from the village
};

struct CSpecialItemManager {
  std::vector<std::pair<int, int> > chests;  // distance from the village and chest type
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

class CTerrainGenStep_Lakes {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  std::vector<Point> Shape(const unsigned &x, const unsigned &y, const unsigned &steps);
  boost::shared_ptr<CRndm> random;  // +0x8
  PerlinPtr noise;                  // +0x18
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

class CTerrainGenStep_Edges {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
};

class CTerrainGenStep_Difficulty {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CTerrainDefinitionManager *definitions;  // +0x18
};

class CTerrainGenStep_VariantHints {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  boost::shared_ptr<CRndm> random;  // +0x8
};

class CTerrainGenStep_Corrections {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CTerrainDefinitionManager *definitions;  // +0x18
};

class CTerrainGenStep_GroundTypes {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  const CTerrainDefinitionManager *definitions;  // +0x8
};

class CTerrainGenStep_Treasure {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CSpecialItemManager *items;  // +0x18
};

class CTerrainGenStep_Beautify {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CTerrainDefinitionManager *definitions;  // +0x18
};

// The special tiles, in the order of TerrainDefinitionsSpecial.json.
enum Special {
  kWattleTrees, kTranquilGlade, kGlacier, kShipwreck, kPhaseCrystal, kStickySapPlant, kConsecratedGround,
  kMoabGraveyard, kCaves, kHeliCrash, kBloonchipperBlueprint, kSubmarineAlliance, kEngineerRescue, kEventMission
};

// A special tile to place: on which tiles, how far from the village and how big.
struct SpecialRequest {
  SpecialRequest(int s, std::vector<Point> *t, int first, int last, float w, float h)
      : special(s), tiles(t), distance(first, last), size(w, h) {}
  int special;
  std::vector<Point> *tiles;        // +0x8
  Point distance;                   // +0x10, first and last
  Vec2 size;                        // +0x18
};

class CTerrainGenStep_Specials {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  bool Place(TerrainGrid &grid, const Rect &village, const int &special, std::vector<Point> &tiles,
             const unsigned &start, const unsigned &first, const unsigned &last, const Vec2 &size);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CTerrainDefinitionManager *definitions;  // +0x18
};
