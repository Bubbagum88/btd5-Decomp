// What bloons get in freeplay: ceramics have 38 health and give 80 cash for it.
// MATCH 0x544a60 _GLOBAL__sub_I_FreeplayStatusEffect.cpp
// MATCH 0x544fa4 _ZN21CFreeplayStatusEffectC2EP15CTextureManager
// MATCH 0x544fd8 _ZN21CFreeplayStatusEffectD2Ev
// MATCH 0x544fdc _ZN21CFreeplayStatusEffectD0Ev
// MATCH 0x544ff4 _ZN21CFreeplayStatusEffect7OnApplyEv
// MATCH 0x54502c _ZN21CFreeplayStatusEffect4DrawEv
// MATCH 0x5450ac _ZNK21CFreeplayStatusEffect5CloneEv
// MATCH 0x54510c _ZNK21CFreeplayStatusEffect7GetFlagEv
// MATCH 0x545114 _ZN21CFreeplayStatusEffect6UpdateERKf
// MATCH 0x54512c _ZN21CFreeplayStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CFreeplayStatusEffect::CFreeplayStatusEffect(CTextureManager *t) : CStatusEffect(-1), textures(t), sprite(0) {}

CFreeplayStatusEffect::~CFreeplayStatusEffect() {}

void CFreeplayStatusEffect::OnApply() {
  if (bloon->GetTypeFlag() == 0x800) {
    bloon->health = 38;
    bloon->cash = 80;
  }
}

void CFreeplayStatusEffect::Draw() {
  if (bloon->visible && sprite) {
    sprite->MoveTo(bloon->GetPosition());
    sprite->SetScale(bloon->scale);
    sprite->Draw(1);
  }
}

CStatusEffect *CFreeplayStatusEffect::Clone() const {
  CFreeplayStatusEffect *e = new CFreeplayStatusEffect(textures);
  e->layers = layers;
  e->layersLeft = layersLeft;
  return e;
}

void CFreeplayStatusEffect::Update(const float &dt) {
  if (sprite) sprite->Update(dt);
}

void CFreeplayStatusEffect::OnRemove() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}
