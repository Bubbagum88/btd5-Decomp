// BTD5
// MATCH 0x36f0ac _ZN13CColouredQuadD2Ev
// MATCH 0x36f10c _ZN13CColouredQuadD1Ev
// MATCH 0x36f178 _ZN13CColouredQuadD0Ev
// MATCH 0x36f530 _ZTv0_n24_N13CColouredQuadD1Ev
// MATCH 0x36f5a4 _ZTv0_n24_N13CColouredQuadD0Ev
// MATCH 0x36cb30 _ZN11CBaseButton16OnTouchCancelledEi
// MATCH 0x36cb34 _ZN11CBaseButton9OnKeyDownEj
// MATCH 0x36cb38 _ZN11CBaseButton7OnKeyUpEj
// MATCH 0x36cb3c _ZN11CBaseButton6OnIdleEf
// MATCH 0x36cb40 _ZN11CBaseButton7OnClickEv
// MATCH 0x7614e8 __cxx_global_array_dtor
// MATCH 0x761bd8 _ZN15CColouredButton4DrawEb
// MATCH 0x761c00 _ZThn264_N15CColouredButton4DrawEb
// MATCH 0x761c24 _ZTv0_n32_N15CColouredButton4DrawEb
// MATCH 0x761860 _ZN15CColouredButtonD1Ev
// MATCH 0x76160c _GLOBAL__sub_I_ColouredButton.cpp
// MATCH 0x76176c _ZN15CColouredButtonC1EP6CInputRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE4Vec2SB_b
// MATCH 0x7619f8 _ZN15CColouredButtonD0Ev
// MATCH 0x761970 _ZTv0_n24_N15CColouredButtonD1Ev
// MATCH 0x761cd4 _ZN15CColouredButton6OnOverEv
// MATCH 0x761d4c _ZN15CColouredButton5OnOutEv
// MATCH 0x761c54 _ZN15CColouredButton10UpdateAreaEv
// MATCH 0x7618f0 _ZThn264_N15CColouredButtonD1Ev
// MATCH 0x761a90 _ZThn264_N15CColouredButtonD0Ev
// MATCH 0x761b18 _ZTv0_n24_N15CColouredButtonD0Ev
// MATCH 0x761ba8 _ZN15CColouredButton13UpdateTouchesERKf
// A button that is a coloured rectangle.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "sprite_button.h"

CColouredButton::CColouredButton(CInput *input, const std::string &name, Vec2 at, Vec2 size, bool scales)
    : CBaseButton(input, name, scales), CColouredQuad(at, size) {
  UpdateMatrix(false);
}

CColouredButton::~CColouredButton() { ; }

void CColouredButton::Draw(bool withChildren) {
  CColouredQuad::Draw(withChildren);
  DrawOutline(this);
}

void CColouredButton::UpdateArea() {
  UpdateMatrix(false);
  GetMatrix().Invert(toLocal);
  if (!area) {
    float x = vertices[0].x, x1 = vertices[1].x;
    float y = vertices[0].y, y1 = vertices[2].y;
    static_cast<AABoundingBox2D *>(defaultArea)->Set(x < x1 ? x : x1, x > x1 ? x : x1, y < y1 ? y : y1, y > y1 ? y : y1);
  }
}

void CColouredButton::OnOver() {
  if (scalesPressed && !isPressed) {
    SetScale(CBasePositionableObject::scale * pressedScale);
    isPressed = true;
    CBaseButton::scale = CBaseButton::scale / pressedScale;
  }
}

void CColouredButton::OnOut() {
  if (scalesPressed && isPressed) {
    SetScale(Vec2(CBasePositionableObject::scale.x / pressedScale, CBasePositionableObject::scale.y / pressedScale));
    isPressed = false;
    CBaseButton::scale = CBaseButton::scale * pressedScale;
  }
}

void CColouredButton::UpdateTouches(const float &dt) {
  UpdateArea();
  CBaseButton::UpdateTouches(dt);
}
