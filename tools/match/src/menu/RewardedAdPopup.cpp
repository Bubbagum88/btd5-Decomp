// Plays a video ad and waits for its end. CRewardedAdPopup, CAdWillNotShow and ITransitionLoader are in the binary, the
// other names are ours. The screen between two screens draws it, the class only answers when it may go on.
// MATCH 0x702b24 _GLOBAL__sub_I_RewardedAdPopup.cpp
// MATCH 0x7031b0 _ZN16CRewardedAdPopupC2EP19CGameSystemPointersRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEESA_SA_
// MATCH 0x7032b4 _ZN16CRewardedAdPopupD2Ev
// MATCH 0x703340 _ZThn8_N16CRewardedAdPopupD1Ev
// MATCH 0x7033cc _ZN16CRewardedAdPopupD0Ev
// MATCH 0x703468 _ZThn8_N16CRewardedAdPopupD0Ev
// MATCH 0x703504 _ZN16CRewardedAdPopup9HasLoadedEv
// MATCH 0x703514 _ZN16CRewardedAdPopup16OnTransitionDoneEv
// MATCH 0x703520 _ZN16CRewardedAdPopup6UpdateERKf
// MATCH 0x703880 _ZN16CRewardedAdPopup8TellNoAdEv
// MATCH 0x703d3c _ZN16CRewardedAdPopup4ShowEv
// MATCH 0x7041cc _ZN16CRewardedAdPopup6DeleteEv
// MATCH 0x7041d8 _ZN16CRewardedAdPopup11OnAdStartedEv
// MATCH 0x7041f0 _ZThn8_N16CRewardedAdPopup11OnAdStartedEv
// MATCH 0x704208 _ZN16CRewardedAdPopup9OnAdEndedEbi
// MATCH 0x704658 _ZThn8_N16CRewardedAdPopup9OnAdEndedEbi
// MATCH 0x704660 _ZN16CRewardedAdPopup9OnAdReadyEv
// MATCH 0x704674 _ZThn8_N16CRewardedAdPopup9OnAdReadyEv
// MATCH 0x70468c _ZN16CRewardedAdPopup6OnNoAdEv
// MATCH 0x7046bc _ZThn8_N16CRewardedAdPopup6OnNoAdEv
// MATCH 0x7046ec _ZN16CRewardedAdPopup10OnAdFailedEv
// MATCH 0x7046f8 _ZThn8_N16CRewardedAdPopup10OnAdFailedEv
// MATCH 0x704704 _ZN16CRewardedAdPopup4OpenEP19CGameSystemPointersRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEESA_SA_
// MATCH 0x7047f8 _ZN17ITransitionLoaderD2Ev
// MATCH 0x7047fc _ZN17ITransitionLoaderD0Ev
// MATCH 0x704800 _ZN14CAdWillNotShowD2Ev
// MATCH 0x704840 _ZN14CAdWillNotShowD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../coop/alert_screen.h"
#include "../event/analytics.h"
#include "../hud/bloons_screen.h"
#include "../hud/input.h"
#include "../hud/screen.h"
#include "../hud/systems.h"
#include "ads.h"

class ITransitionLoader {
public:
  virtual ~ITransitionLoader() {}
  virtual bool HasLoaded() = 0;
  virtual bool IsReady() { return true; }
  virtual void Update(const float &dt) {}
  virtual void Delete() {}
  virtual void OnTransitionDone() = 0;
};
struct STransitionScreenData : public IScreenData {
  STransitionScreenData() : screen(0), data(0), time(6.0f), loader(0), unknown2c(false), unknown30(-1.0f), unknown34(true), unknown38(0) {}
  CBaseScreen *screen;                             // +0x8, the one to show
  IScreenData *data;                               // +0x10, for it
  float time;                                      // +0x18
  ITransitionLoader *loader;                       // +0x20
  int unknown28;
  bool unknown2c;
  float unknown30;
  bool unknown34;
  int unknown38;
};
class CTransitionScreen : public CBaseScreen {
public:
  CTransitionScreen(CGameSystemPointers *systems);  // 0x6f65bc
  char pad158[0x1f0 - 0x158];
};

class CRewardedAdPopup : public ITransitionLoader, public IAdListener {
public:
  enum EState { WAITS_FOR_SCREEN, STARTS, LOADS, FAILED, NO_AD, SHOWS, STARTED, DONE };

  CRewardedAdPopup(CGameSystemPointers *s, const tRewardTypeKey &k, const std::string &r, const std::string &a);
  virtual ~CRewardedAdPopup();
  virtual bool HasLoaded();
  virtual void OnTransitionDone();
  virtual void Update(const float &dt);
  virtual void Delete();
  virtual void OnAdStarted();
  virtual void OnAdEnded(bool completed, int format);
  virtual void OnAdReady();
  virtual void OnNoAd();
  virtual void OnAdFailed();
  static void Open(CGameSystemPointers *systems, const tRewardTypeKey &key, const std::string &reward, const std::string &action);

private:
  void SetState(EState s) {
    state = s;
    time = 0;
  }
  void TellNoAd();
  void Show();

  EState state;                                    // +0x18
  float time;                                      // +0x1c, in this state
  CGameSystemPointers *systems;
  tRewardTypeKey key;                              // +0x28
  std::string reward;                              // +0x40
  std::string action;                              // +0x58
  static CRewardedAdPopup *instance;               // 0xbd3d40
};

CRewardedAdPopup *CRewardedAdPopup::instance = 0;

CRewardedAdPopup::CRewardedAdPopup(CGameSystemPointers *s, const tRewardTypeKey &k, const std::string &r, const std::string &a)
    : IAdListener(s->ads), state(WAITS_FOR_SCREEN), time(0), systems(s), key(k), reward(r), action(a) {}

CRewardedAdPopup::~CRewardedAdPopup() { instance = 0; }

bool CRewardedAdPopup::HasLoaded() { return state == DONE; }

void CRewardedAdPopup::OnTransitionDone() { state = STARTS; }

void CRewardedAdPopup::Update(const float &dt) {
  time += dt;
  bool touch = systems->input->IsTouch(0, 2);
  if (time > 10.0f && (state == LOADS || state == SHOWS || (touch && state == STARTED))) {
    TellNoAd();
    SetState(DONE);
    return;
  }
  if (state == STARTS) {
    if (systems->ads->CanShowAds(key)) {
      Show();
    } else {
      SetState(LOADS);
      if (!systems->ads->FetchAds(key, reward)) OnNoAd();
    }
  }
  if (state == FAILED) {
    if (key != "interstitial") {
      SAlertScreenData data;
      data.title = "AN ERROR HAS OCCURRED";
      data.text = "Please check your internet connection, and try again.";
      systems->screens->Add(CreateScreen("AlertScreen", CScreen::Instance()->device, systems), &data, -10, 0);
    }
  } else if (state == NO_AD) {
    if (key == "monkeymoney") {
      SAlertScreenData data;
      data.title = "NO VIDEOS AVAILABLE";
      data.text = "Please try again later.";
      systems->screens->Add(CreateScreen("AlertScreen", CScreen::Instance()->device, systems), &data, -10, 0);
    }
  } else {
    return;
  }
  TellNoAd();
  SetState(DONE);
}

void CRewardedAdPopup::TellNoAd() {
  systems->events->Post(new CAdWillNotShow(key, reward));
  CTracking::Get()->Send(CTrackingEvent("videoWatchEnd")
                             << "completed" << 0 << "video_provider" << systems->ads->GetProvider() << "reward_type"
                             << reward.c_str() << "reward_amount" << 0,
                         true, false, 2);
}

void CRewardedAdPopup::Show() {
  SetState(SHOWS);
  if (!systems->ads->ShowAds(key, reward)) {
    OnAdFailed();
    return;
  }
  CTracking::Get()->Send(CTrackingEvent("videoWatchStart")
                             << "video_provider" << systems->ads->GetProvider() << "action" << action.c_str() << "reward_type"
                             << reward.c_str(),
                         true, false, 2);
}

void CRewardedAdPopup::Delete() { delete this; }

void CRewardedAdPopup::OnAdStarted() {
  if (state == SHOWS) SetState(STARTED);
}

void CRewardedAdPopup::OnAdEnded(bool completed, int format) {
  if (state != FAILED) SetState(DONE);
  if (key == "interstitial") {
    CTracking::Get()->Send(CTrackingEvent("videoWatchEnd")
                               << "completed" << !completed << "video_provider" << systems->ads->GetProvider() << "reward_type"
                               << reward.c_str() << "reward_amount" << 0,
                           true, false, 2);
  }
}

void CRewardedAdPopup::OnAdReady() {
  if (state == LOADS) Show();
}

void CRewardedAdPopup::OnNoAd() {
  if (state == NO_AD || state == STARTED || state == DONE) return;
  SetState(NO_AD);
}

void CRewardedAdPopup::OnAdFailed() { SetState(FAILED); }

void CRewardedAdPopup::Open(CGameSystemPointers *systems, const tRewardTypeKey &key, const std::string &reward,
                            const std::string &action) {
  if (instance) return;
  instance = new CRewardedAdPopup(systems, key, reward, action);
  STransitionScreenData data;
  data.screen = 0;
  data.loader = instance;
  systems->screens->Add(new CTransitionScreen(systems), &data, -20, 0);
}
