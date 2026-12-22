// City buildings and CCityManager. Class name from the binary, offsets from the
// disassembly, member names ours.
#pragma once
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/unordered_map.hpp>
#include <boost/weak_ptr.hpp>
#include "game_event.h"

typedef unsigned BuildingId;   // FNV-1a hash of the building's name

struct BuildingDefinition {
  int RequirementCount() const;                 // 0x787520
  std::string GetRequirement(int i) const;      // 0x78753c
  BuildingId id;
  char pad4[0x1c];
  unsigned long kind;            // +0x20, one bit per kind
  char pad28[0x38];
  ObfuscatedInt cash;            // +0x60
  ObfuscatedInt bloonstones;     // +0x70
  char pad80[0x30];
  ObfuscatedInt repairMinutes;   // +0xb0
  ObfuscatedInt minLevel;        // +0xc0
  ObfuscatedInt maxCount;        // +0xd0, negative = no limit
  ObfuscatedInt levelsPerExtra;  // +0xe0
  ObfuscatedInt power;           // +0xf0
  char pad100[0xa0];
  std::vector<int> specialItems; // +0x1a0
};

// Why a building can't be placed. Zero = it can.
enum BuildBlocker {
  kNeedsSpecialItem = 1, kNeedsLevel = 2, kNeedsBuilding = 4, kLimitReached = 8,
  kNeedsCash = 0x10, kNeedsBloonstones = 0x20, kNeedsPower = 0x40,
};

BuildingId HashBuildingId(const std::string &name);   // 0x788180

struct Building {
  BuildingDefinition *def;
  char pad8[8];
  unsigned long start, end;      // +0x10, seconds
  BuildingId id;                 // +0x20
  char pad24[9];
  unsigned char built : 1, damaged : 1, moving : 1, researching : 1, upgrading : 1;  // +0x2d
};

struct CityState {
  Building *FindBuildingById(BuildingId id) const;
  char pad0[0x10];
  std::vector<int> ownedTiles;                         // +0x10
  char pad28[0xe8];
  std::vector<boost::shared_ptr<Building> > buildings; // +0x110
  std::vector<boost::shared_ptr<Building> > resources; // +0x128
};

struct BuildingDefinitions {
  const BuildingDefinition *Find(BuildingId id) const {
    boost::unordered_map<BuildingId, BuildingDefinition>::const_iterator it = map.find(id);
    return it == map.end() ? 0 : &it->second;
  }
  char pad0[0x10];
  boost::unordered_map<BuildingId, BuildingDefinition> map;  // +0x10
};

const BuildingId &GetSpecialBuildingId(const int &which);     // 0x7881b4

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
  char pad10[0x20];
};

// Owner of the running timers.
class TimerManager {
public:
  boost::shared_ptr<CBuildingTimer> FindTimer(const Building *b) const;
  void Break(Building *b);
  void CompleteTimer(const Building *b);
  void AddTimer(Building *b, unsigned long start, unsigned long end, bool show);  // 0x77e638
  void CompleteConstruction();   // 0x77c6a8
  void CompleteRepair();         // 0x77c904
  void CompleteUpgrade();        // 0x77cbf8
  void CompleteMove();           // 0x77cf2c
  void CompleteTowerResearch();  // 0x77d248
  char pad0[0xc8];
  EventBus *bus;                 // +0xc8
  char padd0[0xd8];
  Profile *profile;              // +0x1a8
  char pad1b0[8];
  std::vector<TimerEntry> timers;  // +0x1b8
};

struct CityModifiers {
  float Get(const std::string &name, const std::string &detail) const;  // 0x76bd94
};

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

  CityState *State() const { return state.lock().get(); }
  std::vector<int> &OwnedTiles() const { return state.lock()->ownedTiles; }

  GameSystems *systems;
  char pad8[0x158];
  boost::weak_ptr<CityState> state;                    // +0x160
  char pad170[0x10];
  BuildingDefinitions *definitions;                    // +0x180
  char pad188[0x88];
  ObfuscatedInt powerUsed;                             // +0x210
  ObfuscatedInt powerCapacity;                         // +0x220
  ObfuscatedInt cashCapacity;                          // +0x230
  ObfuscatedInt bloontoniumCapacity;                   // +0x240
  ObfuscatedInt bananaBarns;                           // +0x250
};
