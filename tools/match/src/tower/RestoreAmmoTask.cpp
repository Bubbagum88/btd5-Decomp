// Gives a weapon of the tower ammunition back.
// MATCH 0x580278 _GLOBAL__sub_I_RestoreAmmoTask.cpp
// MATCH 0x5804f8 _ZN16CRestoreAmmoTaskC2EP14CWeaponFactory
// MATCH 0x58052c _ZN16CRestoreAmmoTaskD2Ev
// MATCH 0x580530 _ZN16CRestoreAmmoTaskD0Ev
// MATCH 0x580548 _ZNK16CRestoreAmmoTask5CloneEv
// MATCH 0x5805b0 _ZN16CRestoreAmmoTask4FireEP6CBloon4Vec2S2_
// MATCH 0x580624 _ZN16CRestoreAmmoTask7RestoreEP10CBaseTower
// MATCH 0x5808b0 _ZNSt6__ndk14findINS_6vectorIbNS_9allocatorIbEEEELb0EbEENS_14__bit_iteratorIT_XT0_ELi0EEES7_S7_RKT1_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "weapon_task.h"
#include "aircraft.h"
#include <algorithm>

CRestoreAmmoTask::CRestoreAmmoTask(CWeaponFactory *f) : CWeaponTask(f), ofCarrier(false), amount(0), spreads(false), oneSlot(false), slot(2) {}

CRestoreAmmoTask::~CRestoreAmmoTask() {}

CWeaponTask *CRestoreAmmoTask::Clone() const { return new CRestoreAmmoTask(*this); }

void CRestoreAmmoTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (tower && amount) {
    if (ofCarrier && dynamic_cast<CAircraft *>(tower)) Restore(static_cast<CAircraft *>(tower)->base);
    else Restore(tower);
  }
  Finish();
}

void CRestoreAmmoTask::Restore(CBaseTower *t) {
  if (oneSlot) {
    if (slot < t->weapons.size()) {
      CWeapon *w = t->weapons[slot]->GetWeapon();
      if (w->ammo < w->mostAmmo) w->ammo += amount;
    }
    return;
  }
  unsigned first = 0;
  for (unsigned i = 0; i < t->weapons.size(); ++i) {
    if (t->weapons[i] && t->weapons[i]->GetWeapon() && t->weapons[i]->GetWeapon()->automatic) {
      first = i;
      break;
    }
  }
  if (spreads) {
    std::vector<bool> full(t->weapons.size(), false);
    while (amount > 0) {
      CWeapon *w = t->weapons[first]->GetWeapon();
      if (w->ammo < w->mostAmmo) {
        ++t->weapons[first]->GetWeapon()->ammo;
        --amount;
      } else {
        full[first] = true;
      }
      first = (first + 1) % t->weapons.size();
      if (std::find(full.begin(), full.end(), false) == full.end()) break;
    }
  } else {
    CWeapon *w = t->weapons[first]->GetWeapon();
    w->ammo += amount;
  }
}
