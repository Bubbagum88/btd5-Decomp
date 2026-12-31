// BTD5
// MATCH 0x58e948 __cxx_global_array_dtor
// MATCH 0x58ea6c __cxx_global_array_dtor.25
// MATCH 0x58eb90 __cxx_global_array_dtor.45
// MATCH 0x3d1344 _ZN16CTargetingFilterC2ERKS_
// MATCH 0x58ee1c _GLOBAL__sub_I_GoToTargetMovement.cpp
// MATCH 0x58f360 _ZN19CGoToTargetMovementC2Ev
// MATCH 0x58f3d0 _ZN19CGoToTargetMovementD2Ev
// MATCH 0x58f41c _ZN19CGoToTargetMovementD0Ev
// MATCH 0x58f470 _ZNK19CGoToTargetMovement5CloneEv
// MATCH 0x58f4fc _ZN19CGoToTargetMovement5OnHitEP6CBloon
// MATCH 0x58f6f8 _ZN19CGoToTargetMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x58f750 _ZN19CGoToTargetMovement6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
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
      if (near[i]->IsInPlay() && !near[i]->IsHidden() &&
          !near[i]->WasHitBy(*static_cast<CProjectile *>(task))) {
        Vec2 d = near[i]->GetPosition() - task->GetPosition();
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

void CGoToTargetMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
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
  Vec2 d = goal - task->GetPosition();
  if (d.LengthSquared() <= 0.001f) {
    task->Arrive();
    task->Finish();
    return;
  }
  d.Normalise();
  Vec2 to = task->GetPosition() + d * speed * dt;
  if ((goal - to).Dot(d) < 0) to = goal;
  task->MoveTo(to);
}
