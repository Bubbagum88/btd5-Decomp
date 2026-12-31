// CPromoScreen: the pop-up that offers another of the company's games. CPromoScreen is in the binary, member names are
// ours. The constructor, the destructors, Init (0x6aba6c) and the update (0x6ac9c4) aren't written yet.
// MATCH 0x6ac948 _ZN12CPromoScreen4vf18ERK9STimeStep
// MATCH 0x6acb80 _ZN12CPromoScreen3vf5Ev
// MATCH 0x6acc04 _ZN12CPromoScreen3vf6Ev
// MATCH 0x6acc8c _ZN12CPromoScreen4vf10Ev
// MATCH 0x6acce4 _ZN12CPromoScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6ace7c _ZThn392_N12CPromoScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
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

class CPromoScreen : public CPopupScreenBase {
public:
  CPromoScreen(CGameSystemPointers *systems);      // 0x6ab858, not written: the picture's layout at +0x560 isn't traced
  virtual ~CPromoScreen();
  virtual void vf5();                              // 0x6acb80
  virtual void vf6();                              // 0x6acc04
  virtual void vf10();                             // 0x6acc8c, the back button
  virtual void vf18(const STimeStep &step);        // 0x6ac948, the touches
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6acce4

private:
  CSprite *image;                                  // +0x400
  CSpriteButton *yes, *no;                         // +0x408
  std::string url;                                 // +0x418
  int attribution;                                 // +0x430
};

void CPromoScreen::vf18(const STimeStep &step) {
  CPopupScreenBase::vf18(step);
  if (popupState == 2) {
    if (closeButton) closeButton->UpdateTouches(reinterpret_cast<const float &>(step));
    if (yes) yes->UpdateTouches(reinterpret_cast<const float &>(step));
    if (no) no->UpdateTouches(reinterpret_cast<const float &>(step));
  }
}

void CPromoScreen::vf5() {
  CPopupScreenBase::vf5();
  reinterpret_cast<IMainMenuPause *>(screens->FindWithSelf("MainMenuScreen"))->Pause();
}

void CPromoScreen::vf6() {
  CPopupScreenBase::vf6();
  reinterpret_cast<IMainMenuPause *>(screens->FindWithSelf("MainMenuScreen"))->Resume();
}

void CPromoScreen::vf10() {
  CPopupScreenBase::vf10();
  if (!screenCount && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CPromoScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == yes) {
    NKManager *manager = NKManager::Get();
    NKAttribution::send_cross_promo_link_attribution_event(manager->GetDeviceId(), NKAttribution::kClicked,
                                                           "promo_screen", manager->GetAppID(),
                                                           manager->GetSkuID(), attribution);
    OpenUrl(url);
    ClosePopup();
    touch->Reset();
  } else if (button == closeButton || button == no) {
    ClosePopup();
    touch->Reset();
  }
}
