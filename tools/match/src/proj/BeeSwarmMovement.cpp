// BTD5
// MATCH 0x3c639c _ZN16CTargetingFilterD2Ev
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
// MATCH 0x58c6a0 _GLOBAL__sub_I_BeeSwarmMovement.cpp
// MATCH 0x58cbec _ZN17CBeeSwarmMovementC2Ev
// MATCH 0x58cc54 _ZN17CBeeSwarmMovementD2Ev
// MATCH 0x58ccec _ZThn24_N17CBeeSwarmMovementD1Ev
// MATCH 0x58ccf4 _ZThn40_N17CBeeSwarmMovementD1Ev
// MATCH 0x58ccfc _ZThn56_N17CBeeSwarmMovementD1Ev
// MATCH 0x58cd04 _ZN17CBeeSwarmMovementD0Ev
// MATCH 0x58cd1c _ZThn24_N17CBeeSwarmMovementD0Ev
// MATCH 0x58cd38 _ZThn40_N17CBeeSwarmMovementD0Ev
// MATCH 0x58cd54 _ZThn56_N17CBeeSwarmMovementD0Ev
// MATCH 0x58cd70 _ZNK17CBeeSwarmMovement5CloneEv
// MATCH 0x58cec4 _ZN17CBeeSwarmMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x58d028 _ZThn24_N17CBeeSwarmMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x58d030 _ZN17CBeeSwarmMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x58d194 _ZThn56_N17CBeeSwarmMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x58d19c _ZN17CBeeSwarmMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x58d1bc _ZThn40_N17CBeeSwarmMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x58d1dc _ZN17CBeeSwarmMovement5OnHitEP6CBloon
// MATCH 0x58d278 _ZN17CBeeSwarmMovement10LoseTargetEv
// MATCH 0x58d284 _ZN17CBeeSwarmMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x58d394 _ZN17CBeeSwarmMovement6UpdateERKf
// MATCH 0x58d724 _ZN17CBeeSwarmMovement10FindTargetEv
// MATCH 0x58da20 _ZN17CBeeSwarmMovement9GetTargetEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "movement.h"

// 0 to 1 and -1 to 1, from the tower's numbers.
inline float RandomUnit(CBaseTower *t) { return t->NextRandom() * 4.656613e-10f; }
inline float RandomSigned(CBaseTower *t) { return RandomUnit(t) * 2 - 1; }
inline float RandomTurnTime(CBaseTower *t) { return RandomUnit(t) * 0.8f + 0.2; }

CBeeSwarmMovement::CBeeSwarmMovement()
    : CWeaponTaskMovement(kBeeMovement), speed(0), target(0), range(10), started(false), state(kWandering),
      life(0), age(0), turnsIn(0) {}

CWeaponTaskMovement *CBeeSwarmMovement::Clone() const {
  CBeeSwarmMovement *m = new CBeeSwarmMovement(*this);
  float &x = m->direction.x, &y = m->direction.y;
  if (task && task->weapon && task->tower) {
    CBaseTower *t = task->tower;
    m->life = (t->NextRandom() & 3) + 7;
    m->turnsIn = RandomTurnTime(t);
    x = RandomSigned(t);
    y = RandomSigned(t);
  } else {
    m->life = 8;
    m->turnsIn = 0.2f;
    x = 0;
    y = 0;
  }
  return m;
}

void CBeeSwarmMovement::On(CBloonPoppedEvent *event, bool *stop) {
  if (event->bloon != target) return;
  CBloon *next = event->next;
  if (next) {
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(target->GetPosition());
      p->Fire(target, target->GetPosition(), Vec2(0, 0));
      p->Hit(target);
      target->ApplyStatus(new CBeeTarget(), false);
      return;
    }
  } else if (state == kOnBloon) {
    task->Arrive();
    task->Finish();
    return;
  }
  LoseTarget();
}

void CBeeSwarmMovement::On(CBloonUpgradedEvent *event, bool *stop) {
  if (event->bloon != target) return;
  CBloon *next = event->next;
  if (next) {
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(target->GetPosition());
      p->Fire(target, target->GetPosition(), Vec2(0, 0));
      p->Hit(target);
      target->ApplyStatus(new CBeeTarget(), false);
      return;
    }
  } else if (state == kOnBloon) {
    task->Arrive();
    task->Finish();
    return;
  }
  LoseTarget();
}

void CBeeSwarmMovement::On(CBloonEscapedEvent *event, bool *stop) {
  if (event->bloon == target) LoseTarget();
}

void CBeeSwarmMovement::OnHit(CBloon *bloon) {
  if (target == bloon && target && !task->done) {
    state = kOnBloon;
    direction = Vec2(0, 1);
    direction.Normalise();
    task->SetDirection(direction);
  }
}

void CBeeSwarmMovement::LoseTarget() {
  target = 0;
  state = kWandering;
}

void CBeeSwarmMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  if (!started) {
    CObserver<CBloonPoppedEvent>::Observe(task->systems->events);
    CObserver<CBloonEscapedEvent>::Observe(task->systems->events);
    CObserver<CBloonUpgradedEvent>::Observe(task->systems->events);
    started = true;
  }
}

void CBeeSwarmMovement::Update(const float &dt) {
  age += dt;
  turnsIn -= dt;
  if (age >= life) {
    task->Arrive();
    task->Finish();
  }
  if (!task || task->done) return;
  if (target) {
    if (state == kFlying) {
      direction = target->GetPosition() - task->GetPosition();
      direction.Normalise();
      task->SetDirection(direction);
      Vec2 step = direction * speed * dt;
      task->MoveTo(step + task->GetPosition());
      if (direction.Dot(target->GetPosition() - task->GetPosition()) < 0) task->MoveTo(target->GetPosition());
    } else if (state == kOnBloon) {
      task->MoveTo(target->GetPosition());
    }
  } else {
    if (turnsIn <= 0) {
      CBaseTower *t = task->tower;
      direction.x = RandomSigned(t);
      direction.y = RandomSigned(t);
      turnsIn = RandomTurnTime(t);
    }
    Vec2 step = direction * speed * dt;
    task->MoveTo(step + task->GetPosition());
    task->SetDirection(direction);
    task->SetAngle(direction.Angle());  // radians, where SetAngle takes degrees
    FindTarget();
  }
}

void CBeeSwarmMovement::FindTarget() {
  CBloonManager *manager = task->systems->bloons;
  CProjectile *shot = task->kind == kProjectileTask ? static_cast<CProjectile *>(task) : 0;
  CBloonTargetingFilter filter;
  if (!task->CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, kCamo, 1));
  filter.Add(1, FilterRule(kFilterStatus, kBeeTarget, 1));
  filter.Add(1, FilterRule(kFilterStatus, kBeeSting, 1));
  filter.Add(1, FilterRule(kFilterType, 0x100, 1));
  manager->filter = &filter;
  std::vector<CBloon *> bloons;
  manager->GetBloonsInRange(task->GetPosition(), range, bloons);
  manager->filter = &manager->noFilter;
  CBloon *best = 0;
  float least = 1e37f;
  for (unsigned i = 0; i < bloons.size(); ++i) {
    if (!bloons[i]->WasHitBy(*shot) && !bloons[i]->IsHidden() &&
        bloons[i]->IsInPlay()) {
      float distance = (bloons[i]->GetPosition() - task->GetPosition()).LengthSquared();
      if (distance < least) {
        least = distance;
        best = bloons[i];
      }
    }
  }
  if (best) {
    target = best;
    best->ApplyStatus(new CBeeTarget(), false);
    state = kFlying;
    if (task->kind == kProjectileTask) {
      CProjectile *p = static_cast<CProjectile *>(task);
      p->target = target;
      p->pierce = 1;
    }
  }
}

CBloon **CBeeSwarmMovement::GetTarget() { return &target; }
