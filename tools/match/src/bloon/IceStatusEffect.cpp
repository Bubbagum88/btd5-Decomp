// Ice: the bloon stands still and sharp hits do nothing.
// MATCH 0x5467a4 _GLOBAL__sub_I_IceStatusEffect.cpp
// MATCH 0x546cf4 _ZNK16CIceStatusEffect7GetFlagEv
// MATCH 0x546cfc _ZN16CIceStatusEffect7OnApplyEv
// MATCH 0x546f1c _ZN16CIceStatusEffect8OnRemoveEv
// MATCH 0x546fb8 _ZN16CIceStatusEffect6UpdateERKf
// MATCH 0x54722c _ZThn56_N16CIceStatusEffect6UpdateERKf
// MATCH 0x547234 _ZN16CIceStatusEffect4DrawEv
// MATCH 0x547250 _ZN16CIceStatusEffectD2Ev
// MATCH 0x54726c _ZN16CIceStatusEffectD0Ev
// MATCH 0x547290 _ZNK16CIceStatusEffect5CloneEv
// MATCH 0x547344 _ZThn56_N16CIceStatusEffectD1Ev
// MATCH 0x54735c _ZThn56_N16CIceStatusEffectD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

void CIceStatusEffect::OnApply() {
  stopsBloon = true;
  UseMatrixOf(bloon);
  wasImmune = bloon->damageImmunity & 1;
  bloon->damageImmunity |= 1;
  regrow = (bloon->properties & kBloonRegrow) != 0;
  if (regrow) {
    static SSpriteInfo *sprite = textures->GetSpriteInfoPtr("InGame", "ice_effect_regen");
    CSprite::SetSprite(sprite, false);
    SetAlpha(0.75f, 4);
  } else {
    static SSpriteInfo *sprite = textures->GetSpriteInfoPtr("InGame", "ice_effect");
    CSprite::SetSprite(sprite, false);
    SetAlpha(0.75f, 4);
  }
  SetScale(Vec2(bloon->effectScale, bloon->effectScale));
}

inline void CBloon::ExpireStatus(unsigned flag) {
  if (!Has(flag)) return;
  std::map<unsigned, CStatusEffect *>::iterator i = statuses.find(flag);
  if (i != statuses.end()) i->second->expired = true;
}

void CIceStatusEffect::OnRemove() {
  UseMatrixOf(0);
  if (!wasImmune) bloon->damageImmunity &= ~1u;
  if (bloon->Has(kViralFrost)) {
    std::map<unsigned, CStatusEffect *>::iterator i = bloon->statuses.find(kViralFrost);
    if (i != bloon->statuses.end()) i->second->expired = true;
  }
}

void CIceStatusEffect::Update(const float &dt) {
  if (expired) return;
  left -= dt;
  if (left <= 0) {
    bloon->ExpireStatus(kIceShards);
    expired = true;
  }
  bool regrows = (bloon->properties & kBloonRegrow) != 0;
  if (regrows == regrow) return;
  regrow = regrows;
  if (regrow) {
    static SSpriteInfo *sprite = textures->GetSpriteInfoPtr("InGame", "ice_effect_regen");
    CSprite::SetSprite(sprite, false);
    SetAlpha(0.75f, 4);
  } else {
    static SSpriteInfo *sprite = textures->GetSpriteInfoPtr("InGame", "ice_effect");
    CSprite::SetSprite(sprite, false);
    SetAlpha(0.75f, 4);
  }
}

void CIceStatusEffect::Draw() {
  if (bloon->visible) CSprite::Draw(1);
}

CStatusEffect *CIceStatusEffect::Clone() const {
  CIceStatusEffect *e = new CIceStatusEffect(textures, duration, layers);
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->left = left;
  e->wasImmune = wasImmune;
  return e;
}
