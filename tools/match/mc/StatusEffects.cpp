// Effects on bloons without a picture of their own.
// MATCH 0x900fe0 _ZN10CBeeTargetC2Ev
// MATCH 0x901014 _ZN10CBeeTargetD2Ev
// MATCH 0x901018 _ZN10CBeeTargetD0Ev
// MATCH 0x90103c _ZN10CBeeTarget7OnApplyEv
// MATCH 0x901040 _ZN10CBeeTarget4DrawEv
// MATCH 0x901044 _ZNK10CBeeTarget5CloneEv
// MATCH 0x901098 _ZNK10CBeeTarget7GetFlagEv
// MATCH 0x9010a0 _ZN10CBeeTarget6UpdateERKf
// MATCH 0x9010a4 _ZN10CBeeTarget8OnRemoveEv
// MATCH 0x9010a8 _ZN29CBloonChipperSuckStatusEffectC2Ei
// MATCH 0x9010d8 _ZNK29CBloonChipperSuckStatusEffect5CloneEv
// MATCH 0x90113c _ZNK29CBloonChipperSuckStatusEffect7GetFlagEv
// MATCH 0x901144 _ZN29CBloonChipperSuckStatusEffect7OnApplyEv
// MATCH 0x901148 _ZN29CBloonChipperSuckStatusEffect8OnRemoveEv
// MATCH 0x90114c _ZN29CBloonChipperSuckStatusEffect6UpdateERKf
// MATCH 0x901150 _ZN29CBloonChipperSuckStatusEffect4DrawEv
// MATCH 0x901154 _ZN29CBloonChipperSuckStatusEffectD0Ev
// MATCH 0x901178 _ZN17CCamoStatusEffectC2Ev
// MATCH 0x9011ac _ZN17CCamoStatusEffectD2Ev
// MATCH 0x9011b0 _ZN17CCamoStatusEffectD0Ev
// MATCH 0x9011d4 _ZN17CCamoStatusEffect7OnApplyEv
// MATCH 0x9011e4 _ZN17CCamoStatusEffect4DrawEv
// MATCH 0x9011e8 _ZNK17CCamoStatusEffect5CloneEv
// MATCH 0x901248 _ZNK17CCamoStatusEffect7GetFlagEv
// MATCH 0x901250 _ZN17CCamoStatusEffect6UpdateERKf
// MATCH 0x901254 _ZN17CCamoStatusEffect8OnRemoveEv
// MATCH 0x902c58 _ZN17CFoamStatusEffectC2Ev
// MATCH 0x902c8c _ZN17CFoamStatusEffectD2Ev
// MATCH 0x902c90 _ZN17CFoamStatusEffectD0Ev
// MATCH 0x902cb4 _ZN17CFoamStatusEffect7OnApplyEv
// MATCH 0x902cf4 _ZN17CFoamStatusEffect4DrawEv
// MATCH 0x902cf8 _ZNK17CFoamStatusEffect5CloneEv
// MATCH 0x902d60 _ZNK17CFoamStatusEffect7GetFlagEv
// MATCH 0x902d68 _ZN17CFoamStatusEffect6UpdateERKf
// MATCH 0x902d6c _ZN17CFoamStatusEffect8OnRemoveEv
// MATCH 0x907540 _ZN24CSignalFlareStatusEffectC2Ev
// MATCH 0x907574 _ZN24CSignalFlareStatusEffectD2Ev
// MATCH 0x907578 _ZN24CSignalFlareStatusEffectD0Ev
// MATCH 0x90759c _ZN24CSignalFlareStatusEffect7OnApplyEv
// MATCH 0x9075a8 _ZN24CSignalFlareStatusEffect4DrawEv
// MATCH 0x9075ac _ZNK24CSignalFlareStatusEffect5CloneEv
// MATCH 0x907614 _ZNK24CSignalFlareStatusEffect7GetFlagEv
// MATCH 0x90761c _ZN24CSignalFlareStatusEffect6UpdateERKf
// MATCH 0x907620 _ZN24CSignalFlareStatusEffect8OnRemoveEv
// MATCH 0x9024f0 _ZN27CDamageOverTimeStatusEffectC2Eiff
// MATCH 0x90253c _ZN27CDamageOverTimeStatusEffect7OnApplyEv
// MATCH 0x902540 _ZN27CDamageOverTimeStatusEffect4DrawEv
// MATCH 0x902544 _ZNK27CDamageOverTimeStatusEffect5CloneEv
// MATCH 0x9025d8 _ZNK27CDamageOverTimeStatusEffect7GetFlagEv
// MATCH 0x9025e0 _ZN27CDamageOverTimeStatusEffect6UpdateERKf
// MATCH 0x9026dc _ZN27CDamageOverTimeStatusEffect8OnRemoveEv
// MATCH 0x9026e0 _ZN27CDamageOverTimeStatusEffectD0Ev
// MATCH 0x905124 _ZNK23CMultiLayerDamageEffect7GetFlagEv
// MATCH 0x90512c _ZN23CMultiLayerDamageEffect7OnApplyEv
// MATCH 0x90514c _ZN23CMultiLayerDamageEffect8OnRemoveEv
// MATCH 0x905150 _ZN23CMultiLayerDamageEffect6UpdateERKf
// MATCH 0x905154 _ZN23CMultiLayerDamageEffect4DrawEv
// MATCH 0x905158 _ZN23CMultiLayerDamageEffectD0Ev
// MATCH 0x90517c _ZNK23CMultiLayerDamageEffect5CloneEv
#include "status_effect.h"

CBeeTarget::CBeeTarget() : CStatusEffect(1) {}
CBeeTarget::~CBeeTarget() {}
CStatusEffect *CBeeTarget::Clone() const { return new CBeeTarget; }

CBloonChipperSuckStatusEffect::CBloonChipperSuckStatusEffect(int n) : CStatusEffect(n) {}
CStatusEffect *CBloonChipperSuckStatusEffect::Clone() const {
  CStatusEffect *e = new CBloonChipperSuckStatusEffect(layersLeft);
  e->SetTower(tower);
  return e;
}

CCamoStatusEffect::CCamoStatusEffect() : CStatusEffect(-1) {}
CCamoStatusEffect::~CCamoStatusEffect() {}
void CCamoStatusEffect::OnApply() { bloon->SetProperties(bloon->properties | kBloonCamo); }
void CCamoStatusEffect::OnRemove() { bloon->SetProperties(bloon->properties & ~kBloonCamo); }
CStatusEffect *CCamoStatusEffect::Clone() const {
  CStatusEffect *e = new CCamoStatusEffect;
  e->SetLayers(layers);
  return e;
}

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

CSignalFlareStatusEffect::CSignalFlareStatusEffect() : CStatusEffect(-1) {}
CSignalFlareStatusEffect::~CSignalFlareStatusEffect() {}
void CSignalFlareStatusEffect::OnApply() { bloon->RemoveStatus(kCamo); }
CStatusEffect *CSignalFlareStatusEffect::Clone() const {
  CStatusEffect *e = new CSignalFlareStatusEffect;
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  return e;
}

CDamageOverTimeStatusEffect::CDamageOverTimeStatusEffect(int n, float i, float r)
    : CStatusEffect(n), interval(i), time(0), range(r) {}
CStatusEffect *CDamageOverTimeStatusEffect::Clone() const {
  CDamageOverTimeStatusEffect *e = new CDamageOverTimeStatusEffect(layersLeft, interval, range);
  e->SetTower(tower);
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  e->time = time;
  return e;
}
void CDamageOverTimeStatusEffect::Update(const float &dt) {
  if (tower && range >= 0) {
    CVec2 d = tower->GetPosition() - bloon->GetPosition();
    if (d.x * d.x + d.y * d.y > range * range) expired = true;
  }
  if (interval >= 0) {
    time += dt;
    if (time >= interval) {
      time -= interval;
      bloon->TakeDamage(1, 0, false);
      if (bloon->popped && tower) tower->AddPops(1);
    }
  }
}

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
