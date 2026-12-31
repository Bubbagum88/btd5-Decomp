// CSignalFlareStatusEffect.
// MATCH 0x54fe7c _GLOBAL__sub_I_SignalFlareStatusEffect.cpp
// MATCH 0x5503c0 _ZN24CSignalFlareStatusEffectC2Ev
// MATCH 0x5503e4 _ZN24CSignalFlareStatusEffectD2Ev
// MATCH 0x5503e8 _ZN24CSignalFlareStatusEffectD0Ev
// MATCH 0x550400 _ZN24CSignalFlareStatusEffect7OnApplyEv
// MATCH 0x55040c _ZN24CSignalFlareStatusEffect4DrawEv
// MATCH 0x550410 _ZNK24CSignalFlareStatusEffect5CloneEv
// MATCH 0x550468 _ZNK24CSignalFlareStatusEffect7GetFlagEv
// MATCH 0x550470 _ZN24CSignalFlareStatusEffect6UpdateERKf
// MATCH 0x550474 _ZN24CSignalFlareStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CSignalFlareStatusEffect::CSignalFlareStatusEffect() : CStatusEffect(-1) {}
CSignalFlareStatusEffect::~CSignalFlareStatusEffect() {}
void CSignalFlareStatusEffect::OnApply() { bloon->RemoveStatus(kCamo); }
CStatusEffect *CSignalFlareStatusEffect::Clone() const {
  CStatusEffect *e = new CSignalFlareStatusEffect;
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  return e;
}
