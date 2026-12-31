// What a building gives the city, and what happens when it is taken away or broken.
// MATCH 0x71b03c _ZN12CCityManager20BreakRandomBuildingsEi
// MATCH 0x719050 _ZN12CCityManager18AddBuildingEffectsEPK13CBuildingData
// MATCH 0x71894c _ZN12CCityManager21RemoveBuildingEffectsEPK13CBuildingData
// MATCH 0x71ac10 _ZN12CCityManager14BreakBuildingsEi
// MATCH 0x711ae8 _ZNSt6__ndk124uniform_int_distributionIlEclINS_12__rs_defaultEEElRT_RKNS1_10param_typeE
// MATCH 0x72281c _ZNSt6__ndk16vectorIP13CBuildingDataNS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
#include <algorithm>
#include "constants/game_constants.h"
#include "buildings.h"
#include "resource_upgrades.h"

void CCityManager::AddBuildingEffects(const CBuildingData *b) {
  BuildingId id = b->id;
  int level = b->level;
  if (id == GetSpecialBuildingId(kBloonInflationFactory)) {
    bloontoniumCapacity += kBloontoniumPerStorage.Get();
    return;
  }
  const CResourceBuildingUpgradeDefinition *def = resourceUpgrades->Find(id);
  if (!def) return;
  if (id == GetSpecialBuildingId(kWindmill) || id == GetSpecialBuildingId(kWatermill)) {
    powerCapacity += def->FindTier(level)->value.Get();
  } else if (id == GetSpecialBuildingId(kMonkeyBank)) {
    cashCapacity += def->FindTier(level)->value.Get();
  }
}

void CCityManager::RemoveBuildingEffects(const CBuildingData *b) {
  const CBuildingDefinition *info = b->def;
  BuildingId id = b->id;
  int level = b->level;
  powerUsed -= info->power.Get();
  if (info->power.Get() > 0) systems->bus->Send(new CPowerUpdated);
  if (!b->built) return;
  if (id == GetSpecialBuildingId(kBloonInflationFactory)) {
    bloontoniumCapacity -= kBloontoniumPerStorage.Get();
    return;
  }
  const CResourceBuildingUpgradeDefinition *def = resourceUpgrades->Find(id);
  if (!def) return;
  if (id == GetSpecialBuildingId(kWindmill) || id == GetSpecialBuildingId(kWatermill)) {
    powerCapacity -= def->FindTier(level)->value.Get();
    systems->bus->Send(new CPowerUpdated);
  } else if (id == GetSpecialBuildingId(kMonkeyBank)) {
    cashCapacity -= def->FindTier(level)->value.Get();
  }
}

// A lost battle: breaks buildings in a random order until their price covers the damage.
void CCityManager::BreakBuildings(int damage) {
  const MonkeyCityWorld *city = State();
  std::vector<CBuildingData *> targets;
  for (unsigned i = 0; i < city->buildings.size(); ++i) {
    const CBuildingDefinition *def = definitions->Find(city->buildings[i]->id);
    if (!def || def->category != 0) continue;
    const CBuildingData &b = *city->buildings[i];
    if (b.built && !b.damaged && !b.abducted) targets.push_back(city->buildings[i].get());
  }
  for (unsigned i = 0; i < city->resources.size(); ++i) {
    const CBuildingDefinition *def = definitions->Find(city->resources[i]->id);
    if (!def || def->category != 0) continue;
    const CBuildingData &b = *city->resources[i];
    if (b.built && !b.damaged) targets.push_back(city->resources[i].get());
  }
  if (targets.empty()) return;
  std::random_shuffle(targets.begin(), targets.end());
  for (unsigned i = 0; i < targets.size() && damage > 0; ++i) {
    int cash = targets[i]->def->cash.Get();
    BreakBuilding(*systems, targets[i]);
    damage -= cash;
  }
}

// The same with a number of buildings.
void CCityManager::BreakRandomBuildings(int count) {
  const MonkeyCityWorld *city = State();
  std::vector<CBuildingData *> targets;
  for (unsigned i = 0; i < city->buildings.size(); ++i) {
    const CBuildingDefinition *def = definitions->Find(city->buildings[i]->id);
    if (!def || def->category != 0) continue;
    const CBuildingData &b = *city->buildings[i];
    if (b.built && !b.damaged && !b.abducted) targets.push_back(city->buildings[i].get());
  }
  for (unsigned i = 0; i < city->resources.size(); ++i) {
    const CBuildingDefinition *def = definitions->Find(city->resources[i]->id);
    if (!def || def->category != 0) continue;
    const CBuildingData &b = *city->resources[i];
    if (b.built && !b.damaged) targets.push_back(city->resources[i].get());
  }
  if (targets.empty()) return;
  std::random_shuffle(targets.begin(), targets.end());
  for (unsigned i = 0; i < targets.size() && count > 0; ++i) {
    BreakBuilding(*systems, targets[i]);
    --count;
  }
}
