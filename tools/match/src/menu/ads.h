// The shop of video ads: one manager, one interface per provider and kind of reward, and whoever wants to know how an ad
// went. Class names and the EAdState, EConsent, EAudience names are in the binary (C_AdManager, C_AdInterface, IAdListener, tRewardTypeKey, sCurrencyData,
// sAdProviderData, sAdPrivacyData), the member names are ours.
#pragma once
#include <deque>
#include <map>
#include <string>
#include <vector>
#define JSON_SPIRIT_MVALUE_ENABLED
#include <json_spirit_value.h>
#include "../hud/events.h"

class JSON_PropertyReader;
typedef std::string tRewardTypeKey;                // "monkeymoney", "interstitial"

enum EAdFormat { kNonRewarded, kRewarded, kOfferwall };
enum EAdState { ADSTATE_NULL, ADSTATE_INIT, ADSTATE_FETCHING, ADSTATE_NOFILL, ADSTATE_ADREADY, ADSTATE_PLAYING };
enum EConsent { CONSENT_UNKNOWN, CONSENT_DENIED, CONSENT_GIVEN };
enum EAudience { ADS_GAMEAUDIENCE_CHILDREN, ADS_GAMEAUDIENCE_MIXED, ADS_GAMEAUDIENCE_ADULT };

struct sCurrencyData {
  tRewardTypeKey key;
  std::string unknown18;
  int format;                                      // +0x30, an EAdFormat
};
struct sAdProviderData {
  std::string name, appID, adID;
};
struct sAdPrivacyData {
  sAdPrivacyData() : consent(CONSENT_DENIED), audience(ADS_GAMEAUDIENCE_CHILDREN), coppa(true), unknown9(false) {}
  int consent;                                     // an EConsent, which is which is a guess
  int audience;                                    // +0x4, an EAudience
  bool coppa;                                      // +0x8
  bool unknown9;
};

class CAdWillNotShow : public IEvent {
public:
  CAdWillNotShow(const tRewardTypeKey &k, std::string r) : key(k), reward(r), unknown38(true) {}
  tRewardTypeKey key;
  std::string reward;                              // +0x20
  bool unknown38;
};
class CAdEndedEvent : public IEvent {
public:
  CAdEndedEvent(bool c, int f) : completed(c), format(f) {}
  bool completed;                                  // +0x8
  int format;
};
class CAdRewardEvent : public IEvent {
public:
  CAdRewardEvent(const tRewardTypeKey &k, std::string r, int a) : key(k), reward(r), amount(a), unknown3c(0) {}
  tRewardTypeKey key;
  std::string reward;                              // +0x20
  int amount;                                      // +0x38
  int unknown3c;
};

class C_AdManager;
class IAdListener {
public:
  IAdListener(C_AdManager *m);                     // 0x7475d4
  virtual ~IAdListener();                          // 0x747618
  virtual void OnAdStarted() {}
  virtual void OnAdEnded(bool completed, int format) {}
  virtual void OnAdReady() {}
  virtual void OnNoAd() {}
  virtual void OnAdFailed() {}
  virtual void OnReward(const tRewardTypeKey &key, int amount) {}  // 0x416128
  void Listen(C_AdManager *m);                     // 0x7475fc
  C_AdManager *manager;
};

class C_AdInterface {
public:
  C_AdInterface(C_AdManager *m, const std::string &p, const sCurrencyData &c);  // 0x746f38
  virtual ~C_AdInterface();                        // 0x746fdc
  virtual bool IsReady() { return ready; }
  virtual void vf3() {}
  virtual void OnPause() {}
  virtual void OnResume() {}
  virtual void vf6() {}
  virtual void _FetchAds(const tRewardTypeKey &reward) {}
  virtual bool ShowNonRewarded() = 0;
  virtual bool ShowRewarded(const tRewardTypeKey &reward) = 0;
  virtual bool ShowOfferwall() { return false; }
  virtual void ShowTestSuite() {}
  virtual void Update(float dt) {}

  void OnInitialised();                            // 0x747064
  void OnStarted();                                // 0x747074
  void OnEnded(bool completed);                    // 0x7470bc
  void OnLoading();                                // 0x747170
  void OnLoaded();                                 // 0x747188
  void OnNotLoaded();                              // 0x7471e0
  void OnShowFailed();                             // 0x7473e0
  void OnRewarded(int amount);                     // 0x747420

  const std::string &GetProvider() const { return provider; }
  tRewardTypeKey GetKey() const { return key; }
  std::string GetReward() const { return reward; }
  int GetState() const { return state; }
  bool CanFetch() const { return state == ADSTATE_INIT || state == ADSTATE_NOFILL; }
  bool ShowAds(const tRewardTypeKey &reward);
  std::string GetPlacement(const tRewardTypeKey &reward) const {
    std::string placement = defaultPlacement;
    std::map<std::string, std::string>::const_iterator i = placements.find(reward);
    if (i != placements.end()) placement = i->second;
    return placement;
  }
  bool Fetch(const tRewardTypeKey &reward, float next) {
    if ((state == ADSTATE_NOFILL || state == ADSTATE_INIT) && wait <= 0) {
      _FetchAds(reward);
      wait = next;
      return true;
    }
    return false;
  }

  std::string provider;                            // +0x8
  bool ready;                                      // +0x20
  int format;                                      // +0x24
  tRewardTypeKey key;                              // +0x28
  float wait;                                      // +0x40, seconds until the next fetch
  C_AdManager *manager;                            // +0x48
  tRewardTypeKey reward;                           // +0x50, of the ad on the screen
  std::string defaultPlacement;                    // +0x68
  std::map<std::string, std::string> placements;   // +0x80, by the kind of reward
  int state;                                       // +0x98, an EAdState
  int fetches, loads, ends;                        // +0x9c
  int rewards;                                     // +0xa8
};

// Posted when the player answered what may be stored about them.
class CConsentRequestComplete : public IEvent {};
struct SConsent {
  std::string id;
  bool given;                                      // +0x18
  std::string unknown20, unknown38;
};
class CConsentManager {
public:
  SConsent Get(const std::string &id) const;       // 0x748664
  char pad0[0x28];
  std::map<std::string, SConsent> consents;        // +0x28
};

class C_AdManager : public CObserver<CConsentRequestComplete> {
public:
  // Providers that may be used.
  enum { IRON_SOURCE = 0x10, TAPJOY = 0x20 };

  C_AdManager(class IConnectionInfo *c, CEventManager *e);  // 0x747834
  virtual ~C_AdManager();                          // 0x7478b4
  virtual void On(CConsentRequestComplete *event, bool *stop);  // 0x748524

  void AddListener(IAdListener *l);                // 0x747724
  void RemoveListener(IAdListener *l) {
    for (std::vector<IAdListener *>::iterator i = listeners.begin(); i != listeners.end();) {
      if (*i == l)
        i = listeners.erase(i);
      else
        ++i;
    }
  }
  void Update(float dt);                           // 0x747cf8
  bool FetchAds(const tRewardTypeKey &key, const tRewardTypeKey &reward);  // 0x747f94
  bool CanShowAds(const tRewardTypeKey &key);      // 0x748164
  bool ShowAds(const tRewardTypeKey &key, const tRewardTypeKey &reward);   // 0x748234
  void OnPause();                                  // 0x748378
  void OnResume();                                 // 0x748414
  void Setup(const std::string &id, class CGameSystemPointers *systems, int allowed);  // 0x7484b0
  void AddCurrency(const sCurrencyData &c);        // 0x748730
  C_AdInterface *AddAdSystem(const sCurrencyData &c, sAdProviderData &p);  // 0x7487bc
  void Load(json_spirit::mObject &settings, const std::string &user, sAdPrivacyData privacy);  // 0x7491f4
  const sAdPrivacyData &GetPrivacy() const { return privacy; }
  bool IsUnknownF5() const;                        // 0x749a18

  void OnAdStarted() {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdStarted();
  }
  void OnAdEnded(bool completed, int format) {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdEnded(completed, format);
    events->Post(new CAdEndedEvent(completed, format));
  }
  void OnAdReady() {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdReady();
  }
  void OnNoAd(C_AdInterface *from);                // 0x747204
  void OnAdFailed() {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdFailed();
  }
  void OnReward(const tRewardTypeKey &key, std::string reward, int amount);  // 0x7474a4
  std::string GetProvider() const { return provider; }

private:
  void ReadProvider(JSON_PropertyReader &json, const sCurrencyData &c, bool coppa);  // 0x748b80

  std::string provider;                            // +0x10, of the last ad
  std::vector<IAdListener *> listeners;            // +0x28
  typedef std::map<tRewardTypeKey, std::vector<C_AdInterface *> > Interfaces;
  Interfaces interfaces;                           // +0x40
  std::string unknown58;
  std::vector<sCurrencyData> currencies;           // +0x70
  class IConnectionInfo *connection;               // +0x88
  std::deque<tRewardTypeKey> waiting;              // +0x90, no ad of these kinds is loaded yet
  float retry;                                     // +0xc0, seconds until the next of them is tried
  std::string id;                                  // +0xc8
  void *unknowne0;                                 // systems +0x98
  CEventManager *events;                           // +0xe8
  int allowed;                                     // +0xf0, providers
  bool fetchOnLoad;                                // +0xf4
  bool unknownf5;
  CConsentManager *consents;                       // +0xf8
  sAdPrivacyData privacy;                          // +0x100
  std::string unknown110;
};
