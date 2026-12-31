// The tower upgrades that the city can research.
#pragma once
#include <string>
#include <vector>
#include "definition_factory.h"
#include "mc_min.h"

struct TowerUpgradeResearch {
  TowerUpgradeResearch(const std::string &i, int c, int b, int s, int x, int l, const std::vector<std::string> &rb,
                       const std::vector<std::string> &ru, const std::vector<std::string> &rt, const std::vector<std::string> &rp)  // 0x6e1700
      : id(i), cost(c), bloonstoneCost(b), time(s), xpGiven(x), minTownLevel(l), requiresBuilding(rb), requiresUpgrade(ru),
        requiresTerrain(rt), requiresTerrainProperty(rp) {}
  std::string id;
  ObfuscatedInt cost, bloonstoneCost, time, xpGiven, minTownLevel;  // +0x18
  std::vector<std::string> requiresBuilding, requiresUpgrade, requiresTerrain, requiresTerrainProperty;  // +0x68
};

// The class name is a guess.
class CTowerBuildingUpgradeDefinition {
public:
  CTowerBuildingUpgradeDefinition();                                                     // 0x7a38fc
  CTowerBuildingUpgradeDefinition(const std::string &id, const std::vector<TowerUpgradeResearch *> &tiers, unsigned long tower);  // 0x7a3908
  unsigned long TowerType() const { return tower; }
  unsigned long tower;                  // the tower type
  std::string id;                       // +0x8
  TowerUpgradeResearch *tiers[2][4];    // +0x20, by path
};

class CTowerBuildingUpgradeDefinitionFactory : public CDefinitionFactory<std::string, CTowerBuildingUpgradeDefinition> {
public:
  CTowerBuildingUpgradeDefinitionFactory(BattleSystems *systems);  // 0x6dff58
  virtual void Load(const std::string &file);                      // 0x6dff84
};
