// Turns a weapon of the tower on or off.
// MATCH 0x571db8 _GLOBAL__sub_I_EnableWeaponSlotTask.cpp
// MATCH 0x572038 _ZN21CEnableWeaponSlotTaskC2EP14CWeaponFactory
// MATCH 0x572064 _ZN21CEnableWeaponSlotTaskD2Ev
// MATCH 0x572068 _ZN21CEnableWeaponSlotTaskD0Ev
// MATCH 0x572080 _ZNK21CEnableWeaponSlotTask5CloneEv
// MATCH 0x5720e8 _ZN21CEnableWeaponSlotTask4FireEP6CBloon4Vec2S2_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "weapon_task.h"

CEnableWeaponSlotTask::CEnableWeaponSlotTask(CWeaponFactory *f) : CWeaponTask(f), enable(true), slot(0) {}

CEnableWeaponSlotTask::~CEnableWeaponSlotTask() {}

CWeaponTask *CEnableWeaponSlotTask::Clone() const { return new CEnableWeaponSlotTask(*this); }

void CEnableWeaponSlotTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (tower && slot < tower->weapons.size()) tower->weapons[slot]->SetEnabled(enable);
  Finish();
}
