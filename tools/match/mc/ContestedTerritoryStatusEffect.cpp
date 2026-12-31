// Contested territory: more or less health and speed for all bloons.
// Two 8-byte stack slots are swapped (7 words); about 40 ways to write the loop and the copy give the same.
// NEAR  0x901264 _ZN31CContestedTerritoryStatusEffect7OnApplyEv
// MATCH 0x901564 _ZN31CContestedTerritoryStatusEffect8OnRemoveEv
// MATCH 0x901568 _ZN31CContestedTerritoryStatusEffect4DrawEv
// MATCH 0x90156c _ZN31CContestedTerritoryStatusEffectD0Ev
// MATCH 0x901590 _ZNK31CContestedTerritoryStatusEffect5CloneEv
// MATCH 0x901634 _ZNK31CContestedTerritoryStatusEffect7GetFlagEv
#include "status_effect.h"

CContestedTerritoryStatusEffect::CContestedTerritoryStatusEffect(float s, float h)
    : CModifySpeedStatusEffect(kContestedTerritory, s, -1, 1), health(h), speed44(s) {}

// MOABs change their picture at health limits, which move too.
void CContestedTerritoryStatusEffect::OnApply() {
  bloon->health = bloon->health * health;
  if (bloon->GetTypeFlag() < 0x1000) return;
  std::map<int, CCompoundSprite *> sprites;
  for (std::map<int, CCompoundSprite *>::const_iterator i = bloon->def->damageSprites.begin();
       i != bloon->def->damageSprites.end(); ++i)
    sprites[(int)(i->first * health)] = i->second;
  bloon->SetDamageSprites(sprites);
}

CStatusEffect *CContestedTerritoryStatusEffect::Clone() const {
  CStatusEffect *e = new CContestedTerritoryStatusEffect(speed44, health);
  CopyLayers(e);
  e->left = left;
  e->SetTower(tower);
  return e;
}
