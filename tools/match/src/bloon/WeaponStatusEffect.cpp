// An effect that fires a weapon.
// MATCH 0x5543f8 _GLOBAL__sub_I_WeaponStatusEffect.cpp
// MATCH 0x55493c _ZN19CWeaponStatusEffectC2EjiP7CWeaponRKiS3_
// MATCH 0x5549d0 _ZN19CWeaponStatusEffectD2Ev
// MATCH 0x554a18 _ZN19CWeaponStatusEffectD0Ev
// MATCH 0x554a68 _ZN19CWeaponStatusEffect7OnApplyEv
// MATCH 0x554adc _ZN19CWeaponStatusEffect4DrawEv
// MATCH 0x554ae0 _ZNK19CWeaponStatusEffect5CloneEv
// MATCH 0x554ba8 _ZNK19CWeaponStatusEffect7GetFlagEv
// MATCH 0x554bb0 _ZN19CWeaponStatusEffect6UpdateERKf
// MATCH 0x554bf0 _ZN19CWeaponStatusEffect8OnRemoveEv
// MATCH 0x554c98 _ZN19CWeaponStatusEffect4FireEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CWeaponStatusEffect::CWeaponStatusEffect(unsigned f, int w, CWeapon *wp, const int &l, const int &d)
    : CStatusEffect(l), flag(f), weapon(wp), when(w), delay(d), wasPopped(false) {
  weapon->GetTower()->AddUser();
  weapon->hasTarget = true;
  weapon->SetTarget(bloon);
}

CWeaponStatusEffect::~CWeaponStatusEffect() {
  weapon->GetTower()->RemoveUser();
}

void CWeaponStatusEffect::OnApply() {
  if (expired) return;
  wasPopped = bloon->popped;
  int w = when;
  if (delay) {
    --delay;
  } else if (!wasPopped && w & kOnApply) {
    Fire();
  }
  if (when & kLastLayerOnly && layersLeft == 1) expired = true;
}

void CWeaponStatusEffect::OnRemove() {
  if (when & kOnPop && bloon->popped && !wasPopped) Fire();
  if (when & kOnLastPop && bloon->popped && !wasPopped)
    if (layersLeft == 0 || (layersLeft == -1 && bloon->GetTypeFlag() == 2)) Fire();
  if (when & kOnRemove) Fire();
}

void CWeaponStatusEffect::Update(const float &dt) {
  if (weapon) weapon->Update(dt);
  if (when & kOnUpdate) Fire();
}

void CWeaponStatusEffect::Fire() {
  weapon->hasTarget = true;
  weapon->SetTarget(bloon);
  weapon->Fire();
}

CStatusEffect *CWeaponStatusEffect::Clone() const {
  CWeaponStatusEffect *e = new CWeaponStatusEffect(flag, when, weapon);
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->duration = duration;
  e->left = left;
  e->delay = delay;
  e->bloon = bloon;
  return e;
}
