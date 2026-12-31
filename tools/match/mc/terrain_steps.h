// The steps that build a city map, in the order they run. Class names are in the
// binary; offsets from the disassembly, other names ours.
#pragma once
#include <string>
#include <boost/make_shared.hpp>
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
class ITerrainGenStep {
public:
  virtual ~ITerrainGenStep() {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city) = 0;
};

class CTerrainGenStep_Grass : public ITerrainGenStep {
public:
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
};

class CTerrainGenStep_River : public ITerrainGenStep {
public:
  CTerrainGenStep_River(const int &seed) : margin(1), random(boost::make_shared<CRndm>(seed)) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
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

class CTerrainGenStep_Forest : public ITerrainGenStep {
public:
  CTerrainGenStep_Forest(const int &seed) : noise(boost::make_shared<Perlin>(2, seed, 0.5)) { noise->SetScale(3.5, 3.5); }
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  PerlinPtr noise;                  // +0x8
};

class CTerrainGenStep_Hills : public ITerrainGenStep {
public:
  CTerrainGenStep_Hills(PerlinPtr n) : noise(n) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  PerlinPtr noise;                  // +0x8
};

class CTerrainGenStep_Jungle : public ITerrainGenStep {
public:
  CTerrainGenStep_Jungle(const int &seed) : noise(boost::make_shared<Perlin>(3, seed, 0.5)) { noise->SetScale(7, 7); }
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  PerlinPtr noise;                  // +0x8
};

class CTerrainGenStep_Lakes : public ITerrainGenStep {
public:
  CTerrainGenStep_Lakes(PerlinPtr n, const int &seed) : random(boost::make_shared<CRndm>(seed)), noise(n) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  std::vector<Point> Shape(const unsigned &x, const unsigned &y, const unsigned &steps);
  boost::shared_ptr<CRndm> random;  // +0x8
  PerlinPtr noise;                  // +0x18
};

class CTerrainGenStep_Desert : public ITerrainGenStep {
public:
  CTerrainGenStep_Desert(PerlinPtr n, const int &seed) : mainNoise(n), desertNoise(boost::make_shared<Perlin>(2, seed, 0.5)) {
    desertNoise->SetScale(4.5, 4.5);
  }
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  PerlinPtr mainNoise;              // +0x8
  PerlinPtr desertNoise;            // +0x18
};

class CTerrainGenStep_Snow : public ITerrainGenStep {
public:
  CTerrainGenStep_Snow(const int &seed) : random(boost::make_shared<CRndm>(seed)) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  boost::shared_ptr<CRndm> random;  // +0x8
};

class CTerrainGenStep_Edges : public ITerrainGenStep {
public:
  CTerrainGenStep_Edges(const CTerrainDefinitionManager *d) : definitions(d) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  const CTerrainDefinitionManager *definitions;  // +0x8, not used
};

class CTerrainGenStep_Difficulty : public ITerrainGenStep {
public:
  CTerrainGenStep_Difficulty(const int &seed, const CTerrainDefinitionManager *d)
      : random(boost::make_shared<CRndm>(seed)), definitions(d) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CTerrainDefinitionManager *definitions;  // +0x18
};

class CTerrainGenStep_VariantHints : public ITerrainGenStep {
public:
  CTerrainGenStep_VariantHints(const int &seed) : random(boost::make_shared<CRndm>(seed)) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  boost::shared_ptr<CRndm> random;  // +0x8
};

class CTerrainGenStep_Corrections : public ITerrainGenStep {
public:
  CTerrainGenStep_Corrections(const int &seed, const CTerrainDefinitionManager *d)
      : random(boost::make_shared<CRndm>(seed)), definitions(d) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CTerrainDefinitionManager *definitions;  // +0x18
};

class CTerrainGenStep_GroundTypes : public ITerrainGenStep {
public:
  CTerrainGenStep_GroundTypes(const CTerrainDefinitionManager *d) : definitions(d) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  const CTerrainDefinitionManager *definitions;  // +0x8
};

class CTerrainGenStep_Treasure : public ITerrainGenStep {
public:
  CTerrainGenStep_Treasure(const int &seed, const CSpecialItemManager *i)
      : random(boost::make_shared<CRndm>(seed)), items(i) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CSpecialItemManager *items;  // +0x18
};

class CTerrainGenStep_Beautify : public ITerrainGenStep {
public:
  CTerrainGenStep_Beautify(const int &seed, const CTerrainDefinitionManager *d)
      : random(boost::make_shared<CRndm>(seed)), definitions(d) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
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
  CVec2 size;                        // +0x18
};

class CTerrainGenStep_Specials : public ITerrainGenStep {
public:
  CTerrainGenStep_Specials(const int &seed, const CTerrainDefinitionManager *d)
      : random(boost::make_shared<CRndm>(seed)), definitions(d) {}
  virtual bool Run(TerrainGrid &grid, const Rect &village, unsigned city);
  bool Place(TerrainGrid &grid, const Rect &village, const int &special, std::vector<Point> &tiles,
             const unsigned &start, const unsigned &first, const unsigned &last, const CVec2 &size);
  boost::shared_ptr<CRndm> random;  // +0x8
  const CTerrainDefinitionManager *definitions;  // +0x18
};

class CTerrainGenerator {
public:
  bool Generate(TerrainGrid &grid, const Rect &village, const unsigned &seed, unsigned city);
  CTerrainDefinitionManager *definitions;
  CSpecialItemManager *items;
};
