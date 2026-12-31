// Lookups between buildings, towers and upgrades. Names are ours.
// MATCH 0x7155d8 _ZNK12CCityManager14FindDefinitionEj
// MATCH 0x71df88 _ZNK12CCityManager16BuildingsByTowerEv
// MATCH 0x787410 _ZNK19CBuildingDefinition12GetTowerNameEi
// MATCH 0x7e94bc _ZNK12CCityProfile17CountUpgradesFromERKmi
// MATCH 0x7e9574 _ZNK12CCityProfile14HighestUpgradeERKm
#include "buildings.h"
#include "profile.h"

const unsigned long kNoTower = 1;

std::string CBuildingDefinition::GetTowerName(int i) const {
  if (i < 0 || i >= (int)towerNames.size()) return "NONE";
  return towerNames[i];
}

const CBuildingDefinition *CCityManager::FindDefinition(BuildingId id) const { return definitions->Find(id); }

// The building that gives each tower type.
std::map<unsigned long, BuildingId> CCityManager::BuildingsByTower() const {
  std::map<unsigned long, BuildingId> out;
  boost::unordered_map<BuildingId, CBuildingDefinition>::const_iterator it = definitions->infos.begin();
  for (; it != definitions->infos.end(); ++it) {
    unsigned long kind = it->second.kind;
    BuildingId id = it->second.id;
    if (kind != kNoTower) out[kind] = id;
  }
  return out;
}

// On how many paths the city owns the upgrades up to this level.
int CCityProfile::CountUpgradesFrom(const unsigned long &tower, int level) const {
  std::map<unsigned long, std::vector<int> >::const_iterator it = ownedUpgrades.find(tower);
  int n = 0;
  if (it != ownedUpgrades.end())
    for (unsigned i = 0; i < it->second.size(); ++i)
      if (it->second[i] >= level) ++n;
  return n;
}

int CCityProfile::HighestUpgrade(const unsigned long &tower) const {
  std::map<unsigned long, std::vector<int> >::const_iterator it = ownedUpgrades.find(tower);
  int best = 0;
  if (it != ownedUpgrades.end())
    for (unsigned i = 0; i < it->second.size(); ++i) best = std::max(it->second[i] + 1, best);
  return best;
}
