// Makes the weapon ready again when the tower that was made last goes away.
// MATCH 0xa3fab4 _ZN24CResetCooldownWeaponTaskC2Ev
// MATCH 0xa3faf0 _ZN24CResetCooldownWeaponTaskD2Ev
// MATCH 0xa3fb40 _ZThn400_N24CResetCooldownWeaponTaskD1Ev
// MATCH 0xa3fb94 _ZN24CResetCooldownWeaponTaskD0Ev
// MATCH 0xa3fbec _ZThn400_N24CResetCooldownWeaponTaskD0Ev
// MATCH 0xa3fc48 _ZNK24CResetCooldownWeaponTask5CloneEv
// MATCH 0xa3fcb4 _ZN24CResetCooldownWeaponTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3fd2c _ZN24CResetCooldownWeaponTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa3fd78 _ZThn400_N24CResetCooldownWeaponTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x510f38 _GLOBAL__sub_I_ResetCooldownWeaponTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"

CResetCooldownWeaponTask::CResetCooldownWeaponTask() : made(0) {}

CWeaponTask *CResetCooldownWeaponTask::Clone() const { return new CResetCooldownWeaponTask(*this); }

void CResetCooldownWeaponTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  made = tower->made.back();
  Observe(systems->events);
}

void CResetCooldownWeaponTask::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  if (event->tower == made) {
    weapon->ResetCooldown();
    Finish();
  }
}
