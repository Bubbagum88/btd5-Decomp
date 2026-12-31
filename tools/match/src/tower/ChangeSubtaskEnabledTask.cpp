// Turns subtasks of the weapon on and off.
// MATCH 0x568148 _GLOBAL__sub_I_ChangeSubtaskEnabledTask.cpp
// MATCH 0x5683c8 _ZN25CChangeSubtaskEnabledTaskC2EP14CWeaponFactory
// MATCH 0x5683f4 _ZN25CChangeSubtaskEnabledTask4FireEP6CBloon4Vec2S2_
// MATCH 0x5684b4 _ZN25CChangeSubtaskEnabledTaskD2Ev
// MATCH 0x5684f4 _ZN25CChangeSubtaskEnabledTaskD0Ev
// MATCH 0x56853c _ZNK25CChangeSubtaskEnabledTask5CloneEv
// MATCH 0x568580 _ZN25CChangeSubtaskEnabledTaskC2ERKS_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "weapon_task.h"

CChangeSubtaskEnabledTask::CChangeSubtaskEnabledTask(CWeaponFactory *f) : CWeaponTask(f) {}

CWeaponTask *CChangeSubtaskEnabledTask::Clone() const { return new CChangeSubtaskEnabledTask(*this); }

void CChangeSubtaskEnabledTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CWeapon *w = weapon;
  for (unsigned i = 0, n = enable.size(); i < n; ++i) w->EnableSubtask(enable[i]);
  for (unsigned i = 0, n = disable.size(); i < n; ++i) w->DisableSubtask(disable[i]);
  Finish();
}
