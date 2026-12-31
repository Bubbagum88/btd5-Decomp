// CConfirmationScreen: a pop-up that asks yes or no, or shows OK only. The class name is in the binary.
// MATCH 0x61af34 _GLOBAL__sub_I_ConfirmationScreen.cpp
// MATCH 0x61b480 _ZN19CConfirmationScreenC2EP19CGameSystemPointers
// MATCH 0x61b520 _ZN19CConfirmationScreenD2Ev
// MATCH 0x61b524 _ZThn392_N19CConfirmationScreenD1Ev
// MATCH 0x61b52c _ZN19CConfirmationScreenD0Ev
// MATCH 0x61b544 _ZThn392_N19CConfirmationScreenD0Ev
// MATCH 0x61b560 _ZN19CConfirmationScreen4InitEP11IScreenData
// MATCH 0x61bbe8 _ZN19CConfirmationScreen11UpdateInputERKf
// MATCH 0x61bbec _ZN19CConfirmationScreen6UpdateERKf
// MATCH 0x61bbf0 _ZN19CConfirmationScreen6OnBackEv
// MATCH 0x61bc44 _ZN19CConfirmationScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x61bc8c _ZThn392_N19CConfirmationScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../coop/popup.h"
#include "../hud/button.h"
#include "../hud/menu_data.h"
#include "../hud/systems.h"
#include "menu_systems.h"

class CConfirmationScreen : public CPopupScreenBase {
public:
  CConfirmationScreen(CGameSystemPointers *systems);  // 0x61b480
  virtual ~CConfirmationScreen();                  // 0x61b520
  virtual void Init(IScreenData *data);            // 0x61b560
  virtual void OnBack();                           // 0x61bbf0, the same as OK, or as no
  virtual void Update(const float &dt);            // 0x61bbec
  virtual void UpdateInput(const float &dt);       // 0x61bbe8
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x61bc44

private:
  CMainButton *yes, *no, *ok;                      // +0x400
  IButtonDelegate *delegate;                       // +0x418, hears which button it was
};

CConfirmationScreen::CConfirmationScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("ConfirmationScreen", systems), yes(0), no(0), ok(0), delegate(0) {
  flags |= STOPS_INPUT;
}

CConfirmationScreen::~CConfirmationScreen() {}

void CConfirmationScreen::Init(IScreenData *data) {
  SConfirmationScreenData *options = static_cast<SConfirmationScreenData *>(data);
  CPopupScreenBase::Init(data);
  delegate = options->delegate;
  unknown1fc = true;
  unknown1fd = true;
  unknown34c.x += options->unknown4c.x;
  unknown34c.y += options->unknown4c.y;
  layout.at = options->offset + Vec2(0, 40);
  layout.cell = Vec2(150, 70);
  style.sheet = "newshared";
  style.colour = kColourButton;
  SetRow(1, 0, 0, -1);
  SetTitle(options->text.c_str());
  AddText(options->title.c_str(), kColourButton);
  switch (options->unknown40) {
    case 0:
      no = CreateButton("ConfirmNo", "newshared_button_wide", "", systems->loc->GetText(0x106, 0), Vec2(0, 0));
      yes = CreateButton("ConfirmYes", "newshared_button_wide", "", systems->loc->GetText(0x105, 0), Vec2(0, 0));
      break;
    case 1:
      ok = CreateButton("ConfirmOk", "newshared_button_wide", "", systems->loc->GetText(0x107, 0), Vec2(0, 0));
      break;
  }
  Layout();
}

void CConfirmationScreen::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CConfirmationScreen::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CConfirmationScreen::OnBack() {
  if (popupState == 2) {
    SButtonEvent event;
    if (ok) OnButton(ok, event);
    else OnButton(no, event);
  }
}

void CConfirmationScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  ClosePopup();
  if (delegate) delegate->OnButton(button, event);
}
