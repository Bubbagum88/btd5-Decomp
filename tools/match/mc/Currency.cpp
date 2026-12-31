// Bloonstones, battle money and the capped counter behind city XP. Names are ours.
// MATCH 0x7ffd8c _ZN14CPlayerProfile14AddBloonstonesERKl
// MATCH 0x7f4538 _ZN10BattleBank8AddMoneyEd
// MATCH 0x7f5040 _ZN13CappedCounter3AddERKd
// SYM 0x1cc040 _Znwm
// SYM 0x1ccf00 _ZdlPv
// SYM 0xbaf478 _ZN8EventBus4PostEP9GameEvent
#include "buildings.h"
#include "profile.h"

void CPlayerProfile::AddBloonstones(const long &n) {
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

double CappedCounter::Add(const double &amount) {
  double added = value.Get() + amount > limit.Get() ? limit.Get() - value.Get() : amount;
  value.Set(added + value.Get());
  return amount - added;
}
