// BTD5
// MATCH 0x7645d4 __cxx_global_array_dtor
// MATCH 0x764abc _ZThn264_N21CCompoundSpriteButton9UpdateAllERKf
// MATCH 0x7648f8 _ZN21CCompoundSpriteButtonD2Ev
// MATCH 0x7646f8 _GLOBAL__sub_I_CompoundSpriteButton.cpp
// MATCH 0x764858 _ZN21CCompoundSpriteButtonC2EP6CInputRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE4Vec2P15SCompoundSpriteb
// MATCH 0x764928 _ZThn264_N21CCompoundSpriteButtonD1Ev
// MATCH 0x764954 _ZN21CCompoundSpriteButtonD0Ev
// MATCH 0x76498c _ZThn264_N21CCompoundSpriteButtonD0Ev
// MATCH 0x7649c0 _ZN21CCompoundSpriteButton13UpdateTouchesERKf
// MATCH 0x764aa8 _ZN21CCompoundSpriteButton6UpdateERKf
// MATCH 0x764aac _ZThn264_N21CCompoundSpriteButton6UpdateERKf
// MATCH 0x764ab4 _ZN21CCompoundSpriteButton9UpdateAllERKf
// MATCH 0x764ac0 _ZN21CCompoundSpriteButton4DrawEb
// MATCH 0x764aec _ZThn264_N21CCompoundSpriteButton4DrawEb
// MATCH 0x764b14 _ZN21CCompoundSpriteButton6OnOverEv
// MATCH 0x764b88 _ZN21CCompoundSpriteButton5OnOutEv
// NEAR  0x764be0 _ZN21CCompoundSpriteButton10UpdateAreaEv
// MATCH 0x764cac _ZN21CCompoundSpriteButton23SetInvisibleAndDisabledEv
// MATCH 0x764cc0 _ZN21CCompoundSpriteButton20SetVisibleAndEnabledEv
// MATCH 0x764ab0 _ZThn264_N21CCompoundSpriteButton6UpdateERKf
// A button that is a compound sprite: grows under a mouse, shrinks under a finger.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "sprite_button.h"

CCompoundSpriteButton::CCompoundSpriteButton(CInput *input, const std::string &name, Vec2 at, SCompoundSprite *def, bool scales)
    : CBaseButton(input, name, scales), CCompoundSprite(at, 0, 0) {
  SetSprite(def, true, true);
}

CCompoundSpriteButton::~CCompoundSpriteButton() { ; }

void CCompoundSpriteButton::UpdateTouches(const float &dt) {
  UpdateArea();
  CBaseButton::UpdateTouches(dt);
  if (!scalesHovered) return;
  if (isOver && !isHovered && !flags.disabled) {
    SetScale(CSprite::scale * hoverScale);
    isHovered = true;
    CBaseButton::scale = CBaseButton::scale / hoverScale;
  }
  if (!isOver && isHovered) {
    SetScale(Vec2(CSprite::scale.x / hoverScale, CSprite::scale.y / hoverScale));
    isHovered = false;
    CBaseButton::scale = CBaseButton::scale * hoverScale;
  }
}

void CCompoundSpriteButton::Update(const float &dt) { CCompoundSprite::Update(dt); }

void CCompoundSpriteButton::UpdateAll(const float &dt) { CCompoundSprite::UpdateAll(dt); }

void CCompoundSpriteButton::Draw(bool withChildren) {
  CCompoundSprite::Draw(withChildren);
  DrawOutline(this);
}

void CCompoundSpriteButton::OnOver() {
  if (scalesPressed && !isPressed) {
    SetScale(CSprite::scale * pressedScale);
    isPressed = true;
    CBaseButton::scale = CBaseButton::scale / pressedScale;
  }
}

void CCompoundSpriteButton::OnOut() {
  if (scalesPressed && isPressed) {
    SetScale(Vec2(CSprite::scale.x / pressedScale, CSprite::scale.y / pressedScale));
    isPressed = false;
    CBaseButton::scale = CBaseButton::scale * pressedScale;
  }
}

void CCompoundSpriteButton::UpdateArea() {
  UpdateMatrix(false);
  GetMatrix().Invert(toLocal);
  if (!area) {
    const Vec2 &s = CSprite::scale;
    Vec2 by(1.0f / s.x, 1.0f / s.y);
    Vec2 a(s.x * (s.x > 0 ? topLeft.x : bottomRight.x), s.y * (s.y > 0 ? topLeft.y : bottomRight.y));
    Vec2 b(s.x * (s.x > 0 ? bottomRight.x : topLeft.x), s.y * (s.y > 0 ? bottomRight.y : topLeft.y));
    float x = by.x * a.x, x1 = by.x * b.x, y = by.y * a.y, y1 = by.y * b.y;
    static_cast<AABoundingBox2D *>(defaultArea)->Set(x < x1 ? x : x1, x > x1 ? x : x1, y < y1 ? y : y1, y > y1 ? y : y1);
  }
}

void CCompoundSpriteButton::SetInvisibleAndDisabled() {
  visible = false;
  SetDisabled(true);
}

void CCompoundSpriteButton::SetVisibleAndEnabled() {
  visible = true;
  SetDisabled(false);
}
