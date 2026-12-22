// CCity: XP and level-ups (rules in monkey-city/docs/rewards.md), cash, Bloontonium and
// owned tower upgrades. CCity is in the binary, member names are ours.
// MATCH 0x7e781c _ZN5CCity5AddXPERKf
// MATCH 0x7e7f18 _ZN5CCity7AddCashEm
// MATCH 0x7e9630 _ZNK5CCity19IsTowerUpgradeOwnedERKmji
// MATCH 0x7e9f5c _ZN5CCity9SpendCashEj
// MATCH 0x7e9dbc _ZN5CCity14AddBloontoniumEj
// SYM 0x1cc040 _Znwm
// SYM 0x1ccf00 _ZdlPv
// SYM 0xbaf478 _ZN8EventBus4PostEP9GameEvent
#include "buildings.h"
#include "profile.h"

// Hard limit on stored Bloontonium (0x15b21c0).
extern ObfuscatedUInt g_maxBloontonium;

// An analytics event with named values.
class ReportEvent {
public:
  ReportEvent(const std::string &name);           // 0xb7f6d8
  ~ReportEvent();                                 // 0xb7f7b0
  ReportEvent &operator[](const std::string &key);  // 0x691e34
  ReportEvent &operator=(int value);              // 0x693278
  void *pad0[15];
};
class Reporter {
public:
  static Reporter *Get();                         // 0xb7e248
  void Send(ReportEvent &event, int, int, int);   // 0xb7ee5c
};

bool CCity::AddXP(const float &amount) {
  if (!profile->xpEnabled) return false;
  xpDebt.Set(xpDebt.Get() - amount);
  double left = 0;
  if (xpDebt.Get() < 0) {
    left = -xpDebt.Get();
    xpDebt.Set(0);
  }
  unsigned before = level.Get();
  while (left > 0 && xp.limit.Get() > 0) {
    left = xp.Add(left);
    if (xp.value.Get() >= xp.limit.Get()) {
      if (level.Get() < levelCash.size()) AddCash(levelCash[level.Get()].Get());
      if (level.Get() < levelBloonstones.size()) {
        long bloonstones = levelBloonstones[level.Get()].Get();
        profile->AddBloonstones(bloonstones);
      }
      level.Set(level.Get() + 1);
      xp.floor = xp.limit.Get();
      xp.limit = XPForLevel(level.Get());
    }
  }
  if (level.Get() > before) {
    Reporter::Get()->Send((ReportEvent("cityLevelUp")["new_city_level"] = level.Get())["city_index"] = systems->profile->currentCity, 1, 0, 2);
    systems->bus->Post(new CCityLeveledUp(level.Get()));
  }
  systems->bus->Post(new CRankUpdated());
  return level.Get() > before;
}

void CCity::AddCash(unsigned long amount) {
  cash.Set(cash.Get() + amount);
  systems->bus->Post(new CCityCashUpdated());
}

bool CCity::SpendCash(unsigned amount) {
  if (amount) {
    if (cash.Get() < amount) return false;
    cash.Set(cash.Get() - amount);
    systems->bus->Post(new CCityCashUpdated());
  }
  return true;
}

void CCity::AddBloontonium(unsigned amount) {
  profile->bloontoniumEarned += amount;
  bloontonium.Set(bloontonium.Get() + amount);
  bloontonium.Set(bloontonium.Get() < g_maxBloontonium.Get() ? bloontonium.Get() : g_maxBloontonium.Get());
  systems->bus->Post(new CBloontoniumUpdated(bloontonium.Get(), systems->cityManager->bloontoniumCapacity.Get()));
}

bool CCity::IsTowerUpgradeOwned(const unsigned long &tower, unsigned path, int level) const {
  std::map<unsigned long, std::vector<int> >::const_iterator it = ownedUpgrades.find(tower);
  if (it != ownedUpgrades.end() && path < it->second.size()) return it->second[path] >= level;
  return false;
}
