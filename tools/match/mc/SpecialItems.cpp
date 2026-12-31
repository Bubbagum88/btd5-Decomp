// The special items a city can own. CSpecialItemManager is in the binary, other names are ours.
// MATCH 0x76bab8 _ZN19CSpecialItemManager14PickRandomItemEi
// MATCH 0x76bd94 _ZNK19CSpecialItemManager3GetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// SYM 0x1cc040 _Znwm
// SYM 0x1ccf00 _ZdlPv
#include <stdlib.h>
#include "buildings.h"
#include "profile.h"
#include "rndm.h"

// The item of a captured chest: by weight, from the items that the city does not own yet. The original never
// deletes the random generator.
SpecialItem *CSpecialItemManager::PickRandomItem(int chest) {
  CRndm *random = new CRndm(rand());
  if (chest == 1) return Find(1);
  std::vector<SpecialItem *> found;
  int total = 0;
  for (size_t i = 0; i < items.size(); ++i) {
    SpecialItem *item = items[i];
    if (item->lastCity >= systems->profile->currentCity && item->bit != 1 &&
        !(systems->profile->CurrentCity().items & item->bit) && item->weight != -1) {
      found.push_back(item);
      item->start = total;
      total += item->weight;
    }
  }
  int pick = random->Below(total);
  for (int i = (int)found.size() - 1; i >= 0; --i)
    if (pick > found[i]->start) return found[i];
  return Find(1);
}

float CSpecialItemManager::Get(const std::string &name, const std::string &detail) const {
  float sum = 0;
  for (size_t i = 0; i < items.size(); ++i) {
    const SpecialItem *item = items[i];
    if ((item->bit & systems->profile->CurrentCity().items) && item->effect.bonus == name && item->effect.detail == detail)
      sum += item->effect.amount.Get();
  }
  return sum;
}
