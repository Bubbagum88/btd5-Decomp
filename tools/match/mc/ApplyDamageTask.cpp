// Damage of a hit. Knowledge can make it a fraction; what is below 1 is kept by the weapon for its
// next hit.
// MATCH 0xa2cc74 _ZN16CApplyDamageTaskC2Ev
// MATCH 0xa2cce8 _ZN16CApplyDamageTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa2ce7c _ZN16CApplyDamageTaskD2Ev
// MATCH 0xa2cf3c _ZN16CApplyDamageTaskD0Ev
// MATCH 0xa2d008 _ZNK16CApplyDamageTask5CloneEv
// MATCH 0xa2d054 _ZN16CApplyDamageTaskC2ERKS_
// MATCH 0xa2cc48 _ZN11CWeaponTask12SetDirectionE5CVec2
// MATCH 0xa2cc4c _ZNK11CWeaponTask12GetDirectionEv
// MATCH 0xa2cc58 _ZN11CWeaponTask7SetTimeEf
// MATCH 0xa2cc5c _ZN11CWeaponTask6FinishEv
// MATCH 0xa2cc68 _ZN11CWeaponTask6ArriveEv
// MATCH 0xa2cc6c _ZN11CWeaponTask9GetTargetEv
// MATCH 0xa2d004 _ZN11CWeaponTask6UpdateERKf
// MATCH 0xa2d050 _ZN11CWeaponTask4DrawEv
// MATCH 0x4e3058 _GLOBAL__sub_I_ApplyDamageTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "weapon_task.h"

CApplyDamageTask::CApplyDamageTask() : damageTypes(0), damage(0), ceramicScale(1), moabScale(1) {}

CWeaponTask *CApplyDamageTask::Clone() const { return new CApplyDamageTask(*this); }

void CApplyDamageTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (bloon) {
    if (!targets.Accepts(bloon)) {
      Finish();
      return;
    }
    bool force = modifiers.CanPopAllBloons(false);
    bloon->SetCash(modifiers);
    float total = modifiers.Damage((weapon ? weapon->left.damage : 0) + damage);
    float whole = (int)total;
    int slot = 0;
    if (weapon) {
      slot = weapon->slot;
      weapon->left.damage = total - whole;
    }
    if (bloon->GetTypeFlag() == 0x800)
      whole = modifiers.CeramicDamage(whole * modifiers.CeramicScale(ceramicScale, slot), slot);
    if (bloon->GetTypeFlag() >= 0x1000) whole *= modifiers.MoabScale(moabScale, slot);
    bloon->TakeDamage(whole, damageTypes, force);
    if (bloon->popped && tower) tower->AddPops(1);
  }
  Finish();
}
