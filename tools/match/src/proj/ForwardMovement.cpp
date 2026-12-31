// BTD5
// MATCH 0x58da28 __cxx_global_array_dtor
// MATCH 0x58dc70 __cxx_global_array_dtor.45
// MATCH 0x58db4c __cxx_global_array_dtor.25
// MATCH 0x58defc __cxx_global_array_dtor.50
// MATCH 0x58df6c _GLOBAL__sub_I_ForwardMovement.cpp
// MATCH 0x58e538 _ZN16CForwardMovementC2Ev
// MATCH 0x58e58c _ZN16CForwardMovementD2Ev
// MATCH 0x58e590 _ZN16CForwardMovementD0Ev
// MATCH 0x58e5a8 _ZNK16CForwardMovement5CloneEv
// MATCH 0x58e5e8 _ZN16CForwardMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x58e768 _ZN16CForwardMovement6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "movement.h"

CForwardMovement::CForwardMovement()
    : CWeaponTaskMovement(kForwardMovement), speed(0), acceleration(1), cutOff(-1), travelled(0), radius(0), ownDirection(false),
      bounces(false), ends(true) {}
CForwardMovement::~CForwardMovement() {}
CWeaponTaskMovement *CForwardMovement::Clone() const { return new CForwardMovement(*this); }

void CForwardMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  Vec2 p = at;
  if (bounces) {
    TrackBounds b = task->systems->track->GetBounds(task->tower->GetSide());
    float left = b.left + radius, right = b.right - radius;
    float top = b.top + radius, bottom = b.bottom - radius;
    if (p.x < left || at.x > right) p.x = Clamp((double)at.x, (double)left, (double)right);
    if (p.y < top || at.y > bottom) p.y = Clamp((double)at.y, (double)top, (double)bottom);
  }
  if (task) {
    if (!ownDirection) direction = dir;
    direction.Normalise();
    task->MoveTo(p);
    task->SetDirection(direction);
    cutOff = task->modifiers.ProjectileCutOff(cutOff);
  }
}

void CForwardMovement::Update(const float &dt) {
  if (task && !task->done) {
    Vec2 step = direction * task->GetModifiers().ProjectileSpeed(speed) * dt;
    Vec2 to = step + task->GetPosition();
    if (bounces) {
      TrackBounds b = task->systems->track->GetBounds(task->tower->GetSide());
      float left = b.left + radius, right = b.right - radius;
      float top = b.top + radius, bottom = b.bottom - radius;
      if (to.x < left || to.x > right) {
        to.x = Clamp((double)to.x, (double)left, (double)right);
        direction.x = -direction.x;
      }
      if (to.y < top || to.y > bottom) {
        to.y = Clamp((double)to.y, (double)top, (double)bottom);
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
