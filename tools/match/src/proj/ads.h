// Advertisements. C_AdInterface, C_AdManager (AddAdSystem, ShowAds), IAdListener, tRewardTypeKey, sCurrencyData,
// sAdProviderData, sAdPrivacyData, _FetchAds and ShowTestSuite are in the binary; the other names are ours.
#pragma once
#include <deque>
#include <map>
#include <string>
#include <vector>
#include "events.h"
#include "json_reader.h"

class C_AdInterface;
class C_AdManager;

typedef std::string tRewardTypeKey;

enum EAdFormat { AD_INTERSTITIAL, AD_REWARDED, AD_OFFERWALL };

// What an advertisement pays with.
struct sCurrencyData {
  std::string name;
  std::string unknown18;
  int format;                     // +0x30, EAdFormat
};

struct sAdProviderData {
  std::string name;               // "IronSource" or "Tapjoy"
  std::string appID;              // +0x18
  std::string adID;               // +0x30
};

class IAdListener {
public:
  IAdListener(C_AdManager *manager);                                       // 0x7475d4
  virtual ~IAdListener();                                                  // 0x747618
  virtual void OnAdShown() {}
  virtual void OnAdEnded(bool finished, int format) {}
  virtual void OnAdLoaded() {}
  virtual void OnAdFailed() {}
  virtual void OnAdClicked() {}
  virtual void OnAdReward(const std::string &currency, int amount) {}
  void SetAdManager(C_AdManager *manager);                                 // 0x7475fc

private:
  C_AdManager *adManager;         // +0x8, not set when there is none
};

class CAdEndedEvent : public IEvent {
public:
  CAdEndedEvent(bool f, int k) : finished(f), format(k) {}
  bool finished;
  int format;
};

class CAdRewardEvent : public IEvent {
public:
  CAdRewardEvent(const std::string &c, std::string k, int a) : currency(c), key(k), amount(a), unknown3c(0) {}
  std::string currency;           // +0x8
  std::string key;                // +0x20
  int amount;                     // +0x38
  int unknown3c;
};

class CConsentRequestComplete : public IEvent {};

// One source of advertisements for one currency.
class C_AdInterface {
public:
  enum EState { ADSTATE_NULL, INIT, FETCHING, NOFILL, ADREADY, PLAYING };

  C_AdInterface(C_AdManager *manager, const std::string &name, const sCurrencyData &currency);  // 0x746f38
  virtual ~C_AdInterface();                                                // 0x746fdc
  virtual bool IsReady() { return ready; }
  virtual void Unknown18() {}
  virtual void OnPause() {}
  virtual void OnResume() {}
  virtual void ShowTestSuite() {}
  virtual void _FetchAds(const tRewardTypeKey &key) {}
  virtual bool ShowInterstitial() = 0;
  virtual bool ShowRewarded(const tRewardTypeKey &key) = 0;
  virtual bool ShowOfferwall() { return false; }
  virtual void Unknown58() {}
  virtual void Update(float dt) {}

  void OnReady();                                                          // 0x747064
  void OnShown();                                                          // 0x747074
  void OnEnded(bool finished);                                             // 0x7470bc
  void OnLoading();                                                        // 0x747170
  void OnLoaded();                                                         // 0x747188
  void OnFailed();                                                         // 0x7471e0
  void OnClicked();                                                        // 0x7473e0
  void OnReward(int amount);                                               // 0x747420

  bool CanLoad() const { return state == INIT || state == NOFILL; }
  bool ShowAds(const tRewardTypeKey &key);
  void Tick(float dt) {
    wait -= dt;
    Update(dt);
  }
  bool TryLoad(const tRewardTypeKey &key, int network) {
    if (state != INIT && state != NOFILL) return false;
    if (wait <= 0) {
      _FetchAds(key);
      wait = network == 1 ? 20.0f : 40.0f;
      return true;
    }
    return false;
  }
  std::string GetCurrency() const { return currency; }

  static const std::string kStateNames[];

  std::string name;               // +0x8
  bool ready;                     // +0x20
  int format;                     // +0x24, EAdFormat
  std::string currency;           // +0x28
  float wait;                     // +0x40, seconds until it can load again
  C_AdManager *manager;           // +0x48
  std::string key;                // +0x50, what is being shown
  std::string defaultPlacement;   // +0x68
  std::map<std::string, std::string> placements;  // +0x80, our names to theirs
  EState state;                   // +0x98
  int requests;                   // +0x9c
  int loads;                      // +0xa0
  int shows;                      // +0xa4
  int rewards;                    // +0xa8
};

// What the player allowed, by service.
struct SConsent {
  SConsent() : id(""), given(false), name(""), unknown38("") {}
  std::string id;
  bool given;                     // +0x18
  std::string name;               // +0x20
  std::string unknown38;
};
class CConsentManager {
public:
  SConsent Find(std::string id) {                                          // 0x748664
    std::map<std::string, SConsent>::iterator i = services.find(id);
    if (i != services.end()) return i->second;
    return SConsent();
  }
  char pad0[0x28];
  std::map<std::string, SConsent> services;
};

enum EConsent { CONSENT_UNKNOWN, CONSENT_DENIED, CONSENT_GIVEN };
enum EAudience { ADS_GAMEAUDIENCE_CHILDREN, ADS_GAMEAUDIENCE_MIXED, ADS_GAMEAUDIENCE_ADULT };

// How the advertisements have to be chosen for this player.
struct sAdPrivacyData {
  sAdPrivacyData() : consent(CONSENT_DENIED), audience(ADS_GAMEAUDIENCE_CHILDREN), coppa(true), isTest(false) {}
  EConsent consent;
  EAudience audience;
  bool coppa;                     // +0x8, a child
  bool isTest;                    // the name is a guess
};

struct IBasePointers {
  char pad0[0x98];
  void *unknown98;
  char pada0[0xc0 - 0xa0];
  CEventManager *events;          // +0xc0
};

class CAdPlatform {
public:
  virtual ~CAdPlatform();
#define V(n) virtual void vf##n();
  V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16)
#undef V
  virtual int GetNetwork();       // 1 on wifi
};

class C_AdManager : public CObserver<CConsentRequestComplete> {
public:
  enum { IRON_SOURCE = 0x10, TAPJOY = 0x20 };

  C_AdManager(CAdPlatform *app, CEventManager *events);                    // 0x747834
  virtual ~C_AdManager();                                                  // 0x7478b4
  virtual void On(CConsentRequestComplete *event, bool *stop);             // 0x748524

  void Setup(const std::string &name, IBasePointers *systems, unsigned services);  // 0x7484b0
  void Configure(const json_spirit::mObject &config, std::string version, sAdPrivacyData privacy);  // 0x7491f4
  void SetVersion(std::string version) {}
  void AddCurrency(const sCurrencyData &currency);                         // 0x748730
  C_AdInterface *AddAdSystem(const sCurrencyData &currency, sAdProviderData &provider);  // 0x7487bc
  void AddProvider(JSON_PropertyReader &reader, const sCurrencyData &currency, bool coppa);  // 0x748b80
  void Update(float dt);                                                   // 0x747cf8
  bool Load(const tRewardTypeKey &currency, const tRewardTypeKey &key);    // 0x747f94
  bool IsLoaded(const tRewardTypeKey &currency);                           // 0x748164
  bool ShowAds(const tRewardTypeKey &currency, const tRewardTypeKey &key);  // 0x748234
  void OnPause();                                                          // 0x748378
  void OnResume();                                                         // 0x748414
  bool Unknownf5() const;                                                  // 0x749a18

  void AddListener(IAdListener *listener);                                 // 0x747724
  void RemoveListener(IAdListener *listener) {
    for (std::vector<IAdListener *>::iterator i = listeners.begin(); i != listeners.end();) {
      if (*i == listener)
        i = listeners.erase(i);
      else
        ++i;
    }
  }
  void OnShown() {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdShown();
  }
  void OnEnded(bool finished, int format) {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i)
      (*i)->OnAdEnded(finished, format);
    events->Post(new CAdEndedEvent(finished, format));
  }
  void OnLoaded() {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdLoaded();
  }
  void OnFailed(C_AdInterface *ad);                                        // 0x747204
  void OnClicked() {
    for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdClicked();
  }
  void OnReward(const std::string &currency, std::string key, int amount);  // 0x7474a4

  static const std::string kConsentNames[], kAudienceNames[];

  typedef std::map<tRewardTypeKey, std::vector<C_AdInterface *> > tAds;

  std::string lastShown;                    // +0x10
  std::vector<IAdListener *> listeners;     // +0x28
  tAds ads;                                 // +0x40, by currency
  std::string unknown58;
  std::vector<sCurrencyData> currencies;    // +0x70
  CAdPlatform *app;                         // +0x88
  std::deque<std::string> toLoad;           // +0x90, currencies
  float wait;                               // +0xc0
  std::string name;                         // +0xc8
  void *unknowne0;
  CEventManager *events;                    // +0xe8
  unsigned services;                        // +0xf0
  bool fetchOnLoad;                         // +0xf4
  bool unknownf5;
  CConsentManager *consent;                 // +0xf8
  sAdPrivacyData privacy;                       // +0x100
  std::string unknown110;
};
