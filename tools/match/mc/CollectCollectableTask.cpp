// Fetches a banana or something like it, for the tower or for the player's finger.
// MATCH 0xa33080 _ZN23CCollectCollectableTaskC2Ev
// MATCH 0xa330cc _ZN23CCollectCollectableTaskD2Ev
// MATCH 0xa3312c _ZN23CCollectCollectableTaskD0Ev
// MATCH 0xa33194 _ZNK23CCollectCollectableTask5CloneEv
// MATCH 0xa332f0 _ZN23CCollectCollectableTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa333b4 _ZN23CCollectCollectableTask4FindEv
// MATCH 0xa334cc _ZN23CCollectCollectableTask6UpdateERKf
// MATCH 0xa33614 _ZN23CCollectCollectableTask4PullERKf
// MATCH 0xa3374c _ZN23CCollectCollectableTask6FinishEv
// MATCH 0x4e7994 _GLOBAL__sub_I_CollectCollectableTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/terrain_names.h"
#include "constants/building_kinds.h"
#include "constants/territory_colours.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "movement.h"
#include "math_helper.h"
#include "touch_input.h"

CCollectCollectableTask::CCollectCollectableTask()
    : target(0), to(0, 0), speed(0), radius(0), addsPop(false), delay(0), time(0), followsTouch(false) {}

CCollectCollectableTask::~CCollectCollectableTask() {}

CWeaponTask *CCollectCollectableTask::Clone() const {
  CCollectCollectableTask *t = new CCollectCollectableTask(*this);
  if (movement) t->movement = movement->Clone();
  return t;
}

void CCollectCollectableTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (!followsTouch) to = tower->GetPosition();
  else to = systems->touch->GetPosition(0);
  MoveTo(to);
  target = Find();
  if (target) target->ready = false;
  else Finish();
}

CCollectableTask *CCollectCollectableTask::Find() {
  std::vector<CWeaponTask *> found;
  systems->tasks->GetInRange(kCollectableTask, GetPosition(), radius, found);
  for (unsigned i = 0; i < found.size(); ++i) {
    CCollectableTask *c = static_cast<CCollectableTask *>(found[i]);
    if (c->CanCollect() && !c->unknown1e5) return c;
  }
  return 0;
}

void CCollectCollectableTask::Update(const float &dt) {
  if (followsTouch) to = systems->touch->GetPosition(0);
  if (target && !target->done) {
    time += dt;
    if (!(time >= delay)) return;
    target->moves = false;
    if (!Pull(dt)) return;
    if (target) {
      target->Collect();
      if (addsPop) tower->PlayAnimation();
      if (systems->rounds->playing) {
        for (unsigned i = 0; i < enable.size(); ++i) {
          int n = enable[i];
          if (n >= 0 && n < tower->weapons.size() && tower->weapons[n]) tower->weapons[n]->SetEnabled(true);
        }
      }
    }
  }
  Finish();
}

bool CCollectCollectableTask::Pull(const float &dt) {
  if (!target) return false;
  CVec2 d = to - target->GetPosition();
  d.Normalise();
  CVec2 p = target->GetPosition() + d * speed * dt;
  target->MoveTo(p);
  CVec2 left = to - p;
  if (left.LengthSquared() <= 4 || d.Dot(left) < 0) {
    target->MoveTo(to);
    return true;
  }
  return false;
}

void CCollectCollectableTask::Finish() {
  done = true;
  target = 0;
}
