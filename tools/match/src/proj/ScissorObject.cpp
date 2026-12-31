// BTD5
// MATCH 0x82ce54 __cxx_global_array_dtor
// MATCH 0x82cf78 _GLOBAL__sub_I_ScissorObject.cpp
// MATCH 0x82d0b4 _ZN14CScissorObjectC2ERK4Vec2S2_
// MATCH 0x82d0fc _ZN14CScissorObject4DrawEb
// MATCH 0x82d18c _ZN14CScissorObjectD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "scissor.h"

CScissorObject::CScissorObject(const Vec2 &at_, const Vec2 &size_) : at(at_), size(size_), cuts(true), moves(false) {}

void CScissorObject::Draw(bool) {
  if (cuts) {
    Vec2 corner = at;
    if (moves) {
      UpdateMatrix(false);
      corner = GetMatrix() * Vec2(0, 0) + corner;
    }
    PushScissor(corner.x, corner.y, size.x, size.y);
  }
  CBasePositionableObject::Draw(true);
  if (cuts) PopScissor();
}
