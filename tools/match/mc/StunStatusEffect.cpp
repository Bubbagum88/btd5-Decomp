// Stun: the bloon stands still.
// MATCH 0x907724 _ZN17CStunStatusEffectC2EP15CTextureManagerPvfi
// MATCH 0x9077c4 _ZN17CStunStatusEffectD2Ev
// MATCH 0x907810 _ZN17CStunStatusEffectD0Ev
// MATCH 0x90786c _ZN17CStunStatusEffect7OnApplyEv
// MATCH 0x907a30 _ZN17CStunStatusEffect4DrawEv
// MATCH 0x907b00 _ZNK17CStunStatusEffect5CloneEv
// MATCH 0x907bd0 _ZN17CStunStatusEffect6UpdateERKf
// MATCH 0x9077ec _ZThn64_N17CStunStatusEffectD1Ev
// MATCH 0x907840 _ZThn64_N17CStunStatusEffectD0Ev
// MATCH 0x907c18 _ZThn64_N17CStunStatusEffect6UpdateERKf
// MATCH 0x3d7ffc _GLOBAL__sub_I_StunStatusEffect.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "status_effect.h"

CStunStatusEffect::CStunStatusEffect(CTextureManager *t, void *u, float d, int n)
    : CModifySpeedStatusEffect(kStun, 0, d, n), CCompoundSprite(CVec2(0, 0), 0, 0), textures(t), unknown1f0(u) {
  duration = d;
  left = d;
}
void CStunStatusEffect::OnApply() {
  if (!textures || !unknown1f0) return;
  static SCompoundSpriteDef *def = textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "confused_status.json", true);
  if (!def) return;
  SetSprite(def, true, true);
  timeline->Loop(false);
  for (unsigned i = 0; i < parts.size(); ++i)
    if (parts[i]->kind == 2) ((CCompoundSprite *)parts[i])->timeline->Loop(false);
}
void CStunStatusEffect::Update(const float &dt) {
  CCompoundSprite::Update(dt);
  left -= dt;
  if (left <= 0) expired = true;
}
void CStunStatusEffect::Draw() {
  if (!bloon->visible) return;
  MoveTo(bloon->GetPosition() + CVec2(0, (bloon->GetBottomRight().y - bloon->GetTopLeft().y) * -0.5f));
  SetScale(bloon->scale);
  CCompoundSprite::Draw(1);
}
CStatusEffect *CStunStatusEffect::Clone() const {
  CStatusEffect *e = new CStunStatusEffect(textures, unknown1f0, duration, layers);
  CopyLayers(e);
  e->left = left;
  return e;
}
