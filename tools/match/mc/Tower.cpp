// Tower random numbers and the order in which towers act. Names are ours.
// MATCH 0x87c06c _ZN5Tower10NextRandomEv
// MATCH 0x76eee8 _ZN13CTowerManager10SortTowersEv
// MATCH 0x770c04 _ZNSt6__ndk16__sortIR9ActsFirstPP5TowerEEvT0_S6_T_
// MATCH 0x771604 _ZNSt6__ndk17__sort3IR9ActsFirstPP5TowerEEjT0_S6_S6_T_
// MATCH 0x7719b0 _ZNSt6__ndk17__sort4IR9ActsFirstPP5TowerEEjT0_S6_S6_S6_T_
// MATCH 0x771c64 _ZNSt6__ndk17__sort5IR9ActsFirstPP5TowerEEjT0_S6_S6_S6_S6_T_
// MATCH 0x771fe4 _ZNSt6__ndk118__insertion_sort_3IR9ActsFirstPP5TowerEEvT0_S6_T_
// MATCH 0x772214 _ZNSt6__ndk127__insertion_sort_incompleteIR9ActsFirstPP5TowerEEbT0_S6_T_
#include <algorithm>
#include <vector>
#include "tower.h"

unsigned Tower::NextRandom() { return random = (unsigned long)random * 48271 % 0x7fffffff; }

static inline bool IsPlatform(unsigned long type) {
  switch (type) {
    case 1ul << 44:  // Portable Lake
    case 1ul << 45:  // Portable Lake Pro
    case 1ul << 46:  // Pontoon
    case 1ul << 47:  // Pontoon Pro
      return true;
    default:
      return false;
  }
}

// Platforms first, then by position.
struct ActsFirst {
  bool operator()(const Tower *a, const Tower *b) const {
    if (a->type != b->type) {
      if (IsPlatform(a->type)) return true;
      if (IsPlatform(b->type)) return false;
    }
    return a->GetPosition().x < b->GetPosition().x;
  }
};

class CTowerManager {
public:
  void SortTowers();
  char pad0[8];
  std::vector<Tower *> towers;  // +0x8
};

void CTowerManager::SortTowers() { std::sort(towers.begin(), towers.end(), ActsFirst()); }
