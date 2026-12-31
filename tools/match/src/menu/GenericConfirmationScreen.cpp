// CGenericConfirmationScreen: a pop-up with two buttons whose texts and names the caller gives. The class name is in the binary.
// MATCH 0x665724 _GLOBAL__sub_I_GenericConfirmationScreen.cpp
// MATCH 0x665c70 _ZN26CGenericConfirmationScreenC2EP19CGameSystemPointers
// MATCH 0x665d30 _ZN26CGenericConfirmationScreenD2Ev
// MATCH 0x665d34 _ZThn392_N26CGenericConfirmationScreenD1Ev
// MATCH 0x665d3c _ZN26CGenericConfirmationScreenD0Ev
// MATCH 0x665d54 _ZThn392_N26CGenericConfirmationScreenD0Ev
// MATCH 0x665d70 _ZN26CGenericConfirmationScreen6OnBackEv
// MATCH 0x665dbc _ZN26CGenericConfirmationScreen4InitEP11IScreenData
// MATCH 0x6662e8 _ZN26CGenericConfirmationScreen11UpdateInputERKf
// MATCH 0x6662ec _ZN26CGenericConfirmationScreen6UpdateERKf
// MATCH 0x6662f0 _ZN26CGenericConfirmationScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x666338 _ZThn392_N26CGenericConfirmationScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../coop/popup.h"
#include "../hud/button.h"
#include "../hud/text_object.h"
#include "generic_confirmation.h"
#include "menu_systems.h"

class CGenericConfirmationScreen : public CPopupScreenBase {
public:
  CGenericConfirmationScreen(CGameSystemPointers *systems);  // 0x665c70
  virtual ~CGenericConfirmationScreen();           // 0x665d30
  virtual void Init(IScreenData *data);            // 0x665dbc
  virtual void OnBack();                           // 0x665d70, the same as the "no" button
  virtual void Update(const float &dt);            // 0x6662ec
  virtual void UpdateInput(const float &dt);       // 0x6662e8
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6662f0

private:
  CMainButton *yes, *no;                           // +0x400
  IButtonDelegate *delegate;                       // +0x410
};

CGenericConfirmationScreen::CGenericConfirmationScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("GenericConfirmationScreen", systems), yes(0), no(0), delegate(0) {
  flags |= STOPS_INPUT;
}

CGenericConfirmationScreen::~CGenericConfirmationScreen() {}

void CGenericConfirmationScreen::OnBack() {
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(no, event);
  }
}

void CGenericConfirmationScreen::Init(IScreenData *data) {
  SGenericConfirmationScreenData *options = static_cast<SGenericConfirmationScreenData *>(data);
  CPopupScreenBase::Init(data);
  unknown1fc = true;
  unknown1fd = true;
  layout.at = Vec2(0, 60);
  layout.cell = Vec2(150, 70);
  style.sheet = "newshared";
  style.colour = kColourButton;
  SetRow(1, 0, 0, -1);
  delegate = options->delegate;
  SetTitle(options->title.c_str());
  CTextObject *message = AddText(options->text, kColourButton);
  message->SetScale(Vec2(0.85f, 0.85f));
  no = CreateButton(options->noButton, "newshared_button_wide", "", options->no, Vec2(0, 0));
  yes = CreateButton(options->yesButton, "newshared_button_wide", "", options->yes, Vec2(0, 0));
  if (options->subtitle != "") {
    CTextObject *text = new CTextObject(Vec2(0, 0), bigFont, options->subtitle);
    text->MoveTo(RoundToInteger(Vec2(0, 10)));
    AddOnTop(text, 0, true, true);
  }
  Layout();
}

void CGenericConfirmationScreen::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CGenericConfirmationScreen::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CGenericConfirmationScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  ClosePopup();
  if (delegate) delegate->OnButton(button, event);
}
