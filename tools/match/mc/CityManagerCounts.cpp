// What the city has: counts of buildings and tiles, buildings by tower. Names are ours.
// MATCH 0x71cb54 _ZNK12CCityManager18CountRealBuildingsEv
// MATCH 0x71ced4 _ZNK12CCityManager11LevelOfNextEj
// MATCH 0x71d010 _ZNK12CCityManager19CountTowerBuildingsEv
// MATCH 0x71d2a4 _ZNK12CCityManager12CountByTowerEv
// MATCH 0x71d888 _ZNK12CCityManager16BuildingsByTowerEv
// MATCH 0x71db34 _ZNK12CCityManager16TowersByBuildingEv
// MATCH 0x71e0e8 _ZNK12CCityManager15TowerOfBuildingEv
// MATCH 0x71cca8 _ZNK12CCityManager13CountCategoryE17eBuildingCategory
// MATCH 0x71e248 _ZNK12CCityManager15CountOwnedTilesEv
// MATCH 0x71e6c0 _ZNK12CCityManager18CountOwnedSpecialsEv
// MATCH 0x7221f8 _ZNSt6__ndk16__treeINS_12__value_typeIjmEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x7220e4 _ZNSt6__ndk16__treeINS_12__value_typeImiEENS_19__map_value_compareImS2_NS_4lessImEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x722130 _ZNSt6__ndk16__treeINS_12__value_typeImjEENS_19__map_value_compareImS2_NS_4lessImEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x72217c _ZNSt6__ndk16__treeINS_12__value_typeIjNS_6vectorImNS_9allocatorImEEEEEENS_19__map_value_compareIjS6_NS_4lessIjEELb1EEENS3_IS6_EEE7destroyEPNS_11__tree_nodeIS6_PvEE
// MATCH 0x7226b8 _ZNSt6__ndk16vectorImNS_9allocatorImEEE21__push_back_slow_pathIRKmEEvOT_
#include <map>
#include <set>
#include "buildings.h"
#include "profile.h"
#include "tile.h"
#include "tower_research.h"

// All buildings, without the decorations. One kind of decoration counts too.
int CCityManager::CountRealBuildings() const {
  const MonkeyCityWorld *city = State();
  int n = 0;
  for (size_t i = 0; i < city->buildings.size(); ++i) {
    if (city->buildings[i]->def->category != kBuildingDecorations || city->buildings[i]->def->decorationCategory == 3) ++n;
  }
  for (size_t i = 0; i < city->resources.size(); ++i) {
    if (city->resources[i]->def->category != kBuildingDecorations || city->resources[i]->def->decorationCategory == 3) ++n;
  }
  return n;
}

int CCityManager::CountCategory(eBuildingCategory category) const {
  const MonkeyCityWorld *city = State();
  int n = 0;
  for (size_t i = 0; i < city->buildings.size(); ++i)
    if (city->buildings[i]->def->category == category) ++n;
  for (size_t i = 0; i < city->resources.size(); ++i)
    if (city->resources[i]->def->category == category) ++n;
  return n;
}

// The city level at which one more of the building is allowed.
int CCityManager::LevelOfNext(BuildingId id) const {
  const CBuildingDefinition *def = definitions->Find(id);
  int level = systems->profile->CurrentCity().level.Get();
  if (level < def->minLevel.Get()) return def->minLevel.Get();
  int since = level - def->minLevel.Get();
  int next = def->minLevel.Get();
  if (def->levelsPerExtra.Get() > 0) {
    int rest = since % def->levelsPerExtra.Get();
    int step = def->levelsPerExtra.Get();
    next = level - rest + step;
  }
  return next;
}

typedef boost::unordered_map<BuildingId, CBuildingDefinition> Definitions;

// How many towers the buildings give. A farm gives one if the city also has Micro Agriculture.
int CCityManager::CountTowerBuildings() const {
  const MonkeyCityWorld *city = State();
  int n = 0;
  for (size_t i = 0; i < city->buildings.size(); ++i) {
    Definitions::const_iterator it = definitions->infos.find(city->buildings[i]->id);
    if (it == definitions->infos.end()) continue;
    const CBuildingDefinition *def = &it->second;
    if (def->category == kBuildingTower) ++n;
    if (def->id == GetSpecialBuildingId(kBananaFarm) && CountBuildings(GetSpecialBuildingId(kMicroAgriculture))) ++n;
  }
  for (size_t i = 0; i < city->resources.size(); ++i) {
    Definitions::const_iterator it = definitions->infos.find(city->resources[i]->id);
    if (it == definitions->infos.end()) continue;
    const CBuildingDefinition *def = &it->second;
    if (def->category == kBuildingTower) ++n;
    if (def->id == GetSpecialBuildingId(kBananaFarm) && CountBuildings(GetSpecialBuildingId(kMicroAgriculture))) ++n;
  }
  return n;
}

const unsigned long kNoTower = 1, kFarmTower = 0x4000;

std::map<unsigned long, int> CCityManager::CountByTower() const {
  const MonkeyCityWorld *city = State();
  std::map<unsigned long, int> out;
  for (size_t i = 0; i < city->buildings.size(); ++i) {
    Definitions::const_iterator it = definitions->infos.find(city->buildings[i]->id);
    if (it == definitions->infos.end()) continue;
    const CBuildingDefinition *def = &it->second;
    if (def->kind == kNoTower) continue;
    if (def->kind == kFarmTower && CountBuildings(GetSpecialBuildingId(kMicroAgriculture)) == 0) continue;
    if (out.count(def->kind) != 0)
      ++out[def->kind];
    else
      out.insert(std::make_pair(def->kind, 1));
  }
  for (size_t i = 0; i < city->resources.size(); ++i) {
    Definitions::const_iterator it = definitions->infos.find(city->resources[i]->id);
    if (it == definitions->infos.end()) continue;
    const CBuildingDefinition *def = &it->second;
    if (def->kind == kNoTower) continue;
    if (def->kind == kFarmTower && CountBuildings(GetSpecialBuildingId(kMicroAgriculture)) == 0) continue;
    if (out.count(def->kind) != 0)
      ++out[def->kind];
    else
      out.insert(std::make_pair(def->kind, 1));
  }
  return out;
}

typedef boost::unordered_map<std::string, CTowerBuildingUpgradeDefinition> Towers;

// The building where each tower is researched.
std::map<unsigned long, BuildingId> CCityManager::BuildingsByTower() const {
  std::map<unsigned long, BuildingId> out;
  for (Definitions::const_iterator it = definitions->infos.begin(); it != definitions->infos.end(); ++it) {
    const CBuildingDefinition &def = it->second;
    for (int i = 0; i < def.TowerNameCount(); ++i) {
      std::string name = def.GetTowerName(i);
      Towers::const_iterator tower = systems->cityManager->towerUpgrades->infos.find(name);
      if (tower != systems->cityManager->towerUpgrades->infos.end() && def.displayCategory == kBuildingUpgrade)
        out.insert(std::make_pair(tower->second.tower, def.id));
    }
  }
  return out;
}

std::map<BuildingId, std::vector<unsigned long> > CCityManager::TowersByBuilding() const {
  std::map<BuildingId, std::vector<unsigned long> > out;
  for (Definitions::const_iterator it = definitions->infos.begin(); it != definitions->infos.end(); ++it) {
    const CBuildingDefinition &def = it->second;
    std::vector<unsigned long> towers;
    for (int i = 0; i < def.TowerNameCount(); ++i) {
      std::string name = def.GetTowerName(i);
      Towers::const_iterator tower = systems->cityManager->towerUpgrades->infos.find(name);
      if (tower != systems->cityManager->towerUpgrades->infos.end() && def.displayCategory == kBuildingUpgrade)
        towers.push_back(tower->second.tower);
    }
    out.insert(std::pair<const BuildingId, std::vector<unsigned long> >(def.id, towers));
  }
  return out;
}

std::map<BuildingId, unsigned long> CCityManager::TowerOfBuilding() const {
  std::map<BuildingId, unsigned long> out;
  for (Definitions::const_iterator it = definitions->infos.begin(); it != definitions->infos.end(); ++it)
    if (it->second.kind != kNoTower) out[it->second.id] = it->second.kind;
  return out;
}

unsigned CCityManager::CountOwnedTiles() const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return 0;
  return OwnedTiles().size();
}

int CCityManager::CountOwnedSpecials() const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return 0;
  int n = 0;
  for (std::vector<int>::const_iterator it = OwnedTiles().begin(); it != OwnedTiles().end(); ++it) {
    CTile *tile = city->GetTile(CVec2i(*it % city->Width(), *it / city->Width()));
    if (tile && tile->HasSpecial()) ++n;
  }
  return n;
}
