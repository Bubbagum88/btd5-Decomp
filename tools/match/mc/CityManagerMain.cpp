// Start and end of the city manager, and its short functions. Names are ours.
// MATCH 0x7141ec _ZN12CCityManagerC2Ev
// MATCH 0x714af4 _ZN14CAttackContextD2Ev
// MATCH 0x721f38 _ZN14CAttackContextD0Ev
// MATCH 0x714b54 _ZN12CCityManagerD2Ev
// MATCH 0x71506c _ZNK12CCityManager13GetOwnedTilesEv
// MATCH 0x715e34 _ZNK12CCityManager10GetBuyableEv
// MATCH 0x721fa0 _ZNSt6__ndk16__treeINS_12__value_typeIjiEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x721fec _ZNSt6__ndk16__treeINS_12__value_typeIiiEENS_19__map_value_compareIiS2_NS_4lessIiEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
#include "buildings.h"

CCityManager::CCityManager() : unknown200(0), unknown260(0) {}
CCityManager::~CCityManager() {}

std::vector<int> &CCityManager::GetOwnedTiles() const { return state.lock()->ownedTiles; }
std::vector<BuildingId> &CCityManager::GetBuyable() const { return definitions->buyable; }
