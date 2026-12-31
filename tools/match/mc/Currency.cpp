// Bloonstones, battle money and the capped counter behind city XP. Names are ours.
// MATCH 0x7ffd8c _ZN14CPlayerProfile14AddBloonstonesERKl
// MATCH 0x7f4538 _ZN10BattleBank8AddMoneyEd
// MATCH 0x7f5040 _ZN13CappedCounter3AddERKd
// MATCH 0x7f4954 _ZN18CMoneyUpdatedEventD0Ev
// MATCH 0x822348 _ZN19CBloonstonesUpdatedD0Ev
// SYM 0x1cc040 _Znwm
// SYM 0x1ccf00 _ZdlPv
// SYM 0xbaf478 _ZN13CEventManager4SendEP6IEvent
#include "buildings.h"
#include "profile.h"

void CPlayerProfile::AddBloonstones(const long &n) {
  bloonstonesEarned += n;
  bloonstones.Set(bloonstones.Get() + n);
  systems->bus->Send(new CBloonstonesUpdated());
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
  systems->bus->Send(new CMoneyUpdatedEvent(money.Get()));
}

double CappedCounter::Add(const double &amount) {
  double added = value.Get() + amount > limit.Get() ? limit.Get() - value.Get() : amount;
  value.Set(added + value.Get());
  return amount - added;
}
