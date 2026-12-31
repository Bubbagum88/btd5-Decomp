// Tells the analytics server which advertisement or cross promotion brought a player. Names of the namespaces, the event and
// the functions are in the binary (error texts).
#pragma once
#include <stdint.h>
#include <string>
#include <boost/optional.hpp>
#include "../ability/string_helper.h"
#include "../proj/events.h"

// An answer, or the reasons why there is none (one line each).
template <class T> struct ResultOrError {
  // The first reason is kept, later ones are added.
  template <class... A> ResultOrError &AddError(const char *format, A... arguments) noexcept {
    std::string text = StringHelper::Format(format, arguments...);
    text += "\n";
    if (error) *error += text;
    else error = std::move(text);
    return *this;
  }
  std::string GetError() const noexcept { return error.get_value_or(""); }
  bool HasError() const { return !!error; }

  T value;
  boost::optional<std::string> error;  // +0x18
};

namespace NKAttribution {
enum CrossPromoAction { kViewed, kClicked };

void send_link_attribution_event(const std::string deviceId, const int32_t app, const int32_t sku, const std::string providerId);  // 0x8a137c
void send_cross_promo_link_attribution_event(const std::string deviceId, const CrossPromoAction action, const std::string &type,
                                             const int32_t sourceApp, const int32_t sourceSku, const int32_t targetApp);  // 0x8a1788
}

ResultOrError<std::string> nk_unique_device_id();  // 0x8a243c

namespace NKUniqueDeviceId {
struct CNKUniqueDeviceIdEvent : IEvent {
  std::string id;
  bool isValid;                        // +0x20
};
void retrieve_nk_udid(CEventManager *manager);  // 0x8a2670, answers with the event
}
