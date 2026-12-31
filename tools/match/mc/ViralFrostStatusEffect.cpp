// Viral frost: ice that jumps to the bloon behind.
// MATCH 0x9085cc _ZN23CViralFrostStatusEffectC2EPvP7CWeaponfi
// MATCH 0x908644 _ZN23CViralFrostStatusEffectD2Ev
// MATCH 0x908648 _ZN23CViralFrostStatusEffectD0Ev
// MATCH 0x90866c _ZNK23CViralFrostStatusEffect5CloneEv
// MATCH 0x908730 _ZN23CViralFrostStatusEffect6UpdateERKf
// Two registers of the inner loop's counter are swapped.
// NEAR  0x908764 _ZN23CViralFrostStatusEffect4FireEv
#include "status_effect.h"
#include "weapon_task.h"

CViralFrostStatusEffect::CViralFrostStatusEffect(void *u, CWeapon *w, float d, int s)
    : CWeaponStatusEffect(kViralFrost, u, kOnUpdate, w), spreads(s) {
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

// Bug in the original: the inner loop uses the outer loop's counter, and changes only the first
// task. The bloon that is hit is then `near[i]` with the counter after the inner loop.
void CViralFrostStatusEffect::Fire() {
  std::vector<CBloon *> near;
  weapon->tower->systems->bloons->GetBloonsInRange(bloon->GetPosition(), 10, near);
  for (unsigned i = 0; i < near.size(); ++i) {
    if (spreads == 0) break;
    switch (near[i]->statusImmunity & (kIce | kViralFrost)) {
    case 0:
      if (near[i]->distance < bloon->distance) {
        std::vector<CWeaponTask *> tasks;
        weapon->GetTasks(3, tasks);
        for (; i < tasks.size(); ++i) {
          CApplyStatusEffectTask *t = static_cast<CApplyStatusEffectTask *>(tasks[0]);
          if (t->kind == 3) {
            switch (t->flag) {
            case kIce:
              t->duration = left;
              break;
            case kViralFrost:
              t->duration = left;
              t->spreads = spreads - 1;
              break;
            }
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
  CViralFrostStatusEffect *e = new CViralFrostStatusEffect(unknown38, weapon->Clone(), duration, spreads);
  e->layers = layers;
  e->layersLeft = layersLeft;
  return e;
}
