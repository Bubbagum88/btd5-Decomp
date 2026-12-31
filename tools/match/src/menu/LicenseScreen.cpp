// CLicenseScreen: stays open until the licence check says the game was bought. The class name is in the binary; the
// names of the checker and of its functions are ours.
// MATCH 0x677fd0 _GLOBAL__sub_I_LicenseScreen.cpp
// MATCH 0x67851c _ZN14CLicenseScreenC2EP19CGameSystemPointers
// MATCH 0x6785d0 _ZN14CLicenseScreen4InitEP11IScreenData
// MATCH 0x678b0c _ZN14CLicenseScreen6UninitEv
// MATCH 0x678b10 _ZN14CLicenseScreen6UpdateERKf
// MATCH 0x678de4 _ZN14CLicenseScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x678de8 _ZThn392_N14CLicenseScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x678dec _ZN14CLicenseScreenD2Ev
// MATCH 0x678e60 _ZN14CLicenseScreenD0Ev
// MATCH 0x678ee4 _ZThn392_N14CLicenseScreenD1Ev
// MATCH 0x678f58 _ZThn392_N14CLicenseScreenD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../bloon/string_helper.h"
#include "../coop/popup.h"
#include "../hud/button.h"
#include "../hud/font.h"
#include "../hud/text_object.h"
#include "menu_systems.h"

const char *GetLicenseKey();                       // 0x39daa8, the public key of the store's licence check

// What a screen has at +0x70. Only the order of the functions is known.
class ILicenseChecker {
public:
  virtual ~ILicenseChecker();
  virtual int GetChecksDone();                     // shown in the corner
  virtual bool HasAnswer();                        // false while a check runs
  virtual bool IsLicensed();
  virtual void Check(const std::string &key);
};

class CLicenseScreen : public CPopupScreenBase {
public:
  CLicenseScreen(CGameSystemPointers *systems);    // 0x67851c
  virtual void Init(IScreenData *data);            // 0x6785d0
  virtual void Uninit();                           // 0x678b0c
  virtual void Update(const float &dt);            // 0x678b10
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x678de4

private:
  ILicenseChecker *checker() { return static_cast<ILicenseChecker *>(unknown70); }
  float retryIn;                                   // +0x400, seconds until the next check
  CTextObject *retryText;                          // +0x408
  CTextObject *checksText;                         // +0x410
  std::string retryFormat;                         // +0x418, text 0x92
  std::string checking;                            // +0x430, text 0x93
  std::string checksFormat;                        // +0x448, text 0x91
};

CLicenseScreen::CLicenseScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("LicenseScreen", systems), retryIn(0), retryText(0), checksText(0) {
  flags |= STOPS_UPDATE | STOPS_INPUT;
}

void CLicenseScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_36");
  retryFormat = systems->loc->GetText(0x92, 0);
  checking = systems->loc->GetText(0x93, 0);
  checksFormat = systems->loc->GetText(0x91, 0);
  SetTitle(systems->loc->GetText(0x8e, 0));
  AddText(systems->loc->GetText(0x8f, 0), kColourButton);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_36");
  checksText = new CTextObject(Vec2(0, 0), font, StringHelper::Format(checksFormat, checker()->GetChecksDone()));
  checksText->SetAnchors(2, 4);
  checksText->SetScale(Vec2(0.75f, 0.75f));
  checksText->MoveTo(RoundToInteger(Vec2(CScreen::Instance()->width, CScreen::Instance()->height - 5)) - content->GetPosition());
  AddOnTop(checksText, content, true, true);
  retryIn = 30;
  retryText = new CTextObject(Vec2(0, 0), font, StringHelper::Format(retryFormat, (int)retryIn));
  retryText->SetScale(Vec2(0.75f, 0.75f));
  AddRow(retryText, unknown228);
  layout.columns = 1;
  layout.at = Vec2(0, 50);
  Layout();
}

void CLicenseScreen::Uninit() { CPopupScreenBase::Uninit(); }

void CLicenseScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState != 2) return;
  if (checker() && checker()->HasAnswer()) {
    if (checker()->IsLicensed()) {
      ClosePopup();
    } else {
      retryIn -= dt;
      if (retryIn <= 0) {
        checker()->Check(GetLicenseKey());
        retryIn = 30;
      }
    }
  }
  if (retryText) {
    if (checker()->HasAnswer()) retryText->SetText(StringHelper::Format(retryFormat, (int)retryIn));
    else retryText->SetText(checking);
  }
  if (retryText) checksText->SetText(StringHelper::Format(checksFormat, checker()->GetChecksDone()));
}

void CLicenseScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {}
