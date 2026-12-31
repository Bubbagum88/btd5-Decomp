// The Bloon Trap takes a whole bloon: the tower gets its RBE as pops.
// MATCH 0x5854a8 _GLOBAL__sub_I_TrapBloonTask.cpp
// MATCH 0x5859ec _ZN14CTrapBloonTaskC2EP14CWeaponFactory
// MATCH 0x585a10 _ZN14CTrapBloonTask4FireEP6CBloon4Vec2S2_
// MATCH 0x585aa0 _ZN14CTrapBloonTaskD0Ev
// MATCH 0x585ab8 _ZNK14CTrapBloonTask5CloneEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"

CTrapBloonTask::CTrapBloonTask(CWeaponFactory *f) : CWeaponTask(f), traps(false) {}

CWeaponTask *CTrapBloonTask::Clone() const { return new CTrapBloonTask(*this); }

void CTrapBloonTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (bloon && tower && traps) {
    tower->AddPops(bloon->GetRBE(), bloon);
    bloon->state.frozen = true;
    bloon->givesCash = false;
    bloon->TakeDamage((unsigned)bloon->GetRBE() * 2000.0f, 8, true);
  }
  Finish();
}
