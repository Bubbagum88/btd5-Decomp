// Weakened: double damage to the bloon.
// MATCH 0x541380 _GLOBAL__sub_I_DamageMultiplierStatusEffect.cpp
// MATCH 0x5418c4 _ZN29CDamageMultiplierStatusEffectC2Ef
// MATCH 0x54190c _ZN29CDamageMultiplierStatusEffectD2Ev
// MATCH 0x541988 _ZN29CDamageMultiplierStatusEffectD0Ev
// MATCH 0x541a0c _ZN29CDamageMultiplierStatusEffect7OnApplyEv
// MATCH 0x541b30 _ZN29CDamageMultiplierStatusEffect4DrawEv
// MATCH 0x541b7c _ZN29CDamageMultiplierStatusEffect6UpdateERKf
// MATCH 0x541ee0 _ZN29CDamageMultiplierStatusEffect8OnRemoveEv
// MATCH 0x541ef4 _ZNK29CDamageMultiplierStatusEffect5CloneEv
// MATCH 0x541fe4 _ZNK29CDamageMultiplierStatusEffect7GetFlagEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <stdlib.h>
#include "status_effect.h"
#include "particles.h"

const float kSkullInterval = 0.1f;

CDamageMultiplierStatusEffect::CDamageMultiplierStatusEffect(float d) : CStatusEffect(1), playing(0), def(0) {
  duration = d;
  left = d;
}

CDamageMultiplierStatusEffect::~CDamageMultiplierStatusEffect() {
  for (size_t i = 0; i < skulls.size(); ++i) delete skulls[i];
}

void CDamageMultiplierStatusEffect::OnApply() {
  if (bloon) bloon->damageTaken = 2;
  def = tower->systems->textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "weaken_fx_skull.json", true);
  time = 0;
}

void CDamageMultiplierStatusEffect::OnRemove() {
  if (bloon) bloon->damageTaken = 1;
}

void CDamageMultiplierStatusEffect::Draw() {
  for (size_t i = 0; i < playing; ++i) skulls[i]->Draw(1);
}

// The double damage ends with the time, the effect only when all skulls are gone.
void CDamageMultiplierStatusEffect::Update(const float &dt) {
  if (!expired && duration >= 0) {
    left -= dt;
    if (left <= 0) {
      if (bloon) bloon->damageTaken = 1;
      if (playing == 0) expired = true;
    }
  }
  std::vector<CCompoundSprite *> &v = skulls;
  for (size_t i = 0; i < playing;) {
    v[i]->Update(dt);
    if (v[i]->timeline->state == 0) {
      std::swap(v[i], v[playing - 1]);
      --playing;
    } else {
      ++i;
    }
  }
  if (left > 0) {
    time += dt;
    Vec2 at = bloon->GetPosition();
    while (time >= kSkullInterval) {
      time -= kSkullInterval;
      if (playing == skulls.size()) skulls.push_back(new CCompoundSprite(Vec2(0, 0), def, 0));
      const float range = 50;
      CCompoundSprite *skull = skulls[playing];
      skull->MoveTo(at + Vec2(Lerp(-range, range, RandomUnit()), Lerp(-range, range, RandomUnit())));
      skull->timeline->SetTime(0, false);
      skull->timeline->Play(false);
      ++playing;
    }
  }
}

// A plain copy: the tower is not told that it has one more user.
CStatusEffect *CDamageMultiplierStatusEffect::Clone() const { return new CDamageMultiplierStatusEffect(*this); }
