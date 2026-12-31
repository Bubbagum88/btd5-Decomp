// Damage of a hit.
// MATCH 0x560340 _GLOBAL__sub_I_ApplyDamageTask.cpp
// MATCH 0x5605c0 _ZN16CApplyDamageTaskC2EP14CWeaponFactory
// MATCH 0x560620 _ZN16CApplyDamageTask4FireEP6CBloon4Vec2S2_
// MATCH 0x5606f4 _ZN16CApplyDamageTaskD2Ev
// MATCH 0x560740 _ZN16CApplyDamageTaskD0Ev
// MATCH 0x560794 _ZN11CWeaponTask6UpdateERKf
// MATCH 0x560798 _ZNK16CApplyDamageTask5CloneEv
// MATCH 0x560824 _ZN11CWeaponTask4DrawEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "weapon_task.h"

CApplyDamageTask::CApplyDamageTask(CWeaponFactory *f) : CWeaponTask(f), damageTypes(0), damage(0) {}

CWeaponTask *CApplyDamageTask::Clone() const { return new CApplyDamageTask(*this); }

void CApplyDamageTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (bloon) {
    if (!targets.Accepts(bloon)) {
      Finish();
      return;
    }
    bool force = modifiers.CanPopAllBloons(false);
    bloon->SetCash(modifiers);
    unsigned d = modifiers.GetDamage(damage);
    bloon->TakeDamage(d, damageTypes, force);
    if (bloon->popped && tower) tower->AddPops(1, bloon);
  }
  Finish();
}
