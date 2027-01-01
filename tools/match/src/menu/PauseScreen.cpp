// CPauseScreen: the pop-up that pauses a battle. The class name is in the binary, member names are ours.
// MATCH 0x5e1538 _GLOBAL__sub_I_PauseScreen.cpp
// MATCH 0x5e23d0 _ZN12CPauseScreenC2EP19CGameSystemPointers
// MATCH 0x5e2484 _ZN12CPauseScreenD2Ev
// MATCH 0x5e2488 _ZThn392_N12CPauseScreenD1Ev
// MATCH 0x5e2490 _ZN12CPauseScreenD0Ev
// MATCH 0x5e24a8 _ZThn392_N12CPauseScreenD0Ev
// MATCH 0x5e24c4 _ZN12CPauseScreen10LoadAssetsEv
// NEAR  0x5e25f0 _ZN12CPauseScreen4InitEP11IScreenData
// MATCH 0x5e4250 _ZN12CPauseScreen11UpdateInputERKf
// MATCH 0x5e4290 _ZN12CPauseScreen6UpdateERKf
// NEAR  0x5e42f4 _ZN12CPauseScreen6UninitEv
// MATCH 0x5e4990 _ZN12CPauseScreen6OnBackEv
// NEAR  0x5e49ec _ZN12CPauseScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5e576c _ZN12CPauseScreen18AskToPayForRestartEi
// MATCH 0x5e59cc _ZN12CPauseScreen12AskToRestartEi
// MATCH 0x5e5cd0 _ZN12CPauseScreen12ShowCashShopEi
// NEAR  0x5e5dc0 _ZN12CPauseScreen9AskToQuitEi
// MATCH 0x5e60e4 _ZN12CPauseScreen11ShowNoMoneyEi
// MATCH 0x5e60f4 _ZThn392_N12CPauseScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5e60fc _ZN30SGenericConfirmationScreenDataC2EP15IButtonDelegateNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEES8_S8_S8_
// MATCH 0x5e6230 _ZN12CPauseScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x5e639c _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv12CPauseScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x5e644c _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv12CPauseScreeniEEEEviE6invokeERNS1_15function_bufferEi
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
#include "menu_systems.h"
#include "../coop/transition_screen.h"
#include "../hud/font.h"
#include "../hud/info_box_pop_up.h"
#include "../hud/logger.h"
#include "../hud/menu_data.h"
#include "../bloon/string_helper.h"
#include "generic_confirmation.h"

// As in src/screen/analytics.h, which can't be included here.
class CTrackingEvent {
public:
  CTrackingEvent(std::string name);                // 0x7711e0
  ~CTrackingEvent();                               // 0x7712a8
  CTrackingEvent &Add(const std::string &key, const std::string &value);  // 0x38ec48
  CTrackingEvent &Add(const std::string &key, int value);  // 0x38eda0
  void *pad0[15];
};
class CTracking {
public:
  static CTracking *Get();                         // 0x770200
  void Send(const CTrackingEvent &event, bool unknown2, int unknown3, int unknown4);  // 0x770b28
};
inline SGenericConfirmationScreenData::~SGenericConfirmationScreenData() {}
// As in TowerUpgradeScreen_Phone.cpp; defined here, 0x5e60fc.
inline SGenericConfirmationScreenData::SGenericConfirmationScreenData(IButtonDelegate *d, std::string title, std::string text,
                                                                      std::string yes, std::string no)
    : delegate(d), text(text), title(title), yes(yes), no(no), noButton("GenericConfirmNo"), yesButton("GenericConfirmYes") {}

class IEveryplayOverlay;
class CEveryplayPopup : public ITransitionLoader {
public:
  CEveryplayPopup(IEveryplayOverlay *overlay, const char **textures, int count);  // 0x6475b8
  virtual bool IsReady();
  virtual void vf6();
  void Update(CGameSystemPointers *systems);       // 0x6475fc
  char pad8[0x20];
};
static const char *kEveryplayTextures[] = {"InGame", "in_game_hud", "upgrades_popup", "shared_sheet"};

class CServerTime {
public:
  static CServerTime *Get();                       // 0x5e6084
  long Now();                                      // 0x7f6cf0
};
// The parts of the profile and of the systems that only this screen needs. Names are ours.
struct SBloonvasionProgress {
  char pad0[0x590];
  std::string eventId;                             // +0x590
  long endTime;                                    // +0x5a8
  int day;                                         // +0x5b0
  void SetEndTime(long t) { endTime = t; }
  std::string GetEventId() const { return eventId; }
};
class CBloonvasionManager {
public:
  void *GetCurrent();                              // 0x406d48
  void Finish();                                   // 0x40971c
};
inline CBloonvasionManager *GetBloonvasion(CGameSystemPointers *systems) {
  return *reinterpret_cast<CBloonvasionManager **>(reinterpret_cast<char *>(systems) + 0x1e0);
}
class CLevelProgress {
public:
  float GetProgress();                             // 0x4730fc, of the next level
};
class CInGameDebug : public CBaseScreen {
public:
  virtual ~CInGameDebug();
  char pad158[0x278 - 0x158];
  bool hidden;                                     // +0x278
};
class CGameScreenHead : public CBloonsBaseScreen {
public:
  char pad188[0x2e8 - 0x188];
};
class CGameScreen : public CGameScreenHead, public ITransitionLoader {
public:
  virtual ~CGameScreen();
  void OnUnpaused();                               // 0x5c499c
  bool CanRestartFromSave();                       // 0x5c04cc
  char pad2f0[0x4c4 - 0x2f0];
  bool unknown4c4;
  char pad4c5[0x6e4 - 0x4c5];
  bool isSandbox;                                  // +0x6e4, name is a guess
};

static const char *const kMapTypeNames[] = {"Standard", "Random", "Special", "Challenge", "Odyssey", "Boss", "Bloonvasion",
                                           "TheCrucible", "MixNMatch"};
static const char *const kGameModeNames[] = {"Standard", "Apopolypse", "Deflation", "Sandbox"};
static const char *const kDifficultyNames[] = {"Easy", "Medium", "Hard", "Impoppable"};

extern const CColour kColourShop;                  // 0xb851f0

// A button that was only there in debug builds. Nothing makes it. The names are ours.
class CDebugObject {
public:
  virtual ~CDebugObject() {}
  virtual void object2() {}
  virtual void Update(const float &dt);
};
class CDebugButton : public CBaseButton, public virtual CDebugObject {};

class CPauseScreen : public CPopupScreenBase {
public:
  CPauseScreen(CGameSystemPointers *systems);      // 0x5e23d0
  virtual ~CPauseScreen();                         // 0x5e2484
  virtual void LoadAssets();                       // 0x5e24c4
  virtual void Init(IScreenData *data);            // 0x5e25f0
  virtual void Uninit();                           // 0x5e42f4
  virtual void OnBack();                           // 0x5e4990
  virtual void Update(const float &dt);            // 0x5e4290
  virtual void UpdateInput(const float &dt);       // 0x5e4250
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x5e49ec
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x5e6230

  // The buttons' answers, run once the buttons are gone. Names are ours.
  void AskToPayForRestart(int);                    // 0x5e576c
  void AskToRestart(int);                          // 0x5e59cc
  void ShowCashShop(int);                          // 0x5e5cd0
  void AskToQuit(int);                             // 0x5e5dc0
  void ShowNoMoney(int);                           // 0x5e60e4

  enum EChoice { kResume, kQuit, kRestart };
  EChoice choice;                                  // +0x400
  CMainButton *resumeButton, *restartButton, *cashButton, *videoButton;  // +0x408
  CMainButton *quitButton;                         // +0x428
  CToggleButton *musicToggle, *soundToggle, *hintsToggle, *autoRoundToggle;  // +0x430
  CSpriteButton *controlsButton;                   // +0x450
  CTextObject *controlsText;                       // +0x458
  CDebugButton *debugButton;                       // +0x460
  CEveryplayPopup *everyplay;                      // +0x468
};

CPauseScreen::CPauseScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("PauseScreen", systems), choice(kResume), resumeButton(0), restartButton(0), cashButton(0),
      videoButton(0), quitButton(0), musicToggle(0), soundToggle(0), hintsToggle(0), autoRoundToggle(0), controlsButton(0),
      controlsText(0), debugButton(0), everyplay(0) {
  flags |= STOPS_INPUT;
}

CPauseScreen::~CPauseScreen() {}

void CPauseScreen::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
}

void CPauseScreen::OnBack() {
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(resumeButton, event);
  } else {
    CBaseScreen::OnBack();
  }
}

void CPauseScreen::Update(const float &dt) {
  if (everyplay) everyplay->Update(systems);
  CPopupScreenBase::Update(dt);
  if (debugButton) debugButton->Update(dt);
}

void CPauseScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (debugButton) debugButton->UpdateTouches(dt);
}

void CPauseScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30_black_stroke");
  unknown1fc = true;
  unknown1fd = true;
  float y = RoundToInteger(Vec2(0, CScreen::Instance()->height / 3)).y;
  layout.columns = 4;
  layout.cell = Vec2(80, 70);
  layout.at = Vec2(0, -20);
  style.sheet = "newshared";
  style.iconSheet = "shared_sheet";
  CGameScreen *game = dynamic_cast<CGameScreen *>(screens->Find("GameScreen"));
  if (!game->isSandbox) SetTitle(loc->GetText(0xb6, 0).c_str());
  resumeButton = CreateButton("Resume", "newshared_button", "resume", "", Vec2(0, 0));
  restartButton = CreateButton("Reset", "newshared_button", "paused_restart_icon", "", Vec2(0, 0));
  if (game->isSandbox || !(systems->mode->map != 4 && *(reinterpret_cast<bool *>(systems->rules) + 0x89))) {
    restartButton->SetLockSprite(2, systems->textures->GetSpriteInfoPtr("newshared", "newshared_large_cross"), Vec2(0, 0));
    restartButton->SetLocked(2, true);
  }
  if (systems->recorder->IsAvailable()) {
    videoButton = CreateButton("Resume", "newshared_button", "camera_icon", "", Vec2(0, 0));
    videoButton->SetLooksEnabled(systems->recorder->HasRecording());
  }
  cashButton = CreateButton("MoreCash", "newshared_button", "paused_lives_cash_icon", "", Vec2(0, 0));
  cashButton->AddSprite(textures->GetSpriteInfoPtr("shared_sheet", "paused_add_icon"), 0, 0, Vec2(15, -15));
  if (!systems->rules->canEarnMoney) {
    cashButton->AddSprite(textures->GetSpriteInfoPtr("shared_sheet", "stroke"), 0, 0, Vec2(0, 0));
    cashButton->SetDisabled(true);
  }
  musicToggle = CreateIconToggle("Sound", "newshared_button", "music", "stroke", "", true, Vec2(0, 0), Vec2(-2, 0));
  musicToggle->SetOn(C_GameMusicManager::Instance()->IsOn());
  soundToggle = CreateIconToggle("SFX", "newshared_button", "sound", "stroke", "", true, Vec2(0, 0), Vec2(-2, 0));
  soundToggle->SetOn(C_GameSFXManager::Instance()->IsOn());
  if (!systems->rules->disableHints) {
    hintsToggle = CreateIconToggle("Hints", "newshared_button", "info", "stroke", "", true, Vec2(0, 0), Vec2(-2, 0));
    hintsToggle->SetOn(systems->profile->showsHints);
  }
  if (!game->isSandbox && systems->mode->unknown80 != 1 && systems->mode->unknown80 != 3) {
    autoRoundToggle =
        CreateIconToggle("AutoRound", "newshared_button", "auto_start_icon", "stroke", "", true, Vec2(0, 0), Vec2(-2, 0));
    autoRoundToggle->SetOn(systems->profile->showsTips);
    layout.columns = 5;
  }
  quitButton = CreateButton("Quit", "newshared_button", "home", "", Vec2(0, 0));
  controlsButton = new CSpriteButton(input, "Controls", Vec2(0, 0),
                                     textures->GetSpriteInfoPtr("newshared", "newshared_button_wider"), true);
  controlsButton->MoveTo(RoundToInteger(Vec2(controlsButton->halfSize.x - 20, y - controlsButton->halfSize.y - 7)));
  controlsButton->AddDelegate(SButtonDelegate(15, 8, this));
  AddOnTop(controlsButton, 0, true, 1);
  CTextObject *label = new CTextObject(Vec2(0, 0), font, loc->GetText(0xb7, 0));
  label->RefreshVertices();
  label->SetColour(kColourPlayer, 0);
  label->MoveTo(controlsButton->GetPosition() + RoundToInteger(Vec2(-controlsButton->halfSize.x - label->halfSize.x - 5, 0)));
  AddOnTop(label, 0, true, 1);
  int mode = systems->profile->GetInputMode();
  int id = mode == 1 ? 0xb9 : mode == 2 ? 0xc65 : 0xb8;
  controlsText = new CTextObject(Vec2(0, 0), font, loc->GetText(id, 0));
  controlsText->SetParent(controlsButton);
  CSprite *wood = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("shared_sheet", "probar_bg_wood"), false);
  wood->SetParent(content);
  wood->MoveTo(RoundToInteger(Vec2(0, y + wood->halfSize.y + 1)));
  CSprite *bar = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("shared_sheet", "probar_bg"), false);
  bar->SetParent(content);
  bar->MoveTo(RoundToInteger(Vec2(0, y + wood->halfSize.y + 1)));
  CSprite *fill = new CSprite(Vec2(1 - bar->halfSize.x, 0), textures->GetSpriteInfoPtr("shared_sheet", "probar_fill"), false);
  fill->SetAnchors(1, 0);
  fill->SetParent(bar);
  fill->MoveTo(RoundToInteger(Vec2(-bar->halfSize.x, 0)));
  fill->SetColour(kColourPlayer, 4);
  float progress = reinterpret_cast<CLevelProgress *>(reinterpret_cast<char *>(systems->profile) + 0x30)->GetProgress();
  float width = bar->GetScaledWidth() - 2;
  float imageWidth = textures->GetSpriteInfoPtr("shared_sheet", "probar_fill")->width;
  fill->SetScaleX(progress * width / imageWidth);
  unsigned long level = systems->profile->level;
  CTextObject *levelText =
      new CTextObject(Vec2(0, 0), font, StringHelper::Format(loc->GetText(0x1a0, 0), level));
  levelText->SetColour(kColourPlayer, 0);
  levelText->MoveTo(RoundToInteger(Vec2(0, wood->halfSize.y + levelText->halfSize.y)));
  levelText->SetParent(bar);
  AddOnTop(wood, 0, true, 1);
  AddOnTop(bar, 0, true, 1);
  Layout();
}

void CPauseScreen::Uninit() {
  CPopupScreenBase::Uninit();
  resumeButton = 0;
  musicToggle = 0;
  quitButton = 0;
  switch (choice) {
  case kResume: {
    CGameScreen *game = dynamic_cast<CGameScreen *>(screens->Find("GameScreen"));
    if (game) {
      game->OnUnpaused();
    } else {
      Logger::Get().Log("Game/Screens/Generic/Game/PauseScreen.cpp", "virtual void CPauseScreen::Uninit()", 253,
                        "(eResume) GameScreen is NULL - AARRGGGHHH!");
      CGameData *mode = systems->mode;
      if (systems->rounds)
        Logger::Get().Log("Game/Screens/Generic/Game/PauseScreen.cpp", "virtual void CPauseScreen::Uninit()", 261, "Round: %lu",
                          systems->rounds->round);
      if (mode)
        Logger::Get().Log("Game/Screens/Generic/Game/PauseScreen.cpp", "virtual void CPauseScreen::Uninit()", 265,
                          "HasGameOvered = %s, TimePlayed = %lf, Level = %s, GameType = %s, GameMode = %s, GameDifficulty = %s, "
                          "IsCoop = %s?, PlayerId = %lu",
                          *reinterpret_cast<bool *>(reinterpret_cast<char *>(mode) + 0xf0) ? "True" : "False",
                          *reinterpret_cast<double *>(reinterpret_cast<char *>(mode) + 0x18), mode->GetMapName().c_str(),
                          std::string(kMapTypeNames[static_cast<unsigned>(mode->map)]).c_str(), std::string(kGameModeNames[static_cast<unsigned>(mode->unknown80)]).c_str(),
                          std::string(kDifficultyNames[static_cast<unsigned>(mode->difficulty)]).c_str(),
                          !mode->playerNames[1].empty() || mode->playerNames[1] != "" ? "True" : "False", mode->side);
    }
    break;
  }
  case kQuit:
    AfterTransition();
    break;
  case kRestart: {
    STransitionScreenData data;
    CGameScreen *game;
    data.loader = game = dynamic_cast<CGameScreen *>(screens->Find("GameScreen"));
    if (!game)
      Logger::Get().Log("Game/Screens/Generic/Game/PauseScreen.cpp", "virtual void CPauseScreen::Uninit()", 289,
                        "(eRestart) GameScreen is NULL - AARRGGGHHH!");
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

void CPauseScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == resumeButton) {
    choice = kResume;
    ClosePopup();
    return;
  }
  if (button == restartButton) {
    CGameScreen *game = dynamic_cast<CGameScreen *>(screens->Find("GameScreen"));
    if (game->isSandbox) return;
    CGameData *mode = systems->mode;
    if (mode->map == 4 || mode->map == 6) return;
    if (mode->unknown7c == 4)
      HideAllButtons(std::bind1st(std::mem_fun(&CPauseScreen::AskToPayForRestart), this));
    else
      HideAllButtons(std::bind1st(std::mem_fun(&CPauseScreen::AskToRestart), this));
    return;
  }
  if (button == videoButton) {
    if (!systems->recorder->HasRecording()) return;
    if (everyplay) {
      delete everyplay;
      everyplay = 0;
    }
    everyplay = new CEveryplayPopup(reinterpret_cast<IEveryplayOverlay *>(systems->recorder), kEveryplayTextures, 4);
    STransitionScreenData data;
    data.loader = everyplay;
    screens->Add(new CTransitionScreen(systems), &data, -1, 0);
    return;
  }
  if (button == cashButton) {
    HideAllButtons(std::bind1st(std::mem_fun(&CPauseScreen::ShowCashShop), this));
    return;
  }
  if (button == musicToggle) {
    bool on = !C_GameMusicManager::Instance()->IsOn();
    musicToggle->SetOn(on);
    C_GameMusicManager::Instance()->SetOn(on);
    return;
  }
  if (button == soundToggle) {
    bool on = !C_GameSFXManager::Instance()->IsOn();
    soundToggle->SetOn(on);
    C_GameSFXManager::Instance()->SetOn(on);
    return;
  }
  if (button == quitButton) {
    HideAllButtons(std::bind1st(std::mem_fun(&CPauseScreen::AskToQuit), this));
    return;
  }
  if (button->name == "ConfirmYes") {
    C_GameMusicManager::Instance()->Pop();
    systems->recorder->Stop();
    if (systems->mode->map == 6 && GetBloonvasion(systems)->GetCurrent()) {
      GetBloonvasion(systems)->Finish();
      reinterpret_cast<SBloonvasionProgress *>(systems->profile)->SetEndTime(CServerTime::Get()->Now());
      CTracking::Get()->Send(CTrackingEvent("BloonvasionEnd")
                                 .Add("", 0)
                                 .Add("EventID", reinterpret_cast<SBloonvasionProgress *>(systems->profile)->GetEventId())
                                 .Add("DayIndex", reinterpret_cast<SBloonvasionProgress *>(systems->profile)->day)
                                 .Add("Round", systems->rounds->round)
                                 .Add("TimePlayed", static_cast<int>(*reinterpret_cast<double *>(
                                                        reinterpret_cast<char *>(systems->mode) + 0x18))),
                             true, 0, 2);
    }
    STransitionScreenData data;
    data.screen = CreateScreen("MainMenuScreen", CScreen::Instance()->device, systems);
    screens->Add(new CTransitionScreen(systems), &data, 5, 0);
    choice = kQuit;
    ClosePopup();
    return;
  }
  if (button->name == "GenericConfirmYes") {
    systems->profile->Save(files, true, true);
    C_GameMusicManager::Instance()->Pop();
    systems->recorder->Stop();
    choice = kRestart;
    ClosePopup();
    return;
  }
  if (button->name == "BuyYes") {
    if (!systems->profile->SpendMonkeyMoney(50, "Extreme Map Retry", systems->mode->GetMapName())) {
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      popup->HideAllButtons(std::bind1st(std::mem_fun(&CPauseScreen::ShowNoMoney), this));
    } else {
      systems->profile->Save(files, true, true);
      C_GameMusicManager::Instance()->Pop();
      systems->recorder->Stop();
      choice = kRestart;
      CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
      if (popup) popup->ClosePopup();
      ClosePopup();
    }
    return;
  }
  if (button->name == "ConfirmNo" || button->name == "GenericConfirmNo" || button->name == "BuyNo") {
    return;
  }
  if (button->name == "Controls") {
    systems->profile->ToggleInputMode();
    int mode = systems->profile->GetInputMode();
    systems->profile->Save(files, true, true);
    int id = mode == 1 ? 0xb9 : mode == 2 ? 0xc65 : 0xb8;
    controlsText->SetText(loc->GetText(id, 0));
    return;
  }
  if (button == debugButton) {
    CInGameDebug *debug = dynamic_cast<CInGameDebug *>(screens->Find("InGameDebug"));
    if (debug) debug->hidden = !debug->hidden;
    return;
  }
  if (button->name == "Hints" && hintsToggle) {
    systems->profile->showsHints ^= 1;
    hintsToggle->SetOn(systems->profile->showsHints);
    return;
  }
  if (button->name == "AutoRound") {
    systems->profile->showsTips ^= 1;
    autoRoundToggle->SetOn(systems->profile->showsTips);
  }
}

void CPauseScreen::AskToPayForRestart(int) {
  SBuyPopupData data(this, false, 0x97, 2, StringHelper::Format("$%lu", 50), 0, loc->GetText(0x98, 0), false);
  Add(CreateScreen("BuyPopup", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CPauseScreen::AskToRestart(int) {
  SGenericConfirmationScreenData data(this, systems->loc->GetText(0x6f, 0), systems->loc->GetText(0x70, 0),
                                      systems->loc->GetText(0x71, 0), systems->loc->GetText(0x72, 0));
  Add(CreateScreen("GenericConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CPauseScreen::ShowCashShop(int) {
  SShopPopUpData data;
  data.colour = kColourShop;
  data.kind = 2;
  data.unknown114 = false;
  Add(CreateScreen("ShopPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  input->Reset();
}

void CPauseScreen::AskToQuit(int) {
  CGameData *mode = systems->mode;
  CGameScreen *game = dynamic_cast<CGameScreen *>(screens->Find("GameScreen"));
  int text, title;
  if (game->isSandbox) {
    text = 0x69;
    title = 0x6a;
  } else if (!game->unknown4c4 && game->CanRestartFromSave() && (!mode || mode->map != 6)) {
    text = 99;
    title = 100;
  } else {
    text = 0x65;
    title = 0x66;
  }
  SConfirmationScreenData data(this, systems->loc->GetText(text, 0), systems->loc->GetText(title, 0));
  Add(CreateScreen("ConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
}

void CPauseScreen::ShowNoMoney(int) { ShowNotEnoughMoney(this, this, false); }

void CPauseScreen::OnChildScreen(const std::string &name, bool opens) {
  if (popupState == 4 || opens) return;
  if (name == "InfoBoxPopUp" || name == "ConfirmationScreen") {
    CPopupScreenBase *popup = dynamic_cast<CPopupScreenBase *>(Find("BuyPopup"));
    if (popup && popup->state == ACTIVE) popup->ShowAllButtons();
  }
  if (children.size() < 2) ShowAllButtons();
}
