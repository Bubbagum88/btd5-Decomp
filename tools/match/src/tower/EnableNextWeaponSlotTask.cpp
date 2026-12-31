// Switches a tower to its next weapon.
// MATCH 0x5717a8 _GLOBAL__sub_I_EnableNextWeaponSlotTask.cpp
// MATCH 0x571a28 _ZN25CEnableNextWeaponSlotTaskC2EP14CWeaponFactory
// MATCH 0x571a50 _ZN25CEnableNextWeaponSlotTaskD2Ev
// MATCH 0x571a54 _ZN25CEnableNextWeaponSlotTaskD0Ev
// MATCH 0x571a6c _ZNK25CEnableNextWeaponSlotTask5CloneEv
// MATCH 0x571ad4 _ZN25CEnableNextWeaponSlotTask4FireEP6CBloon4Vec2S2_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "weapon_task.h"

CEnableNextWeaponSlotTask::CEnableNextWeaponSlotTask(CWeaponFactory *f) : CWeaponTask(f), wraps(false), disablesThis(false) {}

CEnableNextWeaponSlotTask::~CEnableNextWeaponSlotTask() {}

CWeaponTask *CEnableNextWeaponSlotTask::Clone() const { return new CEnableNextWeaponSlotTask(*this); }

void CEnableNextWeaponSlotTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CBaseTower *t = tower;
  if (t) {
    CWeaponSlot *slot = t->GetSlot(weapon);
    if (slot) {
      int next = t->IndexOf(slot) + 1;
      next = wraps ? next % t->weapons.size() : next;
      if (disablesThis) slot->enabled = false;
      if (next < t->weapons.size()) t->weapons[next]->enabled = true;
    }
  }
  Finish();
}
