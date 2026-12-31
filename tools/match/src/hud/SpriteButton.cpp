// A button that is a picture: grows under a mouse, shrinks under a finger.
// MATCH 0x837098 _GLOBAL__sub_I_SpriteButton.cpp
// MATCH 0x8371f8 _ZN13CSpriteButtonC2EffP6CInputRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEP11SSpriteInfob
// MATCH 0x83726c _ZN13CSpriteButtonD2Ev
// MATCH 0x83729c _ZThn264_N13CSpriteButtonD1Ev
// MATCH 0x8372c8 _ZN13CSpriteButtonD0Ev
// MATCH 0x837300 _ZThn264_N13CSpriteButtonD0Ev
// MATCH 0x837334 _ZN13CSpriteButton13UpdateTouchesERKf
// MATCH 0x83741c _ZN13CSpriteButton6OnOverEv
// MATCH 0x837490 _ZN13CSpriteButton5OnOutEv
// MATCH 0x8374e8 _ZN13CSpriteButton10UpdateAreaEv
// MATCH 0x83756c _ZN13CSpriteButton23SetInvisibleAndDisabledEv
// MATCH 0x837580 _ZN13CSpriteButton20SetVisibleAndEnabledEv
// MATCH 0x837598 _ZN13CSpriteButton4DrawEb
// MATCH 0x8375c4 _ZThn264_N13CSpriteButton4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "sprite_button.h"

CSpriteButton::CSpriteButton(float x, float y, CInput *input, const std::string &name, SSpriteInfo *info, bool scales)
    : CBaseButton(input, name, scales), CSprite(x, y, info, false) {}

CSpriteButton::~CSpriteButton() { ; }

void CSpriteButton::UpdateTouches(const float &dt) {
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

void CSpriteButton::OnOver() {
  if (scalesPressed && !isPressed) {
    SetScale(CSprite::scale * pressedScale);
    isPressed = true;
    CBaseButton::scale = CBaseButton::scale / pressedScale;
  }
}

void CSpriteButton::OnOut() {
  if (scalesPressed && isPressed) {
    SetScale(Vec2(CSprite::scale.x / pressedScale, CSprite::scale.y / pressedScale));
    isPressed = false;
    CBaseButton::scale = CBaseButton::scale * pressedScale;
  }
}

void CSpriteButton::UpdateArea() {
  UpdateMatrix(false);
  GetMatrix().Invert(toLocal);
  if (!area && vertices) {
    float x = vertices[0].x, x1 = vertices[1].x;
    float y = vertices[0].y, y1 = vertices[2].y;
    static_cast<AABoundingBox2D *>(defaultArea)->Set(x < x1 ? x : x1, x > x1 ? x : x1, y < y1 ? y : y1, y > y1 ? y : y1);
  }
}

void CSpriteButton::SetInvisibleAndDisabled() {
  visible = false;
  SetDisabled(true);
}

void CSpriteButton::SetVisibleAndEnabled() {
  visible = true;
  SetDisabled(false);
}

void CSpriteButton::Draw(bool withChildren) {
  CSprite::Draw(withChildren);
  DrawOutline(this);
}
