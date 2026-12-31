// The text that goes up from what was collected, with a picture beside it.
// MATCH 0xa40e18 _ZN15CTextEffectTaskC2Ev
// MATCH 0xa40e64 _ZN15CTextEffectTaskC2ERKS_
// MATCH 0xa41078 _ZN15CTextEffectTaskD2Ev
// MATCH 0xa41144 _ZN15CTextEffectTaskD0Ev
// MATCH 0xa41168 _ZNK15CTextEffectTask5CloneEv
// MATCH 0xa411c8 _ZNK15CTextEffectTask6FillInERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0xa412d0 _ZN15CTextEffectTask4DrawEv
// MATCH 0xa41334 _ZN15CTextEffectTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa41394 _ZN15CTextEffectTask7SetTimeEf
// NEAR  0xa413b4 _ZN15CTextEffectTask9SetUpTextERKN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEERK7CColour
// MATCH 0xa41590 _ZN15CTextEffectTask6UpdateERKf
// MATCH 0xa415a8 _ZN15CTextEffectTask7SetIconERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0xa4168c _ZN15CTextEffectTask7SetTextERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x512b18 _GLOBAL__sub_I_TextEffectTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/pixel_formats.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "movement.h"
#include "string_helper.h"
#include "text_object.h"

// All places of `what` in `s` changed to `with`.
std::string ReplaceAll(const std::string &s, const std::string &what, const std::string &with);

CTextEffectTask::CTextEffectTask() : text(0), icon(0), time(0) { layer = 8; }

CTextEffectTask::CTextEffectTask(const CTextEffectTask &o) : CWeaponTask(o), text(0), font(o.font), icon(0) {
  if (o.text && font) {
    format = o.format;
    text = new CTextObject(font, o.text->text);
    text->UseMatrixOf(this);
    text->SetColour(o.text->colour, 0);
  }
  if (o.icon) icon = new CSprite(o.icon->GetPosition(), o.icon->GetSprite(), 0);
  layer = 8;
}

CTextEffectTask::~CTextEffectTask() {
  if (text) {
    delete text;
    text = 0;
  }
  if (icon) {
    delete icon;
    icon = 0;
  }
}

CWeaponTask *CTextEffectTask::Clone() const {
  CTextEffectTask *t = new CTextEffectTask(*this);
  if (movement) t->movement = movement->Clone();
  return t;
}

std::string CTextEffectTask::FillIn(const std::string &s) const {
  return ReplaceAll(s, "%time%", StringHelper::Format("%.0f", time));
}

void CTextEffectTask::Draw() {
  UpdateMatrix(0);
  if (text) text->Draw(0);
  if (icon) icon->Draw(1);
}

void CTextEffectTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  MoveTo(at);
  if (movement) movement->Start(this, bloon, at, direction);
}

void CTextEffectTask::SetTime(float t) {
  if ((unsigned)time != (unsigned)t) time = (unsigned)t;
}

void CTextEffectTask::SetUpText(const boost::shared_ptr<CFont> &f, const std::string &s, const CColour &colour) {
  if (text) {
    delete text;
    text = 0;
  }
  font = f;
  format = s;
  if (font) {
    text = new CTextObject(font, FillIn(format));
    if (text) {
      text->UseMatrixOf(this);
      text->SetColour(CColour(colour, (unsigned short)colour >> 8, colour >> 16, colour >> 24), 0);
    }
  }
}

void CTextEffectTask::Update(const float &dt) {
  if (movement) movement->Update(dt);
}

void CTextEffectTask::SetIcon(const std::string &texture, const std::string &sprite) {
  if (icon) {
    delete icon;
    icon = 0;
  }
  icon = new CSprite(0, 0, systems->textures->GetSpriteInfoPtr(texture, sprite), 0);
  icon->UseMatrixOf(this);
  text->GetWidth();
  icon->SetAnchor(2);
  icon->SetX(-(text->halfSize.x * text->scale.x));
}

void CTextEffectTask::SetText(const std::string &s) {
  format = s;
  if (text) text->SetText(FillIn(format));
}
