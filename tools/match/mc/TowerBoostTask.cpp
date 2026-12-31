// Starts the boost (weapon type 0xc1) of the selected tower: it is ready again in 30 s or less.
// MATCH 0xa41f2c _ZN15CTowerBoostTaskC2Ev
// MATCH 0xa41f5c _ZNK15CTowerBoostTask5CloneEv
// MATCH 0xa41fb4 _ZN15CTowerBoostTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa42120 _ZN15CTowerBoostTaskD0Ev
// MATCH 0x5143fc _GLOBAL__sub_I_TowerBoostTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/pixel_formats.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/link_error.h"
#include "constants/territory_colours.h"
#include "constants/terrain_names.h"
#include "constants/link_names.h"
#include "constants/building_kinds.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "weapon_task.h"
#include "game_screen.h"

enum { kBoostWeapon = 0xc1 };
#define MIN(a, b) ((a) < (b) ? (a) : (b))

CTowerBoostTask::CTowerBoostTask() {}

CWeaponTask *CTowerBoostTask::Clone() const { return new CTowerBoostTask(*this); }

void CTowerBoostTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  CGameScreen *screen = dynamic_cast<CGameScreen *>(systems->screens->Find("GameScreen"));
  if (!screen) return;
  CBaseTower *selected = screen->crateTower;
  for (size_t i = 0; i < selected->weapons.size(); ++i) {
    if (!selected->weapons[i]) continue;
    CWeapon *w = selected->weapons[i]->GetWeapon();
    if (w && w->type == kBoostWeapon) {
      int state = w->state;
      float time = w->activeTime;
      w->Fire();
      w->ResetCooldown();
      if (state == 1) {
        w->SetTime(MIN(w->GetCooldown() - 30, time));
        return;
      } else {
        w->SetTime(w->GetCooldown() - 30);
        return;
      }
    }
  }
}
