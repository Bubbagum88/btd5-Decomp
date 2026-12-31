// CBloonChipperSuckStatusEffect.
// MATCH 0x53ef58 _GLOBAL__sub_I_BloonChipperSuckStatusEffect.cpp
// MATCH 0x53f49c _ZN29CBloonChipperSuckStatusEffectC2Ei
// MATCH 0x53f4bc _ZNK29CBloonChipperSuckStatusEffect5CloneEv
// MATCH 0x53f518 _ZNK29CBloonChipperSuckStatusEffect7GetFlagEv
// MATCH 0x53f520 _ZN29CBloonChipperSuckStatusEffect7OnApplyEv
// MATCH 0x53f524 _ZN29CBloonChipperSuckStatusEffect8OnRemoveEv
// MATCH 0x53f528 _ZN29CBloonChipperSuckStatusEffect6UpdateERKf
// MATCH 0x53f52c _ZN29CBloonChipperSuckStatusEffect4DrawEv
// MATCH 0x53f530 _ZN29CBloonChipperSuckStatusEffectD0Ev
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CBloonChipperSuckStatusEffect::CBloonChipperSuckStatusEffect(int n) : CStatusEffect(n) {}
CStatusEffect *CBloonChipperSuckStatusEffect::Clone() const {
  CStatusEffect *e = new CBloonChipperSuckStatusEffect(layersLeft);
  e->SetTower(tower);
  return e;
}
