// Bee sting: 1 damage per interval.
// MATCH 0x900d38 _ZN9CBeeStingD0Ev
// MATCH 0x900d94 _ZN9CBeeSting7OnApplyEv
// MATCH 0x900da0 _ZN9CBeeSting4DrawEv
// MATCH 0x900da4 _ZNK9CBeeSting5CloneEv
// MATCH 0x900e74 _ZNK9CBeeSting7GetFlagEv
// MATCH 0x900e7c _ZN9CBeeSting6UpdateERKf
// MATCH 0x900fd0 _ZN9CBeeSting8OnRemoveEv
// MATCH 0x900d14 _ZThn56_N9CBeeStingD1Ev
// MATCH 0x900d68 _ZThn56_N9CBeeStingD0Ev
// MATCH 0x900f20 _ZThn56_N9CBeeSting6UpdateERKf
// MATCH 0x900cec _ZN9CBeeStingD2Ev
#include "status_effect.h"

CBeeSting::CBeeSting(CTextureManager *t, float d, float i)
    : CStatusEffect(1), CCompoundSprite(CVec2(0, 0), 0, 0), textures(t), interval(i), time(0) {
  duration = d;
  left = d;
  unknown30 = 1;
}
void CBeeSting::OnApply() { UseMatrixOf(bloon); }
void CBeeSting::OnRemove() { UseMatrixOf(0); }
void CBeeSting::Update(const float &dt) {
  CCompoundSprite::Update(dt);
  left -= dt;
  if (left <= 0) expired = true;
  if (interval >= 0) {
    time += dt;
    if (time >= interval) {
      time = 0;
      bloon->TakeDamage(1, 0, false);
      if (tower) tower->AddPops(1);
    }
  }
}
CStatusEffect *CBeeSting::Clone() const {
  CStatusEffect *e = new CBeeSting(textures, duration, interval);
  e->SetTower(tower);
  return e;
}
