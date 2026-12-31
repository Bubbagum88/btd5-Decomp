// BTD5
// MATCH 0x451098 _ZN9CObserverI17CBloonPoppedEventE7ReceiveEP6IEventPb
// MATCH 0x4510d8 _ZN9CObserverI17CBloonPoppedEventE11ManagerGoneEv
// MATCH 0x4510e0 _ZN9CObserverI17CBloonPoppedEventE2OnEPS0_
// MATCH 0x4510e4 _ZN9CObserverI17CBloonPoppedEventED2Ev
// MATCH 0x451120 _ZN9CObserverI17CBloonPoppedEventED0Ev
// MATCH 0x45115c _ZN9CObserverI17CBloonPoppedEventE2OnEPS0_Pb
// MATCH 0x4b4c0c _ZN9CObserverI18CBloonEscapedEventE7ReceiveEP6IEventPb
// MATCH 0x4b4c4c _ZN9CObserverI18CBloonEscapedEventE11ManagerGoneEv
// MATCH 0x4b4c54 _ZN9CObserverI18CBloonEscapedEventE2OnEPS0_
// MATCH 0x4b4ca4 _ZN9CObserverI19CBloonUpgradedEventED2Ev
// MATCH 0x4b4ce0 _ZN9CObserverI19CBloonUpgradedEventED0Ev
// MATCH 0x4b4d1c _ZN9CObserverI19CBloonUpgradedEventE7ReceiveEP6IEventPb
// MATCH 0x4b4d5c _ZN9CObserverI19CBloonUpgradedEventE11ManagerGoneEv
// MATCH 0x4b4d64 _ZN9CObserverI19CBloonUpgradedEventE2OnEPS0_Pb
// MATCH 0x4b4d70 _ZN9CObserverI19CBloonUpgradedEventE2OnEPS0_
// MATCH 0x4b4d74 _ZN9CObserverI18CBloonEscapedEventED2Ev
// MATCH 0x4b4db0 _ZN9CObserverI18CBloonEscapedEventED0Ev
// MATCH 0x4b4dec _ZN9CObserverI18CBloonEscapedEventE2OnEPS0_Pb
// MATCH 0x591e60 _GLOBAL__sub_I_ReturnToSenderMovement.cpp
// MATCH 0x5923ac _ZN23CReturnToSenderMovementC2Ev
// MATCH 0x592418 _ZN23CReturnToSenderMovementD2Ev
// MATCH 0x5924b0 _ZThn24_N23CReturnToSenderMovementD1Ev
// MATCH 0x5924b8 _ZThn40_N23CReturnToSenderMovementD1Ev
// MATCH 0x5924c0 _ZThn56_N23CReturnToSenderMovementD1Ev
// MATCH 0x5924c8 _ZN23CReturnToSenderMovementD0Ev
// MATCH 0x5924e0 _ZThn24_N23CReturnToSenderMovementD0Ev
// MATCH 0x5924fc _ZThn40_N23CReturnToSenderMovementD0Ev
// MATCH 0x592518 _ZThn56_N23CReturnToSenderMovementD0Ev
// MATCH 0x592534 _ZNK23CReturnToSenderMovement5CloneEv
// MATCH 0x5925b0 _ZN23CReturnToSenderMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x5925d0 _ZThn24_N23CReturnToSenderMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x5925f0 _ZN23CReturnToSenderMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x592610 _ZThn56_N23CReturnToSenderMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x592630 _ZN23CReturnToSenderMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x592650 _ZThn40_N23CReturnToSenderMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x592670 _ZN23CReturnToSenderMovement5OnHitEP6CBloon
// MATCH 0x592674 _ZN23CReturnToSenderMovement10LoseTargetEv
// MATCH 0x592694 _ZN23CReturnToSenderMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x5928bc _ZN23CReturnToSenderMovement6ReturnEv
// MATCH 0x5929b8 _ZN23CReturnToSenderMovement6UpdateERKf
// MATCH 0x592c7c _ZN23CReturnToSenderMovement9GetTargetEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "movement.h"

CReturnToSenderMovement::CReturnToSenderMovement()
    : CWeaponTaskMovement(kReturnToSenderMovement), speed(0), returnSpeed(0), returning(false), target(0),
      turnsMOABs(false), endsNear(false), startsAtTarget(false), homeRadius(1), hitRadius(10) {}
CWeaponTaskMovement *CReturnToSenderMovement::Clone() const {
  CReturnToSenderMovement *m = new CReturnToSenderMovement(*this);
  m->turnsMOABs = turnsMOABs;
  m->endsNear = endsNear;
  return m;
}

void CReturnToSenderMovement::On(CBloonPoppedEvent *event, bool *stop) {
  if (event->bloon == target) LoseTarget();
}
void CReturnToSenderMovement::On(CBloonUpgradedEvent *event, bool *stop) {
  if (event->bloon == target) LoseTarget();
}
void CReturnToSenderMovement::On(CBloonEscapedEvent *event, bool *stop) {
  if (event->bloon == target) LoseTarget();
}

void CReturnToSenderMovement::OnHit(CBloon *bloon) {}

void CReturnToSenderMovement::LoseTarget() {
  target = 0;
  if (task) task->Finish();
}

void CReturnToSenderMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  CObserver<CBloonPoppedEvent>::Observe(task->systems->events);
  CObserver<CBloonEscapedEvent>::Observe(task->systems->events);
  CObserver<CBloonUpgradedEvent>::Observe(task->systems->events);
  home = t->GetPosition();
  target = bloon;
  direction = dir;
  direction.Normalise();
  task->SetDirection(direction);
  if (target) target->state.frozen = true;
  if (startsAtTarget && target) {
    t->MoveTo(target->GetPosition());
    CProjectile *p = dynamic_cast<CProjectile *>(task);
    if (p) p->Hit(target);
    Return();
  }
}

void CReturnToSenderMovement::Return() {
  direction = home - task->GetPosition();
  direction.Normalise();
  returning = true;
  if (target) target->SetLayer(4);
  if (turnsMOABs && target->GetTypeFlag() >= 0x2000) target->SetAngle(ToDegrees(direction.Angle()) + 90);
}

void CReturnToSenderMovement::Update(const float &dt) {
  if (!task || task->done) return;
  if (target) {
    if (!returning) {
      direction = target->GetPosition() - task->GetPosition();
      direction.Normalise();
    }
    Vec2 step = direction * (returning ? returnSpeed : speed) * dt;
    task->MoveTo(step + task->GetPosition());
    if (returning) {
      target->MoveTo(step + target->GetPosition());
      if ((home - task->GetPosition()).Dot(step) <= 0) target->MoveTo(home);
      Vec2 d = home - task->GetPosition();
      if (endsNear ? d.LengthSquared() <= homeRadius * homeRadius : direction.Dot(d) <= 0) {
        if (!startsAtTarget) task->Arrive();
        task->Finish();
      }
    } else if (target) {
      Vec2 d = target->GetPosition() - task->GetPosition();
      if (d.LengthSquared() <= hitRadius * hitRadius || direction.Dot(d) <= 0) Return();
    }
  } else {
    task->Finish();
  }
}

CBloon **CReturnToSenderMovement::GetTarget() { return &target; }
