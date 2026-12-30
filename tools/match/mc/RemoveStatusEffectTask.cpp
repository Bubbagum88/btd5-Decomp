// Takes effects off a bloon, such as camo.
// MATCH 0xa3f970 _ZN23CRemoveStatusEffectTaskC2Ev
// MATCH 0xa3f9ac _ZN23CRemoveStatusEffectTask4FireEP6CBloon4Vec2S2_
// MATCH 0xa3fa28 _ZN23CRemoveStatusEffectTaskD0Ev
// MATCH 0xa3fa4c _ZNK23CRemoveStatusEffectTask5CloneEv
#include "weapon_task.h"
#include "math_helper.h"

CRemoveStatusEffectTask::CRemoveStatusEffectTask() : flags(0), chance(-1) {}

CWeaponTask *CRemoveStatusEffectTask::Clone() const { return new CRemoveStatusEffectTask(*this); }

void CRemoveStatusEffectTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  float r = RandomUnit();
  float c = modifiers.RemoveStatusChance(chance);
  if (bloon && (r <= c || chance < 0)) bloon->RemoveStatus(flags);
  Finish();
}
