// The pop-up with a title, a text, icons and a button. The names of the class, the file and Init are in the binary.
// MATCH 0x67423c _GLOBAL__sub_I_InfoBoxPopUp.cpp
// MATCH 0x674788 _ZN17SInfoBoxPopUpDataC2Ev
// MATCH 0x6748ac _ZN13CInfoBoxPopUpC2EP19CGameSystemPointers
// MATCH 0x674950 _ZThn392_N13CInfoBoxPopUpD1Ev
// MATCH 0x674958 _ZN13CInfoBoxPopUpD0Ev
// MATCH 0x674970 _ZThn392_N13CInfoBoxPopUpD0Ev
// MATCH 0x67498c _ZN13CInfoBoxPopUp13CloseAndResetEv
// MATCH 0x6749a4 _ZN13CInfoBoxPopUp4DrawEv
// MATCH 0x6749a8 _ZN13CInfoBoxPopUp10LoadAssetsEv
// MATCH 0x6749ac _ZN13CInfoBoxPopUp4InitEP11IScreenData
// MATCH 0x674fd8 _ZN13CInfoBoxPopUp11UpdateInputERKf
// MATCH 0x675018 _ZN13CInfoBoxPopUp6UpdateERKf
// MATCH 0x67501c _ZN13CInfoBoxPopUp4ShowEv
// MATCH 0x675020 _ZN13CInfoBoxPopUp6UninitEv
// MATCH 0x67503c _ZN13CInfoBoxPopUp6OnBackEv
// MATCH 0x675094 _ZN13CInfoBoxPopUp8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6750f8 _ZThn392_N13CInfoBoxPopUp8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x675160 _ZN13CInfoBoxPopUp13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../coop/popup.h"
#include "../hud/events.h"
#include "../hud/info_box_pop_up.h"

extern const CColour kColourTitle;                 // 0xb851f8, name is a guess

class CInfoBoxPopUp : public CPopupScreenBase {
public:
  CInfoBoxPopUp(CGameSystemPointers *systems);
  virtual ~CInfoBoxPopUp() {}
  void CloseAndReset();                            // name is a guess
  virtual void Draw();
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void UpdateInput(const float &dt);
  virtual void Update(const float &dt);
  virtual void Show();
  virtual void Uninit();
  virtual void OnBack();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void OnChildScreen(const std::string &name, bool opens);

private:
  CSpriteButton *button;                           // +0x400
  void *unknown408;
};

SInfoBoxPopUpData::SInfoBoxPopUpData()
    : title(0), colour(kColourTitle), unknown10("oetztype_44"), closeButton("Close"), text(0), textColour(255, 255, 255, 255),
      hasButton(false), delegate(0), icon(0), textWidth(0), textScale(0), textAlign(0), titleText(""), bodyText("") {}

CInfoBoxPopUp::CInfoBoxPopUp(CGameSystemPointers *systems)
    : CPopupScreenBase("InfoBoxPopUp", systems), button(0), unknown408(0) {
  flags |= STOPS_INPUT;
}

void CInfoBoxPopUp::CloseAndReset() {
  ClosePopup();
  input->Reset();
}

void CInfoBoxPopUp::Draw() { CPopupScreenBase::Draw(); }

void CInfoBoxPopUp::LoadAssets() { CPopupScreenBase::LoadAssets(); }

void CInfoBoxPopUp::Init(IScreenData *d) {
  CPopupScreenBase::Init(d);
  SInfoBoxPopUpData *data = static_cast<SInfoBoxPopUpData *>(d);
  for (const std::string &texture : data->textures) {
    StartUsingAsset(CAssetBag::TEXTURE, texture);
  }
  unknown1fc = true;
  unknown1fd = true;
  if (data->hasButton) {
    button = new CSpriteButton(input, data->buttonName, data->buttonAt,
                               textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
    button->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
    if (data->delegate) button->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, data->delegate));
    CTextObject *label = new CTextObject(Vec2(0, 0), boost::shared_ptr<CFont>(font), data->buttonText);
    label->SetParent(button);
    AddRow(button, content);
  }
  if (data->titleText != "") {
    SetTitle(data->titleText);
  } else {
    SetTitle(data->title);
  }
  AddCloseButton(0, data->closeButton);
  SetRow(1, 0, 0, -1);
  std::string text = "";
  if (data->bodyText != "") {
    text = data->bodyText;
  } else {
    text = systems->loc->GetText(data->text, 0);
  }
  if (data->textWidth != 0) textWidth = data->textWidth;
  textScale = data->textScale;
  textAlign = data->textAlign;
  CTextObject *body = AddText(text.c_str(), data->textColour);
  body->SetX(body->GetX() + data->textOffset.x);
  body->SetY(body->GetY() + data->textOffset.y);
  if (data->icons.size() > 0) {
    if (data->icon) {
      LogProblem(0, "Setting values in 'vectorExtraIcons' and also setting single value in 'ExtraIcon', choose one or the other!",
                 "Game/Screens/Generic/Menu/InfoBoxPopUp.cpp", "virtual void CInfoBoxPopUp::Init(IScreenData *)", 143);
    }
    for (CBasePositionableObject *icon : data->icons) {
      icon->SetParent(content);
      AddOnTop(icon, 0, true, true);
    }
  } else if (data->icon) {
    data->icon->SetParent(content);
    AddOnTop(data->icon, 0, true, true);
  }
}

void CInfoBoxPopUp::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (button) button->UpdateTouches(dt);
}

void CInfoBoxPopUp::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CInfoBoxPopUp::Show() { CPopupScreenBase::Show(); }

void CInfoBoxPopUp::Uninit() {
  CPopupScreenBase::Uninit();
  button = 0;
  unknown408 = 0;
}

void CInfoBoxPopUp::OnBack() {
  CPopupScreenBase::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CInfoBoxPopUp::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "Close") CloseAndReset();
}

void CInfoBoxPopUp::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}
