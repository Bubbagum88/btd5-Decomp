// Video ads: asks the providers for ads, shows the first that is ready and tells everyone how it went. The class names and
// ShowAds, AddAdSystem are in the binary, the other names are ours.
// MATCH 0x746804 _GLOBAL__sub_I_AdInterface.cpp
// MATCH 0x746f38 _ZN13C_AdInterfaceC2EP11C_AdManagerRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEERK13sCurrencyData
// MATCH 0x746fdc _ZN13C_AdInterfaceD2Ev
// MATCH 0x747060 _ZN13C_AdInterfaceD0Ev
// MATCH 0x747064 _ZN13C_AdInterface13OnInitialisedEv
// MATCH 0x747074 _ZN13C_AdInterface9OnStartedEv
// MATCH 0x7470bc _ZN13C_AdInterface7OnEndedEb
// MATCH 0x747170 _ZN13C_AdInterface9OnLoadingEv
// MATCH 0x747188 _ZN13C_AdInterface8OnLoadedEv
// MATCH 0x7471e0 _ZN13C_AdInterface11OnNotLoadedEv
// MATCH 0x747204 _ZN11C_AdManager6OnNoAdEP13C_AdInterface
// MATCH 0x7473e0 _ZN13C_AdInterface12OnShowFailedEv
// MATCH 0x747420 _ZN13C_AdInterface10OnRewardedEi
// MATCH 0x7474a4 _ZN11C_AdManager8OnRewardERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_i
// MATCH 0x7475d4 _ZN11IAdListenerC2EP11C_AdManager
// MATCH 0x7475fc _ZN11IAdListener6ListenEP11C_AdManager
// MATCH 0x747618 _ZN11IAdListenerD2Ev
// MATCH 0x74769c _ZN11IAdListenerD0Ev
// MATCH 0x747724 _ZN11C_AdManager11AddListenerEP11IAdListener
// MATCH 0x747834 _ZN11C_AdManagerC2EP15IConnectionInfoP13CEventManager
// MATCH 0x7478b4 _ZN11C_AdManagerD2Ev
// MATCH 0x747bac _ZNSt6__ndk112__deque_baseINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEED2Ev
// MATCH 0x747c18 _ZNSt6__ndk16vectorI13sCurrencyDataNS_9allocatorIS1_EEED2Ev
// MATCH 0x747cc0 _ZNSt6__ndk13mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIP13C_AdInterfaceNS4_IS9_EEEENS_4lessIS6_EENS4_INS_4pairIKS6_SB_EEEEED2Ev
// MATCH 0x747cc8 _ZNSt6__ndk16vectorIP11IAdListenerNS_9allocatorIS2_EEED2Ev
// MATCH 0x747ce0 _ZN11C_AdManagerD0Ev
// MATCH 0x747cf8 _ZN11C_AdManager6UpdateEf
// MATCH 0x747f94 _ZN11C_AdManager8FetchAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x748164 _ZN11C_AdManager10CanShowAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x748234 _ZN11C_AdManager7ShowAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x748378 _ZN11C_AdManager7OnPauseEv
// MATCH 0x748414 _ZN11C_AdManager8OnResumeEv
// MATCH 0x7484b0 _ZN11C_AdManager5SetupERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEP19CGameSystemPointersi
// MATCH 0x748524 _ZN11C_AdManager2OnEP23CConsentRequestCompletePb
// MATCH 0x748664 _ZNK15CConsentManager3GetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x748730 _ZN11C_AdManager11AddCurrencyERK13sCurrencyData
// MATCH 0x7487bc _ZN11C_AdManager11AddAdSystemERK13sCurrencyDataR15sAdProviderData
// MATCH 0x748b80 _ZN11C_AdManager12ReadProviderER19JSON_PropertyReaderRK13sCurrencyDatab
// MATCH 0x7491a0 _ZN15sAdProviderDataD2Ev
// MATCH 0x7491f4 _ZN11C_AdManager4LoadERNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERSG_14sAdPrivacyData
// MATCH 0x749a18 _ZNK11C_AdManager11IsUnknownF5Ev
// MATCH 0x749a20 _ZN13C_AdInterface7IsReadyEv
// MATCH 0x749a28 _ZN13C_AdInterface3vf3Ev
// MATCH 0x749a2c _ZN13C_AdInterface7OnPauseEv
// MATCH 0x749a30 _ZN13C_AdInterface8OnResumeEv
// MATCH 0x749a34 _ZN13C_AdInterface3vf6Ev
// MATCH 0x749a38 _ZN13C_AdInterface9_FetchAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x749a3c _ZN13C_AdInterface13ShowOfferwallEv
// MATCH 0x749a44 _ZN13C_AdInterface13ShowTestSuiteEv
// MATCH 0x749a48 _ZN13C_AdInterface6UpdateEf
// MATCH 0x749a4c _ZN11IAdListener11OnAdStartedEv
// MATCH 0x749a50 _ZN9CObserverI23CConsentRequestCompleteE7ReceiveEP6IEventPb
// MATCH 0x749a90 _ZN9CObserverI23CConsentRequestCompleteE11ManagerGoneEv
// MATCH 0x749a98 _ZN9CObserverI23CConsentRequestCompleteE2OnEPS0_
// MATCH 0x749a9c _ZNSt6__ndk112__deque_baseINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE5clearEv
// MATCH 0x749be0 _ZN13CAdEndedEventD0Ev
// MATCH 0x749be4 _ZN14CAdRewardEventD2Ev
// MATCH 0x749c24 _ZN14CAdRewardEventD0Ev
// MATCH 0x749c78 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE8SConsentEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_21__tree_const_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x749d88 _ZNSt6__ndk15dequeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE19__add_back_capacityEv
// MATCH 0x74a37c _ZNSt6__ndk114__split_bufferIPNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS7_EEE9push_backEOS7_
// MATCH 0x74a528 _ZNSt6__ndk114__split_bufferIPNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS7_EEE10push_frontEOS7_
// MATCH 0x74a6dc _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIP13C_AdInterfaceNS5_ISA_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSO_IJEEEEEENS_4pairINS_15__tree_iteratorISD_PNS_11__tree_nodeISD_PvEElEEbEERKT_DpOT0_
// MATCH 0x74a7ac _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIP13C_AdInterfaceNS5_ISA_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISO_EERKT_
// MATCH 0x74a8c0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE14__assign_multiINS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEEEvT_SM_
// MATCH 0x74ab6c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE19__node_insert_multiEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x74aca4 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE18_DetachedTreeCacheD2Ev
// MATCH 0x74acec _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE15__emplace_multiIJRKNS_4pairIKS7_S7_EEEEENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEDpOT_
// MATCH 0x74ae8c _ZNSt6__ndk110unique_ptrINS_11__tree_nodeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES8_EEPvEENS_22__tree_node_destructorINS6_ISB_EEEEED2Ev
// MATCH 0x74aed8 _ZN9CObserverI23CConsentRequestCompleteED2Ev
// MATCH 0x74af14 _ZN9CObserverI23CConsentRequestCompleteED0Ev
// MATCH 0x74af50 _ZN9CObserverI23CConsentRequestCompleteE2OnEPS0_Pb
// MATCH 0x74af5c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIP13C_AdInterfaceNS5_ISA_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE7destroyEPNS_11__tree_nodeISD_PvEE
// MATCH 0x74afb8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIP13C_AdInterfaceNS5_ISA_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE4findIS7_EENS_15__tree_iteratorISD_PNS_11__tree_nodeISD_PvEElEERKT_
// MATCH 0x74b0c8 _ZNSt6__ndk16vectorI13sCurrencyDataNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x74b320 _ZNSt6__ndk114__split_bufferI13sCurrencyDataRNS_9allocatorIS1_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <algorithm>
#include "../ability/json_reader.h"
#include "../ability/string_helper.h"
#include "../hud/assert_reporter.h"
#define OBSERVER_FILE "./Events/Observer.h"
#include "ads.h"
#include "iron_source.h"

// A text at this address of the original, which match.py fills in: keys of the game's accounts stay out of git.
#define BINARY_TEXT(address) BINARY_TEXT_##address
#ifndef BINARY_TEXT_0x20fbfc
#define BINARY_TEXT_0x20fbfc ""
#define BINARY_TEXT_0x231677 ""
#endif

extern const std::string kAdStates[];
const std::string kAdStates[] = {"ADSTATE_NULL", "ADSTATE_INIT", "ADSTATE_FETCHING", "ADSTATE_NOFILL", "ADSTATE_ADREADY", "ADSTATE_PLAYING"};
extern const std::string kConsents[];
const std::string kConsents[] = {"CONSENT_UNKNOWN", "CONSENT_DENIED", "CONSENT_GIVEN"};
extern const std::string kAudiences[];
const std::string kAudiences[] = {"ADS_GAMEAUDIENCE_CHILDREN", "ADS_GAMEAUDIENCE_MIXED", "ADS_GAMEAUDIENCE_ADULT"};

// Stand-ins with only what this file uses.
class IConnectionInfo {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16)
#undef V
  virtual int GetType();                           // slot 17, 1 = wifi, a guess
};
class CGameSystemPointers {
public:
  char pad0[0x98];
  void *recorder;                                  // +0x98
  char pada0[0x20];
  CEventManager *events;                           // +0xc0, not the +0xc8 of the menus: another list of systems, not traced
};
class IAnalytics;
class DGAnalytics {
public:
  static DGAnalytics *Instance();                  // 0x770200
  IAnalytics *Find(std::string key);               // 0x770508
};

C_AdInterface::C_AdInterface(C_AdManager *m, const std::string &p, const sCurrencyData &c)
    : provider(p), ready(false), format(c.format), key(c.key), wait(0), manager(m), state(ADSTATE_NULL), fetches(0), loads(0), ends(0),
      rewards(0) {}

C_AdInterface::~C_AdInterface() {}

void C_AdInterface::OnInitialised() {
  ready = true;
  state = ADSTATE_INIT;
}

void C_AdInterface::OnStarted() {
  state = ADSTATE_PLAYING;
  if (manager) manager->OnAdStarted();
}

void C_AdInterface::OnEnded(bool completed) {
  ++ends;
  if (state == ADSTATE_PLAYING) state = ADSTATE_INIT;
  if (manager) manager->OnAdEnded(completed, format);
}

void C_AdInterface::OnLoading() {
  if (state != ADSTATE_ADREADY) state = ADSTATE_FETCHING;
}

void C_AdInterface::OnLoaded() {
  state = ADSTATE_ADREADY;
  ++fetches;
  ++loads;
  if (manager) manager->OnAdReady();
}

void C_AdInterface::OnNotLoaded() {
  state = ADSTATE_NOFILL;
  ++fetches;
  if (manager) manager->OnNoAd(this);
}

// The others get their turn first the next time.
void C_AdManager::OnNoAd(C_AdInterface *from) {
  if (from) {
    Interfaces::iterator at = interfaces.find(from->GetKey());
    std::vector<C_AdInterface *> &all = at->second;
    if (all.size() > 1) {
      std::vector<C_AdInterface *>::iterator i = std::find(all.begin(), all.end(), from);
      if (i != all.end()) {
        all.erase(i);
        all.push_back(from);
      }
    }
  }
  for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnNoAd();
}

void C_AdInterface::OnShowFailed() {
  if (manager) manager->OnAdFailed();
}

void C_AdInterface::OnRewarded(int amount) {
  rewards += amount;
  if (manager) manager->OnReward(key, reward, amount);
}

void C_AdManager::OnReward(const tRewardTypeKey &key, std::string reward, int amount) {
  for (std::vector<IAdListener *>::iterator end = listeners.end(), i = listeners.begin(); i != end; ++i) (*i)->OnReward(key, amount);
  events->Post(new CAdRewardEvent(key, reward, amount));
}

IAdListener::IAdListener(C_AdManager *m) { Listen(m); }

void IAdListener::Listen(C_AdManager *m) {
  if (m) {
    manager = m;
    m->AddListener(this);
  }
}

IAdListener::~IAdListener() {
  if (manager) manager->RemoveListener(this);
}

void C_AdManager::AddListener(IAdListener *l) { listeners.push_back(l); }

C_AdManager::C_AdManager(IConnectionInfo *c, CEventManager *e)
    : connection(c), retry(2), unknowne0(0), events(e), allowed(0), fetchOnLoad(false), unknownf5(false), consents(0) {}

C_AdManager::~C_AdManager() {
  Unsubscribe(events);
  for (Interfaces::iterator i = interfaces.begin(); i != interfaces.end(); ++i) {
    std::vector<C_AdInterface *> &all = i->second;
    for (std::vector<C_AdInterface *>::iterator j = all.begin(); j != all.end();) {
      C_AdInterface *one = *j;
      j = all.erase(j);
      delete one;
    }
  }
}

void C_AdManager::Update(float dt) {
  for (Interfaces::iterator i = interfaces.begin(); i != interfaces.end(); ++i) {
    for (std::vector<C_AdInterface *>::iterator j = i->second.begin(); j != i->second.end(); ++j) {
      C_AdInterface *one = *j;
      one->wait -= dt;
      one->Update(dt);
    }
  }
  if (!waiting.empty()) {
    retry -= dt;
    if (retry <= 0) {
      tRewardTypeKey key = waiting.front();
      waiting.pop_front();
      if (!FetchAds(key, "")) waiting.push_back(key);
      retry = 2;
    }
  }
}

bool C_AdManager::FetchAds(const tRewardTypeKey &key, const tRewardTypeKey &reward) {
  Interfaces::iterator i = interfaces.find(key);
  if (i == interfaces.end()) return false;
  std::vector<C_AdInterface *> all = i->second;
  for (C_AdInterface *one : all) {
    switch (one->GetState()) {
      case ADSTATE_ADREADY: return true;
      case ADSTATE_PLAYING: return false;
    }
  }
  for (C_AdInterface *one : all) {
    if (one->CanFetch() && one->Fetch(reward, connection->GetType() == 1 ? 20.0f : 40.0f)) return true;
  }
  return false;
}

bool C_AdManager::CanShowAds(const tRewardTypeKey &key) {
  Interfaces::iterator i = interfaces.find(key);
  if (i == interfaces.end()) return false;
  int best = 0;
  for (C_AdInterface *one : i->second) best = one->GetState() > best ? one->GetState() : best;
  return best == ADSTATE_ADREADY;
}

bool C_AdInterface::ShowAds(const tRewardTypeKey &r) {
  switch (format) {
    case kRewarded:
      reward = r;
      ShowRewarded(r);
      break;
    case kNonRewarded:
      reward = "";
      ShowNonRewarded();
      break;
    case kOfferwall:
      reward = r;
      ShowOfferwall();
      break;
    default:
      LogProblem(0, "Unsupported Ad Format", "AdServer/AdInterface.cpp", __PRETTY_FUNCTION__, 158);
  }
  return true;
}

bool C_AdManager::ShowAds(const tRewardTypeKey &key, const tRewardTypeKey &reward) {
  Interfaces::iterator i = interfaces.find(key);
  if (i == interfaces.end()) return false;
  for (std::vector<C_AdInterface *>::iterator j = i->second.begin(); j != i->second.end(); ++j) {
    if ((*j)->GetState() == ADSTATE_ADREADY) {
      provider = (*j)->GetProvider();
      return (*j)->ShowAds(reward);
    }
  }
  return false;
}

void C_AdManager::OnPause() {
  for (Interfaces::iterator i = interfaces.begin(); i != interfaces.end(); ++i) {
    for (std::vector<C_AdInterface *>::iterator j = i->second.begin(); j != i->second.end(); ++j) (*j)->OnPause();
  }
}

void C_AdManager::OnResume() {
  for (Interfaces::iterator i = interfaces.begin(); i != interfaces.end(); ++i) {
    for (std::vector<C_AdInterface *>::iterator j = i->second.begin(); j != i->second.end(); ++j) (*j)->OnResume();
  }
}

void C_AdManager::Setup(const std::string &i, CGameSystemPointers *systems, int a) {
  id = i;
  unknowne0 = systems->recorder;
  events = systems->events;
  allowed = a;
  Observe(events);
}

void C_AdManager::On(CConsentRequestComplete *event, bool *stop) {
  if (DGAnalytics::Instance()->Find(BINARY_TEXT(0x20fbfc))) {
    SConsent consent = consents->Get(BINARY_TEXT(0x231677));
  }
}

SConsent CConsentManager::Get(const std::string &id) const {
  std::map<std::string, SConsent>::const_iterator i = consents.find(id);
  if (i != consents.end()) return i->second;
  return SConsent{"", false, "", ""};
}

void C_AdManager::AddCurrency(const sCurrencyData &c) { currencies.push_back(c); }

C_AdInterface *C_AdManager::AddAdSystem(const sCurrencyData &c, sAdProviderData &p) {
  if (!allowed) {
    LogProblem(0, "Manager needs setup before use", "AdServer/AdInterface.cpp", __PRETTY_FUNCTION__, 613);
    return 0;
  }
  C_AdInterface *made = 0;
  std::string error = "";
  if (p.name == "IronSource") {
    if (allowed & IRON_SOURCE) {
      C_IronSourceInterface *one = new C_IronSourceInterface(this, c);
      one->Init(p);
      made = one;
    } else {
      error = "IronSource is disabled";
    }
  } else if (p.name == "Tapjoy") {
    if (!(allowed & TAPJOY)) error = "Tapjoy is disabled";
  } else {
    error = StringHelper::Format("Provider '%s' is unrecognised (Currency:'%s')", p.name.c_str(), c.key.c_str());
  }
  if (made) interfaces[c.key].push_back(made);
  if (!error.empty()) {
    NKAssertReporter::Instance().Report("AdServer/AdInterface.cpp", __PRETTY_FUNCTION__, 675,
                                        "[ADS] ERROR: Could not add AdSystem '%s' for Currency '%s': %s", p.name.c_str(),
                                        c.key.c_str(), error.c_str());
  }
  return made;
}

bool ReadFrom(json_spirit::mArray *all, json_spirit::mObject &out, int index);  // 0x380f04

void C_AdManager::ReadProvider(JSON_PropertyReader &json, const sCurrencyData &c, bool coppa) {
  sAdProviderData data;
  bool hasName = json.TryRead(data.name, "name");
  bool hasApp = json.TryRead(data.appID, "appID");
  bool complete = hasName && hasApp;
  json.TryRead(data.adID, "adID");
  if (!complete) return;
  bool enabled = true;
  json.TryRead(enabled, "enabled");
  bool forCoppa = false;
  json.TryRead(forCoppa, "coppa");
  if (!enabled && !forCoppa) return;
  if (forCoppa != coppa) return;
  C_AdInterface *one = AddAdSystem(c, data);
  if (!one) return;
  std::string placement;
  json.TryRead(placement, "defaultPlacementName");
  one->defaultPlacement = placement;
  std::map<std::string, std::string> placements;
  json_spirit::mArray all;
  if (json.TryRead(all, "placementNameMapping")) {
    for (size_t i = 0; i < all.size(); ++i) {
      json_spirit::mObject object;
      if (ReadFrom(&all, object, i)) {
        JSON_PropertyReader reader;
        reader.SetObject(object);
        std::string local, remote;
        reader.TryRead(local, "local");
        reader.TryRead(remote, "remote");
        placements[local] = remote;
      }
    }
    one->placements = placements;
  }
}

// Does nothing with it here, maybe another platform does.
static inline bool SetUser(std::string user) { return true; }

void C_AdManager::Load(json_spirit::mObject &settings, const std::string &user, sAdPrivacyData p) {
  privacy = p;
  try {
    JSON_PropertyReader json;
    json.SetObject(settings);
    json.TryRead(fetchOnLoad, "fetchOnLoad");
    for (sCurrencyData &c : currencies) {
      json.SetObject(settings);
      json_spirit::mObject object;
      if (!json.TryRead(object, c.key)) continue;
      json.SetObject(object);
      json_spirit::mArray lists;
      if (!json.TryRead(lists, "providerList")) {
        sAdProviderData data;
        if (!json.TryRead(data.name, "name")) continue;
        ReadProvider(json, c, p.coppa);
      }
      for (size_t i = 0; i < lists.size(); ++i) {
        json.SetArray(lists);
        json_spirit::mObject list;
        json.ReadElement(list, i);
        json.SetObject(list);
        json_spirit::mArray providers;
        if (!json.TryRead(providers, "providers")) {
          sAdProviderData data;
          if (!json.TryRead(data.name, "name")) continue;
          ReadProvider(json, c, p.coppa);
        }
        for (size_t j = 0; j < providers.size(); ++j) {
          json.SetArray(providers);
          json_spirit::mObject one;
          json.ReadElement(one, j);
          json.SetObject(one);
          ReadProvider(json, c, p.coppa);
        }
      }
    }
    bool isSet = SetUser(user);
  } catch (...) {
  }
  if (fetchOnLoad && connection->GetType() == 1) {
    for (sCurrencyData &c : currencies) waiting.push_back(c.key);
  }
}

bool C_AdManager::IsUnknownF5() const { return unknownf5; }
