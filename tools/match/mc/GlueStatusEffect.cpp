// Glue: slower, and with better glue 1 damage per interval.
// MATCH 0x902d70 _ZN17CGlueStatusEffect7OnApplyEv
// MATCH 0x902da8 _ZN17CGlueStatusEffect13UpdatePictureEv
// MATCH 0x9031e4 _ZN17CGlueStatusEffect8OnRemoveEv
// MATCH 0x9031f0 _ZN17CGlueStatusEffect6UpdateERKf
// MATCH 0x9032bc _ZThn64_N17CGlueStatusEffect6UpdateERKf
// MATCH 0x903388 _ZN17CGlueStatusEffect4DrawEv
// MATCH 0x9033a4 _ZN17CGlueStatusEffectD2Ev
// MATCH 0x9033cc _ZN17CGlueStatusEffectD0Ev
// MATCH 0x9033fc _ZNK17CGlueStatusEffect5CloneEv
// MATCH 0x9034e8 _ZThn64_N17CGlueStatusEffectD1Ev
// MATCH 0x90350c _ZThn64_N17CGlueStatusEffectD0Ev
#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "status_effect.h"

CGlueStatusEffect::CGlueStatusEffect(CTextureManager *t, float d, float s, float i, int n)
    : CModifySpeedStatusEffect(kGlue, s, d, n), CSprite(0, 0, 0, 0), textures(t), regrow(false), interval(i), time(0),
      speed18c(s) {
  duration = d;
  left = d;
}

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
      if (bloon->popped && tower) tower->AddPops(1);
    }
  }
  if (bloon->Regrows() != regrow) {
    regrow = bloon->Regrows();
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
