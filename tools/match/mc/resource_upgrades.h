// Levels of the resource buildings (farms, banks, power). The class names are in the binary.
#pragma once
#include "definition_factory.h"
#include "mc_min.h"

typedef unsigned BuildingId;

struct ResourceUpgradeTier {
  ResourceUpgradeTier(int t, int c, int l, int v, int s, int x) : tier(t), cost(c), requiredLevel(l), value(v), seconds(s), xp(x) {}
  ObfuscatedInt tier, cost, requiredLevel, value, seconds, xp;
};

class CResourceBuildingUpgradeDefinition {
public:
  CResourceBuildingUpgradeDefinition() : building(-1) {}
  CResourceBuildingUpgradeDefinition(std::string i, BuildingId b, std::vector<ResourceUpgradeTier *> t) : id(i), building(b), tiers(t) {}  // 0x6da658
  ~CResourceBuildingUpgradeDefinition() {}
  const ResourceUpgradeTier *FindTier(int tier) const {
    for (size_t i = 0; i < tiers.size(); ++i)
      if (tiers[i]->tier.Get() == tier) return tiers[i];
    return 0;
  }
  std::string id;
  BuildingId building;                        // +0x18
  std::vector<ResourceUpgradeTier *> tiers;   // +0x20
};

class CResourceBuildingUpgradeDefinitionFactory : public CDefinitionFactory<unsigned, CResourceBuildingUpgradeDefinition> {
public:
  CResourceBuildingUpgradeDefinitionFactory(BattleSystems *systems);  // 0x6d9484
  virtual void Load(const std::string &file);                         // 0x6d9518
  const CResourceBuildingUpgradeDefinition *Find(BuildingId id) const {
    boost::unordered_map<unsigned, CResourceBuildingUpgradeDefinition>::const_iterator it = infos.find(id);
    return it == infos.end() ? 0 : &it->second;
  }
};
