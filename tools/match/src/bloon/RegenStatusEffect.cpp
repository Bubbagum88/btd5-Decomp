// Regrow bloons.
// One addition has its operands swapped.
// MATCH 0x54c41c _GLOBAL__sub_I_RegenStatusEffect.cpp
// MATCH 0x54c960 _ZN18CRegenStatusEffectC2Ev
// MATCH 0x54c9a8 _ZN18CRegenStatusEffectD2Ev
// MATCH 0x54c9cc _ZN18CRegenStatusEffectD0Ev
// MATCH 0x54c9f8 _ZN18CRegenStatusEffect7OnApplyEv
// MATCH 0x54caf0 _ZN18CRegenStatusEffect4DrawEv
// MATCH 0x54caf4 _ZNK18CRegenStatusEffect5CloneEv
// MATCH 0x54cbf4 _ZNK18CRegenStatusEffect7GetFlagEv
// NEAR  0x54cbfc _ZN18CRegenStatusEffect6UpdateERKf
// MATCH 0x54cce8 _ZN18CRegenStatusEffect8OnRemoveEv
// MATCH 0x54ccf8 _ZNSt6__ndk112__deque_baseIjNS_9allocatorIjEEED2Ev
// MATCH 0x54cdb4 _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE19__add_back_capacityEv
// MATCH 0x54d3a8 _ZNSt6__ndk114__split_bufferIPjNS_9allocatorIS1_EEE9push_backEOS1_
// MATCH 0x54d554 _ZNSt6__ndk114__split_bufferIPjNS_9allocatorIS1_EEE10push_frontEOS1_
// MATCH 0x54d708 _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE6assignINS_16__deque_iteratorIjPKjRS6_PKS7_lLl1024EEEEEvT_SC_PNS_9enable_ifIXsr33__is_cpp17_random_access_iteratorISC_EE5valueEvE4typeE
// MATCH 0x54d934 _ZNSt6__ndk14copyIjPKjRS1_PKS2_lLl1024EjPjRjPS6_lLl1024EEENS_16__deque_iteratorIT5_T6_T7_T8_T9_XT10_EEENS9_IT_T0_T1_T2_T3_XT4_EEESL_SF_
// MATCH 0x54dac8 _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE8__appendINS_16__deque_iteratorIjPKjRS6_PKS7_lLl1024EEEEEvT_SC_PNS_9enable_ifIXsr27__is_cpp17_forward_iteratorISC_EE5valueEvE4typeE
// MATCH 0x54dc6c _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE19__add_back_capacityEm
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CRegenStatusEffect::CRegenStatusEffect() : CStatusEffect(-1), lowest(0x8000), time(0), interval(3) {}

CRegenStatusEffect::~CRegenStatusEffect() {}

void CRegenStatusEffect::OnApply() {
  if (bloon->GetTypeFlag() > lowest)
    bloon->givesCash = false;
  else
    lowest = bloon->GetTypeFlag();
  if (types.empty() || types.back() != bloon->GetTypeFlag()) types.push_back(bloon->GetTypeFlag());
  bloon->SetProperties(bloon->properties | kBloonRegrow);
}

void CRegenStatusEffect::OnRemove() { bloon->SetProperties(bloon->properties & ~kBloonRegrow); }

// Ice, the Bloonchipper and the vacuum stop the clock.
void CRegenStatusEffect::Update(const float &dt) {
  if (bloon && !bloon->Has(kIce | kShredBloon | kMoveOnCurve | kVac))
    time += dt;
  if (interval >= 0 && time >= interval) {
    time -= interval;
    if (bloon && types.size() > 1) {
      types.pop_back();
      bloon->SetRegrowType(types[types.size() - 1]);
    }
  }
}

CStatusEffect *CRegenStatusEffect::Clone() const {
  CRegenStatusEffect *e = new CRegenStatusEffect;
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->types = types;
  e->lowest = lowest;
  e->time = 0;
  return e;
}
