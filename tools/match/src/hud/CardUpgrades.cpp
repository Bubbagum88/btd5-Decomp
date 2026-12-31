// CCardUpgrades: the card with a title, an icon, a back with a text and a button or a switch.
// MATCH 0x4d0adc _GLOBAL__sub_I_CardUpgrades.cpp
// MATCH 0x4d1020 _ZN13CCardUpgradesC2EP7CSpriteN5boost10shared_ptrI5CFontEEP15CCompoundSpriteP19CGameSystemPointersP15IButtonDelegateNSt6__ndk112basic_stringIcNSC_11char_traitsIcEENSC_9allocatorIcEEEESI_P11SSpriteInfoS5_4Vec2
// MATCH 0x4d2328 _ZN13CCardUpgrades12ShowControlsEv
// MATCH 0x4d239c _ZN13CCardUpgradesD2Ev
// MATCH 0x4d2420 _ZThn296_N13CCardUpgradesD1Ev
// MATCH 0x4d24a4 _ZN13CCardUpgradesD0Ev
// MATCH 0x4d2530 _ZThn296_N13CCardUpgradesD0Ev
// MATCH 0x4d25bc _ZN13CCardUpgrades16OnDeleteChildrenEv
// MATCH 0x4d25d8 _ZN13CCardUpgrades4DrawEb
// MATCH 0x4d263c _ZN13CCardUpgrades10SetMessageEbRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4d26d8 _ZN13CCardUpgrades6UpdateERKf
// MATCH 0x4d27e0 _ZN13CCardUpgrades4TurnEv
// MATCH 0x4d2978 _ZN13CCardUpgrades12OnTransitionEi
// MATCH 0x4d2994 _ZN13CCardUpgrades8SetTitleENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x4d29e4 _ZN13CCardUpgrades11SetBackTextENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE4Vec2
// MATCH 0x4d2a34 _ZN13CCardUpgrades9SetToggleEb
// MATCH 0x4d2ad0 _ZN13CCardUpgrades13SetButtonTextENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4d2b08 _ZN13CCardUpgrades13AddButtonIconEP11SSpriteInfo4Vec2
// MATCH 0x4d2bc0 _ZN13CCardUpgrades14DisableButtonsEb
// MATCH 0x4d2c54 _ZN13CCardUpgrades8MoveIconE4Vec2
// MATCH 0x4d2c6c _ZN13CCardUpgrades8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x4d2c8c _ZThn296_N13CCardUpgrades8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "card.h"
#include "font.h"
#include "sprite.h"
#include "systems.h"

extern const CColour kColourCard;                  // 0xb85220, name is a guess

CCardUpgrades::CCardUpgrades(CSprite *icon_, boost::shared_ptr<CFont> font, CCompoundSprite *background_, CGameSystemPointers *systems_,
                             IButtonDelegate *delegate_, std::string title_, std::string buttonText_, SSpriteInfo *progressIcon_,
                             boost::shared_ptr<CFont> progressFont, Vec2 iconAt_)
    : CCard(background_, systems_), delegate(delegate_), systems2(systems_), title(0), icon(icon_), backTitle(0), backText(0),
      cardButton(0), toggle(0), buttonText(0), message(0), progress(0), progressIcon(0), usesToggle(false), showsBack(false),
      showsMessage(false), locked(false), iconAt(iconAt_) {
  systems_->transitions->Set(wait, 1, 0, 0.18f, TRANSITION_QUAD_IN, 0, true);
  systems2->transitions->Pause(wait);
  systems2->transitions->Set(turnIn, 0, 1, 0.08f, TRANSITION_QUAD_OUT, 0, true);
  systems2->transitions->Pause(turnIn);
  systems2->transitions->Set(turnOut, 1, 0, 0.08f, TRANSITION_QUAD_IN, 0, true);
  systems2->transitions->Pause(turnOut);
  systems2->transitions->Set(bounce, 1, 1.2f, 0.08f, TRANSITION_QUAD_IN, 0, true);
  systems2->transitions->AddStep(bounce, 1.2f, 1, 0.08f, TRANSITION_QUAD_OUT);
  systems2->transitions->Pause(bounce);
  front = new CBasePositionableObject;
  front->SetParent(this);
  frontTop = new CBasePositionableObject;
  frontTop->SetParent(front);
  back = new CBasePositionableObject;
  back->SetParent(this);
  backTop = new CBasePositionableObject;
  backTop->SetParent(back);
  both = new CBasePositionableObject;
  both->SetParent(this);
  bothTop = new CBasePositionableObject;
  bothTop->SetParent(both);
  title = new CTextObject(Vec2(0, 0), font, title_);
  title->SetAnchors(0, 4);
  title->SetWrapWidth(background->size.x - 48, true);
  title->SetParent(front);
  title->MoveTo(Vec2(0, 18));
  title->SetColour(kColourCard, 0);
  if (icon) {
    icon->SetParent(front);
    icon->MoveTo(icon->GetX() + iconAt.x, icon->GetY() + iconAt.y);
  }
  backTitle = new CTextObject(Vec2(0, 0), font, " ");
  backTitle->SetParent(back);
  backTitle->SetWrapWidth(background->size.x - 48, true);
  backTitle->MoveTo(Vec2(0, -80));
  backTitle->SetColour(kColourCard, 0);
  backText = new CTextObject(Vec2(0, -40), font, " ");
  backText->SetScale(Vec2(0.75f, 0.75f));
  backText->SetWrapWidth(background->size.x - 16, true);
  backText->SetParent(back);
  backText->SetColour(kColourCard, 0);
  button = new CSpriteButton(systems->input, "InfoButton", Vec2(0, 0),
                             systems->textures->GetSpriteInfoPtr("newshared", "newshared_info"), true);
  button->MoveTo(Vec2(background->halfSize.x - button->GetScaledHalfWidth(), -background->halfSize.y + button->halfSize.y));
  button->SetParent(front);
  button->SetScale(Vec2(0.7f, 0.7f));
  if (delegate_) button->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, delegate_));
  backButton = new CSpriteButton(systems->input, "BackButton", Vec2(0, 0),
                                 systems->textures->GetSpriteInfoPtr("newshared", "newshared_close"), true);
  backButton->MoveTo(Vec2(background->halfSize.x - backButton->GetScaledHalfWidth(), -background->halfSize.y + backButton->halfSize.y));
  backButton->SetParent(back);
  backButton->SetScale(Vec2(0.7f, 0.7f));
  if (delegate_) backButton->AddDelegate(SButtonDelegate(1, SButtonEvent::CLICKED, delegate_));
  boost::shared_ptr<CFont> stroke = systems->fonts->GetFont("oetztype_24_black_stroke");
  if (progressIcon_) {
    progress = new CCompoundSprite(Vec2(0, 50), systems2->textures->GetCompoundSprite("Assets/JSON/UILayout/", "xp_progress_bar.json", true), 0);
    progress->SetParent(both);
    progressIcon = new CSprite(5 - progress->halfSize.x, 0, progressIcon_, false);
    progressIcon->SetAnchors(1, 0);
    progressIcon->SetParent(progress);
    if (progressFont) {
      progressText = new CTextObject(Vec2(0, 0), progressFont, "");
      progressText->SetParent(progress);
    }
  }
  if (delegate) {
    cardButton = new CSpriteButton(systems->input, "CardButton", Vec2(0, 0),
                                   systems->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
    cardButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, delegate));
    cardButton->AddDelegate(SButtonDelegate(0xf, SButtonEvent::PRESSED, this));
    cardButton->SetParent(both);
    cardButton->MoveTo(Vec2(0, background->halfSize.y - 27));
    toggle = new CToggleButton(systems->input, delegate_, "Toggle",
                               systems->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"),
                               systems->textures->GetSpriteInfoPtr("newshared", "newshared_lightON"),
                               systems->textures->GetSpriteInfoPtr("newshared", "newshared_lightOFF"), true, Vec2(50, 0), Vec2(50, 0));
    toggle->SetTexts(stroke, systems->loc->GetText(283, 0), systems->loc->GetText(282, 0), kColourGreen);
    toggle->SetParent(both);
    toggle->MoveTo(Vec2(0, background->halfSize.y - 27));
    buttonText = new CTextObject(Vec2(0, 0), stroke, buttonText_);
    buttonText->SetAnchors(0, 0);
    buttonText->SetParent(cardButton);
    message = new CTextObject(Vec2(0, 0), stroke, "");
    message->MoveTo(Vec2(0, background->halfSize.y - 27));
    message->SetParent(both);
    message->visible = false;
  }
  ShowControls();
  DisableButtons(true);
}

void CCardUpgrades::ShowControls() {
  if (showsMessage) {
    if (toggle) toggle->visible = false;
    if (cardButton) cardButton->visible = false;
    if (message) message->visible = true;
  } else {
    if (message) message->visible = false;
    if (toggle) toggle->visible = usesToggle;
    if (cardButton) cardButton->visible = !usesToggle && !locked;
  }
}

CCardUpgrades::~CCardUpgrades() {
  if (title) {
    delete title;
    title = 0;
  }
  if (backTitle) {
    delete backTitle;
    backTitle = 0;
  }
  if (backText) {
    delete backText;
    backText = 0;
  }
}

void CCardUpgrades::OnDeleteChildren() {
  CCard::OnDeleteChildren();
  title = 0;
  backTitle = 0;
  backText = 0;
}

void CCardUpgrades::Draw(bool withChildren) {
  if (!isShown) return;
  DrawCard();
  if (showsBack) {
    if (back) back->Draw(true);
  } else {
    if (front) front->Draw(true);
  }
  if (both) both->Draw(true);
}

void CCardUpgrades::SetMessage(bool on, std::string s) {
  showsMessage = on;
  message->SetText(s);
  ShowControls();
}

void CCardUpgrades::Update(const float &dt) {
  CCard::Update(dt);
  if (isShown) {
    CBaseScrollerItem *middle = scroller->GetItem(scroller->middle);
    if (button) button->SetDisabled(middle != this);
    if (backButton) backButton->SetDisabled(middle != this);
    if (middle == this && !showsMessage) {
      if (usesToggle) {
        if (toggle) toggle->SetDisabled(false);
        if (cardButton) cardButton->SetDisabled(true);
      } else {
        if (toggle) toggle->SetDisabled(true);
        if (cardButton) cardButton->SetDisabled(locked);
      }
    } else {
      if (toggle) toggle->SetDisabled(true);
      if (cardButton) cardButton->SetDisabled(true);
    }
  }
}

void CCardUpgrades::Turn() {
  if (systems->transitions->IsRunning(turnIn) || systems->transitions->IsRunning(turnOut) ||
      systems->transitions->IsRunning(wait) || systems->transitions->IsRunning(slowOut)) {
    return;
  }
  Hide(false, true);
  Show(true, false);
}

void CCardUpgrades::OnTransition(TRANS_ID id) {
  if (id == turnOut) showsBack = !showsBack;
}

void CCardUpgrades::SetTitle(std::string s, bool onBack) {
  title->SetText(s);
  if (onBack) backTitle->SetText(s);
}

void CCardUpgrades::SetBackText(std::string s, Vec2 at) {
  backText->MoveTo(at + Vec2(0, -40));
  backText->SetText(s);
}

void CCardUpgrades::SetToggle(bool on) {
  if (usesToggle && toggle) toggle->SetOn(on);
  ShowControls();
}

void CCardUpgrades::SetButtonText(std::string s) {
  if (buttonText) {
    buttonText->SetText(s);
    buttonText->RefreshVertices();
  }
}

void CCardUpgrades::AddButtonIcon(SSpriteInfo *info, Vec2 at) {
  if (cardButton && buttonText) {
    CSprite *sprite = new CSprite(at, info, false);
    sprite->SetParent(cardButton);
    buttonText->SetParent(0);
    buttonText->SetParent(cardButton);
  }
}

void CCardUpgrades::DisableButtons(bool on) {
  if (button) button->SetDisabled(on);
  if (backButton) backButton->SetDisabled(on);
  if (cardButton) cardButton->SetDisabled(on || locked);
  if (toggle) toggle->SetDisabled(on);
}

void CCardUpgrades::MoveIcon(Vec2 at) {
  if (icon) icon->MoveTo(at);
}

void CCardUpgrades::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button && event.type == SButtonEvent::PRESSED) scroller->SetCanScroll(false);
}
