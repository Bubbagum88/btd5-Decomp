// MATCH 0xa498e0 _ZN26CRotateAroundTowerMovementC2Ev
// MATCH 0xa49930 _ZN26CRotateAroundTowerMovementD2Ev
// MATCH 0xa49934 _ZN26CRotateAroundTowerMovementD0Ev
// MATCH 0xa49958 _ZNK26CRotateAroundTowerMovement5CloneEv
// MATCH 0xa499a8 _ZN26CRotateAroundTowerMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa49a2c _ZN26CRotateAroundTowerMovement6UpdateERKf
#include "movement.h"

CVec2 FromAngle(float degrees, float length);       // 0xca6524

CRotateAroundTowerMovement::CRotateAroundTowerMovement()
    : CWeaponTaskMovement(kRotateAroundTowerMovement), angle(0), speed(0), startAngle(0), ends(false) {}
CRotateAroundTowerMovement::~CRotateAroundTowerMovement() {}
CWeaponTaskMovement *CRotateAroundTowerMovement::Clone() const { return new CRotateAroundTowerMovement(*this); }

void CRotateAroundTowerMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  angle = startAngle;
  CVec2 d = FromAngle(startAngle, 1);
  CVec2 off(radius * d.x, radius * d.y);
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
    angle += task->modifiers.ProjectileSpeed(speed) * dt;
    CVec2 d = FromAngle(angle, 1);
      CVec2 off(radius * d.x, radius * d.y);
    task->MoveTo(off + task->tower->GetPosition());
    if (!(ends && angle >= startAngle + 360)) return;
  }
  task->Finish();
}
