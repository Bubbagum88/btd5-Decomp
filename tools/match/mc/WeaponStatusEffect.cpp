// An effect that fires a weapon.
// MATCH 0x908ac4 _ZN19CWeaponStatusEffectC2EjPviP7CWeaponRKiS4_
// MATCH 0x908b6c _ZN19CWeaponStatusEffectD2Ev
// MATCH 0x908bd4 _ZN19CWeaponStatusEffectD0Ev
// MATCH 0x908c44 _ZN19CWeaponStatusEffect7OnApplyEv
// MATCH 0x908ccc _ZN19CWeaponStatusEffect4DrawEv
// MATCH 0x908cd0 _ZNK19CWeaponStatusEffect5CloneEv
// MATCH 0x908dc4 _ZNK19CWeaponStatusEffect7GetFlagEv
// MATCH 0x908dcc _ZN19CWeaponStatusEffect6UpdateERKf
// MATCH 0x908e1c _ZN19CWeaponStatusEffect8OnRemoveEv
// MATCH 0x908ecc _ZN19CWeaponStatusEffect4FireEv
#include "status_effect.h"

CWeaponStatusEffect::CWeaponStatusEffect(unsigned f, void *u, int w, CWeapon *wp, const int &l, const int &d)
    : CStatusEffect(l), flag(f), unknown38(u), weapon(wp), when(w), delay(d), wasPopped(false) {
  weapon->tower->AddUser();
  weapon->hasTarget = true;
  weapon->SetTarget(bloon);
}

CWeaponStatusEffect::~CWeaponStatusEffect() {
  weapon->tower->RemoveUser();
  if (weapon) {
    delete weapon;
    weapon = 0;
  }
}

void CWeaponStatusEffect::OnApply() {
  if (expired) return;
  wasPopped = bloon->popped;
  if (delay) {
    --delay;
  } else if (when & kOnApply && !wasPopped) {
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
  CWeaponStatusEffect *e = new CWeaponStatusEffect(flag, unknown38, when, weapon->Clone());
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->duration = duration;
  e->left = left;
  e->delay = delay;
  return e;
}
