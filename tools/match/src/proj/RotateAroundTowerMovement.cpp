// BTD5
// MATCH 0x592c84 __cxx_global_array_dtor
// MATCH 0x592da8 __cxx_global_array_dtor.25
// MATCH 0x592ecc __cxx_global_array_dtor.45
// MATCH 0x593158 _GLOBAL__sub_I_RotateAroundTowerMovement.cpp
// MATCH 0x59369c _ZN26CRotateAroundTowerMovementC2Ev
// MATCH 0x5936dc _ZN26CRotateAroundTowerMovementD2Ev
// MATCH 0x5936e0 _ZN26CRotateAroundTowerMovementD0Ev
// MATCH 0x5936f8 _ZNK26CRotateAroundTowerMovement5CloneEv
// MATCH 0x593738 _ZN26CRotateAroundTowerMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x5937a4 _ZN26CRotateAroundTowerMovement6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "movement.h"

Vec2 FromAngle(float degrees, float length);       // 0x879e34

CRotateAroundTowerMovement::CRotateAroundTowerMovement()
    : CWeaponTaskMovement(kRotateAroundTowerMovement), angle(0), startAngle(0), ends(false) {}
CRotateAroundTowerMovement::~CRotateAroundTowerMovement() {}
CWeaponTaskMovement *CRotateAroundTowerMovement::Clone() const { return new CRotateAroundTowerMovement(*this); }

void CRotateAroundTowerMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  angle = startAngle;
  Vec2 d = FromAngle(startAngle, 1);
  Vec2 off(radius * d.x, radius * d.y);
  task->MoveTo(off + task->tower->GetPosition());
}

void CRotateAroundTowerMovement::Update(const float &dt) {
  if (!task) return;
  if (task->done) {
    task = 0;
    return;
  }
  if (!task->weapon) {
    task->Arrive();
  } else {
    angle += speed * dt;
    Vec2 d = FromAngle(angle, 1);
      Vec2 off(radius * d.x, radius * d.y);
    task->MoveTo(off + task->tower->GetPosition());
    if (!(ends && angle >= startAngle + 360)) return;
  }
  task->Finish();
}
