// BTD5
// MATCH 0x3c639c _ZN16CTargetingFilterD2Ev
// MATCH 0x3d1344 _ZN16CTargetingFilterC2ERKS_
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
// MATCH 0x593d5c _GLOBAL__sub_I_TargetMovement.cpp
// MATCH 0x5942a8 _ZN15CTargetMovementC2Ev
// MATCH 0x594324 _ZN15CTargetMovementD2Ev
// MATCH 0x5943bc _ZThn24_N15CTargetMovementD1Ev
// MATCH 0x5943c4 _ZThn40_N15CTargetMovementD1Ev
// MATCH 0x5943cc _ZThn56_N15CTargetMovementD1Ev
// MATCH 0x5943d4 _ZN15CTargetMovementD0Ev
// MATCH 0x5943ec _ZThn24_N15CTargetMovementD0Ev
// MATCH 0x594408 _ZThn40_N15CTargetMovementD0Ev
// MATCH 0x594424 _ZThn56_N15CTargetMovementD0Ev
// MATCH 0x594440 _ZN15CTargetMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x594460 _ZThn24_N15CTargetMovement2OnEP17CBloonPoppedEventPb
// MATCH 0x594480 _ZN15CTargetMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x5944a0 _ZThn56_N15CTargetMovement2OnEP19CBloonUpgradedEventPb
// MATCH 0x5944c0 _ZN15CTargetMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x5944e0 _ZThn40_N15CTargetMovement2OnEP18CBloonEscapedEventPb
// MATCH 0x594500 _ZNK15CTargetMovement5CloneEv
// MATCH 0x594574 _ZN15CTargetMovement5OnHitEP6CBloon
// MATCH 0x594588 _ZN15CTargetMovement10LoseTargetEv
// MATCH 0x5945b4 _ZN15CTargetMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x5947c8 _ZN15CTargetMovement6UpdateERKf
// MATCH 0x594b88 _ZN15CTargetMovement10FindTargetEv
// MATCH 0x59512c _ZN15CTargetMovement9GetTargetEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <math.h>
#include "movement.h"

float AngleBetween(Vec2 a, Vec2 b);                // 0x879e88, degrees

CTargetMovement::CTargetMovement()
    : CWeaponTaskMovement(kTargetMovement), target(0), range(0), arc(0), turnSpeed(0), speed(0), mode(1),
      travelled(0), cutOff(-1), endsAlone(false), findsOwnTarget(false), leavesCarrier(false), rangeSquared(0) {}
CWeaponTaskMovement *CTargetMovement::Clone() const { return new CTargetMovement(*this); }

void CTargetMovement::On(CBloonPoppedEvent *event, bool *stop) {
  if (event->bloon == target) target = event->next;
}
void CTargetMovement::On(CBloonUpgradedEvent *event, bool *stop) {
  if (event->bloon == target) target = event->next;
}
void CTargetMovement::On(CBloonEscapedEvent *event, bool *stop) {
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

void CTargetMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  direction = dir;
  direction.Normalise();
  if (leavesCarrier && task->tower->spotter) {
    travelled = -1;
    from = task->tower->spotter->GetPosition();
    float r = task->tower->spotter->GetWeaponRange();
    rangeSquared = r * r;
  }
  if (task) {
    CObserver<CBloonPoppedEvent>::Observe(task->systems->events);
    CObserver<CBloonEscapedEvent>::Observe(task->systems->events);
    CObserver<CBloonUpgradedEvent>::Observe(task->systems->events);
    if (bloon && !findsOwnTarget) {
      Vec2 d = bloon->GetPosition() - task->GetPosition();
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
  if (target && (target->popped || target->WasHitBy(*shot))) target = 0;
  CBloon *bloon = target;
  if (!bloon) bloon = FindTarget();
  if (bloon) {
    float most = ToRadians(turnSpeed * dt);
    Vec2 d = bloon->GetPosition() - task->GetPosition();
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
  float s = task->GetModifiers().ProjectileSpeed(speed) * dt;
  Vec2 step = direction * s;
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
  const SWeaponInfo *info = task->weapons->GetInfo(task->source.type.tower, task->source.type.weapon);
  CBloonTargetingFilter filter = info->filter;
  if (!task->CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, kCamo, 1));
  manager->filter = &filter;
  manager->GetBloonsInRange(task->GetPosition(), range, bloons);
  manager->filter = &manager->noFilter;
  unsigned n = bloons.size();
  Vec2 at = task->GetPosition();
  CBloon *best = 0;
  switch (mode) {
    case 1: {
      float most = -1;
      for (unsigned i = 0; i < n; ++i) {
        CBloon *b = bloons[i];
        if (b->IsInPlay() && !b->IsHidden() && !b->WasHitBy(*shot)) {
          Vec2 d = bloons[i]->GetPosition() - at;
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
        if (b->IsInPlay() && !b->IsHidden() && !b->WasHitBy(*shot)) {
          Vec2 d = bloons[i]->GetPosition() - at;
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
        if (b->IsInPlay() && !b->IsHidden() && !b->WasHitBy(*shot)) {
          Vec2 d = bloons[i]->GetPosition() - at;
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
        if (b->IsInPlay() && !b->IsHidden() && !b->WasHitBy(*shot)) {
          unsigned rbe = bloons[i]->GetRBE();
          Vec2 d = bloons[i]->GetPosition() - at;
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
