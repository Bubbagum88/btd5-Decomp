// BTD5
// MATCH 0x746174 __cxx_global_array_dtor
// MATCH 0x746298 __cxx_global_array_dtor.25
// MATCH 0x7463bc __cxx_global_array_dtor.45
// MATCH 0x746648 __cxx_global_array_dtor.54
// MATCH 0x746724 __cxx_global_array_dtor.59
// MATCH 0x746794 __cxx_global_array_dtor.64
// MATCH 0x36c47c _ZN30JSON_IncompatibleTypeExceptionD0Ev
// MATCH 0x36c4b4 _ZN22JSON_PropertyExceptionD0Ev
// MATCH 0x416118 _ZN11IAdListener9OnAdEndedEbi
// MATCH 0x41611c _ZN11IAdListener10OnAdLoadedEv
// MATCH 0x416120 _ZN11IAdListener10OnAdFailedEv
// MATCH 0x416124 _ZN11IAdListener11OnAdClickedEv
// MATCH 0x416128 _ZN11IAdListener10OnAdRewardERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi
// Advertisements: the list of sources for each currency, loading them ahead and telling the game what was shown.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <algorithm>
#include <string>
#define OBSERVER_FILE "./Events/Observer.h"
#include "ads.h"
#include "analytics.h"
#include "assert_reporter.h"
#include "iron_source.h"
#include "string_helper.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "json_read.h"

#define AD_FILE "AdServer/AdInterface.cpp"

// What the log called them; nothing in this build prints them.
const std::string C_AdInterface::kStateNames[] = {"ADSTATE_NULL", "ADSTATE_INIT", "ADSTATE_FETCHING", "ADSTATE_NOFILL", "ADSTATE_ADREADY", "ADSTATE_PLAYING"};
const std::string C_AdManager::kConsentNames[] = {"CONSENT_UNKNOWN", "CONSENT_DENIED", "CONSENT_GIVEN"};
const std::string C_AdManager::kAudienceNames[] = {"ADS_GAMEAUDIENCE_CHILDREN", "ADS_GAMEAUDIENCE_MIXED", "ADS_GAMEAUDIENCE_ADULT"};

C_AdInterface::C_AdInterface(C_AdManager *m, const std::string &n, const sCurrencyData &c)
    : name(n), ready(false), format(c.format), currency(c.name), wait(0), manager(m), state(ADSTATE_NULL), requests(0), loads(0), shows(0),
      rewards(0) {}

C_AdInterface::~C_AdInterface() {}

void C_AdInterface::OnReady() {
  ready = true;
  state = INIT;
}

void C_AdInterface::OnShown() {
  state = PLAYING;
  if (manager) manager->OnShown();
}

void C_AdInterface::OnEnded(bool finished) {
  ++shows;
  if (state == PLAYING) state = INIT;
  if (manager) manager->OnEnded(finished, format);
}

void C_AdInterface::OnLoading() {
  if (state != ADREADY) state = FETCHING;
}

void C_AdInterface::OnLoaded() {
  state = ADREADY;
  ++requests;
  ++loads;
  if (manager) manager->OnLoaded();
}

void C_AdInterface::OnFailed() {
  state = NOFILL;
  ++requests;
  if (manager) manager->OnFailed(this);
}

void C_AdManager::OnFailed(C_AdInterface *ad) {
  if (ad) {
    // It goes to the end of its list.
    tAds::iterator found = ads.find(ad->GetCurrency());
    std::vector<C_AdInterface *> &v = found->second;
    if (v.size() > 1) {
      std::vector<C_AdInterface *>::iterator i = std::find(v.begin(), v.end(), ad);
      if (i != v.end()) {
        v.erase(i);
        v.push_back(ad);
      }
    }
  }
  for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnAdFailed();
}

void C_AdInterface::OnClicked() {
  if (manager) manager->OnClicked();
}

void C_AdInterface::OnReward(int amount) {
  rewards += amount;
  if (manager) manager->OnReward(currency, key, amount);
}

void C_AdManager::OnReward(const std::string &currency, std::string key, int amount) {
  for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i)
    (*i)->OnAdReward(currency, amount);
  events->Post(new CAdRewardEvent(currency, key, amount));
}

IAdListener::IAdListener(C_AdManager *manager) { SetAdManager(manager); }

void IAdListener::SetAdManager(C_AdManager *manager) {
  if (manager) {
    adManager = manager;
    manager->AddListener(this);
  }
}

IAdListener::~IAdListener() {
  if (adManager) adManager->RemoveListener(this);
}

void C_AdManager::AddListener(IAdListener *listener) { listeners.push_back(listener); }

bool C_AdInterface::ShowAds(const tRewardTypeKey &reward) {
  switch (format) {
  case AD_REWARDED:
    key = reward;
    ShowRewarded(reward);
    break;
  case AD_INTERSTITIAL:
    key = "";
    ShowInterstitial();
    break;
  case AD_OFFERWALL:
    key = reward;
    ShowOfferwall();
    break;
  default: LogProblem(0, "Unsupported Ad Format", AD_FILE, __PRETTY_FUNCTION__, 0x9e); break;
  }
  return true;
}

C_AdManager::C_AdManager(CAdPlatform *a, CEventManager *e)
    : app(a), wait(2), unknowne0(0), events(e), services(0), fetchOnLoad(false), unknownf5(false), consent(0) {}

C_AdManager::~C_AdManager() {
  Unsubscribe(events);
  for (tAds::iterator i = ads.begin(); i != ads.end(); ++i) {
    std::vector<C_AdInterface *>::iterator j = i->second.begin();
    while (j != i->second.end()) {
      C_AdInterface *ad = *j;
      j = i->second.erase(j);
      delete ad;
    }
  }
}

void C_AdManager::Update(float dt) {
  for (tAds::iterator i = ads.begin(); i != ads.end(); ++i) {
    for (std::vector<C_AdInterface *>::iterator j = i->second.begin(); j != i->second.end(); ++j) (*j)->Tick(dt);
  }
  if (toLoad.size() > 0) {
    wait -= dt;
    if (wait <= 0) {
      std::string currency = toLoad.front();
      toLoad.pop_front();
      if (!Load(currency, "")) toLoad.push_back(currency);
      wait = 2;
    }
  }
}

bool C_AdManager::Load(const tRewardTypeKey &currency, const tRewardTypeKey &key) {
  tAds::iterator found = ads.find(currency);
  if (found == ads.end()) return false;
    std::vector<C_AdInterface *> v = found->second;
    for (std::vector<C_AdInterface *>::iterator i = v.begin(); i != v.end(); ++i) {
      if ((*i)->state == C_AdInterface::ADREADY) return true;
      if ((*i)->state == C_AdInterface::PLAYING) return false;
    }
    for (std::vector<C_AdInterface *>::iterator i = v.begin(); i != v.end(); ++i) {
      if ((*i)->CanLoad() && (*i)->TryLoad(key, app->GetNetwork())) return true;
    }
  return false;
}

bool C_AdManager::IsLoaded(const tRewardTypeKey &currency) {
  tAds::iterator found = ads.find(currency);
  if (found != ads.end()) {
    int best = 0;
    for (std::vector<C_AdInterface *>::iterator end = found->second.end(), i = found->second.begin(); i != end; ++i)
      if ((*i)->state > best) best = (*i)->state;
    return best == C_AdInterface::ADREADY;
  }
  return false;
}

bool C_AdManager::ShowAds(const tRewardTypeKey &currency, const tRewardTypeKey &key) {
  tAds::iterator found = ads.find(currency);
  if (found != ads.end()) {
    for (std::vector<C_AdInterface *>::iterator i = found->second.begin(); i != found->second.end(); ++i) {
      if ((*i)->state == C_AdInterface::ADREADY) {
        lastShown = (*i)->name;
        return (*i)->ShowAds(key);
      }
    }
  }
  return false;
}

void C_AdManager::OnPause() {
  for (tAds::iterator i = ads.begin(); i != ads.end(); ++i) {
    for (std::vector<C_AdInterface *>::iterator j = i->second.begin(); j != i->second.end(); ++j) (*j)->OnPause();
  }
}

void C_AdManager::OnResume() {
  for (tAds::iterator i = ads.begin(); i != ads.end(); ++i) {
    for (std::vector<C_AdInterface *>::iterator j = i->second.begin(); j != i->second.end(); ++j) (*j)->OnResume();
  }
}

void C_AdManager::Setup(const std::string &n, IBasePointers *systems, unsigned s) {
  name = n;
  unknowne0 = systems->unknown98;
  events = systems->events;
  services = s;
  Observe(events);
}

void C_AdManager::On(CConsentRequestComplete *event, bool *stop) {
  if (DGAnalytics::Get()->FindService("bbfcb08f5bb52e06ab3e3f62579c9ad48379cfea")) {
    SConsent crashlytics = consent->Find("42vRvlulK96R-F");
  }
}

void C_AdManager::AddCurrency(const sCurrencyData &currency) { currencies.push_back(currency); }

static inline void Start(C_IronSourceInterface *ad, sAdProviderData &provider) { ad->Init(provider.appID); }

C_AdInterface *C_AdManager::AddAdSystem(const sCurrencyData &currency, sAdProviderData &provider) {
  if (services == 0) {
    LogProblem(0, "Manager needs setup before use", AD_FILE, __PRETTY_FUNCTION__, 0x265);
    return 0;
  }
  C_AdInterface *ad = 0;
  std::string error = "";
  if (provider.name == "IronSource") {
    if (services & IRON_SOURCE) {
      ad = new C_IronSourceInterface(this, currency);
      Start(static_cast<C_IronSourceInterface *>(ad), provider);
      ads[currency.name].push_back(ad);
    } else {
      error = "IronSource is disabled";
    }
  } else if (provider.name == "Tapjoy") {
    if (!(services & TAPJOY)) error = "Tapjoy is disabled";
  } else {
    error = StringHelper::Format("Provider '%s' is unrecognised (Currency:'%s')", provider.name.c_str(), currency.name.c_str());
  }
  if (error.length() > 0) {
    NKAssertReporter::Instance().Report(AD_FILE, __PRETTY_FUNCTION__, 0x2a3,
                                        "[ADS] ERROR: Could not add AdSystem '%s' for Currency '%s': %s", provider.name.c_str(),
                                        currency.name.c_str(), error.c_str());
  }
  return ad;
}

void C_AdManager::AddProvider(JSON_PropertyReader &reader, const sCurrencyData &currency, bool coppaOnly) {
  sAdProviderData provider;
  bool ok = reader.TryRead(provider.name, "name");
  ok &= reader.TryRead(provider.appID, "appID");
  reader.TryRead(provider.adID, "adID");
  if (ok) {
    bool enabled = true;
    reader.TryRead(enabled, "enabled");
    bool coppa = false;
    reader.TryRead(coppa, "coppa");
    if ((enabled || coppa) && coppa == coppaOnly) {
      C_AdInterface *ad = AddAdSystem(currency, provider);
      if (ad) {
        std::string placement;
        reader.TryRead(placement, "defaultPlacementName");
        ad->defaultPlacement = placement;
        std::map<std::string, std::string> placements;
        json_spirit::mArray mapping;
        if (reader.TryRead(mapping, "placementNameMapping")) {
          for (size_t i = 0; i < mapping.size(); ++i) {
            json_spirit::mObject pair;
            if (GetValueFromArray(&mapping, pair, i)) {
              JSON_PropertyReader names;
              names.SetObject(pair);
              std::string local, remote;
              names.TryRead(local, "local");
              names.TryRead(remote, "remote");
              placements[local] = remote;
            }
          }
          ad->placements = placements;
        }
      }
    }
  }
}

void C_AdManager::Configure(const json_spirit::mObject &config, std::string version, sAdPrivacyData p) {
  privacy = p;
  try {
    JSON_PropertyReader reader;
    reader.SetObject(config);
    reader.TryRead(fetchOnLoad, "fetchOnLoad");
    for (std::vector<sCurrencyData>::iterator i = currencies.begin(), end = currencies.end(); i != end; ++i) {
      reader.SetObject(config);
      json_spirit::mObject object;
      if (reader.TryRead(object, i->name)) {
        reader.SetObject(object);
        json_spirit::mArray lists;
        if (!reader.TryRead(lists, "providerList")) {
          sAdProviderData provider;
          if (!reader.TryRead(provider.name, "name")) continue;
          AddProvider(reader, *i, p.coppa);
        }
        for (size_t j = 0; j < lists.size(); ++j) {
          reader.SetArray(lists);
          json_spirit::mObject list;
          reader.ReadElement(list, j);
          reader.SetObject(list);
          json_spirit::mArray providers;
          if (!reader.TryRead(providers, "providers")) {
            sAdProviderData provider;
            if (!reader.TryRead(provider.name, "name")) continue;
            AddProvider(reader, *i, p.coppa);
          }
          for (size_t k = 0; k < providers.size(); ++k) {
            reader.SetArray(providers);
            json_spirit::mObject provider;
            reader.ReadElement(provider, k);
            reader.SetObject(provider);
            AddProvider(reader, *i, p.coppa);
          }
        }
      }
    }
    int count = currencies.size(); SetVersion(version);
  } catch (...) {
  }
  if (fetchOnLoad && app->GetNetwork() == 1) {
    for (std::vector<sCurrencyData>::iterator i = currencies.begin(), end = currencies.end(); i != end; ++i) toLoad.push_back(i->name);
  }
}

bool C_AdManager::Unknownf5() const { return unknownf5; }
