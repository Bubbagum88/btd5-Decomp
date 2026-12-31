// Daze: half speed.
// MATCH 0x902704 _ZN17CDazeStatusEffectC2EP15CTextureManagerPvfi
// MATCH 0x9027a4 _ZN17CDazeStatusEffectD2Ev
// MATCH 0x9027f0 _ZN17CDazeStatusEffectD0Ev
// MATCH 0x90284c _ZN17CDazeStatusEffect7OnApplyEv
// MATCH 0x902a10 _ZN17CDazeStatusEffect4DrawEv
// MATCH 0x902ae4 _ZNK17CDazeStatusEffect5CloneEv
// MATCH 0x902bb4 _ZN17CDazeStatusEffect6UpdateERKf
// MATCH 0x902c44 _ZN17CDazeStatusEffect8OnRemoveEv
// MATCH 0x9027cc _ZThn64_N17CDazeStatusEffectD1Ev
// MATCH 0x902820 _ZThn64_N17CDazeStatusEffectD0Ev
// MATCH 0x902bfc _ZThn64_N17CDazeStatusEffect6UpdateERKf
// MATCH 0x3d3738 _GLOBAL__sub_I_DazeStatusEffect.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "status_effect.h"

CDazeStatusEffect::CDazeStatusEffect(CTextureManager *t, void *u, float d, int n)
    : CModifySpeedStatusEffect(kDaze, 0.5f, d, n), CCompoundSprite(CVec2(0, 0), 0, 0), textures(t), unknown1f0(u) {
  duration = d;
  left = d;
}
void CDazeStatusEffect::OnApply() {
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
  MoveTo(bloon->GetPosition() + CVec2(0, (bloon->GetBottomRight().y - bloon->GetTopLeft().y) * -0.5f));
  SetScale(bloon->scale);
  if (bloon->visible) CCompoundSprite::Draw(1);
}
// The clone gets the full time again, unlike other effects.
CStatusEffect *CDazeStatusEffect::Clone() const {
  CStatusEffect *e = new CDazeStatusEffect(textures, unknown1f0, duration, layers);
  CopyLayers(e);
  e->left = duration;
  return e;
}
