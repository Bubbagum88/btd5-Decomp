// Stun: the bloon stands still.
// MATCH 0x55141c _GLOBAL__sub_I_StunStatusEffect.cpp
// MATCH 0x551968 _ZN17CStunStatusEffectC2EP15CTextureManagerPvfi
// MATCH 0x5519f0 _ZN17CStunStatusEffectD2Ev
// MATCH 0x551a0c _ZThn64_N17CStunStatusEffectD1Ev
// MATCH 0x551a24 _ZN17CStunStatusEffectD0Ev
// MATCH 0x551a48 _ZThn64_N17CStunStatusEffectD0Ev
// MATCH 0x551a68 _ZN17CStunStatusEffect7OnApplyEv
// MATCH 0x551c7c _ZN17CStunStatusEffect4DrawEv
// MATCH 0x551c98 _ZNK17CStunStatusEffect5CloneEv
// MATCH 0x551d60 _ZN17CStunStatusEffect6UpdateERKf
// MATCH 0x551da4 _ZThn64_N17CStunStatusEffect6UpdateERKf
// MATCH 0x551de8 _ZN17CStunStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CStunStatusEffect::CStunStatusEffect(CTextureManager *t, void *u, float d, int n)
    : CModifySpeedStatusEffect(kStun, 0, d, n), CCompoundSprite(Vec2(0, 0), 0, 0), textures(t), unknown1f0(u) {
  duration = d;
  left = d;
}
void CStunStatusEffect::OnApply() {
  UseMatrixOf(bloon);
  MoveTo(Vec2(0, (bloon->GetBottomRight().y - bloon->GetTopLeft().y) * -0.5f));
  if (!textures || !unknown1f0) return;
  static SCompoundSpriteDef *def = textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "confused_status.json", true);
  if (!def) return;
  SetSprite(def, true, true);
  timeline->Loop(false);
  for (unsigned i = 0; i < parts.size(); ++i)
    if (parts[i]->kind == 2) ((CCompoundSprite *)parts[i])->timeline->Loop(false);
}
void CStunStatusEffect::OnRemove() { UseMatrixOf(0); }
void CStunStatusEffect::Update(const float &dt) {
  CCompoundSprite::Update(dt);
  left -= dt;
  if (left <= 0) expired = true;
}
void CStunStatusEffect::Draw() {
  if (bloon->visible) CCompoundSprite::Draw(1);
}
CStatusEffect *CStunStatusEffect::Clone() const {
  CStatusEffect *e = new CStunStatusEffect(textures, unknown1f0, duration, layers);
  CopyLayers(e);
  e->left = left;
  return e;
}
