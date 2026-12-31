// Sets the tower's pop count to 0.
// MATCH 0x57fd10 _GLOBAL__sub_I_ResetPopCountTask.cpp
// MATCH 0x57ff90 _ZN18CResetPopCountTaskC2EP14CWeaponFactory
// MATCH 0x57ffb0 _ZN18CResetPopCountTaskD2Ev
// MATCH 0x57ffb4 _ZN18CResetPopCountTaskD0Ev
// MATCH 0x57ffcc _ZNK18CResetPopCountTask5CloneEv
// MATCH 0x58001c _ZN18CResetPopCountTask4FireEP6CBloon4Vec2S2_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "weapon_task.h"

CResetPopCountTask::CResetPopCountTask(CWeaponFactory *f) : CWeaponTask(f) {}

CResetPopCountTask::~CResetPopCountTask() {}

CWeaponTask *CResetPopCountTask::Clone() const { return new CResetPopCountTask(*this); }

void CResetPopCountTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  tower->popCount = 0;
  Finish();
}
