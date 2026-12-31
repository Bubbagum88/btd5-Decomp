// The Bloon Trap takes a whole bloon: the tower gets its RBE as pops.
// MATCH 0xa42144 _ZN14CTrapBloonTaskC2Ev
// MATCH 0xa42178 _ZN14CTrapBloonTask4FireEP6CBloon5CVec2S2_
// MATCH 0x517dc0 _GLOBAL__sub_I_TrapBloonTask.cpp
// MATCH 0xa42210 _ZN14CTrapBloonTaskD0Ev
// MATCH 0xa42234 _ZNK14CTrapBloonTask5CloneEv
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "weapon_task.h"

CTrapBloonTask::CTrapBloonTask() : traps(false) {}

CWeaponTask *CTrapBloonTask::Clone() const { return new CTrapBloonTask(*this); }

void CTrapBloonTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (bloon && tower && traps) {
    tower->AddPops(bloon->GetRBE());
    bloon->state.frozen = true;
    bloon->givesCash = false;
    bloon->TakeDamage((unsigned)bloon->GetRBE() * 2000.0f, 8, true);
  }
  Finish();
}
