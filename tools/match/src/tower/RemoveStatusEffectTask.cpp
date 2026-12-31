// Takes effects off a bloon, such as camo.
// MATCH 0x57eaec _GLOBAL__sub_I_RemoveStatusEffectTask.cpp
// MATCH 0x57ed6c _ZN23CRemoveStatusEffectTaskC2EP14CWeaponFactory
// MATCH 0x57ed90 _ZN23CRemoveStatusEffectTask4FireEP6CBloon4Vec2S2_
// MATCH 0x57edc0 _ZN23CRemoveStatusEffectTaskD0Ev
// MATCH 0x57edd8 _ZNK23CRemoveStatusEffectTask5CloneEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "weapon_task.h"
#include "math_helper.h"

CRemoveStatusEffectTask::CRemoveStatusEffectTask(CWeaponFactory *f) : CWeaponTask(f), flags(0) {}

CWeaponTask *CRemoveStatusEffectTask::Clone() const { return new CRemoveStatusEffectTask(*this); }

void CRemoveStatusEffectTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (bloon) bloon->RemoveStatus(flags);
  Finish();
}
