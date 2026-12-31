// Which advertisement or cross promotion brought a player.
// MATCH 0x8a1100 _GLOBAL__sub_I_nk_attribution.cpp
// MATCH 0x8a123c _ZN13NKAttribution7GetAdIdEiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x8a137c _ZN13NKAttribution27send_link_attribution_eventENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiiS6_
// MATCH 0x8a1788 _ZN13NKAttribution39send_cross_promo_link_attribution_eventENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS_16CrossPromoActionERKS6_iii
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "attribution.h"
#include "../event/analytics.h"

#define SOURCE "Networking/Services/attribution/nk_attribution.cpp"
bool _NKAssert(bool condition, const char *message, const char *file, const char *function, int line);  // 0x752920
std::string MD5Text(const std::string &text);                                                           // 0x7fee08

namespace NKAttribution {
std::string GetAdId(int32_t app, const std::string &deviceId) {
  if (deviceId.empty()) return "";
  std::string text = "AD" + std::to_string(app) + deviceId;
  return MD5Text(text);
}

static std::string GetAttributionId(const std::string &deviceId) {
  if (deviceId.empty()) return "";
  return MD5Text("ATTR" + deviceId);
}

void send_link_attribution_event(const std::string deviceId, const int32_t app, const int32_t sku, const std::string providerId) {
  if (deviceId.empty()) {
    _NKAssert(false, "UDID invalid for link attribution", SOURCE, __PRETTY_FUNCTION__, 0x56);
    return;
  }
  std::string ad = GetAdId(app, deviceId);
  std::string attribution = GetAttributionId(deviceId);
  CTracking::Get()->Send(CTrackingEvent("attribution")
                             .Add("ad_id", ad)
                             .Add("attribution_id", attribution)
                             .Add("provider_id", providerId)
                             .Add("appid", app)
                             .Add("skuid", sku),
                         false, 7, 2);
}

static std::string GetActionName(CrossPromoAction action) {
  switch (action) {
    case kClicked: return "clicked";
    default: return "unknown";
    case kViewed: return "viewed";
  }
}

void send_cross_promo_link_attribution_event(const std::string deviceId, const CrossPromoAction action, const std::string &type,
                                             const int32_t sourceApp, const int32_t sourceSku, const int32_t targetApp) {
  if (deviceId.empty()) {
    _NKAssert(false, "UDID invalid for cross promo attribution", SOURCE, __PRETTY_FUNCTION__, 0x6b);
    return;
  }
  std::string attribution = GetAttributionId(deviceId);
  std::string actionName = GetActionName(action);
  std::string platform = "google_play";
  CTracking::Get()->Send(CTrackingEvent("crosspromotion")
                             .Add("attribution_id", attribution)
                             .Add("action", actionName)
                             .Add("type", type)
                             .Add("source_appid", sourceApp)
                             .Add("source_skuid", sourceSku)
                             .Add("platform", platform)
                             .Add("target_appid", targetApp),
                         false, 7, 2);
}
}
