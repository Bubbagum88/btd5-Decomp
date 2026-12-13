// Economy cash add/spend. Layout: +0x8 owner (CGame* assumed) whose +0xc8 is the
// CEventManager; +0x98 cash (double). See btd5/docs/mechanics (economy).
// MATCH 0x4713a8 _ZN7Economy7AddCashEd
// MATCH 0x4713f0 _ZN7Economy9SpendCashEd
#include "nk_min.h"

class CEvent {
public:
  virtual ~CEvent();
};

class CMoneyUpdatedEvent : public CEvent {   // vtable 0xb076a8, size 0x10
public:
  explicit CMoneyUpdatedEvent(double cash) : m_cash(cash) {}
  double m_cash;
};

class CEventManager {
public:
  void Dispatch(CEvent *e);  // 0x699920 (image offset; Ghidra shows +0x100000)
};

struct CGameOwner {          // name assumed
  char pad[0xc8];
  CEventManager *events;
};

class Economy {
public:
  void AddCash(double amount);
  void SpendCash(double amount);
  void *vptr_or_pad;         // +0x0 (unknown)
  CGameOwner *owner;         // +0x8
  char pad[0x98 - 0x10];
  double cash;               // +0x98
};

void Economy::AddCash(double amount) {
  cash += amount;
  owner->events->Dispatch(new CMoneyUpdatedEvent(cash));
}

void Economy::SpendCash(double amount) {
  cash = (cash < amount) ? 0.0 : cash - amount;
  owner->events->Dispatch(new CMoneyUpdatedEvent(cash));
}
