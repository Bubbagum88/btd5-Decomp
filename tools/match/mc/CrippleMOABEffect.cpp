// Cripple MOAB: stops MOABs, bosses only slow down on screen.
// MATCH 0x901814 _ZN18CCrippleMOABEffectC2Ef
// MATCH 0x90185c _ZN18CCrippleMOABEffectD2Ev
// MATCH 0x9018b8 _ZN18CCrippleMOABEffectD0Ev
// MATCH 0x90191c _ZNK18CCrippleMOABEffect5CloneEv
// MATCH 0x901998 _ZNK18CCrippleMOABEffect7GetFlagEv
// MATCH 0x9019a0 _ZN18CCrippleMOABEffect7OnApplyEv
// MATCH 0x901bec _ZNK18CCrippleMOABEffect11ModifySpeedEf
// MATCH 0x901c04 _ZN18CCrippleMOABEffect4DrawEv
// MATCH 0x901c14 _ZN18CCrippleMOABEffect8OnRemoveEv
// MATCH 0x901c18 _ZN18CCrippleMOABEffect6UpdateERKf
// MATCH 0x901cbc _ZNSt6__ndk16vectorIPN9PARTICLES17CParticleModifierENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
#include <math.h>
#include <stdlib.h>
#include "status_effect.h"
#include "particles.h"

CCrippleMOABEffect::CCrippleMOABEffect(float d) : CStatusEffect(-1), snow(0), gravity(0) {
  duration = d;
  left = d;
}

CCrippleMOABEffect::~CCrippleMOABEffect() {
  delete snow;
  delete gravity;
}

// Shorter on a ZOMG (2 s) and on the next bigger type (half a second).
void CCrippleMOABEffect::OnApply() {
  stopsBloon = true;
  if (!bloon) return;
  if (bloon->GetTypeFlag() == 0x2000) {
    left = fminf(left, 2);
  } else if (bloon->GetTypeFlag() == 0x4000) {
    left = fminf(left, 0.5f);
  } else if (bloon->boss) {
    stopsBloon = false;
    SSpriteInfo *flake = tower->systems->textures->GetSpriteInfoPtr("boss_death", "chill_fx_snowflake");
    gravity = new PARTICLES::CFadeWithGrav;
    gravity->gravity = CVec2(0, 10);
    snow = new CParticleEmitter(bloon->GetPosition(), flake, 0);
    snow->Add(gravity);
    snow->SetUnknown78(10, 0);
    snow->SetInterval(0.1f, false);
    snow->SetLife(2, 0);
    snow->SetSpeed(50, 50);
    snow->SetAngle(90, 0);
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
  if (snow) {
    if (bloon) snow->SetPosition(bloon->GetPosition());
    snow->Update(dt);
  }
}

CStatusEffect *CCrippleMOABEffect::Clone() const {
  CStatusEffect *e = new CCrippleMOABEffect(duration);
  e->left = left;
  e->SetLayers(layers);
  return e;
}
