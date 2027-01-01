// BTD5
// MATCH 0x5b1938 _ZN15CGameOverScreenC2EP19CGameSystemPointers
// MATCH 0x5b1ae4 _ZN15CGameOverScreen10LoadAssetsEv
// MATCH 0x5b4f04 _ZN15CGameOverScreen11UpdateInputERKf
// MATCH 0x5b4ff4 _ZN15CGameOverScreen6UpdateERKf
// MATCH 0x5b5268 _ZN15CGameOverScreen12ScrollToHintERKf
// MATCH 0x5b5348 _ZN15CGameOverScreen6UninitEv
// MATCH 0x5b7238 _ZN15CGameOverScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x5b561c _ZN15CGameOverScreen6OnBackEv
// MATCH 0x5b7018 _ZN15CGameOverScreen4ShowEv
// MATCH 0x5b7174 _ZN15CGameOverScreen10HideForBuyEv
// MATCH 0x5b7574 __cxx_global_array_dtor
// MATCH 0x5b7698 __cxx_global_array_dtor.23
// MATCH 0x5b77bc __cxx_global_array_dtor.45
// MATCH 0x5b7ab8 __cxx_global_array_dtor.86
// The screen at the end of a game. Names are ours except the classes'. Init and OnButton are not written yet.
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
#include "../hud/dynamic_scroller.h"
#include "../hud/local_timer.h"
#include "../hud/math_helper.h"
#include "menu_systems.h"

class IGameOverListener {
public:
  virtual void OnGameOverEvent() = 0;
};

struct SSharedGameScreenPart : public CBaseScreen {
  char pad158[0x2e8 - 0x158];
};
class CGameScreen : public SSharedGameScreenPart, public ITransitionLoader {  // the other bases are left out
public:
  void ContinueAfterLoss();                        // 0x5c3c8c
};
class CEveryplayPopup {
public:
  virtual ~CEveryplayPopup();
  void Update(CGameSystemPointers *systems);       // 0x6475fc
};

class CGameOverScreen : public CPopupScreenBase, public ITransitionLoader, public IGameOverListener {
public:
  CGameOverScreen(CGameSystemPointers *s);  // 0x5b1938
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);

  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual bool vf35() { return true; }
  virtual void HideForBuy();  // 0x5b7174
  void ScrollToHint(const float &dt);              // 0x5b5268, name is ours

  int mode;                          // +0x410
  void *unknown418[2];
  CSprite *glows[4];                 // +0x428
  CBasePositionableObject *unknown448;
  void *unknown450;
  CSpriteButton *firstButton, *secondButton;  // +0x458
  CMainButton *thirdButton;          // +0x468
  CSpriteButton *fourthButton;
  CDynamicScroller *hints;           // +0x478
  bool unknown480, hintMoved;
  int hint;                          // +0x484
  float hintTime, hintDelay;         // +0x488
  CEveryplayPopup *everyplay;        // +0x490
};

CGameOverScreen::CGameOverScreen(CGameSystemPointers *s)
    : CPopupScreenBase("GameOverScreen", s), mode(0), unknown448(0), unknown450(0), firstButton(0), secondButton(0), thirdButton(0), fourthButton(0),
      hints(0), unknown480(true), hintMoved(false), hint(0), hintTime(0), hintDelay(3.5f), everyplay(0) {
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
    if (hints->Contains(input->GetTouchPosition(0, 3))) {
      if (++hint > (unsigned)hints->GetCount() - 1) hint = 0;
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

void CGameOverScreen::Uninit() {
  if (hints) {
    while (hints->GetCount() > 0) hints->Delete(0);
    hints->Clear();
  }
  CPopupScreenBase::Uninit();
  firstButton = secondButton = 0;
  thirdButton = 0;
  fourthButton = 0;
  switch (mode) {
  case 0:
    break;
  case 1: {
    CBaseScreen *screen = CreateScreen("SpecialAgentScreen", CScreen::Instance()->device, systems);
    if (screen) {
      STransitionScreenData data;
      data.screen = screen;
      screens->Add(new CTransitionScreen(systems), &data, -5, 0);
    }
    break;
  }
  case 2:
    static_cast<CGameScreen *>(screens->Find("GameScreen"))->ContinueAfterLoss();
    break;
  default: {
    STransitionScreenData data;
    data.screen = 0;
    data.loader = static_cast<CGameScreen *>(screens->Find("GameScreen"));
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
    break;
  }
  }
  input->Reset();
  if (everyplay) {
    delete everyplay;
    everyplay = 0;
  }
}

void CGameOverScreen::ScrollToHint(const float &dt) {
  float offset = hints->offset;
  float at = hints->GetItem(hint)->GetOffset();
  float to = offset + (float)Clamp((double)(at * -5 * dt), (double)-Abs(at), (double)Abs(at));
  hints->ScrollTo(to);
  hints->snaps = false;
  hints->Update(dt);
  hints->snaps = true;
  if (hints->middle == hint) hintMoved = false;
}

void CGameOverScreen::Update(const float &dt) {
  if (everyplay) everyplay->Update(systems);
  CPopupScreenBase::Update(dt);
  if (firstButton) firstButton->Update(dt);
  if (secondButton) secondButton->Update(dt);
  if (fourthButton) fourthButton->Update(dt);
  if (thirdButton) thirdButton->Update(dt);
  if (glows[0]) {
    glows[0]->SetAlpha((sinf(GetSeconds() * 2) + 1) * 0.5f, 4);
    glows[1]->SetAlpha((sinf(GetSeconds() * 2) + 1) * 0.5f, 4);
    glows[2]->SetAlpha((sinf(GetSeconds() * 2) + 1) * 0.5f, 4);
    glows[3]->SetAlpha((sinf(GetSeconds() * 2) + 1) * 0.5f, 4);
  }
  if (unknown448) unknown448->Update(dt);
  hintTime += dt;
  if (hints) {
    if (hintMoved)
      ScrollToHint(dt);
    else
      hints->Update(dt);
    if (hintTime >= hintDelay) {
      if (++hint > (unsigned)hints->GetCount() - 1) hint = 0;
      hintTime = 0;
      hintMoved = true;
    }
  }
  if (thirdButton && !thirdButton->looksEnabled && systems->recorder->HasRecording()) thirdButton->SetLooksEnabled(true);
}

void CGameOverScreen::OnChildScreen(const std::string &name, bool opens) {
  if (opens) return;
  CPopupScreenBase *screen;
  if ((name == "InfoBoxPopUp" || name == "ConfirmationScreen") && (mode == 2 || mode == 3)) {
    screen = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
  } else {
    if (popupState != 2 || !closing) return;
    CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(FindFromSelf("BuyPopup"));
    if (popup) popup->ClosePopup();
    screen = this;
  }
  screen->ShowAllButtons();
}

void CGameOverScreen::Show() { CPopupScreenBase::Show(); }

void CGameOverScreen::HideForBuy() {
  if (mode != 2) return;
  HidePopup();
  CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
  if (popup) popup->HidePopup();
}
