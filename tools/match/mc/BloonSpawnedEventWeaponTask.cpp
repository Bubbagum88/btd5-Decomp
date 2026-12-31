// Waits for bloons and fires its subtasks at each one that enters.
// MATCH 0xa30b04 _ZN28CBloonSpawnedEventWeaponTaskC2Ev
// MATCH 0xa30b64 _ZN28CBloonSpawnedEventWeaponTaskD2Ev
// MATCH 0xa30c64 _ZThn400_N28CBloonSpawnedEventWeaponTaskD1Ev
// MATCH 0xa30c6c _ZN28CBloonSpawnedEventWeaponTaskD0Ev
// MATCH 0xa30c90 _ZThn400_N28CBloonSpawnedEventWeaponTaskD0Ev
// MATCH 0xa30cb8 _ZNK28CBloonSpawnedEventWeaponTask5CloneEv
// MATCH 0xa30d8c _ZN28CBloonSpawnedEventWeaponTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa30e28 _ZN28CBloonSpawnedEventWeaponTask11HandleEventEP18CBloonSpawnedEventRb
// NEAR  0xa30f14 _ZThn400_N28CBloonSpawnedEventWeaponTask11HandleEventEP18CBloonSpawnedEventRb
// MATCH 0xa31000 _ZN28CBloonSpawnedEventWeaponTask6UpdateERKf
// MATCH 0xa31038 _ZN28CBloonSpawnedEventWeaponTask9GetTargetEv
// MATCH 0x4e525c _GLOBAL__sub_I_BloonSpawnedEventWeaponTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"

CBloonSpawnedEventWeaponTask::CBloonSpawnedEventWeaponTask() : active(false), time(0), target(0) {}

CBloonSpawnedEventWeaponTask::~CBloonSpawnedEventWeaponTask() {
  for (unsigned i = 0; i < children.size(); ++i) delete children[i];
  children.clear();
}

CWeaponTask *CBloonSpawnedEventWeaponTask::Clone() const {
  CBloonSpawnedEventWeaponTask *t = new CBloonSpawnedEventWeaponTask();
  t->time = time;
  t->source.upgrades = source.upgrades;
  t->source.type = source.type;
  t->path = path;
  t->systems = systems;
  return t;
}

void CBloonSpawnedEventWeaponTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (active) return;
  active = true;
  Observe(systems->events);
  systems->weapons->GetChildren(this, children, 0);
}

void CBloonSpawnedEventWeaponTask::HandleEvent(CBloonSpawnedEvent *event, bool &stop) {
  if (done) return;
  target = event->bloon;
  if (!active) return;
  if (target && !target->popped) {
    for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
      CWeaponTask *t = (*i)->Clone();
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(target, target->GetPosition(), CVec2(0, 0));
    }
  }
  target = 0;
}

void CBloonSpawnedEventWeaponTask::Update(const float &dt) {
  if (active) {
    time -= dt;
    if (time <= 0) Finish();
  }
}

CBloon **CBloonSpawnedEventWeaponTask::GetTarget() { return &target; }
