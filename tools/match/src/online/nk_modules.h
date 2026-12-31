// The parts of the online service that the game uses. Each one turns a request into JSON, sends it and gives the caller the answer.
#pragma once
#include <boost/bind.hpp>
#include <boost/make_shared.hpp>
#include "nk_module.h"

namespace NKEndpoints {
std::string StorageSave();              // 0x7e1c70
std::string StorageSaveCloud();         // 0x7e1c98
std::string StorageSaveBuffer();        // 0x7e1cc4
std::string StorageLoadCloud();         // 0x7e1cf0
std::string UserLinkGoogleplayIds();    // 0x7e1d1c
std::string PushRegister();             // 0x7e1d60
std::string PaymentVerifyAndroid();     // 0x7e1d88
std::string UtilityTime();              // 0x7e1dcc
Endpoint UtilityTimeServer();           // 0x7e1df4
}

namespace NKJSON {
// 0x802a64, 0x8045d4, 0x804b34, 0x805cb0, 0x807044
template <class T> std::string ToText(const T &message) {
  json_spirit::mObject object;
  Write(message, object);
  return json_spirit::write_string(json_spirit::mValue(object));
}
}

namespace NKJSONCPP {
// 0x81e040
template <class T> std::string ToText(const T &message) {
  Json::Value object;
  Write(message, object);
  Json::FastWriter writer;
  return writer.write(object);
}
}

class NKModuleIAPVerification : public NKModule {
public:
  typedef boost::function2<void, const NKError *, NKResponsePaymentVerifyAndroid> AndroidCallback;
  void VerifyAndroid(const NKRequestPaymentVerifyAndroid &request, AndroidCallback callback);  // 0x802848
private:
  void OnAndroidVerified(const NKError *error, NKMessageResponse response, RequestContext context);   // 0x802b60
};

class NKModuleStorage : public NKModule {
public:
  typedef boost::function2<void, const NKError *, NKResponseStorageSave> SaveCallback;
  typedef boost::function2<void, const NKError *, NKResponseStorageLoad> LoadCallback;
  void Save(const NKRequestStorageSave &request, SaveCallback callback);              // 0x8043b8
  void Load(const NKRequestStorageLoad &request, LoadCallback callback);              // 0x804918
private:
  void OnSaved(const NKError *error, NKMessageResponse response, RequestContext context);    // 0x8046d0
  void OnLoaded(const NKError *error, NKMessageResponse response, RequestContext context);   // 0x804c30
};

class NKModuleUser : public NKModule {
public:
  typedef boost::function2<void, const NKError *, NKResponseUserLinkGoogleplayIds> LinkCallback;
  void LinkGoogleplayIds(const NKRequestUserLinkGoogleplayIds &request, LinkCallback callback);   // 0x805a94
private:
  void OnGoogleplayIdsLinked(const NKError *error, NKMessageResponse response, RequestContext context);  // 0x805dac
};

class NKModuleUtility : public NKModule {
public:
  typedef boost::function2<void, const NKError *, NKResponseUtilityTime> TimeCallback;
  void GetTime(const NKRequestUtilityTime &request, TimeCallback callback);           // 0x806c7c
private:
  void OnTime(const NKError *error, NKMessageResponse response, RequestContext context);     // 0x807140
};

class NKModulePush : public NKModule {
public:
  typedef boost::function2<void, const NKError *, NKResponsePushRegister> RegisterCallback;
  void Register(const NKRequestPushRegister &request, RegisterCallback callback);        // 0x81de24
private:
  void OnRegistered(const NKError *error, NKMessageResponse response, RequestContext context);  // 0x81e0ec
};
