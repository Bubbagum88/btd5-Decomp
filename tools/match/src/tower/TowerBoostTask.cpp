// Starts the boost (weapon type 0xc3) of the selected tower: it is ready again in 30 s or less.
// MATCH 0x584838 _GLOBAL__sub_I_TowerBoostTask.cpp
// MATCH 0x584d84 _ZN15CTowerBoostTaskC2EP14CWeaponFactory
// MATCH 0x584da4 _ZNK15CTowerBoostTask5CloneEv
// MATCH 0x584fbc _ZN15CTowerBoostTaskD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"
#include "game_screen.h"

enum { kBoostWeapon = 0xc3 };
#define MIN(a, b) ((a) < (b) ? (a) : (b))

CTowerBoostTask::CTowerBoostTask(CWeaponFactory *f) : CWeaponTask(f) {}

CWeaponTask *CTowerBoostTask::Clone() const { return new CTowerBoostTask(*this); }

void CTowerBoostTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CGameScreen *screen = dynamic_cast<CGameScreen *>(systems->screens->Find("GameScreen"));
  if (!screen) return;
  CBaseTower *selected = screen->selected;
  for (size_t i = 0; i < selected->weapons.size(); ++i) {
    if (!selected->weapons[i]) continue;
    CWeapon *w = selected->weapons[i]->GetWeapon();
    if (w && w->type == kBoostWeapon) {
      float time = w->activeTime;
      int state = w->state;
      w->Fire();
      w->ResetCooldown();
      float left;
      if (state == 1) left = MIN(w->GetCooldown() - 30, time);
      else left = w->GetCooldown() - 30;
      w->activeTime = left;
      break;
    }
  }
  systems->mode->boosted = true;
}
