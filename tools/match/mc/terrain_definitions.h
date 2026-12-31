// The terrains and special terrains of the city map, read from Assets/JSON/Terrain. Class names are in the binary,
// member and method names are ours. The other files use the short views in tile.h and terrain_steps.h.
#pragma once
#include <string>
#include <vector>
#include "json_wrapper.h"
#include "json_reader.h"
#include "mc_min.h"

struct BattleSystems;

// A track with its difficulty, or a tower with its price factor.
typedef std::pair<std::string, float> NamedValue;

class CTerrainDefinitionBase {
public:
  CTerrainDefinitionBase(const int &level, int type, const std::vector<std::string> &pictures, const unsigned &item,
                         const int &cashFixed, const int &cashDiff, const int &cashLives, const int &bloonstonesFixed,
                         const float &bloonstonesDiff, const int &bloontonium, const int &xpFixed, const int &xpDiff,
                         bool replayable);
  virtual ~CTerrainDefinitionBase();
  void SetTrackDifficulty(const std::string &track, const float &difficulty);

  int type;                                           // +0x8, a terrain; of a special terrain the one it stands on
  unsigned item;                                      // +0xc, special item
  int level;                                          // +0x10, levelModifier
  std::vector<std::string> pictures;                  // +0x18, mob_variations
  std::vector<NamedValue> tracks;                     // +0x30, by difficulty
  ObfuscatedInt cashFixed, cashDiff, cashLives;       // +0x48
  ObfuscatedInt bloonstonesFixed;                     // +0x78
  ObfuscatedFloat bloonstonesDiff;                    // +0x88
  ObfuscatedInt bloontonium, xpFixed, xpDiff;         // +0x98
  bool replayable;                                    // +0xc8
};

class CSpecialTerrainDefinition : public CTerrainDefinitionBase {
public:
  CSpecialTerrainDefinition(int special, int terrain, const std::string &description, int level, int perMap,
                            const std::vector<std::string> &pictures, const std::vector<std::string> &completedPictures,
                            const unsigned &item, const int &cashFixed, const int &cashDiff, const int &cashLives,
                            const int &bloonstonesFixed, const float &bloonstonesDiff, const int &bloontonium,
                            const int &xpFixed, const int &xpDiff, bool replayable, int listOrder);
  virtual ~CSpecialTerrainDefinition();

  int listOrder;                                      // +0xcc, trackListOrder
  int special;                                        // +0xd0
  std::string description;                            // +0xd8
  int perMap;                                         // +0xf0
  std::vector<std::string> completedPictures;         // +0xf8
};

class CTerrainDefinition : public CTerrainDefinitionBase {
public:
  CTerrainDefinition(int terrain, const std::string &ground, int level, int minimum, int maximum,
                     const std::vector<std::string> &pictures, const unsigned &item, const int &cashFixed,
                     const int &cashDiff, const int &cashLives, const int &bloonstonesFixed, const float &bloonstonesDiff,
                     const int &bloontonium, const int &xpFixed, const int &xpDiff);
  virtual ~CTerrainDefinition();
  void SetTowers(const std::vector<std::string> &disallowed, const std::vector<NamedValue> &favoured);

  int ground;                                         // +0xcc
  int minimum, maximum;                               // +0xd0, how many of them a map has
  std::vector<NamedValue> favoured;                   // +0xd8
  std::vector<std::string> disallowed;                // +0xf0
};

class CTerrainDefinitionManager {
public:
  CTerrainDefinitionManager();
  ~CTerrainDefinitionManager();
  void Load();
  void LoadDefinitionData();
  void LoadSpecialDefinitionData();
  void LoadTowers();
  void LoadTrackDifficulty();
  const CTerrainDefinitionBase *FindByTrack(const std::string &track) const;
  std::vector<const CSpecialTerrainDefinition *> GetSpecials() const;

  BattleSystems *systems;
  CTerrainDefinition *terrains[13];                   // +0x8
  CSpecialTerrainDefinition *specials[15];            // +0x70
  std::vector<unsigned> difficulty;                   // +0xe8, by distance from the village
  int unknown100;
};

int GroundFromName(const std::string &name);              // 0x8615c8
int TerrainTypeFromString(const std::string &name);       // 0x8618ac
std::string TerrainName(const int &terrain);              // 0x8619b4
int SpecialTerrainFromName(const std::string &name);      // 0x861ac4
std::string SpecialTerrainName(const int &special);       // 0x861bcc
unsigned SpecialItemFromName(const std::string &name);    // 0x861cd4
