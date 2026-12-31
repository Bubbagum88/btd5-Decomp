// Daze: half speed.
// MATCH 0x5430b8 _GLOBAL__sub_I_DazeStatusEffect.cpp
// MATCH 0x543604 _ZN17CDazeStatusEffectC2EP15CTextureManagerPvfi
// MATCH 0x54368c _ZN17CDazeStatusEffectD2Ev
// MATCH 0x5436a8 _ZThn64_N17CDazeStatusEffectD1Ev
// MATCH 0x5436c0 _ZN17CDazeStatusEffectD0Ev
// MATCH 0x5436e4 _ZThn64_N17CDazeStatusEffectD0Ev
// MATCH 0x543704 _ZN17CDazeStatusEffect7OnApplyEv
// MATCH 0x543918 _ZN17CDazeStatusEffect4DrawEv
// MATCH 0x543934 _ZNK17CDazeStatusEffect5CloneEv
// MATCH 0x5439fc _ZN17CDazeStatusEffect6UpdateERKf
// MATCH 0x543a40 _ZThn64_N17CDazeStatusEffect6UpdateERKf
// MATCH 0x543a84 _ZN17CDazeStatusEffect8OnRemoveEv
// MATCH 0x543a90 _ZNK24CModifySpeedStatusEffect7GetFlagEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CDazeStatusEffect::CDazeStatusEffect(CTextureManager *t, void *u, float d, int n)
    : CModifySpeedStatusEffect(kDaze, 0.5f, d, n), CCompoundSprite(Vec2(0, 0), 0, 0), textures(t), unknown1f0(u) {
  duration = d;
  left = d;
}
void CDazeStatusEffect::OnApply() {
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
void CDazeStatusEffect::OnRemove() { UseMatrixOf(0); }
void CDazeStatusEffect::Update(const float &dt) {
  CCompoundSprite::Update(dt);
  left -= dt;
  if (left <= 0) expired = true;
}
void CDazeStatusEffect::Draw() {
  if (bloon->visible) CCompoundSprite::Draw(1);
}
// The clone gets the full time again, unlike other effects.
CStatusEffect *CDazeStatusEffect::Clone() const {
  CStatusEffect *e = new CDazeStatusEffect(textures, unknown1f0, duration, layers);
  CopyLayers(e);
  e->left = duration;
  return e;
}
