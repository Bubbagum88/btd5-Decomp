// CMultiLayerDamageEffect.
// MATCH 0x54a970 _GLOBAL__sub_I_MultiLayerDamageEffect.cpp
// MATCH 0x54aeb4 _ZNK23CMultiLayerDamageEffect7GetFlagEv
// MATCH 0x54aebc _ZN23CMultiLayerDamageEffect7OnApplyEv
// MATCH 0x54aedc _ZN23CMultiLayerDamageEffect8OnRemoveEv
// MATCH 0x54aee0 _ZN23CMultiLayerDamageEffect6UpdateERKf
// MATCH 0x54aee4 _ZN23CMultiLayerDamageEffect4DrawEv
// MATCH 0x54aee8 _ZN23CMultiLayerDamageEffectD0Ev
// MATCH 0x54af00 _ZNK23CMultiLayerDamageEffect5CloneEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

void CMultiLayerDamageEffect::OnApply() {
  if (bloon && bloon->health >= 0) expired = true;
}
CStatusEffect *CMultiLayerDamageEffect::Clone() const {
  CStatusEffect *e = new CMultiLayerDamageEffect(killsAll);
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  e->SetTower(tower);
  return e;
}
