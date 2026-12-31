// Rules for starting a tower upgrade's research. Names are ours.
// MATCH 0x8e29cc _Z23CanResearchTowerUpgradeRK11GameSystemsPK31CTowerBuildingUpgradeDefinitionRK20TowerUpgradeResearchPK13CBuildingDataij
#include "buildings.h"
#include "profile.h"

enum ResearchBlocker {
  kOwned = 1, kNeedsPreviousLevel = 2, kBuildingBusy = 4, kCityLevelTooLow = 8,
  kBuildingNotBuilt = 0x10, kNeedsOtherBuilding = 0x20, kBankTooSmall = 0x40,
  kNotEnoughCash = 0x80, kNotEnoughBloonstones = 0x100, kNoTower = 0x200,
};

// Zero = the research can start.
unsigned short CanResearchTowerUpgrade(const GameSystems &systems, const CTowerBuildingUpgradeDefinition *tower, const TowerUpgradeResearch &upgrade,
                                 const CBuildingData *building, int level, unsigned path) {
  unsigned short out = 0;
  if (!tower) return kNoTower;
  if (!building || !building->built) out |= kBuildingNotBuilt;
  CCityProfile &city = systems.profile->CurrentCity();
  if (city.IsTowerUpgradeOwned(tower->TowerType(), path, level)) out |= kOwned;
  if (building && (building->researching || building->upgrading)) out |= kBuildingBusy;
  if (level > 0 && !city.IsTowerUpgradeOwned(tower->TowerType(), path, level - 1)) out |= kNeedsPreviousLevel;
  size_t n = upgrade.requiresBuilding.size();
  if (n > 0) {
    for (size_t i = 0; i < n; ++i) {
      std::string name = upgrade.requiresBuilding[i];
      unsigned id = HashBuildingId(name);
      if (systems.cityManager->CountBuiltBuildings(id) == 0) out |= kNeedsOtherBuilding;
    }
  }
  if (upgrade.minTownLevel.Get() > (int)city.level.Get()) out |= kCityLevelTooLow;
  if (city.cash.Get() < upgrade.cost.Get()) out |= kNotEnoughCash;
  if (systems.profile->bloonstones.Get() < upgrade.bloonstoneCost.Get()) out |= kNotEnoughBloonstones;
  if ((out & kNotEnoughCash) && systems.cityManager->GetCashCapacity() < upgrade.cost.Get()) out |= kBankTooSmall;
  return out;
}
