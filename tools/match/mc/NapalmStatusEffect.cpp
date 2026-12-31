// Napalm: 1 damage per interval, with a flame on the bloon.
// MATCH 0x905200 _ZN19CNapalmStatusEffectC2EP15CTextureManagerPvff
// MATCH 0x9052a8 _ZN19CNapalmStatusEffectD2Ev
// MATCH 0x9052f4 _ZN19CNapalmStatusEffectD0Ev
// MATCH 0x905350 _ZN19CNapalmStatusEffect7OnApplyEv
// MATCH 0x9054ec _ZN19CNapalmStatusEffect4DrawEv
// MATCH 0x9055c0 _ZNK19CNapalmStatusEffect5CloneEv
// MATCH 0x9056ac _ZNK19CNapalmStatusEffect7GetFlagEv
// MATCH 0x9056b4 _ZN19CNapalmStatusEffect6UpdateERKf
// MATCH 0x905828 _ZN19CNapalmStatusEffect8OnRemoveEv
// MATCH 0x9052d0 _ZThn56_N19CNapalmStatusEffectD1Ev
// MATCH 0x905324 _ZThn56_N19CNapalmStatusEffectD0Ev
// MATCH 0x905768 _ZThn56_N19CNapalmStatusEffect6UpdateERKf
// MATCH 0x3d6490 _GLOBAL__sub_I_NapalmStatusEffect.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "status_effect.h"

// Damage doesn't wait a frame longer because of rounding.
const float kTimeSlack = 0.0001f;

CNapalmStatusEffect::CNapalmStatusEffect(CTextureManager *t, void *u, float d, float i)
    : CStatusEffect(-1), CCompoundSprite(CVec2(0, 0), 0, 0), textures(t), unknown1e8(u), interval(i), time(0) {
  duration = d;
  left = d;
  unknown30 = 1;
}
void CNapalmStatusEffect::OnApply() {
  if (textures && unknown1e8) {
    static SCompoundSpriteDef *def = textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "napalm_status.json", true);
    SetSprite(def, true, true);
    timeline->Loop(false);
  }
  if (bloon->Has(kRegen)) SetScale(CVec2(1.25f, 1.25f));
}
void CNapalmStatusEffect::OnRemove() { UseMatrixOf(0); }
void CNapalmStatusEffect::Update(const float &dt) {
  CCompoundSprite::Update(dt);
  left -= dt;
  if (left < 0) expired = true;
  if (interval >= 0) {
    time += dt;
    if (time >= interval - kTimeSlack) {
      time -= interval;
      bloon->TakeDamage(1, 0, false);
      if (tower) tower->AddPops(1);
    }
  }
}
void CNapalmStatusEffect::Draw() {
  if (!bloon->visible || bloon->GetTypeFlag() >= 0x1000) return;
  SetScale(bloon->scale);
  float y = (bloon->GetBottomRight().y - bloon->GetTopLeft().y) * -0.5f - 3;
  MoveTo(bloon->GetPosition() + CVec2(0, y));
  CCompoundSprite::Draw(1);
}
CStatusEffect *CNapalmStatusEffect::Clone() const {
  CNapalmStatusEffect *e = new CNapalmStatusEffect(textures, unknown1e8, duration, interval);
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  e->left = left;
  e->time = time;
  e->SetTower(tower);
  return e;
}
