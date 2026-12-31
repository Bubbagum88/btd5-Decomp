// Viral frost: ice that jumps to the bloon behind.
// MATCH 0x5535dc _GLOBAL__sub_I_ViralFrostStatusEffect.cpp
// MATCH 0x553b20 _ZN23CViralFrostStatusEffectC2EP7CWeaponfi
// MATCH 0x553b84 _ZN23CViralFrostStatusEffectD2Ev
// MATCH 0x553b88 _ZN23CViralFrostStatusEffectD0Ev
// MATCH 0x553ba0 _ZNK23CViralFrostStatusEffect5CloneEv
// MATCH 0x553c28 _ZN23CViralFrostStatusEffect6UpdateERKf
// MATCH 0x553c5c _ZN23CViralFrostStatusEffect4FireEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"
#include "weapon_task.h"

CViralFrostStatusEffect::CViralFrostStatusEffect(CWeapon *w, float d, int s)
    : CWeaponStatusEffect(kViralFrost, kOnUpdate, w), spreads(s) {
  duration = d;
  left = d;
}

CViralFrostStatusEffect::~CViralFrostStatusEffect() {}

void CViralFrostStatusEffect::Update(const float &dt) {
  left -= dt;
  if (spreads == 0)
    expired = true;
  else if (!expired)
    CWeaponStatusEffect::Update(dt);
}

void CViralFrostStatusEffect::Fire() {
  std::vector<CBloon *> near;
  weapon->GetTower()->systems->bloons->GetBloonsInRange(bloon->GetPosition(), near, 10);
  unsigned n = near.size();
  for (unsigned i = 0; i < n; ++i) {
    if (spreads == 0) break;
    switch (near[i]->statusImmunity & (kIce | kViralFrost)) {
    case 0:
      if (near[i]->distance < bloon->distance) {
        std::vector<CWeaponTask *> tasks;
        weapon->GetTasks(3, tasks);
        unsigned count = tasks.size();
        for (unsigned j = 0; j < count; ++j) {
          CApplyStatusEffectTask *t = static_cast<CApplyStatusEffectTask *>(tasks[j]);
          if (t->kind == 3) {
            if (t->flag != kIce) { if (t->flag == kViralFrost) {
              t->duration = left;
              t->spreads = spreads - 1;
            } } else { t->duration = left; }
          }
        }
        weapon->hasTarget = true;
        weapon->target = near[i];
        weapon->Fire();
        CBloon *hit = near[i];
        std::map<unsigned, CStatusEffect *>::iterator ice = hit->statuses.find(kIce);
        std::map<unsigned, CStatusEffect *>::iterator frost = hit->statuses.find(kViralFrost);
        if (ice != hit->statuses.end()) ice->second->SetLeft(left);
        if (frost != hit->statuses.end()) {
          static_cast<CViralFrostStatusEffect *>(frost->second)->spreads = spreads - 1;
          frost->second->left = left;
        }
        spreads = 0;
        continue;
      }
      break;
    case kIce | kViralFrost:
      if (near[i]->distance < bloon->distance) spreads = 0;
      break;
    }
  }
}

CStatusEffect *CViralFrostStatusEffect::Clone() const {
  CViralFrostStatusEffect *e = new CViralFrostStatusEffect(weapon, duration, spreads);
  e->layers = layers;
  e->layersLeft = layersLeft;
  return e;
}
