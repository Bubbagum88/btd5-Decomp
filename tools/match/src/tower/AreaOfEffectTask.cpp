// Fires its subtasks at every bloon in a circle.
// MATCH 0x564b8c _GLOBAL__sub_I_AreaOfEffectTask.cpp
// MATCH 0x5650d0 _ZN17CAreaOfEffectTaskC2EP14CWeaponFactory
// NEAR  0x565110 _ZN17CAreaOfEffectTask4FireEP6CBloon4Vec2S2_
// MATCH 0x565448 _ZN17CAreaOfEffectTask6UpdateERKf
// MATCH 0x565470 _ZN17CAreaOfEffectTask4DrawEv
// MATCH 0x565474 _ZN17CAreaOfEffectTaskD0Ev
// MATCH 0x56548c _ZNK17CAreaOfEffectTask5CloneEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"

CAreaOfEffectTask::CAreaOfEffectTask(CWeaponFactory *f) : CWeaponTask(f), radius(0), duration(1.5f), rangeModifiers(false), hitsHidden(true) {
  time = duration;
}

void CAreaOfEffectTask::Draw() {}

CWeaponTask *CAreaOfEffectTask::Clone() const { return new CAreaOfEffectTask(*this); }

void CAreaOfEffectTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  MoveTo(at);
  CBloonManager *bloons = systems->bloons;
  std::vector<CBloon *> targets;
  CBloonTargetingFilter filter = factory->GetInfo(source.type.tower, source.type.weapon)->filter;
  if (!CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
  if (!hitsHidden) {
    filter.Add(1, FilterRule(kFilterType, 0x100, 1));
    filter.Add(1, FilterRule(kFilterType, 0x1000, 1));
  }
  bloons->filter = &filter;
  float range = rangeModifiers ? GetModifiers().GetTargetRange(radius) : radius;
  bloons->GetBloonsInRange(at, range, targets);
  bloons->filter = &bloons->noFilter;

  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  unsigned n = targets.size();
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    int left = maxTargets;
    CWeaponTask *child = *i;
    for (unsigned j = 0; j < n && left; ++j, --left) {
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
