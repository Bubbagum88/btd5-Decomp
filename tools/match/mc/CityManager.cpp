// Building counts and limits of CCityManager. Names are ours.
// MATCH 0x715648 _ZNK12CCityManager19CountBuiltBuildingsEj
// MATCH 0x7157b0 _ZNK12CCityManager10MaxAllowedEji
// MATCH 0x715928 _ZNK12CCityManager14CountBuildingsEj
// MATCH 0x71a9d0 _ZN12CCityManager16CountBananaBarnsEv
// MATCH 0x718f34 _ZN12CCityManager12AddPowerUsedERK13CBuildingData
// MATCH 0x721e70 _ZNK12CCityManager15GetCashCapacityEv
// MATCH 0x715364 _ZNK12CCityManager16GetBuildBlockersERKj
#include "buildings.h"
#include "profile.h"

// The original tests `built` on buildings[i] in the second loop, not on resources[i].
int CCityManager::CountBuiltBuildings(BuildingId id) const {
  int n = 0;
  if (boost::shared_ptr<MonkeyCityWorld> s = state.lock()) {
    for (size_t i = 0; i < s->buildings.size(); ++i)
      if (s->buildings[i]->id == id) n += s->buildings[i]->built;
    for (size_t i = 0; i < s->resources.size(); ++i)
      if (s->resources[i]->id == id) n += s->buildings[i]->built;
  }
  return n;
}

int CCityManager::MaxAllowed(BuildingId id, int cityLevel) const {
  const CBuildingDefinition *def = definitions->Find(id);
  if (def->maxCount.Get() < 0) return def->maxCount.Get();
  if (cityLevel < def->minLevel.Get()) return 0;
  if (cityLevel >= 35 && (GetSpecialBuildingId(8) == id || GetSpecialBuildingId(7) == id)) return -1;
  if (def->levelsPerExtra.Get() == 0) return 1;
  int extra = (cityLevel - def->minLevel.Get()) / def->levelsPerExtra.Get();
  return def->maxCount.Get() + extra;
}

int CCityManager::CountBuildings(BuildingId id) const {
  const MonkeyCityWorld *s = State();
  int n = 0;
  for (size_t i = 0; i < s->buildings.size(); ++i)
    if (s->buildings[i]->id == id) ++n;
  for (size_t i = 0; i < s->resources.size(); ++i)
    if (s->resources[i]->id == id) ++n;
  return n;
}

static const unsigned long kBananaBarn = 1ul << 63;

void CCityManager::CountBananaBarns() {
  const MonkeyCityWorld *s = State();
  int n = 0;
  for (size_t i = 0; i < s->buildings.size(); ++i) {
    const CBuildingData &b = *s->buildings[i];
    if (b.built && !b.damaged && b.def->kind == kBananaBarn) ++n;
  }
  for (size_t i = 0; i < s->resources.size(); ++i) {
    const CBuildingData &b = *s->resources[i];
    if (b.built && !b.damaged && b.def->kind == kBananaBarn) ++n;
  }
  bananaBarns.Set(n);
}

void CCityManager::AddPowerUsed(const CBuildingData &b) { powerUsed.Set(b.def->power.Get() + powerUsed.Get()); }

int CCityManager::GetCashCapacity() const {
  return cashCapacity.Get() + systems->modifiers->Get("CityCashCapacity", std::string());
}

unsigned CCityManager::GetBuildBlockers(const BuildingId &id) const {
  unsigned char out = 0;
  CCityProfile &city = systems->profile->CurrentCity();
  const CBuildingDefinition *def = definitions->Find(id);
  int level = city.level.Get();
  if (def->cash.Get() > city.cash.Get()) out |= kNeedsCash;
  if (def->bloonstones.Get() > systems->profile->bloonstones.Get()) out |= kNeedsBloonstones;
  if (def->power.Get() != 0 && def->power.Get() > powerCapacity.Get() - powerUsed.Get()) out |= kNeedsPower;
  if (def->minLevel.Get() > level && systems->profile->GetStoredBuildingCount(def->id) == 0) out |= kNeedsLevel;
  if (def->RequirementCount() > 0) {
    std::string required = def->GetRequirement(0);
    if (CountBuiltBuildings(HashBuildingId(required)) == 0) out |= kNeedsBuilding;
  }
  int max = MaxAllowed(id, level);
  if (max > 0 && CountBuildings(id) >= max) out |= kLimitReached;
  for (unsigned i = 0; i < def->specialItems.size(); ++i) {
    if (!systems->cityManager->CountMissionTiles(def->specialItems[i])) {
      out |= kNeedsSpecialItem;
      break;
    }
  }
  return out;
}
