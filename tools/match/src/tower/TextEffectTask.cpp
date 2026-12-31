// The text that goes up from what was collected, with a picture beside it.
// MATCH 0x582320 _GLOBAL__sub_I_TextEffectTask.cpp
// MATCH 0x582864 _ZN15CTextEffectTaskC2EP14CWeaponFactory
// MATCH 0x5828a4 _ZN15CTextEffectTaskC2ERKS_
// MATCH 0x582a5c _ZN15CTextEffectTaskD2Ev
// MATCH 0x582b18 _ZN15CTextEffectTaskD0Ev
// MATCH 0x582b30 _ZNK15CTextEffectTask5CloneEv
// MATCH 0x582b8c _ZNK15CTextEffectTask6FillInERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x582cc0 _ZN15CTextEffectTask4DrawEv
// MATCH 0x582d14 _ZN15CTextEffectTask4FireEP6CBloon4Vec2S2_
// MATCH 0x582d70 _ZN15CTextEffectTask7SetTimeEf
// MATCH 0x582d90 _ZN15CTextEffectTask9SetUpTextEN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEERK7CColour
// MATCH 0x582f08 _ZN15CTextEffectTask6UpdateERKf
// MATCH 0x582fd0 _ZN15CTextEffectTask7SetIconERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x58309c _ZN15CTextEffectTask7SetTextERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x583120 _ZN15CTextEffectTask7SetFadeEbfbf
// MATCH 0x4d835c _ZN12StringHelper6FormatIfEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x4d8f88 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEfEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x4d8f8c _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEfEEvRNS3_13basic_ostreamIT_T0_EEPKv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "movement.h"
#include "math_helper.h"
#include "string_helper.h"
#include "text_object.h"

// All places of `what` in `s` changed to `with`.
std::string ReplaceAll(const std::string &s, const std::string &what, const std::string &with);

CTextEffectTask::CTextEffectTask(CWeaponFactory *f) : CWeaponTask(f), text(0), icon(0), time(0), fades(false), fadeTime(0), faded(0), untilFade(0), fadeDelay(0) {
  layer = 8;
}

CTextEffectTask::CTextEffectTask(const CTextEffectTask &o) : CWeaponTask(o), text(0), font(o.font), icon(0), fades(o.fades), fadeTime(o.fadeTime), faded(0),
      untilFade(o.fadeDelay), fadeDelay(o.fadeDelay) {
  if (o.text && font) {
    format = o.format;
    text = new CTextObject(Vec2(0, 0), font, o.text->text);
    text->UseMatrixOf(this);
    text->SetColour(o.text->colour, 0);
  }
  if (o.icon) icon = new CSprite(o.icon->GetPosition(), o.icon->GetSprite(), o.icon->flipped);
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

void CTextEffectTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  MoveTo(at);
  if (movement) movement->Start(this, bloon, at, direction);
}

void CTextEffectTask::SetTime(float t) {
  if ((unsigned)time != (unsigned)t) time = (unsigned)t;
}

void CTextEffectTask::SetUpText(boost::shared_ptr<CFont> f, const std::string &s, const CColour &colour) {
  if (text) {
    delete text;
    text = 0;
  }
  font = f;
  format = s;
  if (font) {
    text = new CTextObject(Vec2(0, 0), font, FillIn(format));
    if (text) {
      text->UseMatrixOf(this);
      text->SetColour(colour, 0);
    }
  }
}

void CTextEffectTask::Update(const float &dt) {
  if (fades) {
    untilFade -= dt;
    if (untilFade <= 0) {
      faded += dt;
      float left = 1 - Clamp(faded / fadeTime, 0.0f, 1.0f);
      if (text) text->SetAlpha(left * (easesOut ? left * left * left : 1.0f));
    }
  }
  if (movement) movement->Update(dt);
}

void CTextEffectTask::SetIcon(const std::string &texture, const std::string &sprite) {
  if (icon) {
    delete icon;
    icon = 0;
  }
  icon = new CSprite(0, 0, systems->textures->GetSpriteInfoPtr(texture, sprite), 0);
  icon->UseMatrixOf(this);
  icon->SetX(text->GetWidth() * -0.8f);
}

void CTextEffectTask::SetText(const std::string &s) {
  format = s;
  if (text) text->SetText(FillIn(format));
}

void CTextEffectTask::SetFade(bool on, float time, bool eases, float delay) {
  fades = on;
  easesOut = eases;
  fadeTime = time;
  faded = 0;
  untilFade = delay;
  fadeDelay = delay;
}
