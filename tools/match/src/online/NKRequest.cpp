// Signs a message to the online service and sends it. File name chosen.
// MATCH 0x80a218 _GLOBAL__sub_I_NKRequest.cpp
// MATCH 0x80a678 _Z11SendRequestRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES5_11HTTP_METHODP13IHttpCallbackll
// MATCH 0x80a704 _Z10SendSignedRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES5_11HTTP_METHODP13IHttpCallbackll
// MATCH 0x80aaf0 _Z13SendToServiceRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES5_11HTTP_METHODP13IHttpCallbackll
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../event/analytics.h"
#include "nk_endpoints.h"
#include "nk_manager.h"

long GetBootTime();  // 0x77cc7c

int SendSigned(const std::string &url, std::string data, HTTP_METHOD method, IHttpCallback *callback, long total, long slowTime);

// 0x80a678
int SendRequest(const std::string &url, std::string data, HTTP_METHOD method, IHttpCallback *callback, long timeout, long unknown) {
  return SendSigned(url, data, method, callback, timeout, timeout);
}

// 0x80a704: -1 = 15 seconds and 10 seconds
int SendSigned(const std::string &url, std::string data, HTTP_METHOD method, IHttpCallback *callback, long total, long slowTime) {
  std::string secret = NKManager::Get()->GetSecret();
  std::map<std::string, std::string> headers;
  NKMessageRequest message;
  message.auth.session = NKManager::Get()->GetSettings()->GetSession().token;
  message.auth.device = CTracking::Get()->GetUnlinkedUser();
  message.auth.appID = NKManager::Get()->GetAppID();
  message.auth.skuID = NKManager::Get()->GetSkuID();
  message.data = data;
  message.nonce = NKSignature::MakeNonce(NKManager::Get()->GetStartTime(), GetBootTime());
  message.sig = NKSignature::Sign(message.auth.session, secret, message.data, message.nonce);
  SHttpTimeoutOptions timeouts;
  timeouts.total = total == -1 ? 15 : total;
  timeouts.slowBytes = 1024;
  timeouts.slowTime = slowTime == -1 ? 10 : slowTime;
  return NKEndpoints::Send(url, headers, NKJSON::ToText(message), "", method, callback, timeouts);
}

// 0x80aaf0
int SendToService(const std::string &path, std::string data, HTTP_METHOD method, IHttpCallback *callback, long timeout, long unknown) {
  std::string url = NKEndpoints::ApiServer(NKManager::Get()->GetSettings()->GetEnvironment()) + path;
  return SendSigned(url, data, method, callback, timeout, timeout);
}
