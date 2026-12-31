// The cards of the Monkey Lab: the picture of an upgrade, its level out of 13 as a bar, its price or its switch.
// MATCH 0x4f82ac _ZN14CMonkeyLabItemC2EP7CSpriteRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEP8SLabInfoN5boost10shared_ptrI5CFontEEP15CCompoundSpriteP19CGameSystemPointersP15IButtonDelegateiSG_
// MATCH 0x4f8e74 _ZN12StringHelper6FormatIJPKcjEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x4f909c _ZN14CMonkeyLabItem4vf46Ev
// MATCH 0x4f90b4 _ZN14CMonkeyLabItemD2Ev
// MATCH 0x4f912c _ZThn296_N14CMonkeyLabItemD1Ev
// MATCH 0x4f91a4 _ZN14CMonkeyLabItemD0Ev
// MATCH 0x4f9224 _ZThn296_N14CMonkeyLabItemD0Ev
// MATCH 0x4f92a4 _ZN14CMonkeyLabItem8SetLevelEj
// MATCH 0x4f943c _ZN12StringHelper6FormatIJjiEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_DpT_
// MATCH 0x4f9664 _ZN14CMonkeyLabItem8SetPriceEj
// MATCH 0x4f97ec _ZN14CMonkeyLabItem4DrawEi
// MATCH 0x4f9814 _ZN14CMonkeyLabItem6UpdateERKf
// MATCH 0x4f986c _ZN14CMonkeyLabItem10PlayUnlockEv
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "monkey_lab.h"

CMonkeyLabItem::CMonkeyLabItem(CSprite *picture, const std::string &name, SLabInfo *info, boost::shared_ptr<CFont> font,
                               CCompoundSprite *card, CGameSystemPointers *systems, IButtonDelegate *delegate, int index,
                               boost::shared_ptr<CFont> priceFont)
    : CCardUpgrades(picture, Vec2(0, -50), font, card, systems, delegate, systems->loc->GetText(info->name, 0), "",
                    systems->textures->GetSpriteInfoPtr("shared_sheet", "orange_xp_bar"), priceFont),
      name(name), info(info), sparkles(0), fade(0), flare(0) {
  SSpriteInfo *sparkle = systems->textures->GetSpriteInfoPtr("shared_sheet", "sparkle_shared");
  if (sparkle) {
    fade = new PARTICLES::CFadeWithGrav();
    sparkles = new CParticleEmitter(GetTotalPosition().xy(), sparkle, 0);
    sparkles->SetOwner(frame);
    sparkles->SetColour(CColour(255, 200, 25, 255));
    sparkles->SetCount(16);
    sparkles->SetAngle(-90, 360);
    sparkles->SetLife(1, 0.4f);
    sparkles->SetUnknown78(50, 15);
    sparkles->Add(fade);
    sparkles->SetEnds(false, 0);
  }
  flare = new CCompoundSprite(this->picture->GetPosition(),
                              CCard::systems->textures->GetCompoundSprite("Assets/JSON/UILayout/", "padlock_unlock_flare.json", true), 0);
  flare->SetParent(padlock);
  flare->SetVisible(false);
  nextRank = new CBasePositionableObject;
  nextRank->SetParent(frame);
  unsigned rank = CCard::systems->profile->masteryPacks;
  unsigned next = rank + 1;
  if (next <= 5) {
    std::string key = StringHelper::Format("LOC_MASTERY_LEVEL_%d", next);
    std::string text = StringHelper::Format(CCard::systems->loc->GetText(2855, 0), CCard::systems->loc->GetText(key.c_str(), 0).c_str(), rank + 9);
    CSprite *plank = new CSprite(Vec2(0, 0), CCard::systems->textures->GetSpriteInfoPtr("shared_sheet", "plank"), false);
    plank->SetParent(nextRank);
    CTextObject *label = new CTextObject(Vec2(0, 0), priceFont, text);
    label->SetParent(nextRank);
    label->SetWrap(plank->size.x + 5, true);
    label->SetX(-40);
    label->SetColour(CColour::kLabel, 0);
    label->ScaleTo(0.7f);
    label->SetLayer(1);
    SSpriteInfo *medal = CCard::systems->mastery->GetMedal(next, true);
    if (medal) {
      CSprite *sprite = new CSprite(Vec2(0, 0), medal, false);
      sprite->SetParent(nextRank);
      sprite->ScaleTo(0.5f);
      sprite->SetX(-60);
    }
  }
  nextRank->SetVisible(false);
}

CMonkeyLabItem::~CMonkeyLabItem() {
  flare = 0;
  if (sparkles) {
    delete sparkles;
    sparkles = 0;
  }
  if (fade) {
    delete fade;
    fade = 0;
  }
}

void CMonkeyLabItem::vf46() {
  CCardUpgrades::vf46();
  sparkles->Reload();
}

void CMonkeyLabItem::SetLevel(unsigned level) {
  unsigned most = CCard::systems->profile->GetMaxLabLevel();
  unsigned shown = std::min(level, most);
  levelText->SetText(StringHelper::Format(CCardUpgrades::systems->loc->GetText(280, 0), shown, 13));
  levelText->SetColour(CColour::kLabel, 0);
  float x = (shown / 13.f) * (frame->GetScaledWidth() - 10);
  bar->SetScaleX(x);
  if (level >= most) {
    isBought = true;
    SetToggle(CCard::systems->profile->HasLabItem(name));
    if ((unsigned)CCard::systems->profile->masteryPacks < 5) nextRank->SetVisible(true);
  }
}

void CMonkeyLabItem::SetPrice(unsigned price) {
  std::string text = StringHelper::Format(CCardUpgrades::systems->loc->GetText(339, 0), "", StringHelper::Format("%d", price).c_str());
  priceText->SetText(text);
  priceText->SetColour(CColour::kLabel, 0);
}

void CMonkeyLabItem::Draw(int layer) {
  CCardUpgrades::Draw(1);
  if (sparkles) sparkles->Draw();
}

void CMonkeyLabItem::Update(const float &dt) {
  CCardUpgrades::Update(dt);
  if (flare) flare->SetVisible(flare->timeline->state != 0);
  if (sparkles) sparkles->Update(dt);
}

void CMonkeyLabItem::PlayUnlock() {
  float left = frame->half.x;
  float x = bar->GetScaledWidth() - left;
  sparkles->SetPosition(Vec2(x, 0));
  sparkles->SetEnds(true, 0);
  sparkles->Update(0.4f);
  sparkles->SetEnds(false, 0);
  flare->timeline->Restart(true);
}
