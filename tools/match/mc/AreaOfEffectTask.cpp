// Fires its subtasks at every bloon in a circle.
// MATCH 0xa303a8 _ZN17CAreaOfEffectTaskC2Ev
// NEAR  0xa303f8 _ZN17CAreaOfEffectTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa30a3c _ZN17CAreaOfEffectTask6UpdateERKf
// MATCH 0xa30a68 _ZN17CAreaOfEffectTaskD0Ev
// MATCH 0xa30a8c _ZNK17CAreaOfEffectTask5CloneEv
// MATCH 0xa30a64 _ZN17CAreaOfEffectTask4DrawEv
// MATCH 0x4e48e8 _GLOBAL__sub_I_AreaOfEffectTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"

CAreaOfEffectTask::CAreaOfEffectTask()
    : radius(0), duration(1.5f), rangeModifiers(false), targetModifiers(false), hitsHidden(true) {
  time = duration;
}

void CAreaOfEffectTask::Draw() {}

CWeaponTask *CAreaOfEffectTask::Clone() const { return new CAreaOfEffectTask(*this); }

void CAreaOfEffectTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  MoveTo(at);
  CBloonManager *bloons = systems->bloons;
  std::vector<CBloon *> targets;
  CWeaponFactory *factory = systems->weapons;
  CBloonTargetingFilter filter = factory->GetInfo(source.type.tower, source.type.weapon)->filter;
  if (!CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
  if (!hitsHidden) filter.Add(1, FilterRule(kFilterType, 0x200, 1));
  bloons->filter = &filter;
  int slot = weapon ? weapon->slot : 0;
  float range = rangeModifiers ? modifiers.TargetRange(radius, slot) : radius;
  bloons->GetBloonsInRange(at, range, targets);
  bloons->filter = &bloons->noFilter;

  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  size_t n = targets.size();
  unsigned most = targetModifiers ? (unsigned)modifiers.MaxTargets(maxTargets, slot) : maxTargets;
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    CWeaponTask *child = *i;
    for (int j = 0; j < n && (unsigned)j < most; ++j) {
      CWeaponTask *t = child->Clone();
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(targets[j], at, direction);
    }
    delete child;
  }
}

void CAreaOfEffectTask::Update(const float &dt) {
  time -= dt;
  if (time <= 0) Finish();
}
