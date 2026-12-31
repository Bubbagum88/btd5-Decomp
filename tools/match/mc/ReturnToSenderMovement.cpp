// MATCH 0xa48f68 _ZN23CReturnToSenderMovementC2Ev
// MATCH 0xa48fec _ZN23CReturnToSenderMovementD2Ev
// MATCH 0xa4909c _ZThn24_N23CReturnToSenderMovementD1Ev
// MATCH 0xa490a4 _ZThn40_N23CReturnToSenderMovementD1Ev
// MATCH 0xa490ac _ZThn56_N23CReturnToSenderMovementD1Ev
// MATCH 0xa490b4 _ZN23CReturnToSenderMovementD0Ev
// MATCH 0xa490d8 _ZThn24_N23CReturnToSenderMovementD0Ev
// MATCH 0xa49100 _ZThn40_N23CReturnToSenderMovementD0Ev
// MATCH 0xa49128 _ZThn56_N23CReturnToSenderMovementD0Ev
// MATCH 0xa49150 _ZNK23CReturnToSenderMovement5CloneEv
// MATCH 0xa491f0 _ZN23CReturnToSenderMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa49210 _ZThn24_N23CReturnToSenderMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa49234 _ZN23CReturnToSenderMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa49254 _ZThn56_N23CReturnToSenderMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa49278 _ZN23CReturnToSenderMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa49298 _ZThn40_N23CReturnToSenderMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa492bc _ZN23CReturnToSenderMovement5OnHitEP6CBloon
// MATCH 0xa492c0 _ZN23CReturnToSenderMovement10LoseTargetEv
// MATCH 0xa492e0 _ZN23CReturnToSenderMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa49500 _ZN23CReturnToSenderMovement6ReturnEv
// NEAR  0xa49618 _ZN23CReturnToSenderMovement6UpdateERKf
// MATCH 0xa498d8 _ZN23CReturnToSenderMovement9GetTargetEv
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

void CReturnToSenderMovement::HandleEvent(CBloonPoppedEvent *event, bool &stop) {
  if (event->bloon == target) LoseTarget();
}
void CReturnToSenderMovement::HandleEvent(CBloonUpgradedEvent *event, bool &stop) {
  if (event->bloon == target) LoseTarget();
}
void CReturnToSenderMovement::HandleEvent(CBloonEscapedEvent *event, bool &stop) {
  if (event->bloon == target) LoseTarget();
}

void CReturnToSenderMovement::OnHit(CBloon *bloon) {}

void CReturnToSenderMovement::LoseTarget() {
  target = 0;
  if (task) task->Finish();
}

void CReturnToSenderMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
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
  if (turnsMOABs && target->GetTypeFlag() >= 0x1000) target->SetAngle(ToDegrees(direction.Angle()) + 90);
}

void CReturnToSenderMovement::Update(const float &dt) {
  if (!task || task->done) return;
  if (target) {
    if (!returning) {
      direction = target->GetPosition() - task->GetPosition();
      direction.Normalise();
    }
    CVec2 step = direction * (returning ? returnSpeed : speed) * dt;
    task->MoveTo(step + task->GetPosition());
    if (returning) {
      target->MoveTo(step + target->GetPosition());
      if (!(step.Dot(home - task->GetPosition()) > 0)) target->MoveTo(home);
      CVec2 d = home - task->GetPosition();
      if (endsNear ? d.LengthSquared() <= homeRadius * homeRadius : !(d.Dot(direction) > 1)) {
        if (!startsAtTarget) task->Arrive();
        task->Finish();
      }
    } else if (target) {
      CVec2 d = target->GetPosition() - task->GetPosition();
      if (d.LengthSquared() <= hitRadius * hitRadius || !(d.Dot(direction) > 0)) Return();
    }
  } else {
    task->Finish();
  }
}

CBloon **CReturnToSenderMovement::GetTarget() { return &target; }
