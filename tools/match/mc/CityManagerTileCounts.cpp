// What the city's tiles and buildings are asked for by quests and the map. Names are ours.
// MATCH 0x71e9a0 _ZNK12CCityManager16CountOwnedAtTierEi
// MATCH 0x71ecf0 _ZNK12CCityManager19CountOwnedWithBloonEi
// MATCH 0x71f0cc _ZNK12CCityManager21CountBuildingsAtLevelEji
// MATCH 0x71f3a4 _ZNK12CCityManager9SeesChestEv
// MATCH 0x71f558 _ZNK12CCityManager11SeesSpecialEv
// MATCH 0x71f70c _ZNK12CCityManager15CanReachSpecialEi
// MATCH 0x71d004 _ZNK12CCityManager8HonorForEimb
// MATCH 0x7208d8 _ZNK12CCityManager8CashLossEv
// MATCH 0x7211d8 _ZNK12CCityManager17FindBloonResearchE18eBloonResearchType
// MATCH 0x72126c _ZNK12CCityManager16BloonResearchDueEv
// MATCH 0x713e14 _ZNK15MonkeyCityWorld19CountFinishedTimersEv
// MATCH 0x7134b0 _Z18CompleteUnfinishedR11GameSystemsP15MonkeyCityWorld
// MATCH 0x713568 _ZNK15MonkeyCityWorld13FindBuildingsEj
// MATCH 0x71375c _ZNK15MonkeyCityWorld12FindBuildingEji14BuildingFilter
// MATCH 0x713f74 _ZNK19CBuildingDefinition13ResearchLevelERK11GameSystems
// MATCH 0x714128 _ZNK12CCityManager9FindTowerERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
#include "bloon_research.h"
#include "buildings.h"
#include "fixed_formulae.h"
#include "profile.h"
#include "tile.h"
#include "tower_research.h"

const int kMapWidth = 60, kMapHeight = 52;

// Owned tiles of one capture tier, at the city's level now.
int CCityManager::CountOwnedAtTier(int tier) const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return 0;
  int n = 0;
  for (std::vector<int>::const_iterator it = OwnedTiles().begin(); it != OwnedTiles().end(); ++it) {
    CTile *tile = city->GetTile(CVec2i(*it % city->Width(), *it / city->Width()));
    if (tile && CITY_FORMULA::CaptureTier((int)systems->profile->CurrentCity().level.Get(), tile->GetDifficulty(),
                                          tile->BaseDifficulty(), tile->GetTrackDifficulty()) == tier)
      ++n;
  }
  return n;
}

// The strongest bloon (as a bit) that comes at a difficulty.
static inline int StrongestBloon(float difficulty) {
  int bloon = 2;
  if (difficulty >= 2.f) bloon = 4;
  if (difficulty >= 3.f) bloon = 8;
  if (difficulty >= 4.f) bloon = 0x10;
  if (difficulty >= 5.f) bloon = 0x20;
  if (difficulty >= 9.f) bloon = 0x40;
  if (difficulty >= 10.f) bloon = 0x80;
  if (difficulty >= 11.f) bloon = 0x200;
  if (difficulty >= 12.f) bloon = 0x100;
  if (difficulty >= 13.f) bloon = 0x400;
  if (difficulty >= 15.f) bloon = 0x800;
  if (difficulty >= 20.f) bloon = 0x1000;
  if (difficulty >= 25.f) bloon = 0x2000;
  if (difficulty >= 30.f) bloon = 0x4000;
  return bloon;
}

int CCityManager::CountOwnedWithBloon(int bloon) const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return 0;
  int n = 0;
  for (std::vector<int>::const_iterator it = OwnedTiles().begin(); it != OwnedTiles().end(); ++it) {
    CTile *tile = city->GetTile(CVec2i(*it % city->Width(), *it / city->Width()));
    if (tile && StrongestBloon(tile->GetDifficulty()) >= bloon) ++n;
  }
  return n;
}

int CCityManager::CountBuildingsAtLevel(BuildingId id, int level) const {
  boost::shared_ptr<MonkeyCityWorld> held = state.lock();
  if (!held) return 0;
  boost::shared_ptr<MonkeyCityWorld> held2 = state.lock();
  if (!held2) return 0;
  const MonkeyCityWorld *city = State();
  int n = 0;
  for (size_t i = 0; i < city->buildings.size(); ++i) {
    const CBuildingData *b = city->buildings[i].get();
    if (b->built && b->id == id && b->level == level) ++n;
  }
  for (size_t i = 0; i < city->resources.size(); ++i) {
    const CBuildingData *b = city->resources[i].get();
    if (b->built && b->id == id && b->level == level) ++n;
  }
  return n;
}

bool CCityManager::SeesChest() const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return false;
  for (int x = 0; x < kMapWidth; ++x)
    for (int y = 0; y < kMapHeight; ++y)
      if (city->fog->Visibility(x, y) && city->GetTile(x, y) && city->GetTile(x, y)->Chest()) return true;
  return false;
}

bool CCityManager::SeesSpecial() const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return false;
  for (int x = 0; x < kMapWidth; ++x)
    for (int y = 0; y < kMapHeight; ++y)
      if (city->fog->Visibility(x, y)) {
        const CTile *tile = city->GetTile(x, y);
        if (tile && tile->HasSpecial() && !tile->owned) return true;
      }
  return false;
}

// A visible special tile of this kind with an owned tile next to it. No check of the map's edge.
bool CCityManager::CanReachSpecial(int special) const {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (city) {
  for (int x = 0; x < kMapWidth; ++x)
    for (int y = 0; y < kMapHeight; ++y)
      if (city->fog->Visibility(x, y)) {
        const CTile *tile = city->GetTile(x, y);
        if (tile && tile->Special() == special)
          return city->GetTile(x - 1, y - 1)->owned || city->GetTile(x - 1, y)->owned ||
                 city->GetTile(x - 1, y + 1)->owned || city->GetTile(x, y - 1)->owned ||
                 city->GetTile(x, y + 1)->owned || city->GetTile(x + 1, y - 1)->owned ||
                 city->GetTile(x + 1, y)->owned || city->GetTile(x + 1, y + 1)->owned;
      }
  }
  return false;
}

const CBloonResearchData *CCityManager::FindBloonResearch(eBloonResearchType type) const {
  return bloonResearch->Find(type);
}

// The last kind that a city of this level should have.
const CBloonResearchData *CCityManager::BloonResearchDue() const {
  unsigned level = systems->profile->CurrentCity().level.Get();
  const CBloonResearchData *best = 0;
  for (int i = 0; i < kBloonResearchCount; ++i) {
    const CBloonResearchData *data = bloonResearch->Find((eBloonResearchType)i);
    if (data->mustHaveBy.Get() <= level) best = data;
  }
  return best;
}

int MonkeyCityWorld::CountFinishedTimers() const {
  int n = 0;
  for (unsigned i = 0; i < timers.size(); ++i) {
    boost::shared_ptr<CBuildingTimer> timer = timers[i].timer;
    if (timer->IsDone()) ++n;
  }
  return n;
}

void CompleteUnfinished(GameSystems &systems, MonkeyCityWorld *city) {
  for (unsigned i = 0; i < city->buildings.size(); ++i)
    if (!city->buildings[i]->built) CompleteConstruction(systems, city->buildings[i].get());
  for (unsigned i = 0; i < city->resources.size(); ++i)
    if (!city->resources[i]->built) CompleteConstruction(systems, city->resources[i].get());
}

std::vector<CBuildingData *> MonkeyCityWorld::FindBuildings(BuildingId id) const {
  std::vector<CBuildingData *> out;
  for (unsigned i = 0; i < buildings.size(); ++i)
    if (buildings[i]->id == id) out.push_back(buildings[i].get());
  for (unsigned i = 0; i < resources.size(); ++i)
    if (resources[i]->id == id) out.push_back(resources[i].get());
  return out;
}

#define FIND(TEST)                                                              \
  for (unsigned i = 0; i < buildings.size(); ++i) {                             \
    CBuildingData *b = buildings[i].get();                                           \
    if (b->id == id && (level == 0 || b->level == level) && (TEST)) return b;   \
  }                                                                             \
  for (unsigned i = 0; i < resources.size(); ++i) {                             \
    CBuildingData *b = resources[i].get();                                           \
    if (b->id == id && (level == 0 || b->level == level) && (TEST)) return b;   \
  }                                                                             \
  break;

CBuildingData *MonkeyCityWorld::FindBuilding(BuildingId id, int level, BuildingFilter filter) const {
  switch (filter) {
    case kNotBuilt: FIND(!b->built)
    case kDamaged: FIND(b->damaged)
    case kWorking: FIND(b->researching || b->upgrading)
    case kImproving: FIND(b->improving)
    case kWorking2: FIND(b->researching || b->upgrading)
    case kBuilt: FIND(b->built)
  }
  return 0;
}

const CTowerBuildingUpgradeDefinition *CCityManager::FindTower(const std::string &name) const {
  return towerUpgrades->Find(name);
}

// One more than the upgrade paths that the city owns up to level 3 for the building's tower, or than the highest
// upgrade of its towers.
int CBuildingDefinition::ResearchLevel(const GameSystems &systems) const {
  if (category == kBuildingTower) {
    unsigned long tower = kind;
    return systems.profile->CurrentCity().CountUpgradesFrom(tower, 3) + 1;
  }
  if (category == kBuildingUpgrade) {
    unsigned best = 0;
    for (unsigned i = 0; i < towerNames.size(); ++i) {
      const CTowerBuildingUpgradeDefinition *def = systems.cityManager->FindTower(towerNames[i]);
      unsigned n = systems.profile->CurrentCity().HighestUpgrade(def->tower);
      best = best > n ? best : n;
    }
    return best + 1;
  }
  return 1;
}

int CCityManager::HonorFor(int, unsigned long, bool won) const { return won ? CITY_FORMULA::HonorWon() : CITY_FORMULA::HonorLost(); }

int CCityManager::CashLoss() const { return CITY_FORMULA::CashPerCityLevel(systems->profile->CurrentCity().level.Get()); }
