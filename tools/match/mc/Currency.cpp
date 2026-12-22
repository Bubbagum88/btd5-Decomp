// City cash, Bloontonium, Bloonstones and battle money. CCity is in the binary,
// member and method names are ours.
// MATCH 0x7e7f18 _ZN5CCity7AddCashEm
// MATCH 0x7e9630 _ZNK5CCity19IsTowerUpgradeOwnedERKmji
// MATCH 0x7e9f5c _ZN5CCity9SpendCashEj
// MATCH 0x7e9dbc _ZN5CCity14AddBloontoniumEj
// MATCH 0x7ffd8c _ZN7Profile14AddBloonstonesERKl
// MATCH 0x7f4538 _ZN10BattleBank8AddMoneyEd
// MATCH 0x7f5040 _ZN13CappedCounter3AddERKd
// SYM 0x1cc040 _Znwm
// SYM 0x1ccf00 _ZdlPv
// SYM 0xbaf478 _ZN8EventBus4PostEP9GameEvent
#include "buildings.h"
#include "profile.h"

// Hard limit on stored Bloontonium (0x15b21c0).
extern ObfuscatedUInt g_maxBloontonium;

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

void Profile::AddBloonstones(const long &n) {
  bloonstonesEarned += n;
  bloonstones.Set(bloonstones.Get() + n);
  systems->bus->Post(new CBloonstonesUpdated());
}

class BattleBank {
public:
  void AddMoney(double amount);
  GameSystems *systems;
  char pad8[0x98];
  ObfuscatedDouble money;         // +0xa0
};

void BattleBank::AddMoney(double amount) {
  money.Set(money.Get() + amount);
  systems->bus->Post(new CMoneyUpdatedEvent(money.Get()));
}

// A value with an upper limit; Add returns what did not fit.
class CappedCounter {
public:
  double Add(const double &amount);
  ObfuscatedDouble value;
  char pad20[0x20];
  ObfuscatedDouble limit;         // +0x40
};

double CappedCounter::Add(const double &amount) {
  double added = value.Get() + amount > limit.Get() ? limit.Get() - value.Get() : amount;
  value.Set(added + value.Get());
  return amount - added;
}
