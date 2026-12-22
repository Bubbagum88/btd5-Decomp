// The player's profile and the cities in it. CCity is in the binary, member names
// are ours.
#pragma once
#include <map>
#include <vector>
#include "game_event.h"

class CCity {
public:
  void AddCash(unsigned long amount);
  bool SpendCash(unsigned amount);
  void AddBloontonium(unsigned amount);
  bool IsTowerUpgradeOwned(const unsigned long &tower, unsigned path, int level) const;
  GameSystems *systems;
  Profile *profile;
  char pad10[0x20];
  ObfuscatedUInt level;           // +0x30
  char pad40[0x118];
  std::map<unsigned long, std::vector<int> > ownedUpgrades;  // +0x158, tower -> level per path
  char pad170[0x60];
  ObfuscatedU64 cash;             // +0x1d0
  ObfuscatedU64 bloontonium;      // +0x1f0
  char pad210[0xd8];
};

struct Profile {
  CCity &CurrentCity() { return cities[currentCity]; }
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
  CCity *cities;                  // +0x1f8
  char pad200[0x10];
  int currentCity;                // +0x210
  char pad214[0x34];
  ObfuscatedU64 bloonstones;      // +0x248
  char pad268[0x318];
  long bloonstonesEarned;         // +0x580
  unsigned long bloontoniumEarned;  // +0x588
  char pad590[0x3c8];
  ObfuscatedInt knowledgePoints[1];  // +0x958, one per kind, length not known
};
