// MATCH 0x843550 _ZN10CTowerPool5ClearEv
// MATCH 0x8429b8 _ZNK10CTowerPool12GetAvailableERKm
// MATCH 0x842a24 _ZNK10CTowerPool14GetUnavailableERKm
// MATCH 0x842a90 _ZNK10CTowerPool8ContainsERKm
// MATCH 0x842b5c _ZN10CTowerPool4TakeEm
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
