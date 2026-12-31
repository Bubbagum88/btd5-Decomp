// Switches a tower to its next weapon.
// MATCH 0xa38278 _ZN25CEnableNextWeaponSlotTaskC2Ev
// MATCH 0xa382b0 _ZN25CEnableNextWeaponSlotTaskD2Ev
// MATCH 0xa382b4 _ZN25CEnableNextWeaponSlotTaskD0Ev
// MATCH 0xa382d8 _ZNK25CEnableNextWeaponSlotTask5CloneEv
// MATCH 0xa38358 _ZN25CEnableNextWeaponSlotTask4FireEP6CBloon5CVec2S2_
// MATCH 0x4f8a98 _GLOBAL__sub_I_EnableNextWeaponSlotTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "weapon_task.h"

CEnableNextWeaponSlotTask::CEnableNextWeaponSlotTask() : wraps(false), disablesThis(false) {}

CEnableNextWeaponSlotTask::~CEnableNextWeaponSlotTask() {}

CWeaponTask *CEnableNextWeaponSlotTask::Clone() const { return new CEnableNextWeaponSlotTask(*this); }

void CEnableNextWeaponSlotTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  CBaseTower *t = tower;
  if (t) {
    CWeaponSlot *slot = t->GetSlot(weapon);
    if (slot) {
      int next = t->IndexOf(slot) + 1;
      next = wraps ? next % t->weapons.size() : next;
      if (disablesThis) slot->enabled = false;
      if (next < (int)t->weapons.size()) t->weapons[next]->enabled = true;
    }
  }
  Finish();
}
