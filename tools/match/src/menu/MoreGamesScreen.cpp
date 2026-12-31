// CMoreGamesScreen: the pop-up that shows another of the company's games or asks for an update. CMoreGamesScreen and
// CMoreGamesData are in the binary, member names are ours. Init (0x6971e8) isn't written yet.
// MATCH 0x696fe4 _ZN16CMoreGamesScreenC2EP19CGameSystemPointers
// MATCH 0x6970c0 _ZN16CMoreGamesScreenD2Ev
// MATCH 0x697100 _ZThn392_N16CMoreGamesScreenD1Ev
// MATCH 0x69714c _ZN16CMoreGamesScreenD0Ev
// MATCH 0x697194 _ZThn392_N16CMoreGamesScreenD0Ev
// MATCH 0x698284 _ZN16CMoreGamesScreen4vf18ERK9STimeStep
// MATCH 0x6982e8 _ZN16CMoreGamesScreen15UpdateFixedStepERKf
// MATCH 0x69832c _ZN16CMoreGamesScreen3vf5Ev
// MATCH 0x6983b0 _ZN16CMoreGamesScreen3vf6Ev
// MATCH 0x698438 _ZN16CMoreGamesScreen4vf10Ev
// MATCH 0x698490 _ZN16CMoreGamesScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x698638 _ZThn392_N16CMoreGamesScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "../screen/main_menu.h"

// online/nk_manager.h and online/attribution.h as far as used; their headers can't be mixed with the screens'.
class NKManager {
public:
  NKManager();                                     // 0x7f6700
  static NKManager *Get() {
    if (instance == NULL) instance = new NKManager();
    return instance;
  }
  int GetAppID();                                  // 0x7f6a28
  int GetSkuID();                                  // 0x7f6a30
  const std::string &GetDeviceId() { return deviceId; }  // name is a guess
  static NKManager *instance;                      // 0xbf9e20
private:
  char pad0[0x78];
  std::string deviceId;                            // +0x78, name is a guess
};
namespace NKAttribution {
enum CrossPromoAction { kViewed, kClicked };
void send_cross_promo_link_attribution_event(const std::string deviceId, const CrossPromoAction action, const std::string &type,
                                             const int32_t sourceApp, const int32_t sourceSku, const int32_t targetApp);  // 0x8a1788
}

// The main menu's two virtuals that this calls. What they are in it isn't traced.
struct IMainMenuPause {
  virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();  virtual void slot4();
  virtual void slot5();  virtual void slot6();  virtual void slot7();  virtual void slot8();  virtual void slot9();
  virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
  virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
  virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24();
  virtual void slot25();
  virtual void Pause();                            // slot 26, name is a guess
  virtual void Resume();                           // slot 27, name is a guess
};

class CMoreGamesScreen : public CPopupScreenBase {
public:
  CMoreGamesScreen(CGameSystemPointers *systems);  // 0x696fe4
  virtual ~CMoreGamesScreen();                     // 0x6970c0
  virtual void Init(IScreenData *data);            // 0x6971e8
  virtual void vf5();                              // 0x69832c
  virtual void vf6();                              // 0x6983b0
  virtual void vf10();                             // 0x698438, the back button
  virtual void UpdateFixedStep(const float &dt);   // 0x6982e8
  virtual void vf18(const STimeStep &step);        // 0x698284, the touches
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x698490

private:
  CSpriteButton *picture;                          // +0x400, the advertised game's
  std::string url;                                 // +0x408
  int attribution;                                 // +0x420, -1: none
  CMoreGamesData data;                             // +0x428
};

CMoreGamesScreen::CMoreGamesScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("MoreGames", systems), picture(0), attribution(-1) {
  flags |= 8;                                      // stops the input of what is below
}

CMoreGamesScreen::~CMoreGamesScreen() {}

void CMoreGamesScreen::vf18(const STimeStep &step) {
  CPopupScreenBase::vf18(step);
  if (popupState == 2) {
    if (closeButton) closeButton->UpdateTouches(reinterpret_cast<const float &>(step));
    if (picture) picture->UpdateTouches(reinterpret_cast<const float &>(step));
  }
}

void CMoreGamesScreen::UpdateFixedStep(const float &dt) {
  CPopupScreenBase::UpdateFixedStep(dt);
  if (picture) picture->Update(dt);
}

void CMoreGamesScreen::vf5() {
  CPopupScreenBase::vf5();
  reinterpret_cast<IMainMenuPause *>(screens->FindWithSelf("MainMenuScreen"))->Pause();
}

void CMoreGamesScreen::vf6() {
  CPopupScreenBase::vf6();
  reinterpret_cast<IMainMenuPause *>(screens->FindWithSelf("MainMenuScreen"))->Resume();
}

void CMoreGamesScreen::vf10() {
  CPopupScreenBase::vf10();
  if (!screenCount && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CMoreGamesScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == picture) {
    OpenUrl(url);
    if (attribution != -1) {
      NKManager *manager = NKManager::Get();
      NKAttribution::send_cross_promo_link_attribution_event(manager->GetDeviceId(), NKAttribution::kClicked,
                                                             "more_games_screen", manager->GetAppID(),
                                                             manager->GetSkuID(), attribution);
    }
    if (data.unknown9c && data.unknown9d) ClosePopup();
    touch->Reset();
  } else if (button == closeButton) {
    if (data.unknown9c) ClosePopup();
    touch->Reset();
  }
}
