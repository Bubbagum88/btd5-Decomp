// BTD5
// MATCH 0x770158 _ZNSt6__ndk16vectorIN11DGAnalytics8SWaitingENS_9allocatorIS2_EEED2Ev
// MATCH 0x7704d4 _ZN11DGAnalytics8SWaitingD2Ev
// MATCH 0x770f4c _ZNSt6__ndk16vectorIN11DGAnalytics8SWaitingENS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
// MATCH 0x771168 _ZNSt6__ndk114__split_bufferIN11DGAnalytics8SWaitingERNS_9allocatorIS2_EEED2Ev
// MATCH 0x770200 _ZN11DGAnalytics3GetEv
// MATCH 0x770294 _ZN11DGAnalytics10AddServiceEP10IAnalyticsRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEERK16SAnalyticsConfigb
// MATCH 0x770508 _ZN11DGAnalytics4FindERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x770650 _ZN11DGAnalytics3LogERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEz
// MATCH 0x7707e0 _ZN11DGAnalytics13Unknown7707e0Ev
// MATCH 0x770824 _ZN11DGAnalytics13Unknown770824Ev
// MATCH 0x770868 _ZN11DGAnalytics5CloseEv
// MATCH 0x7708cc _ZN11DGAnalytics8PurchaseENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIS6_S6_NS0_4lessIS6_EENS4_INS0_4pairIKS6_S6_EEEEEE6SPriceii
// MATCH 0x7709dc _ZN11DGAnalytics13Unknown7709dcERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x770a50 _ZN11DGAnalytics13Unknown770a50ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x770ac4 _ZN11DGAnalytics8SetValueERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x770b28 _ZN11DGAnalytics4SendERK14CTrackingEventbii
// MATCH 0x770cd8 _ZN11DGAnalytics7GetUserEv
// MATCH 0x770e68 _ZN11DGAnalytics15GetUnlinkedUserEv
// MATCH 0x770ef8 _ZN11DGAnalytics12SetSessionIDEi
// MATCH 0x7711e0 _ZN14CTrackingEventC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7712a8 _ZN14CTrackingEventD2Ev
// MATCH 0x76fbd4 __cxx_global_array_dtor
// MATCH 0x76fcf8 _GLOBAL__sub_I_DGAnalytics.cpp
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <cstdarg>
#include <cstdio>
#include "analytics.h"
#include "system_info.h"

// The signed-in user of the Ninja Kiwi framework. Names are ours.
class CUserSession {
public:
  const std::string &GetID();  // 0x8103ac
};
class CUserManager {
public:
  CUserManager();              // 0x7f6700
  CUserSession *GetSession();  // 0x7f69b4
  static CUserManager *Get() {
    if (!instance) instance = new CUserManager;
    return instance;
  }
  static CUserManager *instance;

private:
  char unknown0[0x90];
};

DGAnalytics *DGAnalytics::Get() {
  static DGAnalytics *instance = 0;
  if (!instance) instance = new DGAnalytics;
  return instance;
}

void DGAnalytics::AddService(IAnalytics *service, const std::string &key, const SAnalyticsConfig &config, bool start) {
  services.push_back(service);
  if (start) {
    service->Start(key, config);
  } else {
    SWaiting w(key, config, service);
    waiting.push_back(w);
  }
}

IAnalytics *DGAnalytics::Find(const std::string &key) {
  for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
    if ((*i)->GetKey() == key) return *i;
  }
  return 0;
}

void DGAnalytics::Log(const std::string &format, ...) {
  char text[2048];
  va_list args;
  va_start(args, format);
  vsnprintf(text, sizeof(text), format.c_str(), args);
  va_end(args);
  std::string line = text;
  for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
    if ((*i)->started) (*i)->Log(line);
  }
}

void DGAnalytics::Unknown7707e0() {
  for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
    if ((*i)->started) (*i)->Unknown28();
  }
}

void DGAnalytics::Unknown770824() {
  for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
    if ((*i)->started) (*i)->Unknown30();
  }
}

void DGAnalytics::Close() {
  for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
    if ((*i)->started) (*i)->Unknown38();
  }
  services.clear();
}

void DGAnalytics::Purchase(std::string name, const std::map<std::string, std::string> &values, SPrice price, int level, int mask) {
  if (everything || enabled) {
    for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
      if ((*i)->started && (*i)->Accepts(mask)) (*i)->Purchase(name, values, price, level);
    }
  }
}

void DGAnalytics::Unknown7709dc(const std::string &a, const std::string &b) {
  if (everything || enabled) {
    for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
      if ((*i)->started) (*i)->Unknown58(a, b);
    }
  }
}

void DGAnalytics::Unknown770a50(const std::string &a, const std::string &b) {
  if (everything || enabled) {
    for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
      if ((*i)->started) (*i)->Unknown60(a, b);
    }
  }
}

void DGAnalytics::SetValue(const std::string &name, const std::string &value) {
  for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
    if ((*i)->started) (*i)->SetValue(name, value);
  }
}

void DGAnalytics::Send(const CTrackingEvent &event, bool purchase, int level, int mask) {
  int priority = 0;
  if (level != 1 && !everything) {
    if (!enabled) return;
    const CAnalyticsLevels::SLevel &l = levels.Get(level);
    if (!l.enabled) return;
    priority = l.priority;
  }
  if (purchase) Purchase(event.GetName(), event.values, event.GetPrice(), level, mask);
  for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
    if ((*i)->started && (*i)->Accepts(mask)) (*i)->Event(GetUser(), event, priority);
  }
}

std::string DGAnalytics::GetUser() {
  std::string user = CUserManager::Get()->GetSession()->GetID();
  if (user.empty()) user = GetUnlinkedUser();
  return user;
}

std::string DGAnalytics::GetUnlinkedUser() {
  std::string user = "";
  std::string id = GetUniqueID();
  if (!id.empty()) user = "NO_LINK" + id;
  return user;
}

void DGAnalytics::SetSessionID(int32_t id) {
  if (session != 0 && session != id) {
    LogProblem(0, "Changing the session ID after it has already been set, is this intentional?", "Analytics/DGAnalytics.cpp",
               __PRETTY_FUNCTION__, 316);
  }
  session = id;
}

CTrackingEvent::CTrackingEvent(std::string name) : failed(false) {
  this->name = name;
  named = true;
}
CTrackingEvent::~CTrackingEvent() {}
