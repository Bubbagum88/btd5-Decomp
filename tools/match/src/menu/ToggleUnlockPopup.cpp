// CToggleUnlockPopup: a pop-up with one on/off button, and a price when the thing is still locked. The class name is in
// the binary; the name of its data and of the members are ours.
// MATCH 0x6d2820 _GLOBAL__sub_I_ToggleUnlockPopup.cpp
// MATCH 0x6d2d6c _ZN18CToggleUnlockPopupC2EP19CGameSystemPointers
// MATCH 0x6d2e08 _ZN18CToggleUnlockPopupD2Ev
// MATCH 0x6d2e0c _ZThn392_N18CToggleUnlockPopupD1Ev
// MATCH 0x6d2e14 _ZN18CToggleUnlockPopupD0Ev
// MATCH 0x6d2e2c _ZThn392_N18CToggleUnlockPopupD0Ev
// MATCH 0x6d2e48 _ZN18CToggleUnlockPopup10LoadAssetsEv
// MATCH 0x6d2f8c _ZN18CToggleUnlockPopup4InitEP11IScreenData
// MATCH 0x6d39c0 _ZN18CToggleUnlockPopup5SetOnEb
// MATCH 0x6d3c00 _ZN18CToggleUnlockPopup6UninitEv
// MATCH 0x6d3c04 _ZN18CToggleUnlockPopup11UpdateInputERKf
// MATCH 0x6d3c08 _ZN18CToggleUnlockPopup6UpdateERKf
// MATCH 0x6d3c0c _ZN18CToggleUnlockPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6d3cc0 _ZThn392_N18CToggleUnlockPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../coop/popup.h"
#include "../hud/button.h"
#include "../hud/font.h"
#include "../hud/text_object.h"
#include "menu_systems.h"

extern const CColour kColourCode;                  // 0xb85218
extern const CColour kColourTokens;                // 0xb851ec

struct SToggleUnlockPopupData : public IScreenData {
  IButtonDelegate *delegate;                       // +0x8
  std::string title;                               // +0x10
  std::string unknown28;
  bool on;                                         // +0x40
  bool disabled;                                   // +0x41, the button can't be pressed
  std::string text;                                // +0x48, shown when there is no icon
  SSpriteInfo *icon;                               // +0x60
  std::string amount;                              // +0x68, right of the icon
  CColour amountColour;                            // +0x80
  std::string label;                               // +0x88, left of the icon
};

class CToggleUnlockPopup : public CPopupScreenBase {
public:
  CToggleUnlockPopup(CGameSystemPointers *systems);  // 0x6d2d6c
  virtual ~CToggleUnlockPopup();                   // 0x6d2e08
  virtual void LoadAssets();                       // 0x6d2e48
  virtual void Init(IScreenData *data);            // 0x6d2f8c
  virtual void Uninit();                           // 0x6d3c00
  virtual void Update(const float &dt);            // 0x6d3c08
  virtual void UpdateInput(const float &dt);       // 0x6d3c04
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6d3c0c
  void SetOn(bool on);                             // 0x6d39c0

private:
  CSpriteButton *toggle;                           // +0x400
  CSprite *toggleIcon;                             // +0x408
  CTextObject *toggleText;                         // +0x410
  bool isOn;                                       // +0x418
  IButtonDelegate *delegate;                       // +0x420, hears every button
};

CToggleUnlockPopup::CToggleUnlockPopup(CGameSystemPointers *systems)
    : CPopupScreenBase("ToggleUnlockPopup", systems), toggle(0), toggleIcon(0), delegate(0) {
  flags |= STOPS_INPUT;
}

CToggleUnlockPopup::~CToggleUnlockPopup() {}

void CToggleUnlockPopup::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_44");
}

void CToggleUnlockPopup::Init(IScreenData *data) {
  SToggleUnlockPopupData *options = static_cast<SToggleUnlockPopupData *>(data);
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> font30 = fonts->GetFont("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> font20 = fonts->GetFont("oetztype_20_black_stroke");
  boost::shared_ptr<CFont> font44 = fonts->GetFont("oetztype_44");
  unknown1fc = true;
  unknown1fd = true;
  delegate = options->delegate;
  isOn = options->on;
  titleColour = kColourCode;
  layout.at = Vec2(0, CScreen::Instance()->height * 0.3);
  layout.cell = Vec2(0, 70);
  SetTitle(options->title.c_str());
  AddCloseButton(0, "");
  if (options->icon) {
    CSprite *icon = new CSprite(-50, -4, options->icon, false);
    icon->SetParent(unknown228);
    CTextObject *label = new CTextObject(Vec2(0, 0), font20, options->label);
    label->SetAnchors(0, 3);
    label->SetWrapWidth(80, true);
    label->SetColour(kColourTokens, 0);
    label->MoveTo(RoundToInteger(Vec2(-20 - icon->halfSize.x, -icon->halfSize.y)));
    label->SetParent(icon);
    CTextObject *amount = new CTextObject(Vec2(0, 0), font44, options->amount);
    amount->SetAnchors(1, 0);
    amount->SetColour(options->amountColour, 0);
    amount->MoveTo(RoundToInteger(Vec2(icon->halfSize.x + 3, 0)));
    amount->SetParent(icon);
  } else {
    AddText(options->text.c_str(), kColourButton);
  }
  toggle = new CSpriteButton(input, "Toggle", Vec2(0, 0), textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
  toggle->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  toggleIcon = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "off_icon_shared"), false);
  toggleIcon->SetAnchors(2, 0);
  toggleIcon->SetParent(toggle);
  toggleText = new CTextObject(Vec2(0, 0), font30, "");
  toggleText->SetAnchors(1, 0);
  toggleText->SetX(5);
  toggleText->SetParent(toggleIcon);
  SetOn(isOn);
  toggleIcon->SetX((toggleText->GetScaledWidth() + 5 + toggleIcon->GetScaledWidth()) / -2 + toggleIcon->GetScaledWidth());
  if (options->disabled) {
    toggle->visible = false;
    toggle->SetDisabled(true);
  }
  AddRow(toggle, unknown228);
  Layout();
}

void CToggleUnlockPopup::SetOn(bool on) {
  isOn = on;
  if (on) {
    toggleIcon->SetSprite(textures->GetSpriteInfoPtr("shared_sheet", "on_icon_shared"), true);
    toggleText->SetText(loc->GetText(0xa2, 0));
  } else {
    toggleIcon->SetSprite(textures->GetSpriteInfoPtr("shared_sheet", "off_icon_shared"), true);
    toggleText->SetText(loc->GetText(0xa3, 0));
  }
  toggleIcon->SetX((toggleText->GetScaledWidth() + 5 + toggleIcon->GetScaledWidth()) / -2 + toggleIcon->GetScaledWidth());
}

void CToggleUnlockPopup::Uninit() { CPopupScreenBase::Uninit(); }

void CToggleUnlockPopup::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CToggleUnlockPopup::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CToggleUnlockPopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) {
    ClosePopup();
  } else if (button->name == "Toggle") {
    SetOn(!isOn);
  }
  if (delegate) delegate->OnButton(button, event);
}
