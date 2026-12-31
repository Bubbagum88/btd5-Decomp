// Regrow bloons.
// MATCH 0x905834 _ZN18CRegenStatusEffectC2Ev
// MATCH 0x905884 _ZN18CRegenStatusEffectD2Ev
// MATCH 0x9059d4 _ZN18CRegenStatusEffectD0Ev
// MATCH 0x9059f8 _ZN18CRegenStatusEffect7OnApplyEv
// MATCH 0x905b08 _ZN18CRegenStatusEffect4DrawEv
// MATCH 0x905b0c _ZNK18CRegenStatusEffect5CloneEv
// MATCH 0x905c10 _ZNK18CRegenStatusEffect7GetFlagEv
// One addition has its operands swapped.
// NEAR  0x905c18 _ZN18CRegenStatusEffect6UpdateERKf
// MATCH 0x905d2c _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE6assignINS_16__deque_iteratorIjPKjRS6_PKS7_lLl1024EEEEEvT_SC_PNS_9enable_ifIXsr27__is_random_access_iteratorISC_EE5valueEvE4typeE
// MATCH 0x905ecc _ZNSt6__ndk14copyIjPKjRS1_PKS2_lLl1024EjPjRjPS6_lLl1024EEENS_16__deque_iteratorIT5_T6_T7_T8_T9_XT10_EEENS9_IT_T0_T1_T2_T3_XT4_EEESL_SF_
// MATCH 0x9060b8 _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE8__appendINS_16__deque_iteratorIjPKjRS6_PKS7_lLl1024EEEEEvT_SC_PNS_9enable_ifIXsr21__is_forward_iteratorISC_EE5valueEvE4typeE
// MATCH 0x9061d0 _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE14__erase_to_endENS_16__deque_iteratorIjPKjRS5_PKS6_lLl1024EEE
// MATCH 0x906384 _ZNSt6__ndk15dequeIjNS_9allocatorIjEEE19__add_back_capacityEm
#include "status_effect.h"

CRegenStatusEffect::CRegenStatusEffect() : CStatusEffect(-1), lowest(0x4000), time(0), interval(3) {}

CRegenStatusEffect::~CRegenStatusEffect() {}

void CRegenStatusEffect::OnApply() {
  if (bloon->GetTypeFlag() > lowest)
    bloon->givesCash = false;
  else
    lowest = bloon->GetTypeFlag();
  if (types.empty() || types.back() != bloon->GetTypeFlag()) types.push_back(bloon->GetTypeFlag());
  bloon->SetProperties(bloon->properties | kBloonRegrow);
}

void CRegenStatusEffect::OnRemove() {}

// Ice, the Bloonchipper and the vacuum stop the clock, glue halves its speed.
void CRegenStatusEffect::Update(const float &dt) {
  if (bloon && !bloon->Has(kIce | kShredBloon | kMoveOnCurve | kVac))
    time += (bloon->Has(kGlue) ? 0.5f : 1.0f) * dt;
  if (interval >= 0 && time >= interval) {
    time -= interval;
    if (bloon && types.size() > 1) {
      types.pop_back();
      bloon->SetRegrowType(types.back());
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
