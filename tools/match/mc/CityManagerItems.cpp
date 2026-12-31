// The special item that changes how much the first building of a kind can hold. Names are ours.
// NEAR  0x71f9d4 _ZN12CCityManager18ApplyCapacityItemsEv
#include "buildings.h"
#include "collection_timer.h"
#include "profile.h"
#include "resource_upgrades.h"

// For each owned item of this sort: the building of its kind that was finished first gets a higher limit.
void CCityManager::ApplyCapacityItems() {
  std::vector<SpecialItem *> items(systems->modifiers->items.data(), systems->modifiers->items.data() + systems->modifiers->items.size());
  MonkeyCityWorld *city = State();
  for (size_t i = 0; i < items.size(); ++i) {
    if (!systems->profile->CurrentCity().HasItem(items[i]->bit)) continue;
    if (items[i]->effect.bonus != "FirstBuildingCapacity") continue;
    boost::shared_ptr<CBuildingData> first;
    for (unsigned j = 0; j < city->buildings.size(); ++j) {
      boost::shared_ptr<CBuildingData> b = city->buildings[j];
      if (!b) continue;
      std::string name = BuildingNameFromId(b->id);
      std::string wanted = items[i]->effect.detail;
      if (name == wanted && (!first || (long)city->buildings[j]->end < (long)first->end)) first = b;
    }
    for (unsigned j = 0; j < city->resources.size(); ++j) {
      boost::shared_ptr<CBuildingData> b = city->resources[j];
      if (!b) continue;
      std::string name = BuildingNameFromId(b->id);
      std::string wanted = items[i]->effect.detail;
      if (name == wanted && (!first || (long)city->resources[j]->end < (long)first->end)) first = b;
    }
    if (!first) continue;
    boost::shared_ptr<CCollectionTimer> timer = state.lock()->FindCollectionTimer(first.get());
    if (timer) {
      const ResourceUpgradeTier *tier = resourceUpgrades->Find(first->id)->FindTier(first->level);
      int limit = tier->value.Get();
      timer->factoryLimit = limit + items[i]->effect.amount.Get();
    }
  }
}
