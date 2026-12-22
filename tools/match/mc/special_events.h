// Timed server events. The class names are in the binary, member names are ours.
#pragma once
#include <string>
#include "mc_min.h"

namespace CSpecialEvents {
class SpecialEvent {
public:
  virtual ~SpecialEvent() {}
  char pad8[0x60];
  int seed;                 // +0x68
};
}

namespace BMCSpecialEvents {
class MultiplierPrefabEvent : public CSpecialEvents::SpecialEvent {
public:
  virtual ~MultiplierPrefabEvent() {}
  char pad6c[0x88];
  int minLevel;             // +0xf4, city level
  char padf8[0x90];
  float multiplier;         // +0x188
};
}

class ServerClock {
public:
  ServerClock();            // 0xc0aed4
  long Now() const;         // 0xc0b61c
  static ServerClock *Get() {
    if (!s_instance) s_instance = new ServerClock;
    return s_instance;
  }
  char pad0[0x90];
  static ServerClock *s_instance __attribute__((visibility("default")));
};

class SpecialEventManager {
public:
  static SpecialEventManager *Get();   // 0xc73ca0
  CSpecialEvents::SpecialEvent *FindActive(const std::string &name, long now);   // 0xc7516c
};

extern const char *const kBountifulHarvest __attribute__((visibility("default")));  // "bmc_bountifulharvest"
extern const char *const kBossEvent __attribute__((visibility("default")));         // "bmc_boss"
extern const char *const kMeltdown __attribute__((visibility("default")));          // "bmc_meltdown"
