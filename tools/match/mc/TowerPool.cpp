// MATCH 0x843550 _ZN10CTowerPool5ClearEv
// MATCH 0x8429b8 _ZNK10CTowerPool12GetAvailableERKm
// MATCH 0x842a24 _ZNK10CTowerPool14GetUnavailableERKm
// MATCH 0x842a90 _ZNK10CTowerPool8ContainsERKm
// MATCH 0x842b5c _ZN10CTowerPool4TakeEm
// MATCH 0x842cec _ZN10CTowerPool15GiveUnavailableEm
// MATCH 0x8431a0 _ZN10CTowerPool4GiveEm
// MATCH 0x8430a0 _ZNSt6__ndk13mapIm10ObfuscatedIjENS_4lessImEENS_9allocatorINS_4pairIKmS2_EEEEEixERS7_
// MATCH 0x843648 _ZNSt6__ndk16__treeINS_12__value_typeIm10ObfuscatedIjEEENS_19__map_value_compareImS4_NS_4lessImEELb1EEENS_9allocatorIS4_EEE16__construct_nodeIJRKNS_21piecewise_construct_tENS_5tupleIJRKmEEENSG_IJEEEEEENS_10unique_ptrINS_11__tree_nodeIS4_PvEENS_22__tree_node_destructorINS9_ISO_EEEEEEDpOT_
// MATCH 0x7f4bb0 _ZNSt6__ndk16__treeINS_12__value_typeIm10ObfuscatedIjEEENS_19__map_value_compareImS4_NS_4lessImEELb1EEENS_9allocatorIS4_EEE16__construct_nodeIJNS_4pairIKmS3_EEEEENS_10unique_ptrINS_11__tree_nodeIS4_PvEENS_22__tree_node_destructorINS9_ISJ_EEEEEEDpOT_
#include "tower_pool.h"

void CTowerPool::Clear() {
  available.clear();
  unavailable.clear();
}

int CTowerPool::GetAvailable(const unsigned long &tower) const {
  std::map<unsigned long, ObfuscatedUInt>::const_iterator it = available.find(tower);
  return it != available.end() ? it->second.Get() : 0;
}

int CTowerPool::GetUnavailable(const unsigned long &tower) const {
  std::map<unsigned long, ObfuscatedUInt>::const_iterator it = unavailable.find(tower);
  return it != unavailable.end() ? it->second.Get() : 0;
}

bool CTowerPool::Contains(const unsigned long &tower) const {
  bool a = available.find(tower) != available.end();
  bool b = unavailable.find(tower) != unavailable.end();
  return a || b;
}

bool CTowerPool::Take(unsigned long tower) {
  std::map<unsigned long, ObfuscatedUInt>::iterator it = available.find(tower);
  if (it == available.end()) return false;
  if (it->second.Get() == 0) return false;
  it->second.Set(it->second.Get() - 1);
  return true;
}

void CTowerPool::GiveUnavailable(unsigned long tower) {
  if (unavailable.count(tower))
    unavailable[tower] += 1;
  else
    unavailable.insert(std::pair<const unsigned long, ObfuscatedUInt>(tower, ObfuscatedUInt(1)));
}

void CTowerPool::Give(unsigned long tower) {
  if (available.count(tower))
    available[tower] += 1;
  else
    available.insert(std::pair<const unsigned long, ObfuscatedUInt>(tower, ObfuscatedUInt(1)));
}
