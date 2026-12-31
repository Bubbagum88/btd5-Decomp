// BTD5::CScissorObject: cuts off what its children draw outside its size.
// MATCH 0x510fb4 _GLOBAL__sub_I_ScissorObject.cpp
// MATCH 0x5110f0 _ZN4BTD514CScissorObjectC2Ev
// MATCH 0x511118 _ZN4BTD514CScissorObject4DrawEb
// MATCH 0x5111e8 _ZN4BTD514CScissorObjectD0Ev
// MATCH 0x511200 _ZN12_GLOBAL__N_14StayER4Vec2f
// MATCH 0x511204 _ZN12_GLOBAL__N_18MoveDownER4Vec2f
// MATCH 0x511218 _ZN12_GLOBAL__N_16MoveUpER4Vec2f
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "boss_display.h"

void BeginScissor(float x, float y, float width, float height);  // 0x8299ac
void EndScissor();                                               // 0x829a50

namespace {
void Stay(Vec2 &, float) {}
void MoveDown(Vec2 &at, float height) { at.y += height * 0.5f; }
void MoveUp(Vec2 &at, float height) { at.y -= height * 0.5f; }
void (*const kToCentre[])(Vec2 &at, float height) = {Stay, Stay, Stay, MoveDown, MoveUp, Stay};
}  // namespace

namespace BTD5 {
CScissorObject::CScissorObject() : on(true) {}
void CScissorObject::Draw(bool pass) {
  if (!visible) return;
  Vec2 at = GetScreenPosition();
  Vec2 size = GetScaledSize();
  kToCentre[anchorY](at, size.y);
  if (on) {
    BeginScissor((int)(at.x - size.x * 0.5f), (int)(at.y - size.y * 0.5f), (int)size.x, (int)size.y);
    CBasePositionableObject::Draw(pass);
    EndScissor();
  } else {
    CBasePositionableObject::Draw(pass);
  }
}
}  // namespace BTD5
