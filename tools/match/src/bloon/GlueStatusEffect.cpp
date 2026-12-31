// Glue: slower, and with better glue 1 damage per interval.
// MATCH 0x545628 _GLOBAL__sub_I_GlueStatusEffect.cpp
// MATCH 0x545b78 _ZN17CGlueStatusEffect7OnApplyEv
// MATCH 0x545ba4 _ZN17CGlueStatusEffect13UpdatePictureEv
// MATCH 0x545fd0 _ZN17CGlueStatusEffect8OnRemoveEv
// MATCH 0x545fdc _ZN17CGlueStatusEffect6UpdateERKf
// MATCH 0x546098 _ZThn64_N17CGlueStatusEffect6UpdateERKf
// MATCH 0x546154 _ZN17CGlueStatusEffect4DrawEv
// MATCH 0x546170 _ZN17CGlueStatusEffectD2Ev
// MATCH 0x54618c _ZN17CGlueStatusEffectD0Ev
// MATCH 0x5461b0 _ZNK17CGlueStatusEffect5CloneEv
// MATCH 0x546298 _ZThn64_N17CGlueStatusEffectD1Ev
// MATCH 0x5462b0 _ZThn64_N17CGlueStatusEffectD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

void CGlueStatusEffect::OnApply() {
  regrow = bloon->Regrows();
  UseMatrixOf(bloon);
  UpdatePicture();
}

void CGlueStatusEffect::UpdatePicture() {
  if (regrow) {
    static SSpriteInfo *slow = textures->GetSpriteInfoPtr("InGame", "glue_effect_regen_01");
    static SSpriteInfo *fast = textures->GetSpriteInfoPtr("InGame", "glue_effect_regen_02");
    if (interval < 0 || interval > 0.75f)
      CSprite::SetSprite(slow, false);
    else
      CSprite::SetSprite(fast, false);
    MoveTo(Vec2(0, -4));
  } else {
    static SSpriteInfo *slow = textures->GetSpriteInfoPtr("InGame", "glue_effect_01");
    static SSpriteInfo *fast = textures->GetSpriteInfoPtr("InGame", "glue_effect_02");
    if (interval < 0 || interval > 0.75f)
      CSprite::SetSprite(slow, false);
    else
      CSprite::SetSprite(fast, false);
    MoveTo(Vec2(0, -3));
  }
  SetScale(Vec2(bloon->effectScale, bloon->effectScale));
}

void CGlueStatusEffect::OnRemove() { UseMatrixOf(0); }

void CGlueStatusEffect::Update(const float &dt) {
  left -= dt;
  if (left <= 0) expired = true;
  if (interval >= 0) {
    time += dt;
    if (time >= interval) {
      time -= interval;
      bloon->TakeDamage(1, 0, false);
      if (bloon->popped && tower) tower->AddPops(1, bloon);
    }
  }
  bool regrows = (bloon->properties & kBloonRegrow) != 0;
  if (regrows != regrow) {
    regrow = regrows;
    UpdatePicture();
  }
}

void CGlueStatusEffect::Draw() {
  if (bloon->visible) CSprite::Draw(1);
}

CStatusEffect *CGlueStatusEffect::Clone() const {
  CStatusEffect *e = new CGlueStatusEffect(textures, duration, speed18c, interval, layers);
  CopyLayers(e);
  e->left = left;
  e->SetTower(tower);
  return e;
}
