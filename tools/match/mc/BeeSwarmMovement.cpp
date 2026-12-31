// MATCH 0xa466a0 _ZN17CBeeSwarmMovementC2Ev
// MATCH 0xa467d4 _ZThn24_N17CBeeSwarmMovementD1Ev
// MATCH 0xa467dc _ZThn40_N17CBeeSwarmMovementD1Ev
// MATCH 0xa467e4 _ZThn56_N17CBeeSwarmMovementD1Ev
// MATCH 0xa467ec _ZN17CBeeSwarmMovementD0Ev
// MATCH 0xa46810 _ZThn24_N17CBeeSwarmMovementD0Ev
// MATCH 0xa46838 _ZThn40_N17CBeeSwarmMovementD0Ev
// MATCH 0xa46860 _ZThn56_N17CBeeSwarmMovementD0Ev
// MATCH 0xa46724 _ZN17CBeeSwarmMovementD2Ev
// MATCH 0xa46888 _ZNK17CBeeSwarmMovement5CloneEv
// MATCH 0xa469e0 _ZN17CBeeSwarmMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa46b40 _ZThn24_N17CBeeSwarmMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa46b48 _ZN17CBeeSwarmMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa46ca8 _ZThn56_N17CBeeSwarmMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa46cb0 _ZN17CBeeSwarmMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa46cd0 _ZThn40_N17CBeeSwarmMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa46cf4 _ZN17CBeeSwarmMovement5OnHitEP6CBloon
// MATCH 0xa46d88 _ZN17CBeeSwarmMovement10LoseTargetEv
// MATCH 0xa46d94 _ZN17CBeeSwarmMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa46ea4 _ZN17CBeeSwarmMovement6UpdateERKf
// MATCH 0xa47200 _ZN17CBeeSwarmMovement10FindTargetEv
// MATCH 0xa4763c _ZN17CBeeSwarmMovement9GetTargetEv
#include "movement.h"

// 0 to 1 and -1 to 1, from the tower's numbers.
inline float RandomUnit(CBaseTower *t) { return t->NextRandom() * 4.656613e-10f; }
inline float RandomSigned(CBaseTower *t) { return RandomUnit(t) * 2 - 1; }
inline float RandomTurnTime(CBaseTower *t) { return RandomUnit(t) * 0.8f + 0.2f; }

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

void CBeeSwarmMovement::HandleEvent(CBloonPoppedEvent *event, bool &stop) {
  if (event->bloon != target) return;
  if (NextOf(event)) {
    CBloon *next = NextOf(event);
    if (!next) return;
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(target->GetPosition());
      p->Fire(target, target->GetPosition(), CVec2(0, 0));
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

void CBeeSwarmMovement::HandleEvent(CBloonUpgradedEvent *event, bool &stop) {
  if (event->bloon != target) return;
  if (NextOf(event)) {
    CBloon *next = NextOf(event);
    if (!next) return;
    CWeaponTask *t = task;
    target = next;
    if (t->kind == kProjectileTask && !target->Has(kBeeSting)) {
      CProjectile *p = static_cast<CProjectile *>(t);
      p->pierce = 1;
      p->MoveTo(target->GetPosition());
      p->Fire(target, target->GetPosition(), CVec2(0, 0));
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

void CBeeSwarmMovement::HandleEvent(CBloonEscapedEvent *event, bool &stop) {
  if (event->bloon == target) LoseTarget();
}

void CBeeSwarmMovement::OnHit(CBloon *bloon) {
  if (target == bloon && target && !task->done) {
    state = kOnBloon;
    direction = CVec2(0, 1);
    direction.Normalise();
    task->SetDirection(direction);
  }
}

void CBeeSwarmMovement::LoseTarget() {
  target = 0;
  state = kWandering;
}

void CBeeSwarmMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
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
      CVec2 step = direction * speed * dt;
      task->MoveTo(step + task->GetPosition());
      if ((target->GetPosition() - task->GetPosition()).Dot(direction) < 0) task->MoveTo(target->GetPosition());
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
    CVec2 step = direction * speed * dt;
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
  filter.Add(1, FilterRule(kFilterType, 0x200, 1));
  manager->filter = &filter;
  std::vector<CBloon *> bloons;
  manager->GetBloonsInRange(task->GetPosition(), range, bloons);
  manager->filter = &manager->noFilter;
  CBloon *best = 0;
  float least = 1e37f;
  for (unsigned i = 0; i < bloons.size(); ++i) {
    if (!bloons[i]->WasHitBy(*(const Projectile *)shot) && !bloons[i]->IsHidden() && !bloons[i]->IsUnderBridge() &&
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
    if (task && task->kind == kProjectileTask) {
      CProjectile *p = static_cast<CProjectile *>(task);
      p->target = target;
      p->pierce = 1;
    }
  }
}

CBloon **CBeeSwarmMovement::GetTarget() { return &target; }
