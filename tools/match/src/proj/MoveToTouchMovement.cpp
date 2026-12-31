// BTD5
// MATCH 0x590b24 __cxx_global_array_dtor
// MATCH 0x590d6c __cxx_global_array_dtor.45
// MATCH 0x590c48 __cxx_global_array_dtor.23
// MATCH 0x590ff8 _GLOBAL__sub_I_MoveToTouchMovement.cpp
// MATCH 0x591684 _ZN20CMoveToTouchMovementC2Ev
// MATCH 0x591710 _ZN20CMoveToTouchMovementD2Ev
// MATCH 0x59173c _ZN20CMoveToTouchMovementD0Ev
// MATCH 0x591780 _ZNK20CMoveToTouchMovement5CloneEv
// MATCH 0x5917c0 _ZN20CMoveToTouchMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x591884 _ZN20CMoveToTouchMovement6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "movement.h"

CMoveToTouchMovement::CMoveToTouchMovement()
    : CWeaponTaskMovement(kMoveToTouchMovement), speed(0), goal(CScreen::Width() / 2, CScreen::Height() / 2),
      hud(0) {}
CMoveToTouchMovement::~CMoveToTouchMovement() {
  if (hud) hud->ChangeTouchCount(-1);
}
CWeaponTaskMovement *CMoveToTouchMovement::Clone() const { return new CMoveToTouchMovement(*this); }

void CMoveToTouchMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  if (task && !task->done) {
    CGameHudScreen *h = task->systems->screens->Find("GameHudScreen");
    hud = h;
    if (h) h->ChangeTouchCount(1);
  }
}

void CMoveToTouchMovement::Update(const float &dt) {
  if (task && !task->done) {
    goal = task->tower->GetAim();
    Vec2 d = goal - task->GetPosition();
    d.Normalise();
    Vec2 step = d * speed * dt;
    Vec2 to = step + task->GetPosition();
    if ((goal - to).Dot(d) < 0) to = goal;
    task->MoveTo(to);
  }
}
