// Cripple MOAB: stops MOABs, bosses go on. Its particles are never deleted.
// MATCH 0x5404fc _GLOBAL__sub_I_CrippleMOABEffect.cpp
// MATCH 0x540a40 _ZN18CCrippleMOABEffectC2Ef
// MATCH 0x540a7c _ZN18CCrippleMOABEffectD2Ev
// MATCH 0x540a80 _ZN18CCrippleMOABEffectD0Ev
// MATCH 0x540a98 _ZNK18CCrippleMOABEffect5CloneEv
// MATCH 0x540b0c _ZNK18CCrippleMOABEffect7GetFlagEv
// MATCH 0x540b14 _ZN18CCrippleMOABEffect7OnApplyEv
// MATCH 0x540e1c _ZNK18CCrippleMOABEffect11ModifySpeedEf
// MATCH 0x540e44 _ZN18CCrippleMOABEffect4DrawEv
// MATCH 0x540e54 _ZN18CCrippleMOABEffect8OnRemoveEv
// MATCH 0x540e58 _ZN18CCrippleMOABEffect6UpdateERKf
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <math.h>
#include <stdlib.h>
#include "status_effect.h"
#include "particles.h"

CCrippleMOABEffect::CCrippleMOABEffect(float d) : CStatusEffect(-1), snow(0), gravity(0) {
  duration = d;
  left = d;
}

CCrippleMOABEffect::~CCrippleMOABEffect() {}

// Shorter on a ZOMG (2 s) and on the next bigger type (half a second).
void CCrippleMOABEffect::OnApply() {
  stopsBloon = true;
  if (!bloon) return;
  if (bloon->GetTypeFlag() == 0x4000) {
    left = fminf(left, 2);
  } else if (bloon->GetTypeFlag() == 0x8000) {
    left = fminf(left, 0.5f);
  } else if (bloon->boss) {
    stopsBloon = false;
    SSpriteInfo *flake = tower->systems->textures->GetSpriteInfoPtr("boss_death", "chill_fx_snowflake");
    gravity = new PARTICLES::CFadeWithGrav;
    gravity->gravity = Vec2(0, 10);
    snow = new CParticleEmitter(bloon->GetPosition(), flake, 0);
    PARTICLES::CParticleModifier *m = gravity;
    snow->modifiers.push_back(m);
    snow->SetUnknown78(10, 0);
    snow->SetInterval(0.01f, false);
    snow->SetLife(2, 0);
    snow->SetSpeed(50, 50);
    snow->SetAngle(90, 0);
    snow->SetDuration(0.3f);
  }
}

float CCrippleMOABEffect::ModifySpeed(float s) const { return bloon && bloon->boss ? 0 : s; }

void CCrippleMOABEffect::Draw() {
  if (snow) snow->Draw();
}

void CCrippleMOABEffect::Update(const float &dt) {
  if (duration >= 0) {
    left -= dt;
    if (left <= 0) expired = true;
  }
  if (snow) snow->Update(dt);
}

CStatusEffect *CCrippleMOABEffect::Clone() const {
  CStatusEffect *e = new CCrippleMOABEffect(duration);
  e->left = left;
  e->SetLayers(layers);
  return e;
}
