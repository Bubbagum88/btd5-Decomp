// CFoamStatusEffect.
// MATCH 0x543f6c _GLOBAL__sub_I_FoamStatusEffect.cpp
// MATCH 0x5444b0 _ZN17CFoamStatusEffectC2Ev
// MATCH 0x5444d4 _ZN17CFoamStatusEffectD2Ev
// MATCH 0x5444d8 _ZN17CFoamStatusEffectD0Ev
// MATCH 0x5444f0 _ZN17CFoamStatusEffect7OnApplyEv
// MATCH 0x544520 _ZN17CFoamStatusEffect4DrawEv
// MATCH 0x544524 _ZNK17CFoamStatusEffect5CloneEv
// MATCH 0x54457c _ZNK17CFoamStatusEffect7GetFlagEv
// MATCH 0x544584 _ZN17CFoamStatusEffect6UpdateERKf
// MATCH 0x544588 _ZN17CFoamStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CFoamStatusEffect::CFoamStatusEffect() : CStatusEffect(-1) {}
CFoamStatusEffect::~CFoamStatusEffect() {}
void CFoamStatusEffect::OnApply() {
  if (!bloon) return;
  bloon->RemoveStatus(kCamo);
  bloon->RemoveStatus(kRegen);
}
CStatusEffect *CFoamStatusEffect::Clone() const {
  CStatusEffect *e = new CFoamStatusEffect;
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  return e;
}
