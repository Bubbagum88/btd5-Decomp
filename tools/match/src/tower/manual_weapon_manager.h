// Which of the player's towers have an ability, by weapon type. Class name from the binary, the rest is ours.
#pragma once
#include <map>
#include <set>
#include "tower.h"

class CManualWeaponManager : public CObserver<CTowerAddedManualWeaponEvent>,
                             public CObserver<CTowerRemovedEvent>,
                             public CObserver<CTowerRemovedManualWeaponEvent> {
public:
  CManualWeaponManager();                                               // 0x52f42c
  virtual ~CManualWeaponManager();                                      // 0x52f45c
  virtual void On(CTowerAddedManualWeaponEvent *event, bool *stop);     // 0x52f5d4
  virtual void On(CTowerRemovedManualWeaponEvent *event, bool *stop);   // 0x52f7bc
  virtual void On(CTowerRemovedEvent *event, bool *stop);               // 0x52f900
  void Clear();                                                         // 0x52f5b0

  typedef std::map<unsigned, std::set<CWeapon *> > Groups;
  BattleSystems *systems;             // +0x30
  Groups weapons;                     // +0x38
};
