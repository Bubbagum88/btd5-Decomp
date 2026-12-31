// CTowerUpgradeInfoBox: the text that slides out of the upgrade panel of a phone.
// NEAR 0x5274ac _ZN20CTowerUpgradeInfoBox9SetLengthEf
// MATCH 0x526ae4 _ZN20CTowerUpgradeInfoBoxC2EP19CGameSystemPointers4Vec2fRKbS4_
// MATCH 0x526f08 _ZN20CTowerUpgradeInfoBoxD2Ev
// MATCH 0x526fa8 _ZN20CTowerUpgradeInfoBoxD0Ev
// MATCH 0x526fc0 _ZN20CTowerUpgradeInfoBox9SetTextIdERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x5270d0 _ZN20CTowerUpgradeInfoBox6LayoutEv
// MATCH 0x5273a8 _ZN20CTowerUpgradeInfoBox7SetTextERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x527480 _ZN20CTowerUpgradeInfoBox9SetMarginE4Vec2
// NEAR  0x5274ac _ZN20CTowerUpgradeInfoBox9SetLengthEf
// MATCH 0x527540 _ZN20CTowerUpgradeInfoBox4OpenEf
// MATCH 0x527638 _ZN20CTowerUpgradeInfoBox5CloseEv
// MATCH 0x52773c _ZN20CTowerUpgradeInfoBox6UpdateERKf
// MATCH 0x5278f4 _ZN20CTowerUpgradeInfoBox4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/easing_names.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "tower_upgrade_info_box.h"
#include "math_helper.h"
#include "screen.h"
#include "sprite.h"
#include "systems.h"
#include "text_object.h"

Vec2 CTowerUpgradeInfoBox::startMargin;

CTowerUpgradeInfoBox::CTowerUpgradeInfoBox(CGameSystemPointers *s, Vec2 d, float l, const bool &m, const bool &narrow)
    : systems(s), margin(startMargin), direction(d), length(l), mirrored(m), closesIn(-1) {
  transitions = systems->transitions;
  panel = new CBasePositionableObject();
  CCompoundSprite *back = new CCompoundSprite(
      Vec2(0, 0),
      systems->textures->GetCompoundSprite("Assets/JSON/UILayout/",
                                           narrow ? "upgrade_panel_phone_narrow.json" : "upgrade_panel_phone.json", true),
      0);
  back->SetParent(panel);
  panel->SetSize(back->GetScaledSize());
  if (m) back->SetScaleX(-1);
  AddChild(panel);
  boost::shared_ptr<CFont> font = systems->fonts->GetFont("oetztype_20");
  textObject = new CTextObject(Vec2(0, 0), font, "");
  textObject->SetAnchors(1, 3);
  textObject->MoveTo(margin);
  textObject->SetParent(panel);
  part = transitions->Create(0, true);
  state = CLOSED;
}

CTowerUpgradeInfoBox::~CTowerUpgradeInfoBox() {
  transitions->DeleteTransition(part);
  this->DeleteChildren();
}

void CTowerUpgradeInfoBox::SetTextId(const std::string &id) {
  if (textId != id) {
    textId = id;
    text = systems->loc->GetText(textId, 0);
    Layout();
  }
}

void CTowerUpgradeInfoBox::Layout() {
  if (CScreen::Instance()->device == 1) {
    textObject->SetWrapWidth(panel->GetScaledWidth() - margin.x * 2, true);
    textObject->SetText(text);
  } else {
    // As narrow as the height allows.
    float most = panel->size.y * 2 / 3 - margin.y * 2;
    float width = most * 2;
    for (int i = 0; i < 5; i++) {
      textObject->SetWrapWidth(width, true);
      textObject->SetText(text);
      textObject->Build();
      if (textObject->GetScaledHeight() <= most) break;
      width += width * 0.5f;
    }
  }
  textObject->Build();
  if (direction.x == 0) {
    length = textObject->GetScaledHeight() + margin.y * 2;
  } else {
    length = textObject->GetScaledWidth() + margin.x * 2;
    if (mirrored) {
      textObject->SetX(margin.x);
    } else {
      textObject->SetX(margin.x - length);
    }
  }
  Place();
}

void CTowerUpgradeInfoBox::SetText(const std::string &t) {
  if (text != t) {
    textId = "";
    text = t;
    Layout();
  }
}

void CTowerUpgradeInfoBox::SetMargin(Vec2 m) {
  margin = m;
  textObject->MoveTo(m);
  Layout();
}

void CTowerUpgradeInfoBox::SetLength(float l) {
  length = l;
  if (direction.x != 0) textObject->SetX(margin.x - (mirrored ? 0 : length));
  Place();
}

void CTowerUpgradeInfoBox::Open(float seconds) {
  closesIn = seconds;
  transitions->Set(part, 0, 1, 0.25f, TRANSITION_QUAD_IN_OUT, 0, true);
  transitions->Restart(part);
  transitions->Resume(part);
  float out = Clamp((double)(panel->GetPosition().Length() / length), 0.0, 1.0);
  transitions->Get(part)->Update(out * 0.25f);
  state = OPENS;
}

void CTowerUpgradeInfoBox::Close() {
  transitions->Set(part, 1, 0, 0.25f, TRANSITION_QUAD_IN_OUT, 0, true);
  transitions->Restart(part);
  transitions->Resume(part);
  float out = Clamp((double)(panel->GetPosition().Length() / length), 0.0, 1.0);
  transitions->Get(part)->Update((1 - out) * 0.25f);
  state = CLOSES;
}

void CTowerUpgradeInfoBox::Update(const float &dt) {
  if (state == OPEN && closesIn > 0) {
    closesIn -= dt;
    if (closesIn <= 0) {
      closesIn = -1;
      Close();
    }
  }
  if (!transitions->IsPaused(part)) Place();
  if (transitions->IsOver(part)) {
    Place();
    state = transitions->GetValue(part) != 0 ? OPEN : CLOSED;
    transitions->Pause(part);
  }
}

void CTowerUpgradeInfoBox::Draw(bool withChildren) {
  UpdateMatrix(false);
  CBasePositionableObject::DrawChildren();
}
