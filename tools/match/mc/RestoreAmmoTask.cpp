// Gives a weapon of the tower ammunition back.
// MATCH 0xa3fe80 _ZN16CRestoreAmmoTaskC2Ev
// MATCH 0xa3fec8 _ZN16CRestoreAmmoTaskD2Ev
// MATCH 0xa3fecc _ZN16CRestoreAmmoTaskD0Ev
// MATCH 0xa3fef0 _ZNK16CRestoreAmmoTask5CloneEv
// MATCH 0xa3ff60 _ZN16CRestoreAmmoTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3ffd8 _ZN16CRestoreAmmoTask7RestoreEP10CBaseTower
// MATCH 0x511be0 _GLOBAL__sub_I_RestoreAmmoTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "weapon_task.h"
#include <algorithm>

CRestoreAmmoTask::CRestoreAmmoTask()
    : ofCarrier(false), amount(0), spreads(false), oneSlot(false), slot(2) {}

CRestoreAmmoTask::~CRestoreAmmoTask() {}

CWeaponTask *CRestoreAmmoTask::Clone() const { return new CRestoreAmmoTask(*this); }

void CRestoreAmmoTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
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
      if (w->ammo < w->GetMostAmmo()) w->ammo += amount;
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
      if (t->weapons[first]->GetWeapon()->IsShort()) {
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
