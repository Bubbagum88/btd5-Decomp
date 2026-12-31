// Timed server events. The class names are in the binary, member names are ours.
#pragma once
#include <string>
#include <map>
#include <vector>
#define JSON_SPIRIT_MVALUE_ENABLED
#include "json_spirit_value.h"
#include "mc_min.h"

namespace CSpecialEvents {
class SpecialEvent {
public:
  virtual ~SpecialEvent() {}
  std::string id;           // +0x8
  std::string name;         // +0x20, a guess
  char pad38[0x30];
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
using CSpecialEvents::SpecialEvent;

// One prize per city level band.
class MiniPrefabEvent : public CSpecialEvents::SpecialEvent {
public:
  virtual ~MiniPrefabEvent() {}
  char pad6c[0x88];
  int minLevel;             // +0xf4, city level
  char padf8[0x48];
  std::vector<int> levels;  // +0x140, city levels, each set is for the levels below
  std::vector<std::map<std::string, json_spirit::mValue> > rewards;   // +0x158
};
// Spending Bloonstones gives Monkey Knowledge packs.
class FestivalBloonstonePrefabEvent : public CSpecialEvents::SpecialEvent {
public:
  virtual ~FestivalBloonstonePrefabEvent() {}
  char pad6c[0x88];
  int minLevel;             // +0xf4, city level
  char padf8[0x90];
  struct Costs { int pack, ancientPack; };
  Costs GetCosts() const { return costs; }
  Costs costs;              // +0x188, in Bloonstones
};
// A boss Bloon can be fought on the tile with the Bloon Beacon.
class BossPrefabEvent : public CSpecialEvents::SpecialEvent {
public:
  virtual ~BossPrefabEvent() {}
  char pad6c[0x88];
  int minLevel;             // +0xf4, city level
  char padf8[0x90];
  std::string boss;         // +0x188, a bloon type
};
class MonkeyTeamsPrefabEvent : public CSpecialEvents::SpecialEvent {
public:
  virtual ~MonkeyTeamsPrefabEvent() {}
  char pad6c[0x88];
  int minLevel;             // +0xf4, city level
  char padf8[0x90];
  std::vector<std::string> towers;   // +0x188
};
}

class ServerClock {
public:
  ServerClock();            // 0xc0aed4
  long Now() const;         // 0xc0b61c
  class Account &GetAccount() const;   // 0xc0b1d8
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
extern const char *const kFestivalBloonstones __attribute__((visibility("default")));  // "bmc_festivalbloonstones"
extern const char *const kMeltdown __attribute__((visibility("default")));          // "bmc_meltdown"
extern const char *const kMonkeyTeams __attribute__((visibility("default")));       // "bmc_monkeyteams"

enum PrizeType {
  kNoPrize, kPrizeCash, kPrizeBloonstones, kPrizePack, kPrizeDecoration, kPrizeRedHotSpikes, kPrizeTowerBoost, kPrizeCrates,
  kPrizeBonusSpin, kPrizeMonkeyKnowledge
};
// The struct name is in the binary, the members are ours; what the two extra parts hold isn't traced.
struct SRegularPrize {
  // Leaves kindB without a value.
  SRegularPrize(PrizeType t = kNoPrize, int a = 0, int ka = 0, std::string na = std::string(), std::string nb = std::string())
      : type(t), amount(a), kindA(ka), nameA(std::move(na)), nameB(std::move(nb)) {}
  SRegularPrize(PrizeType t, int a, int ka, std::string na, int kb, std::string nb)
      : type(t), amount(a), kindA(ka), nameA(std::move(na)), kindB(kb), nameB(std::move(nb)) {}
  PrizeType type;
  int amount;
  int kindA;                // +0x8
  std::string nameA;        // +0x10
  int kindB;                // +0x28
  std::string nameB;        // +0x30
};
