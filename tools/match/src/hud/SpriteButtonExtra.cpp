// A picture button with a second picture and a text on it.
// MATCH 0x51a204 _GLOBAL__sub_I_SpriteButtonExtra.cpp
// MATCH 0x51a748 _ZN18CSpriteButtonExtraC2EffPvP6CInputRKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEP11SSpriteInfob
// MATCH 0x51a7b0 _ZN18CSpriteButtonExtraD2Ev
// MATCH 0x51a870 _ZThn264_N18CSpriteButtonExtraD1Ev
// MATCH 0x51a878 _ZN18CSpriteButtonExtraD0Ev
// MATCH 0x51a890 _ZThn264_N18CSpriteButtonExtraD0Ev
// MATCH 0x51a8ac _ZN18CSpriteButtonExtra7SetIconE4Vec2P11SSpriteInfoS0_
// MATCH 0x51a958 _ZN18CSpriteButtonExtra7AddTextE4Vec2RKN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEERK7CColourii
// MATCH 0x51aa80 _ZN18CSpriteButtonExtra7SetTextERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x51aa98 _ZN18CSpriteButtonExtra6UpdateERKf
// MATCH 0x51aab0 _ZThn264_N18CSpriteButtonExtra6UpdateERKf
// MATCH 0x51aac8 _ZN18CSpriteButtonExtra4DrawEb
// MATCH 0x51ab4c _ZThn264_N18CSpriteButtonExtra4DrawEb
// MATCH 0x51abd0 _ZN18CSpriteButtonExtra10UpdateAreaEv
// MATCH 0x51abd4 _ZN18CSpriteButtonExtra11SetAllScaleE4Vec2b
// MATCH 0x51ac20 _ZN18CSpriteButtonExtra12SetIconScaleE4Vec2
// MATCH 0x51ac38 _ZN18CSpriteButtonExtra10SetVisibleEb
// MATCH 0x51ac50 _ZN18CSpriteButtonExtra13PlaceInCornerEib
// MATCH 0x51ac5c _ZN18CSpriteButtonExtra13PlaceInCornerEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "sprite_button_extra.h"
#include "math_helper.h"
#include "screen.h"

CSpriteButtonExtra::CSpriteButtonExtra(float x, float y, void *unknown, CInput *input, const std::string &name, SSpriteInfo *info,
                                       bool scales)
    : CSpriteButton(input, name, Vec2(x, y), info, false), icon(0), unknown258(unknown), text(0), narrow(false) {
  scalesPressed = scales;
}

CSpriteButtonExtra::~CSpriteButtonExtra() {
  DeleteChildren();
  if (icon) {
    delete icon;
    icon = 0;
  }
}

void CSpriteButtonExtra::SetIcon(Vec2 offset, SSpriteInfo *info, Vec2 scale) {
  iconOffset = offset;
  Vec2 at = offset + GetPosition();
  icon = new CSprite(at, info, false);
  icon->SetScale(scale);
}

void CSpriteButtonExtra::AddText(Vec2 at, const boost::shared_ptr<CFont> &f, const std::string &s, const CColour &colour, int anchorX,
                                 int anchorY) {
  font = f;
  text = new CTextObject(at, font, s);
  text->SetAnchors(anchorX, anchorY);
  text->SetColour(colour, 0);
  text->SetParent(this);
}

void CSpriteButtonExtra::SetText(const std::string &s) {
  if (text) text->SetText(s);
}

void CSpriteButtonExtra::Update(const float &dt) {
  if (icon) icon->Update(dt);
}

void CSpriteButtonExtra::Draw(bool withChildren) {
  if (flags.disabled) return;
  if (icon) {
    icon->MoveTo(GetPosition() + iconOffset);
    icon->Draw(true);
  }
  CSprite::Draw(withChildren);
}

void CSpriteButtonExtra::UpdateArea() { CSpriteButton::UpdateArea(); }

void CSpriteButtonExtra::SetAllScale(Vec2 s, bool withIcon) {
  if (withIcon && icon) icon->SetScale(s);
  CSprite::SetScale(s);
}

void CSpriteButtonExtra::SetIconScale(Vec2 s) {
  if (icon) icon->SetScale(s);
}

void CSpriteButtonExtra::SetVisible(bool on) {
  if (icon) icon->visible = on;
  visible = on;
}

void CSpriteButtonExtra::PlaceInCorner(int c, bool n) {
  corner = c;
  narrow = n;
  PlaceInCorner();
}

void CSpriteButtonExtra::PlaceInCorner() {
  CSprite *sprite = this;
  if (narrow) {
    if (corner == 0) {
      Vec2 half = halfSize;
      Vec2 p = half + Vec2((CScreen::Instance()->width - CScreen::Instance()->unknown44[0]) / 2 + 5, 5);
      sprite->MoveTo(Vec2(RoundToInteger(p.x), RoundToInteger(p.y)));
    } else {
      Vec2 p(CScreen::Instance()->width + (CScreen::Instance()->unknown44[0] - CScreen::Instance()->width) / 2 - 5 - halfSize.x, 23);
      sprite->MoveTo(Vec2(RoundToInteger(p.x), RoundToInteger(p.y)));
    }
  } else {
    if (corner == 0) {
      Vec2 p = halfSize + Vec2(5, 5);
      sprite->MoveTo(Vec2(RoundToInteger(p.x), RoundToInteger(p.y)));
    } else {
      Vec2 p(CScreen::Instance()->width - 5 - halfSize.x, 23);
      sprite->MoveTo(Vec2(RoundToInteger(p.x), RoundToInteger(p.y)));
    }
  }
}
