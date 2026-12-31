// City buildings and CCityManager. Class name from the binary, offsets from the
// disassembly, member names ours.
#pragma once
#include <string>
#include <vector>
#include <map>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/unordered_map.hpp>
#include <boost/weak_ptr.hpp>
#include "game_event.h"
#include "targeting_filter.h"
#include "tile.h"
#include "tower_modifiers.h"

typedef unsigned BuildingId;   // FNV-1a hash of the building's name

class CTileGrid;

struct UpgradeResearch {
  char pad0[0x18];
  ObfuscatedInt cash;                   // +0x18
  ObfuscatedInt bloonstones;            // +0x28
  char pad38[0x10];
  ObfuscatedInt xp;                     // +0x48
  ObfuscatedInt minLevel;               // +0x58
  std::vector<std::string> buildings;   // +0x68, all must be built
};

struct TowerUpgrades {
  unsigned long Id() const { return id; }
  unsigned long id;                     // the tower type
  std::string name;                     // +0x8
  const UpgradeResearch *upgrades[2][4];  // +0x20
};

enum eBuildingCategory {
  kBuildingNoCategory = -1,
  kBuildingTower, kBuildingUpgrade, kBuildingSpecial, kBuildingPVP, kBuildingResource, kBuildingDecorations,
  kBuildingCategoryCount
};
enum eSpecialTerrainType { kNoSpecialTerrain = -1 };
enum eDecorationCategory { kNoDecoration = -1, kDecorationCategoryCount = 5 };
eBuildingCategory BuildingCategoryFromString(std::string name);      // 0x7877b8
eDecorationCategory DecorationCategoryFromString(std::string name);  // 0x787be4
std::string BuildingCategoryName(eBuildingCategory category);        // 0x787ad8
std::string DecorationCategoryName(eDecorationCategory category);    // 0x788074

// One building of BuildingData*.json. The class name is in the binary.
struct CBuildingDefinition {
  CBuildingDefinition();                        // 0x786304
  int RequirementCount() const;                 // 0x787520
  std::string GetRequirement(int i) const;      // 0x78753c
  bool AllowsTile(const CTile *tile) const;     // 0x786c44
  bool HasTerrain(const CTile *tile, CTileGrid *const &grid) const;  // 0x786f60, stands on or near a terrain of the list; false for an empty list
  int TowerNameCount() const;                   // 0x7873f4
  std::string GetTowerName(int i) const;        // 0x787410
  int TerrainCount() const;                     // 0x78764c
  std::string GetTerrain(int i) const;          // 0x787668
  BuildingId id;
  std::string name;              // +0x8
  unsigned long kind;            // +0x20, one bit per kind; the tower type for tower buildings
  std::string spawnMonkey;       // +0x28
  std::string aircraft;          // +0x40, flies around the building
  bool aircraftParticles;        // +0x58
  float aircraftSpeed;           // +0x5c
  ObfuscatedInt cash;            // +0x60
  ObfuscatedInt bloonstones;     // +0x70
  std::string productId;         // +0x80, only for sale in the store
  std::string requiredEvent;     // +0x98
  ObfuscatedInt repairMinutes;   // +0xb0, also the time to build
  ObfuscatedInt minLevel;        // +0xc0
  ObfuscatedInt maxCount;        // +0xd0, negative = no limit
  ObfuscatedInt levelsPerExtra;  // +0xe0
  ObfuscatedInt power;           // +0xf0
  ObfuscatedInt xp;              // +0x100
  ObfuscatedInt towers;          // +0x110, how many towers it gives in battles
  Vec2 footprint;                // +0x120, cells
  std::vector<std::string> terrain;          // +0x128, must be near
  std::vector<std::string> disallowTerrain;  // +0x140
  std::vector<std::string> requirements;     // +0x158, buildings
  std::vector<std::string> towerNames;       // +0x170, for category 1
  std::vector<std::string> buildingUpgrades;  // +0x188
  std::vector<eSpecialTerrainType> specialItems;  // +0x1a0, a tile with each of these special terrains
  int category;                  // +0x1b8, 0 = gives towers, 1 = towers are researched here
  int displayCategory;           // +0x1bc
  int decorationCategory;        // +0x1c0
  std::string graphic;           // +0x1c8, a format with the level
  std::string sound;             // +0x1e0
  bool canBuild, canStore, isPath;  // +0x1f8
  int forcedConfiguration;       // +0x1fc
  bool forceNoFlip, isFence, isWall, canBeStackedOn, canStackOn, hasRiverConfig;  // +0x200
  unsigned char orientations;    // +0x206, bits
  std::string particles;         // +0x208
  bool priority;                 // +0x220
};

// Why a building can't be placed. Zero = it can.
enum BuildBlocker {
  kNeedsSpecialItem = 1, kNeedsLevel = 2, kNeedsBuilding = 4, kLimitReached = 8,
  kNeedsCash = 0x10, kNeedsBloonstones = 0x20, kNeedsPower = 0x40,
};

BuildingId HashBuildingId(const std::string &name);   // 0x788180

struct Building {
  CBuildingDefinition *def;
  unsigned long lastCollected;   // +0x8, seconds
  unsigned long start, end;       // +0x10, seconds
  BuildingId id;                 // +0x20
  char pad24[7];
  signed char level;             // +0x2b
  struct { unsigned char path : 4, tier : 4; } research;  // +0x2c
  unsigned char built : 1, damaged : 1, improving : 1, researching : 1, upgrading : 1,
      abducted : 1;              // +0x2d, improving = a resource upgrade runs, abducted = Monkeys from Space
};

class CBuildingTimer {
public:
  long GetRemaining() const;
  void Reset(int elapsed, int length);
  char pad0[0x108];
  Building *building;            // +0x108
  char pad110[0x10];
  unsigned long endTime;         // +0x120, seconds
  int duration;                  // +0x128
};

struct TimerEntry {
  boost::shared_ptr<CBuildingTimer> timer;
  boost::function<void()> onDone;  // +0x10
};

struct CityState {
  boost::shared_ptr<CBuildingTimer> FindTimer(const Building *b) const;
  Building *FindBuildingById(BuildingId id) const;
  void RemoveTimer(const Building *b);
  char pad0[0x10];
  std::vector<int> ownedTiles;                         // +0x10
  char pad28[0xe8];
  std::vector<boost::shared_ptr<Building> > buildings; // +0x110
  std::vector<boost::shared_ptr<Building> > resources; // +0x128
  char pad140[0x78];
  std::vector<TimerEntry> timers;                      // +0x1b8
};

struct BuildingDefinitions {
  const CBuildingDefinition *Find(BuildingId id) const {
    boost::unordered_map<BuildingId, CBuildingDefinition>::const_iterator it = map.find(id);
    return it == map.end() ? 0 : &it->second;
  }
  char pad0[0x10];
  boost::unordered_map<BuildingId, CBuildingDefinition> map;  // +0x10
};

const BuildingId &GetSpecialBuildingId(const int &which);     // 0x7881b4

// Timers of the current city. The complete functions run when a timer has ended.
void BreakBuilding(GameSystems &systems, Building *b);              // 0x77e580
void CompleteTimer(GameSystems &systems, Building *b);        // 0x77c630
void StartTowerResearch(GameSystems &systems, Building *b, int path, int tier,
                        unsigned long start, unsigned long end);    // 0x77fffc
void AddTimer(GameSystems &systems, Building *b, unsigned long start, unsigned long end, bool show);  // 0x77e638
void CompleteConstruction(GameSystems &systems, const Building *b);   // 0x77c6a8
void CompleteRepair(GameSystems &systems, const Building *b);         // 0x77c904
void CompleteUpgrade(GameSystems &systems, const Building *b);        // 0x77cbf8
void CompleteMove(GameSystems &systems, const Building *b);           // 0x77cf2c
void CompleteTowerResearch(GameSystems &systems, Building *b);        // 0x77d248
void SaveBuildingTimer(GameSystems &systems, Building *b, CityState *city, int why);  // 0x77d770

// What a special item does to some of the towers.
struct ItemModifier {
  ItemModifier(const TowerModifier &m, const CTowerTargetingFilter &f) : modifier(m), filter(f) {}
  TowerModifier modifier;
  CTowerTargetingFilter filter;                        // +0x1b0
};
// What it does to the city.
struct ItemEffect {
  ItemEffect() : amount(0), detail("") {}              // 0x76bfa0
  std::string bonus;                                   // what it changes
  ObfuscatedFloat amount;                              // +0x18
  std::string detail;                                  // +0x28, a building, or empty
};
// A special item. One bit per item in CCity::items.
struct SpecialItem {
  SpecialItem() : textType(0), start(0) {}
  unsigned bit;
  std::string name;                                    // +0x8
  int textType;                                        // +0x20
  int weight;                                          // +0x24, chance to be in a chest, -1 = never
  int start;                                           // +0x28, sum of the weights before it
  int lastCity;                                        // +0x2c, not in later cities
  bool hideUntilOwned;                                 // +0x30
  ItemEffect effect;                                   // +0x38
  std::string rules;                                   // +0x78, JSON members for Rules
  std::string setup;                                   // +0x90, and for Setup
  std::vector<ItemModifier> towers;                    // +0xa8
};
unsigned SpecialItemFromName(const std::string &name);  // 0x861cd4, 0 = unknown

struct SpecialMission;

struct CSpecialItemManager {
  std::vector<SpecialItem *> GetItems() const { return items; }
  SpecialItem *Find(unsigned bit) const {
    for (size_t i = 0; i < items.size(); ++i)
      if (items[i]->bit == bit) return items[i];
    return 0;
  }
  SpecialItem *PickRandomItem(int chest);              // 0x76bab8
  CSpecialItemManager(GameSystems *systems);           // 0x76a05c
  ~CSpecialItemManager();                              // 0x76a44c
  SpecialItem *GetItem(unsigned bit) const;            // 0x76ba74
  void LoadDefinitionData();                           // 0x76a4d0
  struct ChestItem {
    ChestItem(int i, int n) : item(i), count(n) {}
    int item, count;
  };
  std::vector<ChestItem> chestItems;                    // item and a count, use not traced
  std::vector<SpecialItem *> items;                    // +0x18
  GameSystems *systems;                                // +0x30
  float Get(const std::string &name, const std::string &detail) const;  // 0x76bd94
};

enum MissionId { kNoMission = -1 };
struct SpecialMissions;

class CCityManager {
public:
  bool OwnsTile(int id) const;
  void AddOwnedTile(int id);
  int CountBuiltBuildings(BuildingId id) const;
  int CountBuildings(BuildingId id) const;
  void CountBananaBarns();
  int MaxAllowed(BuildingId id, int cityLevel) const;
  unsigned GetBuildBlockers(const BuildingId &id) const;
  int OwnsSpecialItem(int id) const;                   // 0x715b3c
  void AddPowerUsed(const Building &b);
  int GetCashCapacity() const;
  const TowerUpgrades *FindTower(const std::string &name) const;       // 0x714128
  const CBuildingDefinition *FindDefinition(BuildingId id) const;
  void SetBuildingLevel(BuildingId id, int level);     // 0x7180b0
  void BreakBuildings(unsigned damage);                // 0x71ac10
  void UpdateAfterBattle();                            // 0x71f9d4
  void AddBuildingEffects(const Building *b);          // 0x719050
  void FinishResourceUpgrade(Building *b);             // 0x7194d0
  std::map<unsigned long, BuildingId> BuildingsByTower() const;

  CityState *State() const { return state.lock().get(); }
  std::vector<int> &OwnedTiles() const { return state.lock()->ownedTiles; }

  // The battle that was chosen on the map.
  void SetTrack(std::string name) { track = name; }
  std::string GetTrack() const { return track; }
  bool IsBossBattle() const {
    switch (battleMode) {
      case 0x10000: case 0x20000: case 0x40000: case 0x80000: return true;
      default: return false;
    }
  }
  const SpecialMission *FindMission(int special) const;                // 0x71cac0

  GameSystems *systems;
  char pad8[0x78];
  unsigned chestItem;                                  // +0x80, item of the reward that starts at +0x10
  char pad84[0x34];
  const SpecialMission *mission;                       // +0xb8, used once
  char padc0[0x18];
  int battleSource;                                    // +0xd8, BattleSource
  GridPoint position;                                  // +0xdc
  std::string track;                                   // +0xe8
  float trackDifficulty;                               // +0x100
  int captureTier;                                     // +0x104
  int battlePick;                                      // +0x108
  char pad10c[8];
  int beaconTheme;                                     // +0x114
  char pad118[0x3c];
  bool endless, endless2;                              // +0x154
  int battleMode;                                      // +0x158, 1 or a boss
  boost::weak_ptr<CityState> state;                    // +0x160
  char pad170[0x10];
  BuildingDefinitions *definitions;                    // +0x180
  char pad188[0x38];
  SpecialMissions *missions;                           // +0x1c0
  char pad1c8[0x48];
  ObfuscatedInt powerUsed;                             // +0x210
  ObfuscatedInt powerCapacity;                         // +0x220
  ObfuscatedInt cashCapacity;                          // +0x230
  ObfuscatedInt bloontoniumCapacity;                   // +0x240
  ObfuscatedInt bananaBarns;                           // +0x250
};
