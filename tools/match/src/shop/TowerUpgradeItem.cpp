// CTowerUpgradeItem: one tier of the upgrades of a tower in the almanac. What the player doesn't have yet is dim, with a padlock.
// MATCH 0x527dec _GLOBAL__sub_I_TowerUpgradeItem.cpp
// MATCH 0x528330 _ZN17CTowerUpgradeItemC2EP23CBasePositionableObjectP19CGameSystemPointersN5boost10shared_ptrI5CFontEES7_P15IButtonDelegate
// MATCH 0x5288b0 _ZN17CTowerUpgradeItemD2Ev
// MATCH 0x528980 _ZN17CTowerUpgradeItemD0Ev
// MATCH 0x528998 _ZN17CTowerUpgradeItem11SetUpgradesEmP10STowerInfoi
// MATCH 0x52937c _ZN17CTowerUpgradeItem4DrawEb
// MATCH 0x5294d4 _ZN17CTowerUpgradeItem6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../hud/font.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "tower_upgrade_item.h"

extern const CColour kColourUpgradeText;           // 0xb85224, name is a guess

CTowerUpgradeItem::CTowerUpgradeItem(CBasePositionableObject *background_, CGameSystemPointers *systems_, boost::shared_ptr<CFont> titleFont_,
                                     boost::shared_ptr<CFont> textFont_, IButtonDelegate *delegate_)
    : CCard(background_, systems_), titleFont(titleFont_), textFont(textFont_), leftIcon(0), rightIcon(0), leftCorner(0), rightCorner(0),
      leftPadlock(0), rightPadlock(0), delegate(delegate_) {
  leftCorner = new CBasePositionableObject();
  leftCorner->MoveTo(Vec2(background->halfSize.x - 24, -20));
  leftCorner->SetParent(this);
  rightCorner = new CBasePositionableObject();
  rightCorner->MoveTo(Vec2(background->halfSize.x - 24, background->halfSize.y - 28));
  rightCorner->SetParent(this);
  SSpriteInfo *padlock = systems->textures->GetSpriteInfoPtr("shared_sheet", "padlock_shared");
  leftPadlock = new CSprite(0, -40, padlock, false);
  leftPadlock->SetParent(this);
  leftPadlock->visible = false;
  rightPadlock = new CSprite(0, background->halfSize.y - 48, padlock, false);
  rightPadlock->SetParent(this);
  rightPadlock->visible = false;
  infoButton = new CSpriteButton(systems->input, "InfoButton", Vec2(0, 0), systems->textures->GetSpriteInfoPtr("newshared", "newshared_close"), true);
  infoButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, delegate));
  infoButton->MoveTo(Vec2(background->halfSize.x - infoButton->halfSize.x, -background->halfSize.y + infoButton->halfSize.y));
  infoButton->SetParent(this);
  infoButton->SetScale(Vec2(0.7f, 0.7f));
  leftTitle = new CTextObject(Vec2(0, 0), titleFont, "");
  leftText = new CTextObject(Vec2(0, 0), textFont, "");
  rightTitle = new CTextObject(Vec2(0, 0), titleFont, "");
  rightText = new CTextObject(Vec2(0, 0), textFont, "");
}

void CTowerUpgradeItem::SetUpgrades(unsigned long type, STowerInfo *info_, int tier) {
  info = info_;
  leftIcon = new CSprite(leftCorner->GetPosition(), systems->textures->GetSpriteInfoPtr("towers_almanac_upgrades", info->upgrades[0][tier]->almanacIcon), false);
  leftIcon->SetParent(this);
  leftIcon->SetAlpha(0.7f, ALL_CORNERS);
  leftIcon->SetAnchor(2);
  rightIcon = new CSprite(rightCorner->GetPosition(), systems->textures->GetSpriteInfoPtr("towers_almanac_upgrades", info->upgrades[1][tier]->almanacIcon), false);
  rightIcon->SetParent(this);
  rightIcon->SetAlpha(0.7f, ALL_CORNERS);
  rightIcon->SetAnchor(2);

  float y, titleHeight, textHeight;
  std::string title = systems->towerFactory->GetUpgradeTitle(type, UpgradeChoice(0, tier));
  std::string text = systems->towerFactory->GetUpgradeDescription(type, UpgradeChoice(0, tier));
  const std::string &language = systems->loc->language->code;
  float down = language == "ja" || language == "ko" ? 8 : 0;
  float scale = CTextureManager::GetQuality() == 1 ? 1.0f : 2.0f;

  leftTitle->SetAnchors(0, 3);
  leftTitle->SetWrapWidth(background->GetScaledWidth() - 53, true);
  leftTitle->SetText(title);
  leftTitle->SetColour(kColourUpgradeText, 0);
  leftTitle->SetParent(this);
  y = down - 103;
  leftTitle->MoveTo(Vec2(0, y));
  leftTitle->RefreshVertices();
  titleHeight = scale * titleFont->GetLineHeight() * leftTitle->GetLineCount();
  leftText->SetAnchors(0, 3);
  leftText->SetWrapWidth(background->GetScaledWidth() - 53, true);
  leftText->SetText(text);
  leftText->SetColour(kColourUpgradeText, 0);
  leftText->SetParent(this);
  leftText->MoveTo(Vec2(0, y + 2 + titleHeight / scale));
  leftText->RefreshVertices();
  textHeight = scale * textFont->GetLineHeight() * leftText->GetLineCount();
  if (titleHeight + textHeight + 2 > 200) leftText->SetScale(Vec2(0.85f, 0.85f));

  std::string title2 = systems->towerFactory->GetUpgradeTitle(type, UpgradeChoice(1, tier));
  std::string text2 = systems->towerFactory->GetUpgradeDescription(type, UpgradeChoice(1, tier));
  rightTitle->SetAnchors(0, 3);
  rightTitle->SetWrapWidth(background->GetScaledWidth() - 53, true);
  rightTitle->SetText(title2);
  rightTitle->SetColour(kColourUpgradeText, 0);
  rightTitle->SetParent(this);
  y = down + 2;
  rightTitle->MoveTo(Vec2(0, y));
  rightTitle->RefreshVertices();
  titleHeight = scale * titleFont->GetLineHeight() * rightTitle->GetLineCount();
  rightText->SetAnchors(0, 3);
  rightText->SetWrapWidth(background->GetScaledWidth() - 53, true);
  rightText->SetText(text2);
  rightText->SetColour(kColourUpgradeText, 0);
  rightText->SetParent(this);
  rightText->MoveTo(Vec2(0, y + 2 + titleHeight / scale));
  rightText->RefreshVertices();
  textHeight = scale * textFont->GetLineHeight() * rightText->GetLineCount();
  if (titleHeight + textHeight + 2 > 200) rightText->SetScale(Vec2(0.85f, 0.85f));

  if (systems->profile->IsUpgradeUnlocked(type, 0, tier)) {
    leftPadlock->visible = false;
    leftIcon->SetAlpha(0.7f, ALL_CORNERS);
  } else {
    leftPadlock->visible = true;
    leftTitle->SetAlpha(0.5f);
    leftText->SetAlpha(0.5f);
    leftIcon->SetAlpha(0.4f, ALL_CORNERS);
  }
  if (systems->profile->IsUpgradeUnlocked(type, 1, tier)) {
    rightPadlock->visible = false;
    rightIcon->SetAlpha(0.7f, ALL_CORNERS);
  } else {
    rightPadlock->visible = true;
    rightTitle->SetAlpha(0.5f);
    rightText->SetAlpha(0.5f);
    rightIcon->SetAlpha(0.4f, ALL_CORNERS);
  }
}

void CTowerUpgradeItem::Draw(bool withChildren) {
  SetY(parent == scroller ? 0 : 38);
  DrawCard();
  UpdateMatrix(false);
  leftCorner->Draw(true);
  rightCorner->Draw(true);
  if (leftIcon) leftIcon->Draw(true);
  if (rightIcon) rightIcon->Draw(true);
  if (infoButton) infoButton->Draw(true);
  if (leftTitle) leftTitle->Draw(true);
  if (leftText) leftText->Draw(true);
  if (rightTitle) rightTitle->Draw(true);
  if (rightText) rightText->Draw(true);
  if (leftPadlock) leftPadlock->Draw(true);
  if (rightPadlock) rightPadlock->Draw(true);
}

void CTowerUpgradeItem::Update(const float &dt) {
  CCard::Update(dt);
  leftCorner->Update(dt);
  rightCorner->Update(dt);
  if (leftIcon) leftIcon->Update(dt);
  if (rightIcon) rightIcon->Update(dt);
  if (infoButton) {
    infoButton->Update(dt);
    infoButton->UpdateTouches(dt);
  }
  if (leftTitle) leftTitle->Update(dt);
  if (leftText) leftText->Update(dt);
  if (rightTitle) rightTitle->Update(dt);
  if (rightText) rightText->Update(dt);
  if (leftPadlock) leftPadlock->Update(dt);
  if (rightPadlock) rightPadlock->Update(dt);
}
