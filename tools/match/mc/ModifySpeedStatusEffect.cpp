// Effects that change a bloon's speed.
// MATCH 0x903d44 _ZN24CModifySpeedStatusEffectC2Ejffi
// MATCH 0x903d9c _ZN24CModifySpeedStatusEffectD2Ev
// MATCH 0x903da0 _ZN24CModifySpeedStatusEffectD0Ev
// MATCH 0x903dc4 _ZN24CModifySpeedStatusEffect7OnApplyEv
// MATCH 0x903dc8 _ZNK24CModifySpeedStatusEffect11ModifySpeedEf
// MATCH 0x903dd4 _ZN24CModifySpeedStatusEffect4DrawEv
// MATCH 0x903dd8 _ZNK24CModifySpeedStatusEffect5CloneEv
// MATCH 0x902c50 _ZNK24CModifySpeedStatusEffect7GetFlagEv
// MATCH 0x903e64 _ZNK24CModifySpeedStatusEffect10CopyLayersEP13CStatusEffect
// MATCH 0x903e7c _ZN24CModifySpeedStatusEffect6UpdateERKf
// MATCH 0x903eac _ZN24CModifySpeedStatusEffect8OnRemoveEv
#include "status_effect.h"

CModifySpeedStatusEffect::CModifySpeedStatusEffect(unsigned f, float s, float d, int n)
    : CStatusEffect(n), flag(f), speed(s), time(0) {
  duration = d;
}

CModifySpeedStatusEffect::~CModifySpeedStatusEffect() {}

CStatusEffect *CModifySpeedStatusEffect::Clone() const {
  CModifySpeedStatusEffect *e = new CModifySpeedStatusEffect(flag, speed, duration, layers);
  CopyLayers(e);
  return e;
}

void CModifySpeedStatusEffect::CopyLayers(CStatusEffect *to) const {
  if (!to) return;
  to->SetLayers(layers);
  to->layersLeft = layersLeft;
}

void CModifySpeedStatusEffect::Update(const float &dt) {
  if (duration >= 0) {
    time += dt;
    if (time >= duration) expired = true;
  }
}
