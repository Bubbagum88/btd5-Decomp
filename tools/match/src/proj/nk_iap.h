// The part of the Ninja Kiwi library (src/online) that the Android store uses to have a purchase checked by the
// server. Declared here again because the online headers don't mix with these.
#pragma once
#include <stdint.h>
#include <string>
#include <boost/function.hpp>

struct NKError {
  int type;             // +0x0
  std::string message;  // +0x8
};

struct NKRequestPaymentVerifyAndroid {
  std::string itemid;                             // +0x0
  bool isRestore, isSubscription;                 // +0x18
  std::string identifier, receipt, signature;     // +0x20
  std::string currency;                           // +0x68
  uint64_t price;                                 // +0x80
  std::string nexusCreator;                       // +0x88
};

struct NKResponsePaymentVerifyAndroidReceipt { bool valid; };
struct NKResponsePaymentVerifyAndroid { NKResponsePaymentVerifyAndroidReceipt receipt; };

class NKModule {
public:
  NKModule();  // 0x7ff498
  virtual ~NKModule() {}
  char unknown8[24];
};

class NKModuleIAPVerification : public NKModule {
public:
  typedef boost::function2<void, const NKError *, NKResponsePaymentVerifyAndroid> AndroidCallback;
  void VerifyAndroid(const NKRequestPaymentVerifyAndroid &request, AndroidCallback callback);  // 0x802848
};

class NKModules {
public:
  NKModuleIAPVerification *GetIAPVerification() {
    if (!iap) iap = new NKModuleIAPVerification();
    return iap;
  }
  char unknown0[0x40];
  NKModuleIAPVerification *iap;  // +0x40
};

class NKManager {
public:
  NKManager();  // 0x7f6700
  static NKManager *Get() {
    if (!instance) instance = new NKManager();
    return instance;
  }
  NKModules *GetModules();  // 0x7f6a18
  char unknown0[0x90];
  __attribute__((visibility("default"))) static NKManager *instance;  // 0xbf9e20
};
