// The player's profile and the cities in it. CCity is in the binary, member names
// are ours.
#pragma once
#include <map>
#include <vector>
#include "game_event.h"
#include "tile.h"

// A value with an upper limit; Add returns what did not fit.
class CappedCounter {
public:
  double Add(const double &amount);
  ObfuscatedDouble value;
  ObfuscatedDouble floor;         // +0x20, the limit before this one
  ObfuscatedDouble limit;         // +0x40
};

class CCity {
public:
  void StartMVMBattle(GridPoint tile, int round, int rounds);   // 0x7ea1fc
  bool AddXP(const float &amount, const std::string &reason);
  float XPForLevel(unsigned l) const { return l < levelXP.size() ? levelXP[l].Get() : 1e37f; }
  void AddCash(unsigned long amount);
  bool SpendCash(unsigned amount, const std::string &reason);
  void AddBloontonium(unsigned amount);
  bool SpendHonor(unsigned amount);
  bool HasItem(unsigned bit) const { return (items & bit) != 0; }
  void AddHonor(unsigned amount);
  bool IsTowerUpgradeOwned(const unsigned long &tower, unsigned path, int level) const;
  int CountUpgradesFrom(const unsigned long &tower, int level) const;
  int HighestUpgrade(const unsigned long &tower) const;         // 0x7e9574, 1 = the first
  GameSystems *systems;
  Profile *profile;
  char pad10[0x20];
  ObfuscatedUInt level;           // +0x30
  CappedCounter xp;               // +0x40, limit = XP for the next level
  ObfuscatedInt xpDebt;           // +0xa0, paid off before XP counts
  char padb0[0x60];
  std::vector<ObfuscatedU64> levelXP;           // +0x110, by level
  std::vector<ObfuscatedU64> levelCash;         // +0x128, level-up rewards
  std::vector<ObfuscatedU64> levelBloonstones;  // +0x140
  std::map<unsigned long, std::vector<int> > ownedUpgrades;  // +0x158, tower -> level per path
  char pad170[0x60];
  ObfuscatedU64 cash;             // +0x1d0
  ObfuscatedU64 bloontonium;      // +0x1f0
  ObfuscatedU64 honor;            // +0x210
  ObfuscatedInt bloonResearch;    // +0x230, finished levels
  unsigned items;                 // +0x240, one bit per special item
  char pad244[0x1c];
  bool mvmStarted;                // +0x260
  GridPoint mvmTile;              // +0x264
  int mvmRound, mvmRounds;        // +0x26c
  char pad274[0x74];
};

struct Profile {
  CCity &CurrentCity() { return cities[currentCity]; }
  int CityLevel() {
    if (cities.size() == 0) return 0;
    return CurrentCity().level.Get();
  }
  int GetKnowledgeRank(unsigned kind) const;
  int RankForPoints(int points) const;
  void AddBloonstones(const long &n);
  void Save(bool now);            // 0x7fe564
  unsigned GetStoredBuildingCount(unsigned id) const;
  char pad0[0x80];
  GameSystems *systems;           // +0x80
  char pad88[0xf0];
  std::map<unsigned, ObfuscatedUInt> storedBuildings;  // +0x178
  char pad190[0x68];
  std::vector<CCity> cities;      // +0x1f8
  int currentCity;                // +0x210
  char pad214[0x34];
  ObfuscatedU64 bloonstones;      // +0x248
  char pad268[0x318];
  long bloonstonesEarned;         // +0x580
  unsigned long bloontoniumEarned;  // +0x588
  unsigned long honorEarned;      // +0x590
  char pad598[0x88];
  bool seenMOAB, seenBFB, seenZOMG, seenDDT;  // +0x620, already met in a tile's rounds
  char pad624[0x334];
  union {
    ObfuscatedInt knowledgePoints[1];  // +0x958, one per kind, length not known
    struct {
      char pad958[0x238];
      ObfuscatedInt packs;        // +0xb90, Monkey Knowledge packs
      ObfuscatedInt ancientPacks; // +0xba0
      char padbb0[0x28];
      ObfuscatedFloat bossHealth; // +0xbd8, 0 = the normal health of that round
      ObfuscatedInt bossRound;    // +0xbe8, where the next boss battle starts
      char padbf8[0x38];
    };
  };
  bool xpEnabled;                 // +0xc30, nothing earns XP while it is false
};
