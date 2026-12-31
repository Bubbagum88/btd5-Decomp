// MATCH 0xa49b30 _ZN15CTargetMovementC2Ev
// MATCH 0xa49bc4 _ZN15CTargetMovementD2Ev
// MATCH 0xa49c74 _ZThn24_N15CTargetMovementD1Ev
// MATCH 0xa49c7c _ZThn40_N15CTargetMovementD1Ev
// MATCH 0xa49c84 _ZThn56_N15CTargetMovementD1Ev
// MATCH 0xa49c8c _ZN15CTargetMovementD0Ev
// MATCH 0xa49cb0 _ZThn24_N15CTargetMovementD0Ev
// MATCH 0xa49cd8 _ZThn40_N15CTargetMovementD0Ev
// MATCH 0xa49d00 _ZThn56_N15CTargetMovementD0Ev
// MATCH 0xa49d28 _ZN15CTargetMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa49d44 _ZThn24_N15CTargetMovement11HandleEventEP17CBloonPoppedEventRb
// MATCH 0xa49d60 _ZN15CTargetMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa49d7c _ZThn56_N15CTargetMovement11HandleEventEP19CBloonUpgradedEventRb
// MATCH 0xa49d98 _ZN15CTargetMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa49db8 _ZThn40_N15CTargetMovement11HandleEventEP18CBloonEscapedEventRb
// MATCH 0xa49ddc _ZNK15CTargetMovement5CloneEv
// MATCH 0xa49e6c _ZN15CTargetMovement5OnHitEP6CBloon
// MATCH 0xa49e80 _ZN15CTargetMovement10LoseTargetEv
// MATCH 0xa49eac _ZN15CTargetMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa4a110 _ZN15CTargetMovement6UpdateERKf
// MATCH 0xa4a458 _ZN15CTargetMovement10FindTargetEv
// MATCH 0xa4acc8 _ZN15CTargetMovement9GetTargetEv
#include <math.h>
#include "movement.h"

float AngleBetween(CVec2 a, CVec2 b);                // 0xca657c, degrees

CTargetMovement::CTargetMovement()
    : CWeaponTaskMovement(kTargetMovement), target(0), range(0), arc(0), turnSpeed(0), speed(0), mode(1),
      travelled(0), cutOff(-1), endsAlone(false), findsOwnTarget(false), leavesCarrier(false), rangeSquared(0) {}
CWeaponTaskMovement *CTargetMovement::Clone() const { return new CTargetMovement(*this); }

void CTargetMovement::HandleEvent(CBloonPoppedEvent *event, bool &stop) {
  if (event->bloon == target) target = event->next;
}
void CTargetMovement::HandleEvent(CBloonUpgradedEvent *event, bool &stop) {
  if (event->bloon == target) target = event->next;
}
void CTargetMovement::HandleEvent(CBloonEscapedEvent *event, bool &stop) {
  if (event->bloon == target) LoseTarget();
}

void CTargetMovement::OnHit(CBloon *bloon) {
  target = 0;
  if (leavesCarrier) travelled = 0;
}

void CTargetMovement::LoseTarget() {
  target = 0;
  if (leavesCarrier) travelled = 0;
  if (endsAlone) task->Finish();
}

void CTargetMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  direction = dir;
  direction.Normalise();
  cutOff = task->modifiers.ProjectileCutOff(cutOff);
  if (leavesCarrier && task->tower->spotter) {
    travelled = -1;
    from = task->tower->spotter->GetPosition();
    float r = task->tower->spotter->GetWeaponRange();
    rangeSquared = r * r;
  }
  if (task) {
    if (task->weapon) mode = task->weapon->targetMode.set ? task->weapon->targetMode.value : task->tower->targetMode;
    CObserver<CBloonPoppedEvent>::Observe(task->systems->events);
    CObserver<CBloonEscapedEvent>::Observe(task->systems->events);
    CObserver<CBloonUpgradedEvent>::Observe(task->systems->events);
    if (bloon && !findsOwnTarget) {
      CVec2 d = bloon->GetPosition() - task->GetPosition();
      float angle = AngleBetween(direction, d);
      if (Abs((double)angle) <= arc) target = bloon;
    }
  }
}

inline float WrapTurn(float a) {
  while (a < -3.1415927f) a += 6.2831855f;
  while (a > 3.1415927f) a -= 6.2831855f;
  return a;
}

void CTargetMovement::Update(const float &dt) {
  if (!task || task->done) return;
  CProjectile *shot = task->kind == kProjectileTask ? static_cast<CProjectile *>(task) : 0;
  if (target && (target->popped || target->WasHitBy(*(const Projectile *)shot))) target = 0;
  CBloon *bloon = target;
  if (!bloon) bloon = FindTarget();
  if (bloon) {
    float most = ToRadians(turnSpeed * dt);
    CVec2 d = bloon->GetPosition() - task->GetPosition();
    float turn = WrapTurn(atan2f(d.y, d.x) - direction.Angle());
    float t = turn < -most ? -most : turn;
    turn = turn > most ? most : t;
    float a = direction.Angle() + turn;
    a = WrapTurn(a);
    direction.SetAngle(a);
  } else if (endsAlone) {
    task->Finish();
    return;
  }
  float s = task->modifiers.ProjectileSpeed(speed) * dt;
  CVec2 step = direction * s;
  if (travelled >= 0) {
    travelled += s;
  } else if (leavesCarrier && (from - task->GetPosition()).LengthSquared() <= rangeSquared) {
    travelled = 0;
  }
  task->MoveTo(step + task->GetPosition());
  task->SetDirection(direction);
  if (cutOff > 0 && travelled >= cutOff) {
    task->Arrive();
    task->Finish();
  }
}

CBloon *CTargetMovement::FindTarget() {
  CProjectile *shot = task->kind == kProjectileTask ? static_cast<CProjectile *>(task) : 0;
  CBloonManager *manager = task->systems->bloons;
  std::vector<CBloon *> bloons;
  CBloonTargetingFilter filter =
      task->systems->weapons->GetInfo(task->source.type.tower, task->source.type.weapon)->filter;
  if (!task->CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, kCamo, 1));
  manager->filter = &filter;
  manager->GetBloonsInRange(task->GetPosition(), range, bloons);
  manager->filter = &manager->noFilter;
  size_t n = bloons.size();
  CVec2 at = task->GetPosition();
  CBloon *best = 0;
  switch (mode) {
    case 1: {
      float most = -1;
      for (unsigned i = 0; i < n; ++i) {
        CBloon *b = bloons[i];
        if (b->IsInPlay() && !b->IsHidden() && !b->IsUnderBridge() && !b->WasHitBy(*(const Projectile *)shot)) {
          CVec2 d = bloons[i]->GetPosition() - at;
          float distance = bloons[i]->distance;
          float angle = AngleBetween(direction, d);
          if (distance >= most && Abs((double)angle) <= arc) {
            best = bloons[i];
            most = distance;
          }
        }
      }
      break;
    }
    case 2: {
      float least = 1e37f;
      for (unsigned i = 0; i < n; ++i) {
        CBloon *b = bloons[i];
        if (b->IsInPlay() && !b->IsHidden() && !b->IsUnderBridge() && !b->WasHitBy(*(const Projectile *)shot)) {
          CVec2 d = bloons[i]->GetPosition() - at;
          float distance = bloons[i]->distance;
          float angle = AngleBetween(direction, d);
          if (distance <= least && Abs((double)angle) <= arc) {
            best = bloons[i];
            least = distance;
          }
        }
      }
      break;
    }
    case 4: {
      float least = 1e37f;
      for (unsigned i = 0; i < n; ++i) {
        CBloon *b = bloons[i];
        if (b->IsInPlay() && !b->IsHidden() && !b->IsUnderBridge() && !b->WasHitBy(*(const Projectile *)shot)) {
          CVec2 d = bloons[i]->GetPosition() - at;
          float angle = AngleBetween(direction, d);
          float distance = d.LengthSquared();
          if (distance <= least && Abs((double)angle) <= arc) {
            best = bloons[i];
            least = distance;
          }
        }
      }
      break;
    }
    case 8: {
      unsigned most = 0;
      for (unsigned i = 0; i < n; ++i) {
        CBloon *b = bloons[i];
        if (b->IsInPlay() && !b->IsHidden() && !b->IsUnderBridge() && !b->WasHitBy(*(const Projectile *)shot)) {
          unsigned rbe = bloons[i]->GetRBE();
          CVec2 d = bloons[i]->GetPosition() - at;
          float angle = AngleBetween(direction, d);
          if (rbe >= most && Abs((double)angle) <= arc) {
            best = bloons[i];
            most = rbe;
          }
        }
      }
      break;
    }
  }
  return best;
}

CBloon **CTargetMovement::GetTarget() { return &target; }
