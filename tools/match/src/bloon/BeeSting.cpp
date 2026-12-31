// Bee sting: 1 damage per interval.
// MATCH 0x53d744 _GLOBAL__sub_I_BeeSting.cpp
// MATCH 0x53dc88 _ZN9CBeeStingC2EP15CTextureManagerff
// MATCH 0x53dd1c _ZN9CBeeStingD2Ev
// MATCH 0x53dd38 _ZThn56_N9CBeeStingD1Ev
// MATCH 0x53dd50 _ZN9CBeeStingD0Ev
// MATCH 0x53dd74 _ZThn56_N9CBeeStingD0Ev
// MATCH 0x53dd94 _ZN9CBeeSting7OnApplyEv
// MATCH 0x53dda4 _ZN9CBeeSting4DrawEv
// MATCH 0x53dda8 _ZNK9CBeeSting5CloneEv
// MATCH 0x53de68 _ZNK9CBeeSting7GetFlagEv
// MATCH 0x53de70 _ZN9CBeeSting6UpdateERKf
// MATCH 0x53df14 _ZThn56_N9CBeeSting6UpdateERKf
// MATCH 0x53dfb8 _ZN9CBeeSting8OnRemoveEv
// MATCH 0x53dfc4 _ZNK13CStatusEffect11ModifySpeedEf
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CBeeSting::CBeeSting(CTextureManager *t, float d, float i)
    : CStatusEffect(1), CCompoundSprite(Vec2(0, 0), 0, 0), textures(t), interval(i), time(0) {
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
      if (tower) tower->AddPops(1, bloon);
    }
  }
}
CStatusEffect *CBeeSting::Clone() const {
  CStatusEffect *e = new CBeeSting(textures, duration, interval);
  e->SetTower(tower);
  return e;
}
