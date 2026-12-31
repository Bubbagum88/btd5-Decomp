// MATCH 0xa47644 _ZN16CForwardMovementC2Ev
// MATCH 0xa476a4 _ZN16CForwardMovementD2Ev
// MATCH 0xa476a8 _ZN16CForwardMovementD0Ev
// MATCH 0xa476cc _ZNK16CForwardMovement5CloneEv
// MATCH 0xa4771c _ZN16CForwardMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa4780c _ZN16CForwardMovement6UpdateERKf
#include "movement.h"
#include "track_screen.h"

CForwardMovement::CForwardMovement()
    : CWeaponTaskMovement(kForwardMovement), speed(0), acceleration(1), cutOff(-1), travelled(0), ownDirection(false),
      bounces(false), ends(true) {}
CForwardMovement::~CForwardMovement() {}
CWeaponTaskMovement *CForwardMovement::Clone() const { return new CForwardMovement(*this); }

void CForwardMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  if (task) {
    if (!ownDirection) direction = dir;
    direction.Normalise();
    task->MoveTo(at);
    task->SetDirection(direction);
    cutOff = task->modifiers.ProjectileCutOff(cutOff);
  }
}

void CForwardMovement::Update(const float &dt) {
  if (task && !task->done) {
    CVec2 step = direction * task->modifiers.ProjectileSpeed(speed) * dt;
    CVec2 to = step + task->GetPosition();
    if (bounces) {
      TrackBounds b = task->systems->track->GetBounds(task->tower->GetSide());
      if (to.x < b.left || to.x > b.right) {
        to.x = Clamp(to.x, b.left, b.right);
        direction.x = -direction.x;
      }
      if (to.y < b.top || to.y > b.bottom) {
        to.y = Clamp(to.y, b.top, b.bottom);
        direction.y = -direction.y;
      }
    }
    task->MoveTo(to);
    travelled += step.Length();
    if (cutOff > 0 && travelled >= cutOff) {
      task->Arrive();
      if (ends) task->Finish();
    }
    speed *= acceleration;
  }
}
