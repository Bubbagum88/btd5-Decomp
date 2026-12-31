// CAlertScreen: a pop-up with a text, a close button and nothing else. The class name is in the binary.
// MATCH 0x600bc0 _GLOBAL__sub_I_AlertScreen.cpp
// MATCH 0x60110c _ZN12CAlertScreenC2EP19CGameSystemPointers
// MATCH 0x6011a8 _ZN12CAlertScreenD2Ev
// MATCH 0x6011ac _ZThn392_N12CAlertScreenD1Ev
// MATCH 0x6011b4 _ZN12CAlertScreenD0Ev
// MATCH 0x6011cc _ZThn392_N12CAlertScreenD0Ev
// MATCH 0x6011e8 _ZN12CAlertScreen4InitEP11IScreenData
// MATCH 0x601388 _ZN12CAlertScreen11UpdateInputERKf
// MATCH 0x60138c _ZN12CAlertScreen6UpdateERKf
// MATCH 0x601390 _ZN12CAlertScreen6OnBackEv
// MATCH 0x6013dc _ZN12CAlertScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x601424 _ZThn392_N12CAlertScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../coop/alert_screen.h"
#include "../coop/popup.h"
#include "../hud/button.h"
#include "menu_systems.h"

class CAlertScreen : public CPopupScreenBase {
public:
  CAlertScreen(CGameSystemPointers *systems);      // 0x60110c
  virtual ~CAlertScreen();                         // 0x6011a8
  virtual void Init(IScreenData *data);            // 0x6011e8
  virtual void OnBack();                           // 0x601390
  virtual void Update(const float &dt);            // 0x60138c
  virtual void UpdateInput(const float &dt);       // 0x601388
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6013dc

private:
  IButtonDelegate *delegate;                       // +0x400, hears the close button too
};

CAlertScreen::CAlertScreen(CGameSystemPointers *systems) : CPopupScreenBase("AlertScreen", systems), delegate(0) {
  flags |= STOPS_INPUT;
}

CAlertScreen::~CAlertScreen() {}

void CAlertScreen::Init(IScreenData *data) {
  SAlertScreenData *alert = static_cast<SAlertScreenData *>(data);
  CPopupScreenBase::Init(data);
  delegate = alert->delegate;
  if (!alert->unknown50.empty()) StartUsingAsset(CAssetBag::eAssetType(0), alert->unknown50);
  AddCloseButton(0, "");
  if (alert->title != "") SetTitle(alert->title);
  if (alert->unknown48) AddOnTop(static_cast<CBasePositionableObject *>(alert->unknown48), 0, true, true);
  AddText(alert->text, kColourButton);
}

void CAlertScreen::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CAlertScreen::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CAlertScreen::OnBack() {
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CAlertScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  ClosePopup();
  if (delegate) delegate->OnButton(button, event);
}
