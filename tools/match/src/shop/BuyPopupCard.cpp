// CBuyPopupCardCard: CBuyPopupCard on a wooden card. The names of the class, the file and Init are in the binary.
// MATCH 0x611f70 _GLOBAL__sub_I_BuyPopupCard.cpp
// MATCH 0x612558 _ZN13CBuyPopupCardC2EP19CGameSystemPointers
// MATCH 0x6125f0 _ZN13CBuyPopupCardD2Ev
// MATCH 0x6125f4 _ZThn392_N13CBuyPopupCardD1Ev
// MATCH 0x6125fc _ZN13CBuyPopupCardD0Ev
// MATCH 0x612614 _ZThn392_N13CBuyPopupCardD0Ev
// MATCH 0x612630 _ZN13CBuyPopupCard10LoadAssetsEv
// MATCH 0x6127c8 _ZN13CBuyPopupCard4InitEP11IScreenData
// MATCH 0x613f74 _ZN13CBuyPopupCard11UpdateInputERKf
// MATCH 0x613f78 _ZN13CBuyPopupCard6UpdateERKf
// MATCH 0x613f7c _ZN13CBuyPopupCard6OnBackEv
// MATCH 0x613fcc _ZN13CBuyPopupCard8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x614068 _ZThn392_N13CBuyPopupCard8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x614104 _ZN13CBuyPopupCard13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../coop/popup.h"
#include "../event/analytics.h"
#include "../hud/assert_reporter.h"
#include "../hud/events.h"
#include "../hud/font.h"
#include "../hud/menu_data.h"
#include "currency_names.h"

extern const CColour kColourTokens;                // 0xb851ec
extern const CColour kColourWhite;                 // 0xb85208, name is a guess
extern const CColour kColourCode;                  // 0xb85218, name from the co-op screens
extern const CColour kColourButton;                // 0xb8521c

// The binary multiplies all four parts. An operator of CColour would explain it; that isn't verified.
static inline CColour Scale(const CColour &c, float by) {
  return CColour(c.colour.r * by, c.colour.g * by, c.colour.b * by, c.colour.a * by);
}

class CBuyPopupCard : public CPopupScreenBase {
public:
  CBuyPopupCard(CGameSystemPointers *systems);
  virtual ~CBuyPopupCard();
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void UpdateInput(const float &dt);
  virtual void Update(const float &dt);
  virtual void OnBack();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void OnChildScreen(const std::string &name, bool opens);

private:
  CMainButton *buyButton;                          // +0x400
  IButtonDelegate *delegate;                       // +0x408
  bool closes;                                     // +0x410, on any button
  CCompoundSprite *card;                           // +0x418
};

CBuyPopupCard::CBuyPopupCard(CGameSystemPointers *systems) : CPopupScreenBase("BuyPopup", systems), buyButton(0), delegate(0) {
  flags |= STOPS_INPUT;
}

CBuyPopupCard::~CBuyPopupCard() {}

void CBuyPopupCard::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::FONT, "oetztype_44");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
}

void CBuyPopupCard::Init(IScreenData *d) {
  CPopupScreenBase::Init(d);
  boost::shared_ptr<CFont> big = fonts->GetFont("oetztype_44");
  boost::shared_ptr<CFont> small = fonts->GetFont("oetztype_20_black_stroke");
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30_black_stroke");
  unknown1fc = true;
  unknown1fd = true;
  titleColour = kColourCode;
  style.font = font;
  style.sheet = "newshared";
  SBuyPopupData *data = static_cast<SBuyPopupData *>(d);
  delegate = data->delegate;
  closes = data->unknown10;
  SetTitle(loc->GetText(data->unknown14, 0));
  card = new CCompoundSprite(Vec2(0, 10), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card.json", true), 0);
  AddOnTop(card, 0, true, 1);
  if (data->unknown60) {
    CBasePositionableObject *group = new CBasePositionableObject();
    CSprite *icon = new CSprite(0, -4, (SSpriteInfo *)data->unknown60, false);
    icon->SetParent(group);
    CTextObject *label = new CTextObject(Vec2(0, 0), small, data->unknown88);
    label->SetAnchors(0, 3);
    label->SetWrapWidth(80, true);
    label->SetColour(kColourTokens, 0);
    label->MoveTo(RoundToInteger(Vec2(-20 - icon->halfSize.x, -icon->halfSize.y)));
    label->SetParent(group);
    CTextObject *count = new CTextObject(Vec2(0, 0), big, data->unknown68);
    count->SetAnchors(1, 0);
    count->SetColour(data->colour, 0);
    count->MoveTo(RoundToInteger(Vec2(icon->halfSize.x + 3, 0)));
    count->SetParent(group);
    group->MoveTo(-50, 0);
    AddOnTop(group, 0, true, 1);
  } else {
    CTextObject *text = new CTextObject(Vec2(0, -40), bigFont, data->text);
    text->SetAnchors(0, 3);
    text->SetWrapWidth(100, true);
    AddOnTop(text, 0, true, 1);
  }
  AddCloseButton(0, "BuyNo");
  buyButton = CreateButtonIn(content, "BuyYes", "newshared_button_wide", "", "", Vec2(0, 100));
  std::string price = data->price.c_str();
  if (data->unknown40) price = "";
  CTextObject *priceText = buyButton->AddText(font, price, Vec2(0, 0), kColourButton);
  priceText->SetAnchors(1, 0);
  CTextObject *label;
  if (!data->unknown40) {
    unsigned text = data->unknown30 == 3 ? 214 : 213;
    label = new CTextObject(Vec2(0, 0), font, loc->GetText(text, 0));
  } else {
    label = new CTextObject(Vec2(0, 0), font, loc->GetText(215, 0));
    buyButton->SetName("BuyPopUpOk");
  }
  label->SetAnchors(1, 0);
  label->MoveTo(RoundToInteger(Vec2(priceText->GetScaledWidth() + 5, 0)));
  label->SetParent(priceText);
  CSprite *icon;
  if (!data->unknown38 || data->unknown40 == true) {
    priceText->SetX((priceText->GetScaledWidth() + 5 + label->GetScaledWidth()) * -0.5f);
    icon = 0;
  } else {
    icon = new CSprite(0, 0, (SSpriteInfo *)data->unknown38, false);
    icon->SetAnchors(1, 0);
    icon->SetParent(buyButton);
    priceText->SetParent(icon);
    priceText->SetX(icon->GetScaledWidth() + 2);
    icon->SetX((icon->GetScaledWidth() + 2 + priceText->GetScaledWidth() + 5 + label->GetScaledWidth()) * -0.5f);
  }
  switch (data->unknown30) {
  case 1:
    priceText->SetColour(Scale(kColourWhite, data->unknown40 ? 0.7f : 1.0f), 0);
    label->SetColour(Scale(kColourWhite, data->unknown40 ? 0.7f : 1.0f), 0);
    if (icon) icon->SetColour(Scale(kColourWhite, data->unknown40 ? 0.7f : 1.0f), 4);
    break;
  case 2:
    priceText->SetColour(Scale(kColourGreen, data->unknown40 ? 0.7f : 1.0f), 0);
    label->SetColour(Scale(kColourGreen, data->unknown40 ? 0.7f : 1.0f), 0);
    if (icon) icon->SetColour(Scale(kColourButton, data->unknown40 ? 0.7f : 1.0f), 4);
    break;
  case 3:
    priceText->SetColour(Scale(kColourTokens, data->unknown40 ? 0.7f : 1.0f), 0);
    label->SetColour(Scale(kColourTokens, data->unknown40 ? 0.7f : 1.0f), 0);
    if (icon) icon->SetColour(Scale(kColourButton, data->unknown40 ? 0.7f : 1.0f), 4);
    break;
  case 4:
    priceText->SetColour(Scale(kColourGreen, data->unknown40 ? 0.7f : 1.0f), 0);
    label->SetColour(Scale(kColourGreen, data->unknown40 ? 0.7f : 1.0f), 0);
    if (icon) icon->SetColour(Scale(kColourButton, data->unknown40 ? 0.7f : 1.0f), 4);
    break;
  default:
    NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/BuyPopupCard.cpp", "virtual void CBuyPopupCard::Init(IScreenData *)", 222,
                                        "Unhandled currency type: %d.", data->unknown30);
    break;
  }
  if (data->unknown40) label->SetColour(kColourWhite, 0);
  CTracking::Get()->Send(CTrackingEvent("BuyPopup")
                             .Add("Currency", kCurrencyNames[(unsigned)data->unknown30])
                             .Add("Cost", data->price)
                             .Add("Description", loc->GetText(data->unknown14, loc->GetLanguage("en", true))),
                         true, 0, 2);
}

void CBuyPopupCard::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CBuyPopupCard::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CBuyPopupCard::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CBuyPopupCard::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "BuyNo") ClosePopup();
  if (closes) ClosePopup();
  if (delegate) delegate->OnButton(button, event);
}

void CBuyPopupCard::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}
