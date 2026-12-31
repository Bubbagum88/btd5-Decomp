// The addresses of the online service and the way to send something there.
#pragma once
#include "http_request.h"

namespace NKEndpoints {
struct Endpoint {
  Endpoint() {
    url = "";
    complete = false;
  }
  Endpoint(std::string path, bool c = false) {
    url = path;
    complete = c;
  }
  std::string url;
  bool complete;  // +0x18, the whole address and not a path
};

void SetHttpClient(IHttpClient *client);              // 0x7e1564
const std::string ApiServer(int environment);         // 0x7e1570
const std::string CacheFolder();                            // 0x7e1684
const std::string StorageLoad();                            // 0x7e16b0
const std::string StaticDocuments(int environment);   // 0x7e16d8
const std::string StaticDocument(int environment, const std::string &a, const std::string &b, const std::string &c);                // 0x7e17c4
const std::string StaticDocument(int environment, int priority, const std::string &a, const std::string &b, const std::string &c);  // 0x7e17dc
const std::string StorageSave();              // 0x7e1c70
const std::string StorageSaveCloud();         // 0x7e1c98
const std::string StorageSaveBuffer();        // 0x7e1cc4
const std::string StorageLoadCloud();         // 0x7e1cf0
const std::string UserLinkGoogleplayIds();    // 0x7e1d1c
const std::string PushRegister();             // 0x7e1d60
const std::string PaymentVerifyAndroid();     // 0x7e1d88
const std::string UtilityTime();              // 0x7e1dcc
Endpoint UtilityTimeServer();           // 0x7e1df4
int Send(const std::string &url, const std::map<std::string, std::string> &headers, const std::string &data, const std::string &userAgent,
         HTTP_METHOD method, IHttpCallback *callback, SHttpTimeoutOptions timeouts);  // 0x7e1eb0
}
