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
