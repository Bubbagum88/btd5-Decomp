// CDGSplashScreen: the logo at the start. Loads the textures, bloons and towers behind it, then shows the main menu.
// MATCH 0x70116c _GLOBAL__sub_I_SplashScreen.cpp
// MATCH 0x701cf4 _ZN15CDGSplashScreenC2EP19CGameSystemPointers
// MATCH 0x701dac _ZN15CDGSplashScreen10LoadAssetsEv
// MATCH 0x701e88 _ZN15CDGSplashScreen4InitEP11IScreenData
// MATCH 0x702020 _ZN15CDGSplashScreen6UninitEv
// MATCH 0x702064 _ZN15CDGSplashScreen4ShowEv
// MATCH 0x70208c _ZN15CDGSplashScreen4DrawEv
// MATCH 0x7020b4 _ZN15CDGSplashScreen11UpdateInputERKf
// MATCH 0x7020b8 _ZN15CDGSplashScreen6UpdateERKf
// MATCH 0x7023ec _ZN15CDGSplashScreen12LoadTexturesEv
// MATCH 0x702500 _ZN15CDGSplashScreen10LoadTowersEv
// MATCH 0x7025b0 _ZN15CDGSplashScreen9OnRefreshEv
// MATCH 0x7025b4 _ZN15CDGSplashScreenD0Ev
// MATCH 0x70264c _ZN19SMainMenuScreenDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../hud/input.h"
#include "../hud/animation_system.h"
#include "../hud/bloons_screen.h"
#include "../hud/local_timer.h"
#include "../hud/screen.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "menu_systems.h"

struct CFilePolicy { char pad0[0x38]; };
class CBaseFileIO {
public:
  bool FileExists(const std::string &path, const CFilePolicy &policy);  // 0x7598e8
  char pad0[0x20];
  CFilePolicy assetPath;                           // +0x20
};
// Multipliers of the running events.
class CMultipliers {
public:
  static CMultipliers *Get();                      // 0x435530
  void Refresh();
};
class CMainMenuScreen {
public:
  static std::string GetMenuSheet();               // 0x67b700, with "_christmas" then
  static std::string GetIntroSheet();              // 0x67b768
};
struct SMainMenuScreenData : public IScreenData {
  SMainMenuScreenData(bool f) : isFirst(f) {}
  bool isFirst;                                    // right after the start of the app
};

class CDGSplashScreen : public CBloonsBaseScreen {
public:
  CDGSplashScreen(CGameSystemPointers *s);         // 0x701cf4
  virtual void LoadAssets();                       // 0x701dac
  virtual void Init(IScreenData *data);            // 0x701e88
  virtual void Uninit();                           // 0x702020
  virtual void Show();                             // 0x702064
  virtual void OnRefresh() { CBaseScreen::OnRefresh(); }  // 0x7025b0
  virtual void Update(const float &dt);            // 0x7020b8
  virtual void UpdateInput(const float &dt);       // 0x7020b4
  virtual void Draw();                             // 0x70208c

private:
  enum EState { BLACK, LOADS_TEXTURES, STARTS, PLAYS, LOADS_TOWERS, WAITS, SHOWS_MENU };
  void LoadTextures();                             // 0x7023ec
  void LoadTowers();                               // 0x702500

  int state;                                       // +0x188
  float time;                                      // +0x18c
  int frames;                                      // +0x190
  CCompoundSprite *logo;                           // +0x198
  CSprite *unknown1a0;                             // never made
  bool isDone;                                     // +0x1a8
};

CDGSplashScreen::CDGSplashScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("DGSplashScreen", s), state(BLACK), frames(0), logo(0), unknown1a0(0), isDone(false) {}

void CDGSplashScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::TEXTURE, "kiwi_splash");
  StartUsingAsset(CAssetBag::TEXTURE, CMainMenuScreen::GetMenuSheet());
  StartUsingAsset(CAssetBag::TEXTURE, CMainMenuScreen::GetIntroSheet());
}

void CDGSplashScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  std::string folder = "Assets/JSON/ScreenDefinitions/NinjaSplashScreen/";
  logo = new CCompoundSprite(Vec2(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2),
                             textures->GetCompoundSprite(folder, "ninja_splash.json", true), 0);
  logo->UpdateMatrix(false);
  C_GameSFXManager::Instance()->Setup(systems);
  C_GameSFXManager::Instance()->SetGroup(0, true);
  C_GameSFXManager::Instance()->SetGroup(1, true);
  state = BLACK;
  time = 0;
}

void CDGSplashScreen::Uninit() {
  CBaseScreen::Uninit();
  if (logo) {
    delete logo;
    logo = 0;
  }
  if (unknown1a0) {
    delete unknown1a0;
    unknown1a0 = 0;
  }
}

void CDGSplashScreen::Show() {
  CBaseScreen::Show();
  logo->timeline->PlayToEnd(true);
  time = 0;
}

void CDGSplashScreen::Draw() {
  if (logo && frames == 0) logo->Draw(true);
}

void CDGSplashScreen::UpdateInput(const float &dt) {}

void CDGSplashScreen::Update(const float &dt) {
  logo->MoveTo(Vec2(CScreen::Instance()->width, CScreen::Instance()->height) * 0.5f);
  SNoTime step = reinterpret_cast<const SNoTime &>(dt);
  static bool started = false;
  if (!started) {
    started = true;
    step.seconds = 0;
  }
  if (logo) logo->Update(step.seconds);
  switch (state) {
  case BLACK:
    time += step.seconds;
    if (time >= 0.5f) state = LOADS_TEXTURES;
    break;
  case LOADS_TEXTURES:
    LoadTextures();
    state = STARTS;
    break;
  case STARTS:
    state = PLAYS;
    logo->timeline->GoTo(logo->timeline->length - 0.0001f);
    break;
  case PLAYS: {
    static bool hasPlayed = false;
    if (logo->timeline->state == CAnimationSystem::STOPPED) {
      state = LOADS_TOWERS;
      time = 0;
    } else if (!hasPlayed && logo->timeline->time > 0.8f) {
      hasPlayed = true;
      int sound = C_GameSFXManager::Instance()->Find("SCHWING");
      C_GameSFXManager::Instance()->Play(sound);
    }
    break;
  }
  case LOADS_TOWERS:
    LoadTowers();
    state = WAITS;
    break;
  case WAITS: state = SHOWS_MENU; break;
  case SHOWS_MENU:
    if (time > 0.5f && frames++ >= 3 && !isDone) {
      isDone = true;
      SMainMenuScreenData data(true);
      screens->Add(CreateScreen("MainMenuScreen", CScreen::Instance()->device, systems), &data, 5, 1);
    }
    time += step.seconds;
    break;
  }
}

void CDGSplashScreen::LoadTextures() {
  std::string file = "Assets/Textures/FullSpriteInfo.xml";
  systems->textures->LoadTextureXMLFile(file, false);
  file = "Assets/Textures/ExtraSpriteInfo.xml";
  if (systems->files->FileExists(file, reinterpret_cast<CBaseFileIO *>(files)->assetPath)) systems->textures->LoadTextureXMLFile(file, false);
  systems->bloonFactory->LoadAll();
  systems->buildings->LoadAll();
  CMultipliers::Get()->Refresh();
  systems->input->Load(systems->textures);
}

void CDGSplashScreen::LoadTowers() {
  systems->towerFactory->LoadAll();
  systems->towerFactory->StartCaching();
  C_GameMusicManager::Instance()->Setup(systems);
  C_GameMusicManager::Instance()->Play("main.mp3");
  CTipManager::Instance()->Setup(systems);
  CTipManager::Instance()->Load();
}
