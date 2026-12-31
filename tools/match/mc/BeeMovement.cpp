// MATCH 0xa45c74 _ZN12CBeeMovementC2Ev
// MATCH 0xa45cec _ZN12CBeeMovementD2Ev
// MATCH 0xa45d9c _ZThn24_N12CBeeMovementD1Ev
// MATCH 0xa45da4 _ZThn40_N12CBeeMovementD1Ev
// MATCH 0xa45dac _ZThn56_N12CBeeMovementD1Ev
// MATCH 0xa45db4 _ZN12CBeeMovementD0Ev
// MATCH 0xa45dd8 _ZThn24_N12CBeeMovementD0Ev
// MATCH 0xa45e00 _ZThn40_N12CBeeMovementD0Ev
// MATCH 0xa45e28 _ZThn56_N12CBeeMovementD0Ev
// MATCH 0xa45e50 _ZNK12CBeeMovement5CloneEv
// MATCH 0xa45ed8 _ZN12CBeeMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa46010 _ZThn24_N12CBeeMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa46018 _ZN12CBeeMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa46150 _ZThn56_N12CBeeMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa46158 _ZN12CBeeMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa46178 _ZThn40_N12CBeeMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa4619c _ZN12CBeeMovement5OnHitEP6CBloon
// MATCH 0xa46240 _ZN12CBeeMovement10LoseTargetEv
// MATCH 0xa46300 _ZN12CBeeMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa464b4 _ZN12CBeeMovement6UpdateERKf
// MATCH 0xa46698 _ZN12CBeeMovement9GetTargetEv
#include "movement.h"

CBeeMovement::CBeeMovement()
    : CWeaponTaskMovement(kBeeMovement), speed(0), returnSpeed(0), target(0), started(false), state(kFlying) {}
CWeaponTaskMovement *CBeeMovement::Clone() const { return new CBeeMovement(*this); }

void CBeeMovement::HandleEvent(CBloonPoppedEvent *event, bool &stop) {
  if (event->bloon != target) return;
  if (NextOf(event)) {
    CBloon *next = NextOf(event);
    if (!next) return;
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(event->bloon->GetPosition());
      p->Fire(target, event->bloon->GetPosition(), CVec2(0, 0));
      p->Hit(target);
      target->ApplyStatus(new CBeeTarget(), false);
      return;
    }
  }
  LoseTarget();
}

void CBeeMovement::HandleEvent(CBloonUpgradedEvent *event, bool &stop) {
  if (event->bloon != target) return;
  if (NextOf(event)) {
    CBloon *next = NextOf(event);
    if (!next) return;
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(event->bloon->GetPosition());
      p->Fire(target, event->bloon->GetPosition(), CVec2(0, 0));
      p->Hit(target);
      target->ApplyStatus(new CBeeTarget(), false);
      return;
    }
  }
  LoseTarget();
}

void CBeeMovement::HandleEvent(CBloonEscapedEvent *event, bool &stop) {
  if (event->bloon == target) LoseTarget();
}

void CBeeMovement::OnHit(CBloon *bloon) {
  if (target == bloon && target && !task->done) {
    state = kOnBloon;
    direction = CVec2(0, 1);
    direction.Normalise();
    task->SetDirection(direction);
    task->Arrive();
  }
}

void CBeeMovement::LoseTarget() {
  target = 0;
  CVec2 &d = direction;
  d = home - task->GetPosition();
  d.Normalise();
  task->SetDirection(d);
  state = kReturning;
  CBloon **t = task->GetTarget();
  if (*t) *t = 0;
}

void CBeeMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  if (!started) {
    CObserver<CBloonPoppedEvent>::Observe(task->systems->events);
    CObserver<CBloonEscapedEvent>::Observe(task->systems->events);
    CObserver<CBloonUpgradedEvent>::Observe(task->systems->events);
    home = t->GetPosition();
    started = true;
  }
  target = bloon;
  direction = dir;
  direction.Normalise();
  task->SetDirection(direction);
}

void CBeeMovement::Update(const float &dt) {
  if (!task || task->done) return;
  if (!target && state != kReturning) state = kReturning;
  CVec2 step;
  if (state == kFlying) {
    direction = target->GetPosition() - task->GetPosition();
    direction.Normalise();
    task->SetDirection(direction);
    step = direction * speed * dt;
  }
  if (state == kOnBloon) task->MoveTo(target->GetPosition());
  if (state == kReturning) {
    step = direction * returnSpeed * dt;
    if ((home - task->GetPosition()).Dot(direction) <= 0) {
      if (task->weapon) --task->weapon->shotsOut;
      task->Finish();
    }
  }
  task->MoveTo(step + task->GetPosition());
}

CBloon **CBeeMovement::GetTarget() { return &target; }
