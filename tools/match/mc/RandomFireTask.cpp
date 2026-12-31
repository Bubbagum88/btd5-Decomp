// Fires at a random place around a point: at the track, where a tower fits, or anywhere.
// MATCH 0xa3e8fc _ZN15CRandomFireTaskC2Ev
// NEAR  0xa3e958 _ZN15CRandomFireTask12RandomOffsetEf
// MATCH 0xa3ea8c _ZN15CRandomFireTask4FireEP6CBloon4Vec2S2_
// MATCH 0xa3f0c4 _ZN15CRandomFireTask6UpdateERKf
// MATCH 0xa3f13c _ZN15CRandomFireTaskD0Ev
// MATCH 0xa3f160 _ZNK15CRandomFireTask5CloneEv
// MATCH 0xa3f1e0 _ZN15CRandomFireTask9GetTargetEv
#include "weapon_task.h"

CRandomFireTask::CRandomFireTask()
    : target(0), onTrack(false), forTower(false), exact(false), towerType(0), startsThere(false), radius(10), least(0),
      minDelay(0), maxDelay(0), delay(0) {}

CWeaponTask *CRandomFireTask::Clone() const { return new CRandomFireTask(*this); }

Vec2 CRandomFireTask::RandomOffset(float most) {
  float angle = Lerp(0, 359, random() / (float)RAND_MAX);
  if (!exact) {
    unsigned r = random();
    most = r % (int)most;
  }
  Vec2 offset(most + least, 0);
  offset.SetAngle(angle * 3.1415927f / 180);
  return offset;
}

void CRandomFireTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  random.seed(tower->NextRandom());
  delay = Lerp(minDelay, maxDelay, random() / (float)RAND_MAX);
  target = bloon;
  if (exact && onTrack) exact = false;
  if (delay <= 0) {
    from = at;
    Shoot();
  }
}

void CRandomFireTask::Update(const float &dt) {
  if (done) return;
  if (delay > 0) {
    delay -= dt;
    if (delay <= 0 && tower) from = tower->GetPosition();
  } else {
    Shoot();
  }
}

CBloon **CRandomFireTask::GetTarget() { return &target; }
