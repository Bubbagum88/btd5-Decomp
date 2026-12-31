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
// MATCH 0x58b2e4 _GLOBAL__sub_I_BeeMovement.cpp
// MATCH 0x58b830 _ZN12CBeeMovementC2Ev
// MATCH 0x58b890 _ZN12CBeeMovementD2Ev
// MATCH 0x58b928 _ZThn24_N12CBeeMovementD1Ev
// MATCH 0x58b930 _ZThn40_N12CBeeMovementD1Ev
// MATCH 0x58b938 _ZThn56_N12CBeeMovementD1Ev
// MATCH 0x58b940 _ZN12CBeeMovementD0Ev
// MATCH 0x58b958 _ZThn24_N12CBeeMovementD0Ev
// MATCH 0x58b974 _ZThn40_N12CBeeMovementD0Ev
// MATCH 0x58b990 _ZThn56_N12CBeeMovementD0Ev
// MATCH 0x58b9ac _ZNK12CBeeMovement5CloneEv
// MATCH 0x58ba18 _ZN12CBeeMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x58bb48 _ZThn24_N12CBeeMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x58bb50 _ZN12CBeeMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x58bc80 _ZThn56_N12CBeeMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x58bc88 _ZN12CBeeMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x58bca8 _ZThn40_N12CBeeMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x58bcc8 _ZN12CBeeMovement5OnHitEP6CBloon
// MATCH 0x58bd74 _ZN12CBeeMovement10LoseTargetEv
// MATCH 0x58be24 _ZN12CBeeMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x58bfc4 _ZN12CBeeMovement6UpdateERKf
// MATCH 0x58c1c4 _ZN12CBeeMovement9GetTargetEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "movement.h"

CBeeMovement::CBeeMovement()
    : CWeaponTaskMovement(kBeeMovement), speed(0), returnSpeed(0), target(0), started(false), state(kFlying) {}
CWeaponTaskMovement *CBeeMovement::Clone() const { return new CBeeMovement(*this); }

void CBeeMovement::On(CBloonPoppedEvent *event, bool *stop) {
  if (event->bloon != target) return;
  CBloon *next = event->next;
  if (next) {
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(event->bloon->GetPosition());
      p->Fire(target, event->bloon->GetPosition(), Vec2(0, 0));
      p->Hit(target);
      target->ApplyStatus(new CBeeTarget(), false);
      return;
    }
  }
  LoseTarget();
}

void CBeeMovement::On(CBloonUpgradedEvent *event, bool *stop) {
  if (event->bloon != target) return;
  CBloon *next = event->next;
  if (next) {
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(event->bloon->GetPosition());
      p->Fire(target, event->bloon->GetPosition(), Vec2(0, 0));
      p->Hit(target);
      target->ApplyStatus(new CBeeTarget(), false);
      return;
    }
  }
  LoseTarget();
}

void CBeeMovement::On(CBloonEscapedEvent *event, bool *stop) {
  if (event->bloon == target) LoseTarget();
}

void CBeeMovement::OnHit(CBloon *bloon) {
  if (target == bloon && target && !task->done) {
    state = kOnBloon;
    direction = Vec2(0, 1);
    direction.Normalise();
    task->SetDirection(direction);
    task->Arrive();
  }
}

void CBeeMovement::LoseTarget() {
  target = 0;
  Vec2 &d = direction;
  d = home - task->GetPosition();
  d.Normalise();
  task->SetDirection(d);
  state = kReturning;
  CBloon **t = task->GetTarget();
  if (*t) *t = 0;
}

void CBeeMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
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
  Vec2 step;
  if (state == kFlying) {
    direction = target->GetPosition() - task->GetPosition();
    direction.Normalise();
    task->SetDirection(direction);
    step = direction * speed * dt;
  }
  if (state == kOnBloon) task->MoveTo(target->GetPosition());
  if (state == kReturning) {
    step = direction * returnSpeed * dt;
    if (direction.Dot(home - task->GetPosition()) <= 0) {
      if (task->weapon) --task->weapon->shotsOut;
      task->Finish();
    }
  }
  task->MoveTo(step + task->GetPosition());
}

CBloon **CBeeMovement::GetTarget() { return &target; }
