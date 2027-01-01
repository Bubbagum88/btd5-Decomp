// BTD5
// MATCH 0x5b1a18 _ZN15CGameOverScreenD2Ev
// MATCH 0x5b1a1c _ZThn392_N15CGameOverScreenD1Ev
// MATCH 0x5b1a24 _ZThn1024_N15CGameOverScreenD1Ev
// MATCH 0x5b1a80 _ZN15CGameOverScreen8SetStateEi
// MATCH 0x5b74a8 _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv15CGameOverScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x5b7558 _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv15CGameOverScreeniEEEEviE6invokeERNS1_15function_bufferEi
// MATCH 0x5b1938 _ZN15CGameOverScreenC2EP19CGameSystemPointers
// MATCH 0x5b1ae4 _ZN15CGameOverScreen10LoadAssetsEv
// MATCH 0x5b4f04 _ZN15CGameOverScreen11UpdateInputERKf
// MATCH 0x5b4ff4 _ZN15CGameOverScreen6UpdateERKf
// MATCH 0x5b5268 _ZN15CGameOverScreen12ScrollToHintERKf
// MATCH 0x5b5348 _ZN15CGameOverScreen6UninitEv
// MATCH 0x5b7238 _ZN15CGameOverScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x5b561c _ZN15CGameOverScreen6OnBackEv
// MATCH 0x5b5674 _ZN15CGameOverScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5b6238 _ZN15CGameOverScreen15ShowTrackSelectEi
// MATCH 0x5b6478 _ZN15CGameOverScreen12ShowMainMenuEi
// MATCH 0x5b6574 _ZN15CGameOverScreen17ShowContinuePopupEi
// MATCH 0x5b6bd4 _ZN15CGameOverScreen14ShowRetryPopupEi
// MATCH 0x5b6e34 _ZN15CGameOverScreen11ShowNoMoneyEi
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
#include "../hud/dynamic_scroller.h"
#include "../hud/local_timer.h"
#include "../hud/math_helper.h"
#include "../hud/font.h"
#include "../hud/menu_data.h"
#include "../bloon/string_helper.h"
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
class IEveryplayOverlay;
class CEveryplayPopup : public ITransitionLoader {
public:
  CEveryplayPopup(IEveryplayOverlay *overlay, const char **textures, int count);  // 0x6475b8
  virtual bool IsReady();
  virtual void vf6();
  void Update(CGameSystemPointers *systems);       // 0x6475fc
  char pad8[0x20];
};
static const char *kEveryplayTextures[] = {"InGame", "in_game_hud", "game_over_popup", "upgrades_popup", "shared_sheet"};

enum EMedal { kNoMedal };
class CTrackSelectData : public IScreenData {
public:
  CTrackSelectData(std::string track, std::vector<int> unknown2, bool unknown3, bool unknown4, bool unknown5, bool unknown6,
                   bool unknown7, bool unknown8, bool unknown9);  // 0x5b702c
  std::string track;
  std::vector<EMedal> unlocked;
  int unknown38;
  bool unknown3c, unknown3d, unknown3e, unknown3f, unknown40, unknown41;
};
class CBloonvasionManager {
public:
  int GetPrizeForRound(int round) const;           // 0x4092c8
};
class COdysseyManager {
public:
  void Track(std::string name);                    // 0x42745c
  void Reset();                                    // 0x42859c
};
struct SSavePath;
class CFileSystem {
public:
  bool Exists(const std::string &file, const SSavePath &path);      // 0x7598e8
  void FileDelete(const std::string &file, const SSavePath &path);  // 0x759ae0
  const SSavePath &GetSavePath() const { return *(const SSavePath *)savePath; }
  char pad0[0x58];
  char savePath[8];                                // +0x58
};
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148
enum eGameType { kGameTypeNone };
struct CGameProfile {
  static std::string GetFileName(eGameType type);  // 0x45fc50
};

class CGameOverScreen : public CPopupScreenBase, public ITransitionLoader, public IGameOverListener {
public:
  CGameOverScreen(CGameSystemPointers *s);  // 0x5b1938
  virtual ~CGameOverScreen();
  virtual void SetState(int state);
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
  void ShowTrackSelect(int unused);                // 0x5b6238, these five names are ours
  void ShowMainMenu(int unused);                   // 0x5b6478
  void ShowContinuePopup(int unused);              // 0x5b6574
  void ShowRetryPopup(int unused);                 // 0x5b6bd4
  void ShowNoMoney(int unused);                    // 0x5b6e34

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

CGameOverScreen::~CGameOverScreen() {}

void CGameOverScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  if (state == 2 && systems->recorder->IsRecording()) {
    C_GameMusicManager::Instance()->Pop();
    systems->recorder->Stop();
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

void CGameOverScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (popupState != 2) return;
  if (button == closeButton || button == fourthButton) {
    if (systems->mode->map == 4) {
      systems->odyssey->Track("OdysseyLost");
      systems->odyssey->Reset();
    }
    if (systems->mode->map != 5 && systems->mode->map != 6) {
      std::string file = CGameProfile::GetFileName((eGameType)systems->mode->map);
      if (files->Exists(file, files->GetSavePath())) files->FileDelete(file, files->GetSavePath());
    }
    systems->profile->Save(files, true, true);
    if (systems->mode->map == 6)
      HideAllButtons(std::bind1st(std::mem_fun(&CGameOverScreen::ShowTrackSelect), this));
    else
      HideAllButtons(std::bind1st(std::mem_fun(&CGameOverScreen::ShowMainMenu), this));
  } else if (button->name == "Continue") {
    HideAllButtons(std::bind1st(std::mem_fun(&CGameOverScreen::ShowContinuePopup), this));
  } else if (button->name == "Retry") {
    mode = 3;
    if (systems->mode->unknown7c == 4) {
      HideAllButtons(std::bind1st(std::mem_fun(&CGameOverScreen::ShowRetryPopup), this));
    } else {
      systems->profile->Save(files, true, true);
      ClosePopup();
    }
  } else if (button->name == "Replay") {
    if (!systems->recorder->HasRecording()) return;
    if (everyplay) {
      delete everyplay;
      everyplay = 0;
    }
    everyplay = new CEveryplayPopup(reinterpret_cast<IEveryplayOverlay *>(systems->recorder), kEveryplayTextures, 5);
    STransitionScreenData data;
    data.screen = 0;
    data.loader = everyplay;
    screens->Add(new CTransitionScreen(systems), &data, -1, 0);
  } else if (button->name == "Advert") {
    if (systems->mode->map != 5 && systems->mode->map != 6) {
      std::string file = CGameProfile::GetFileName((eGameType)systems->mode->map);
      if (files->Exists(file, files->GetSavePath())) files->FileDelete(file, files->GetSavePath());
    }
    systems->profile->Save(files, true, true);
    mode = 1;
    ClosePopup();
  } else if (button->name == "ConfirmYes" || (button->name == "BuyYes" && mode == 2)) {
    if (systems->profile->SpendMonkeyMoney(500, "Continue", systems->mode->GetMapName())) {
      if (systems->mode->map == 4) systems->odyssey->Track("OdysseyContinue");
      systems->profile->Save(files, true, true);
      mode = 2;
      STransitionScreenData data;
      data.screen = 0;
      data.loader = this;
      screens->Add(new CTransitionScreen(systems), &data, 5, 0);
    } else {
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      popup->HideAllButtons(std::bind1st(std::mem_fun(&CGameOverScreen::ShowNoMoney), this));
    }
  } else if (button->name == "BuyYes" && mode == 3) {
    if (systems->profile->SpendMonkeyMoney(50, "Extreme Map Retry", systems->mode->GetMapName())) {
      systems->profile->Save(files, true, true);
      HidePopup();
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      if (popup) popup->ClosePopup();
    } else {
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      popup->HideAllButtons(std::bind1st(std::mem_fun(&CGameOverScreen::ShowNoMoney), this));
    }
  } else if (button->name == "ConfirmNo" || button->name == "BuyNo") {
    CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("ShopPopUp"));
    if (popup) popup->HidePopup();
    mode = 0;
  } else if (button->name == "Prev") {
    if (hints->middle != 0 && !hintMoved) {
      hintMoved = true;
      hint = hints->middle - 1;
    }
  } else if (button->name == "Next") {
    if (hints->middle != hints->GetCount() - 1 && !hintMoved) {
      hintMoved = true;
      hint = hints->middle + 1;
    }
  }
}

void CGameOverScreen::ShowTrackSelect(int) {
  std::string track = systems->mode->GetMapName();
  bool won = false;
  if (systems->mode->map == 6) {
    int best = systems->profile->bloonvasionPrize;
    won = systems->bloonvasion->GetPrizeForRound(systems->profile->bloonvasionRound) > best;
  }
  STransitionScreenData data;
  data.screen = CreateScreen("TrackSelectionScreen", CScreen::Instance()->device, systems);
  data.data = new CTrackSelectData(track, std::vector<int>(), false, false, won, false, false, false, false);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
}

void CGameOverScreen::ShowMainMenu(int) {
  STransitionScreenData data;
  data.screen = CreateScreen("MainMenuScreen", CScreen::Instance()->device, systems);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
}

void CGameOverScreen::ShowContinuePopup(int) {
  CSprite *icon = new CSprite(0, 0, textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_shared"), false);
  icon->MoveTo(Vec2(115, -38));
  icon->SetScale(Vec2(0.8f, 0.8f));
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30");
  std::string money = "$" + FormatNumber(systems->profile->money, loc->GetText(2, 0));
  CTextObject *text = new CTextObject(Vec2(), font, money);
  text->SetAnchors(2, 0);
  text->SetParent(icon);
  text->MoveTo(Vec2(icon->halfSize.x * -0.8f, 0));
  text->SetColour(kColourGreen, 0);
  std::string info;
  if (systems->mode && systems->mode->difficulty == 3)
    info = loc->GetText(0x9f, 0);
  else
    info = loc->GetText(0x9e, 0);
  SBuyPopupData data(this, false, 0x9d, 2, StringHelper::Format("$%lu", 500), 0, info, false);
  Add(CreateScreen("BuyPopup", CScreen::Instance()->device, systems), &data, -1, 0);
  mode = 2;
}

void CGameOverScreen::ShowRetryPopup(int) {
  SBuyPopupData data(this, false, 0xa0, 2, StringHelper::Format("$%lu", 50), 0, loc->GetText(0xa1, 0), false);
  Add(CreateScreen("BuyPopup", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CGameOverScreen::ShowNoMoney(int) { ShowNotEnoughMoney(this, this, false); }

void CGameOverScreen::Show() { CPopupScreenBase::Show(); }

void CGameOverScreen::HideForBuy() {
  if (mode != 2) return;
  HidePopup();
  CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
  if (popup) popup->HidePopup();
}
