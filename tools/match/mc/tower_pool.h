// The towers a player can place in a tile battle. The class name is in the binary,
// member names are ours.
#pragma once
#include <map>
#include "mc_min.h"

class CTowerPool {
public:
  void Clear();
  int GetAvailable(const unsigned long &tower) const;
  int GetUnavailable(const unsigned long &tower) const;
  bool Contains(const unsigned long &tower) const;
  bool Take(unsigned long tower);
  void Give(unsigned long tower);
  void GiveUnavailable(unsigned long tower);

  std::map<unsigned long, ObfuscatedUInt> available;     // +0x0
  std::map<unsigned long, ObfuscatedUInt> unavailable;   // +0x18
};
