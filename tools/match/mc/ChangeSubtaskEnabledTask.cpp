// Turns subtasks of the weapon on and off.
// MATCH 0xa3247c _ZN25CChangeSubtaskEnabledTaskC2Ev
// MATCH 0xa324b8 _ZN25CChangeSubtaskEnabledTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3255c _ZN25CChangeSubtaskEnabledTaskD2Ev
// MATCH 0xa325ec _ZN25CChangeSubtaskEnabledTaskD0Ev
// MATCH 0xa32684 _ZNK25CChangeSubtaskEnabledTask5CloneEv
// MATCH 0xa326cc _ZN25CChangeSubtaskEnabledTaskC2ERKS_
// MATCH 0x4e6404 _GLOBAL__sub_I_ChangeSubtaskEnabledTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "weapon_task.h"

CChangeSubtaskEnabledTask::CChangeSubtaskEnabledTask() {}

CWeaponTask *CChangeSubtaskEnabledTask::Clone() const { return new CChangeSubtaskEnabledTask(*this); }

void CChangeSubtaskEnabledTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  CWeapon *w = weapon;
  for (unsigned i = 0; i < enable.size(); ++i) w->EnableSubtask(enable[i]);
  for (unsigned i = 0; i < disable.size(); ++i) w->DisableSubtask(disable[i]);
  Finish();
}
