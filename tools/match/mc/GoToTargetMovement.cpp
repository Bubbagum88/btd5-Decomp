// MATCH 0xa479c4 _ZN19CGoToTargetMovementC2Ev
// MATCH 0xa47a44 _ZN19CGoToTargetMovementD2Ev
// MATCH 0xa47b04 _ZN19CGoToTargetMovementD0Ev
// MATCH 0xa47bcc _ZNK19CGoToTargetMovement5CloneEv
// MATCH 0xa47e44 _ZN19CGoToTargetMovement5OnHitEP6CBloon
// MATCH 0xa48084 _ZN19CGoToTargetMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa480e0 _ZN19CGoToTargetMovement6UpdateERKf
#include "movement.h"

CGoToTargetMovement::CGoToTargetMovement()
    : CWeaponTaskMovement(kGoToTargetMovement), speed(0), range(0), endsAlone(false), bloons(0) {}
CWeaponTaskMovement *CGoToTargetMovement::Clone() const { return new CGoToTargetMovement(*this); }

void CGoToTargetMovement::OnHit(CBloon *bloon) {
  if (!bloon || !task || task->done || !bloons) return;
  bloons->filter = &filter;
  std::vector<CBloon *> near;
  bloons->GetBloonsInRange(task->GetPosition(), range, near);
    float least = 1e37f;
    CBloon *best = 0;
    for (unsigned i = 0; i < near.size(); ++i) {
      if (near[i]->IsInPlay() && !near[i]->IsHidden() && !near[i]->IsUnderBridge() &&
          !near[i]->WasHitBy(*(const Projectile *)task)) {
        CVec2 d = near[i]->GetPosition() - task->GetPosition();
        float distance = d.LengthSquared();
        if (distance < least) {
          best = near[i];
          least = distance;
        }
      }
    }
    bloons->filter = &bloons->noFilter;
    if (best) {
      goal = best->GetPosition();
      return;
    }
  if (endsAlone) task->Finish();
}

void CGoToTargetMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  if (bloon && task) {
    bloons = task->systems->bloons;
    goal = bloon->GetPosition();
  }
}

void CGoToTargetMovement::Update(const float &dt) {
  if (!task) return;
  if (task->done) {
    task = 0;
    return;
  }
  CVec2 d = goal - task->GetPosition();
  if (d.LengthSquared() <= 0.001f) {
    task->Arrive();
    task->Finish();
    return;
  }
  d.Normalise();
  float s = task->modifiers.ProjectileSpeed(speed);
  CVec2 to = task->GetPosition() + d * s * dt;
  if (d.Dot(goal - to) < 0) to = goal;
  task->MoveTo(to);
}
