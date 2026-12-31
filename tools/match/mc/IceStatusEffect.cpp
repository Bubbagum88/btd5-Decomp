// Ice: the bloon stands still and sharp hits do nothing.
// MATCH 0x903538 _ZNK16CIceStatusEffect7GetFlagEv
// MATCH 0x903540 _ZN16CIceStatusEffect7OnApplyEv
// MATCH 0x903790 _ZN16CIceStatusEffect8OnRemoveEv
// MATCH 0x903894 _ZN16CIceStatusEffect6UpdateERKf
// MATCH 0x903b5c _ZThn56_N16CIceStatusEffect6UpdateERKf
// MATCH 0x903b64 _ZN16CIceStatusEffect4DrawEv
// MATCH 0x903bd8 _ZN16CIceStatusEffectD2Ev
// MATCH 0x903c00 _ZN16CIceStatusEffectD0Ev
// MATCH 0x903c30 _ZNK16CIceStatusEffect5CloneEv
// MATCH 0x903cf4 _ZThn56_N16CIceStatusEffectD1Ev
// MATCH 0x903d18 _ZThn56_N16CIceStatusEffectD0Ev
// MATCH 0x3d4934 _GLOBAL__sub_I_IceStatusEffect.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "status_effect.h"

void CIceStatusEffect::OnApply() {
  stopsBloon = true;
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
}

inline void CBloon::ExpireStatus(unsigned flag) {
  if (!Has(flag)) return;
  std::map<unsigned, CStatusEffect *>::iterator i = statuses.find(flag);
  if (i != statuses.end()) i->second->expired = true;
}

void CIceStatusEffect::OnRemove() {
  if (!wasImmune) bloon->damageImmunity &= ~1u;
  if (bloon->Has(kViralFrost)) {
    std::map<unsigned, CStatusEffect *>::iterator i = bloon->statuses.find(kViralFrost);
    if (i != bloon->statuses.end()) i->second->expired = true;
  }
  if (layersLeft == 0) bloon->ExpireStatus(kIceShards);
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
  if (!bloon->visible) return;
  MoveTo(bloon->GetPosition());
  SetScale(bloon->scale);
  CSprite::Draw(1);
}

CStatusEffect *CIceStatusEffect::Clone() const {
  CIceStatusEffect *e = new CIceStatusEffect(textures, duration, layers);
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->left = left;
  e->wasImmune = wasImmune;
  return e;
}
