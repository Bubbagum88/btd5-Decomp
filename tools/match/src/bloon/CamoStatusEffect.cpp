// CCamoStatusEffect.
// MATCH 0x53fa1c _GLOBAL__sub_I_CamoStatusEffect.cpp
// MATCH 0x53ff60 _ZN17CCamoStatusEffectC2Ev
// MATCH 0x53ff84 _ZN17CCamoStatusEffectD2Ev
// MATCH 0x53ff88 _ZN17CCamoStatusEffectD0Ev
// MATCH 0x53ffa0 _ZN17CCamoStatusEffect7OnApplyEv
// MATCH 0x53ffb0 _ZN17CCamoStatusEffect4DrawEv
// MATCH 0x53ffb4 _ZNK17CCamoStatusEffect5CloneEv
// MATCH 0x54000c _ZNK17CCamoStatusEffect7GetFlagEv
// MATCH 0x540014 _ZN17CCamoStatusEffect6UpdateERKf
// MATCH 0x540018 _ZN17CCamoStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CCamoStatusEffect::CCamoStatusEffect() : CStatusEffect(-1) {}
CCamoStatusEffect::~CCamoStatusEffect() {}
void CCamoStatusEffect::OnApply() { bloon->SetProperties(bloon->properties | kBloonCamo); }
void CCamoStatusEffect::OnRemove() { bloon->SetProperties(bloon->properties & ~kBloonCamo); }
CStatusEffect *CCamoStatusEffect::Clone() const {
  CStatusEffect *e = new CCamoStatusEffect;
  e->SetLayers(layers);
  return e;
}
