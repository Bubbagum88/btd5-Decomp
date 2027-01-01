// BTD5
// MATCH 0x5b1938 _ZN15CGameOverScreenC2EP19CGameSystemPointers
// MATCH 0x5b1ae4 _ZN15CGameOverScreen10LoadAssetsEv
// MATCH 0x5b4f04 _ZN15CGameOverScreen11UpdateInputERKf
// MATCH 0x5b561c _ZN15CGameOverScreen6OnBackEv
// MATCH 0x5b7018 _ZN15CGameOverScreen4ShowEv
// MATCH 0x5b7174 _ZN15CGameOverScreen10HideForBuyEv
// MATCH 0x5b7574 __cxx_global_array_dtor
// MATCH 0x5b7698 __cxx_global_array_dtor.23
// MATCH 0x5b77bc __cxx_global_array_dtor.45
// MATCH 0x5b7ab8 __cxx_global_array_dtor.86
// The screen at the end of a game. Names are ours except the classes'. Init is not written yet.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../coop/popup.h"
#include "../coop/transition_screen.h"
#include "menu_systems.h"

class IGameOverListener {
public:
  virtual void OnGameOverEvent() = 0;
};

// The list of hints that scrolls by.
class CHintScroller {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
  V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31)
  V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
  V(48) V(49)
#undef V
  virtual void UpdateInput(const float &dt);
  bool WasSwiped(Vec2 at);  // 0x797498
  char pad8[0xf8 - 8];
  std::vector<void *> pages;   // +0xf8
};

class CGameOverScreen : public CPopupScreenBase, public ITransitionLoader, public IGameOverListener {
public:
  CGameOverScreen(CGameSystemPointers *s);  // 0x5b1938
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void Show();
  virtual void OnBack();
  virtual void UpdateInput(const float &dt);

  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual bool vf35() { return true; }
  virtual void HideForBuy();  // 0x5b7174

  int mode;                          // +0x410
  void *unknown418[2];
  CSprite *glows[4];                 // +0x428
  void *unknown448, *unknown450;
  CSpriteButton *firstButton, *secondButton, *thirdButton, *fourthButton;  // +0x458
  CHintScroller *hints;              // +0x478
  bool unknown480, hintMoved;
  int hint;                          // +0x484
  float hintTime, hintDelay;         // +0x488
  void *video;                       // +0x490
};

CGameOverScreen::CGameOverScreen(CGameSystemPointers *s)
    : CPopupScreenBase("GameOverScreen", s), mode(0), unknown448(0), unknown450(0), firstButton(0), secondButton(0), thirdButton(0), fourthButton(0),
      hints(0), unknown480(true), hintMoved(false), hint(0), hintTime(0), hintDelay(3.5f), video(0) {
  glows[0] = glows[1] = glows[2] = glows[3] = 0;
  flags |= 8;
}

void CGameOverScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::eAssetType(0), "newshared");
  StartUsingAsset(CAssetBag::eAssetType(0), "game_over_popup");
  StartUsingAsset(CAssetBag::eAssetType(0), "in_game_hud");
  StartUsingAsset(CAssetBag::eAssetType(0), "icloud_popup");
  StartUsingAsset(CAssetBag::eAssetType(0), "game_over_hints_icons");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_30");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_24");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_30_black_stroke");
}

void CGameOverScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (firstButton) firstButton->UpdateTouches(dt);
  if (secondButton) secondButton->UpdateTouches(dt);
  if (fourthButton) fourthButton->UpdateTouches(dt);
  if (thirdButton) thirdButton->UpdateTouches(dt);
  if (hints) {
    hints->UpdateInput(dt);
    if (hints->WasSwiped(input->GetTouchPosition(0, 3))) {
      if (++hint > (unsigned)hints->pages.size() - 1) hint = 0;
      hintTime = 0;
      hintMoved = true;
    }
  }
}

void CGameOverScreen::OnBack() {
  CBaseScreen::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CGameOverScreen::Show() { CPopupScreenBase::Show(); }

void CGameOverScreen::HideForBuy() {
  if (mode != 2) return;
  HidePopup();
  CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
  if (popup) popup->HidePopup();
}
