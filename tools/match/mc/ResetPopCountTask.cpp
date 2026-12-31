// Sets the tower's pop count to 0.
// MATCH 0xa3fdbc _ZN18CResetPopCountTaskC2Ev
// MATCH 0xa3fdec _ZN18CResetPopCountTaskD2Ev
// MATCH 0xa3fdf0 _ZN18CResetPopCountTaskD0Ev
// MATCH 0xa3fe14 _ZNK18CResetPopCountTask5CloneEv
// MATCH 0xa3fe6c _ZN18CResetPopCountTask4FireEP6CBloon5CVec2S2_
// MATCH 0x511764 _GLOBAL__sub_I_ResetPopCountTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "weapon_task.h"

CResetPopCountTask::CResetPopCountTask() {}

CResetPopCountTask::~CResetPopCountTask() {}

CWeaponTask *CResetPopCountTask::Clone() const { return new CResetPopCountTask(*this); }

void CResetPopCountTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  tower->popCount = 0;
  Finish();
}
