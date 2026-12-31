// Makes the weapon ready again when the tower that was made last goes away.
// MATCH 0x57f304 _GLOBAL__sub_I_ResetCooldownWeaponTask.cpp
// MATCH 0x57f848 _ZN24CResetCooldownWeaponTaskC2EP14CWeaponFactory
// MATCH 0x57f874 _ZN24CResetCooldownWeaponTaskD2Ev
// MATCH 0x57f8b4 _ZThn416_N24CResetCooldownWeaponTaskD1Ev
// MATCH 0x57f8f4 _ZN24CResetCooldownWeaponTaskD0Ev
// MATCH 0x57f93c _ZThn416_N24CResetCooldownWeaponTaskD0Ev
// MATCH 0x57f984 _ZNK24CResetCooldownWeaponTask5CloneEv
// MATCH 0x57f9e4 _ZN24CResetCooldownWeaponTask4FireEP6CBloon4Vec2S2_
// MATCH 0x57fa50 _ZN24CResetCooldownWeaponTask2OnEP18CTowerRemovedEventPb
// MATCH 0x57fa8c _ZThn416_N24CResetCooldownWeaponTask2OnEP18CTowerRemovedEventPb
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"

CResetCooldownWeaponTask::CResetCooldownWeaponTask(CWeaponFactory *f) : CWeaponTask(f), made(0) {}

CWeaponTask *CResetCooldownWeaponTask::Clone() const { return new CResetCooldownWeaponTask(*this); }

void CResetCooldownWeaponTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  made = tower->made.back();
  Observe(systems->events);
}

void CResetCooldownWeaponTask::On(CTowerRemovedEvent *event, bool *stop) {
  if (event->tower == made) {
    weapon->ResetCooldown();
    Finish();
  }
}
