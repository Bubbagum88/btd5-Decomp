// CBuyPopup: asks before something is bought. The names of the class, the file and Init are in the binary.
// MATCH 0x60f80c _GLOBAL__sub_I_BuyPopup.cpp
// MATCH 0x60fdf4 _ZN9CBuyPopupC2EP19CGameSystemPointers
// MATCH 0x60fe8c _ZN9CBuyPopupD2Ev
// MATCH 0x60fe90 _ZThn392_N9CBuyPopupD1Ev
// MATCH 0x60fe98 _ZN9CBuyPopupD0Ev
// MATCH 0x60feb0 _ZThn392_N9CBuyPopupD0Ev
// MATCH 0x60fecc _ZN9CBuyPopup10LoadAssetsEv
// MATCH 0x610010 _ZN9CBuyPopup4InitEP11IScreenData
// MATCH 0x611830 _ZN9CBuyPopup11UpdateInputERKf
// MATCH 0x611834 _ZN9CBuyPopup6UpdateERKf
// MATCH 0x611838 _ZN9CBuyPopup6OnBackEv
// MATCH 0x6118a0 _ZN9CBuyPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x61193c _ZThn392_N9CBuyPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6119d8 _ZN9CBuyPopup13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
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
extern const CColour kColourButton;                // 0xb8521c

// The binary multiplies all four parts. An operator of CColour would explain it; that isn't verified.
static inline CColour Scale(const CColour &c, float by) {
  return CColour(c.colour.r * by, c.colour.g * by, c.colour.b * by, c.colour.a * by);
}

class CBuyPopup : public CPopupScreenBase {
public:
  CBuyPopup(CGameSystemPointers *systems);
  virtual ~CBuyPopup();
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
};

CBuyPopup::CBuyPopup(CGameSystemPointers *systems) : CPopupScreenBase("BuyPopup", systems), buyButton(0), delegate(0) {
  flags |= STOPS_INPUT;
}

CBuyPopup::~CBuyPopup() {}

void CBuyPopup::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::FONT, "oetztype_44");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
}

void CBuyPopup::Init(IScreenData *d) {
  CPopupScreenBase::Init(d);
  boost::shared_ptr<CFont> small = fonts->GetFont("oetztype_20_black_stroke");
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> big = fonts->GetFont("oetztype_44");
  unknown1fc = true;
  unknown1fd = true;
  style.font = font;
  style.sheet = "newshared";
  SBuyPopupData *data = static_cast<SBuyPopupData *>(d);
  delegate = data->delegate;
  closes = data->unknown10;
  SetTitle(loc->GetText(data->unknown14, 0));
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
    CTextObject *text = AddText(data->text.c_str(), kColourButton);
    text->SetAnchors(0, 3);
    text->SetWrapWidth(300, true);
  }
  buyButton = CreateButton("BuyYes", "newshared_button_wide", "", "", Vec2(0, 100));
  std::string price = data->price.c_str();
  if (data->unknown40) price = "";
  CTextObject *priceText = buyButton->AddText(font, price, Vec2(0, 0), kColourButton);
  priceText->SetAnchors(1, 0);
  priceText->RefreshVertices();
  CTextObject *label;
  bool canRefuse;
  if (!data->unknown40) {
    if (data->unknown30 != 4) {
      unsigned text = data->unknown30 == 3 ? 214 : 213;
      label = new CTextObject(Vec2(0, 0), font, loc->GetText(text, 0));
      canRefuse = true;
    } else {
      label = new CTextObject(Vec2(0, 0), font, "MM");
      buyButton->SetName("AcceptGift");
      canRefuse = false;
    }
  } else {
    label = new CTextObject(Vec2(0, 0), font, loc->GetText(215, 0));
    buyButton->SetName("BuyPopUpOk");
    canRefuse = true;
  }
  label->SetAnchors(1, 0);
  label->MoveTo(RoundToInteger(Vec2(priceText->GetScaledWidth() + 5, 0)));
  label->SetParent(priceText);
  label->RefreshVertices();
  if (canRefuse) AddCloseButton(0, "BuyNo");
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
    NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/BuyPopup.cpp", "virtual void CBuyPopup::Init(IScreenData *)", 228,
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

void CBuyPopup::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CBuyPopup::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CBuyPopup::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    if (closeButton)
      OnButton(closeButton, event);
    else
      OnButton(buyButton, event);
  }
}

void CBuyPopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "BuyNo") ClosePopup();
  if (closes) ClosePopup();
  if (delegate) delegate->OnButton(button, event);
}

void CBuyPopup::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}
