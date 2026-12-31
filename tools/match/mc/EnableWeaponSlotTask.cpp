// Turns a weapon of the tower on or off.
// MATCH 0xa38404 _ZN21CEnableWeaponSlotTaskC2Ev
// MATCH 0xa38440 _ZN21CEnableWeaponSlotTaskD2Ev
// MATCH 0xa38444 _ZN21CEnableWeaponSlotTaskD0Ev
// MATCH 0xa38468 _ZNK21CEnableWeaponSlotTask5CloneEv
// MATCH 0xa384e8 _ZN21CEnableWeaponSlotTask4FireEP6CBloon5CVec2S2_
// MATCH 0x4f8f14 _GLOBAL__sub_I_EnableWeaponSlotTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "weapon_task.h"

CEnableWeaponSlotTask::CEnableWeaponSlotTask() : enable(true), slot(0) {}

CEnableWeaponSlotTask::~CEnableWeaponSlotTask() {}

CWeaponTask *CEnableWeaponSlotTask::Clone() const { return new CEnableWeaponSlotTask(*this); }

void CEnableWeaponSlotTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (tower && slot < tower->weapons.size()) tower->weapons[slot]->SetEnabled(enable);
  Finish();
}
