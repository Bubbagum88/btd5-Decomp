// The addresses of the online service and the way to send something there. File and function names chosen.
// MATCH 0x7e1104 _GLOBAL__sub_I_NKEndpoints.cpp
// MATCH 0x7e1564 _ZN11NKEndpoints13SetHttpClientEP11IHttpClient
// MATCH 0x7e1570 _ZN11NKEndpoints9ApiServerEi
// MATCH 0x7e1684 _ZN11NKEndpoints11CacheFolderEv
// MATCH 0x7e16b0 _ZN11NKEndpoints11StorageLoadEv
// MATCH 0x7e16d8 _ZN11NKEndpoints15StaticDocumentsEi
// MATCH 0x7e17c4 _ZN11NKEndpoints14StaticDocumentEiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_
// MATCH 0x7e17dc _ZN11NKEndpoints14StaticDocumentEiiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_
// MATCH 0x7e1c70 _ZN11NKEndpoints11StorageSaveEv
// MATCH 0x7e1c98 _ZN11NKEndpoints16StorageSaveCloudEv
// MATCH 0x7e1cc4 _ZN11NKEndpoints17StorageSaveBufferEv
// MATCH 0x7e1cf0 _ZN11NKEndpoints16StorageLoadCloudEv
// MATCH 0x7e1d1c _ZN11NKEndpoints21UserLinkGoogleplayIdsEv
// MATCH 0x7e1d60 _ZN11NKEndpoints12PushRegisterEv
// MATCH 0x7e1d88 _ZN11NKEndpoints20PaymentVerifyAndroidEv
// MATCH 0x7e1dcc _ZN11NKEndpoints11UtilityTimeEv
// MATCH 0x7e1df4 _ZN11NKEndpoints17UtilityTimeServerEv
// MATCH 0x7e1eb0 _ZN11NKEndpoints4SendERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIS6_S6_NS0_4lessIS6_EENS4_INS0_4pairIS7_S6_EEEEEES8_S8_11HTTP_METHODP13IHttpCallback19SHttpTimeoutOptions
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "nk_endpoints.h"

std::string GetLanguageCode();  // 0x77d170

static IHttpClient *httpClient = NULL;  // 0xbf8e80

namespace NKEndpoints {
// 0x7e1564
void SetHttpClient(IHttpClient *client) { httpClient = client; }

// 0x7e1570: two developers, staging, live
const std::string ApiServer(int environment) {
  switch (environment) {
    case 0: return "http://alan-link-dev.dundee.ninjakiwi.com";
    case 1: return "http://ross-link-dev.dundee.ninjakiwi.com";
    case 2: return "https://api-staging.ninjakiwi.com";
    case 3: return "https://api.ninjakiwi.com";
  }
  return "";
}

const std::string CacheFolder() { return "com.ninjakiwi.link/"; }  // 0x7e1684
const std::string StorageLoad() { return "/storage/load"; }  // 0x7e16b0

// 0x7e16d8
const std::string StaticDocuments(int environment) {
  switch (environment) {
    case 0:
    case 1: return "http://nkapi-user-documents-dev.s3.amazonaws.com";
    case 2: return "https://static-api-staging.nkstatic.com";
    case 3: return "https://static-api.nkstatic.com";
  }
  return "";
}

// 0x7e17c4
const std::string StaticDocument(int environment, const std::string &a, const std::string &b, const std::string &c) {
  return StaticDocument(environment, 0, a, b, c);
}

static const std::string StaticServer(int environment, int priority) {
  switch (environment) {
    case 0:
    case 1: return "http://nkapi-user-documents-dev.s3.amazonaws.com";
    case 2:
      if (priority == 1) return "https://priority-static-api-staging.nkstatic.com/storage/static";
      return "https://static-api-staging.nkstatic.com";
    case 3:
      if (priority == 1) return "https://priority-static-api.nkstatic.com/storage/static";
      return "https://static-api.nkstatic.com";
  }
  return "";
}

// 0x7e17dc
const std::string StaticDocument(int environment, int priority, const std::string &a, const std::string &b, const std::string &c) {
  std::string server = StaticServer(environment, priority);
  std::string slash = "/";
  return server + slash + a + slash + b + slash + c;
}

const std::string StorageSave() { return "/storage/save"; }                       // 0x7e1c70
const std::string StorageSaveCloud() { return "/storage/save/cloud"; }            // 0x7e1c98
const std::string StorageSaveBuffer() { return "/storage/save/buffer"; }          // 0x7e1cc4
const std::string StorageLoadCloud() { return "/storage/load/cloud"; }            // 0x7e1cf0
const std::string UserLinkGoogleplayIds() { return "/user/link/googleplay/ids"; }  // 0x7e1d1c
const std::string PushRegister() { return "/push/register"; }                     // 0x7e1d60
const std::string PaymentVerifyAndroid() { return "/payment/verify/android"; }    // 0x7e1d88
const std::string UtilityTime() { return "/utility/time"; }                       // 0x7e1dcc

// 0x7e1df4
Endpoint UtilityTimeServer() {
  return Endpoint("https://time.ninjakiwi.com", true);
}

// 0x7e1eb0
int Send(const std::string &url, const std::map<std::string, std::string> &headers, const std::string &data, const std::string &userAgent,
         HTTP_METHOD method, IHttpCallback *callback, SHttpTimeoutOptions timeouts) {
  if (httpClient == NULL) return 0;
  SHttpRequest request;
  request.userAgent = userAgent;
  request.method = method;
  request.unknown4c = 2;
  request.unknown50 = 0;
  request.data = data;
  request.url = url;
  request.unknown80 = false;
  request.timeout = 60;
  if (timeouts.connect == 0) timeouts.connect = 15;
  if (timeouts.slowBytes == 0) timeouts.slowBytes = 1024;
  if (timeouts.slowTime == 0) timeouts.slowTime = 10;
  request.timeouts = timeouts;
  request.headers = headers;
  request.headers["nk-locale"] = GetLanguageCode();
  return httpClient->Send(request, callback);
}
}
