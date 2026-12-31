// BTD5
// MATCH 0x7910b4 _Z20CreateStoreInterfaceP4CApp
// MATCH 0x791118 _ZN19DroidStoreInterfaceD2Ev
// MATCH 0x7911ac _ZN19DroidStoreInterfaceD0Ev
// MATCH 0x793230 _ZN19DroidStoreInterface19_InitStoreInterfaceEv
// MATCH 0x7921a4 _ZN19DroidStoreInterface13ConsumeOrdersERKNSt6__ndk16vectorI15DroidStoreOrderNS0_9allocatorIS2_EEEE
// MATCH 0x793004 _ZN19DroidStoreInterface17AcknowledgeOrdersERKNSt6__ndk16vectorI15DroidStoreOrderNS0_9allocatorIS2_EEEE
// MATCH 0x794758 _ZN19DroidStoreInterface17_RestorePurchasesEv
// MATCH 0x7948d0 _ZN19DroidStoreInterface18CheckSubscriptionsEv
// MATCH 0x794a3c _ZN19DroidStoreInterface16RefreshPurchasesEv
// MATCH 0x7946ec _ZN11SStoreErrorD2Ev
// MATCH 0x7924d0 _ZN19DroidStoreInterface14TestValidationEv
// NEAR 0x793638 _ZN19DroidStoreInterface18_UpdateProductDataEv
// MATCH 0x791a5c _ZN19DroidStoreInterface17ValidateSignatureERK15DroidStoreOrder
// MATCH 0x790fb4 _Z23DroidStore_initCallbackP7_JNIEnvP8_jobjectb
// MATCH 0x790fd0 _Z36DroidStore_cancelTransactionCallbackP7_JNIEnvP8_jobjectb
// MATCH 0x790fe0 _ZN19DroidStoreInterface20TransactionCancelledEb
// MATCH 0x7910a8 _Z34DroidStore_completeRestoreCallbackP7_JNIEnvP8_jobject
// MATCH 0x790c38 _ZN19DroidStoreInterface26UpdateSubscriptionCallbackERKNSt6__ndk16vectorI15DroidStoreOrderNS0_9allocatorIS2_EEEE
// MATCH 0x794e28 _ZN21CIAPSubscriptionEventD2Ev
// MATCH 0x794e64 _ZN21CIAPSubscriptionEventD0Ev
// MATCH 0x794ea0 _ZN21CIAPSubscriptionEvent7CanWaitEv
// NEAR 0x790278 _ZN19DroidStoreInterface25UpdateTransactionCallbackERKNSt6__ndk16vectorI15DroidStoreOrderNS0_9allocatorIS2_EEEEb
// MATCH 0x791e2c _ZN19DroidStoreInterface16CompletePurchaseERK15DroidStoreOrderb
// MATCH 0x792a18 _ZN19DroidStoreInterface18OnPurchaseVerifiedEPS_15DroidStoreOrderPK7NKError30NKResponsePaymentVerifyAndroid
// MATCH 0x792f0c _ZN19DroidStoreInterface13CompleteOrderERK15DroidStoreOrder
// MATCH 0x791cf0 _ZN19IAPCompletePurchaseC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_iS8_S8_S8_
// MATCH 0x794cfc _ZN19IAPCompletePurchaseD2Ev
// MATCH 0x794d8c _ZN19IAPCompletePurchaseD0Ev
// MATCH 0x78fe14 _Z36DroidStore_updateTransactionCallbackP7_JNIEnvP8_jobjectP13_jobjectArrayib
// MATCH 0x79084c _Z37DroidStore_updateSubscriptionCallbackP7_JNIEnvP8_jobjectP13_jobjectArrayi
// MATCH 0x79020c _ZN15DroidStoreOrderD2Ev
// MATCH 0x792c38 _ZN15DroidStoreOrderC2ERKS_
// MATCH 0x78fa44 _Z23DroidStore_itemCallbackP7_JNIEnvP8_jobjectP13_jobjectArray
// NEAR 0x7911c4 _ZN19DroidStoreInterface15ValidatePayloadERK15DroidStoreOrderRNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// SYM 0x7b3a60 _ZN19JSON_PropertyReaderC1Ev
// SYM 0x7b3a78 _ZN19JSON_PropertyReader5ResetEv
// MATCH 0x793b24 _ZN19DroidStoreInterface11_BuyProductERK18SProductDefinitionRKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x7943a4 _ZN16IAPBeginPurchaseC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiS8_S8_S8_
// MATCH 0x794f98 _ZN16IAPBeginPurchaseD2Ev
// MATCH 0x795010 _ZN16IAPBeginPurchaseD0Ev
// MATCH 0x795094 _ZN15IAPFailPurchaseD2Ev
// MATCH 0x7950f4 _ZN15IAPFailPurchaseD0Ev
// MATCH 0x7935cc _ZN7_JNIEnv9NewObjectEP7_jclassP10_jmethodIDz
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "json_reader.h"
#include <json_spirit_reader.h>
#include "string_helper.h"
#include "assert_reporter.h"
#include <algorithm>
#include <cctype>
#include <map>
#include "../loaders/md5wrapper.h"
#include <cstdlib>
#include <string>
#include <boost/bind.hpp>
#include "analytics.h"
#include "app.h"
#include "droid_store_interface.h"
#include "events.h"
#include "java_class.h"

// Handed to the delegates when the store reports a problem.
struct SStoreError {
  std::string unknown0;
  int code;
  std::string unknown20, unknown38, message;
};

// Which subscriptions are running.
class CIAPSubscriptionEvent : public IEvent {
public:
  explicit CIAPSubscriptionEvent(const std::map<std::string, long> &active) : unknown20(0), active(active) {}
  virtual bool CanWait() { return true; }
  std::string unknown8;
  long unknown20;
  std::map<std::string, long> active;  // +0x28
};

// A product was paid for.
class IAPCompletePurchase : public IEvent {
public:
  IAPCompletePurchase(const std::string &id, const std::string &payload, int kind, const std::string &fullPrice,
                      const std::string &unknown60, const std::string &price)
      : fullPrice(fullPrice), kind(kind), unknown28(unknown60), price(price), id(id), payload(payload) {}
  std::string fullPrice;                 // +8
  int kind;                              // +0x20
  std::string unknown28, price, id, payload;
};

// A purchase was asked for.
class IAPBeginPurchase : public IEvent {
public:
  IAPBeginPurchase(const std::string &id, int kind, const std::string &fullPrice, const std::string &unknown60,
                   const std::string &price)
      : fullPrice(fullPrice), kind(kind), unknown28(unknown60), price(price), id(id) {}
  std::string fullPrice;  // +8
  int kind;               // +0x20
  std::string unknown28, price, id;
};

class IAPFailPurchase : public IEvent {
public:
  IAPFailPurchase(const std::string &id, const std::string &extra, const std::string &reason)
      : reason(reason), id(id), extra(extra) {}
  std::string reason, id, extra;  // +8, +0x20, +0x38
};

std::string gPayloadSalt;  // 0xbe6950, its value is set by the file's start-up code, which is not matched yet

static inline bool Accepted(const NKError *error) {
  if (!error) return true;
  if (error->type == 3 && error->message == "ERR_PAYMENT_NOT_VALID") return false;
  return error->type != 8;
}

static inline void Fail(CStoreInterface *store, std::string why) { store->Unknown40(why); }

// Test data of one order: match.py reads the long ones from the binary.
#define BINARY_TEXT(address) BINARY_TEXT_##address
#ifndef BINARY_TEXT_0x242e00
#define BINARY_TEXT_0x242e00 ""
#define BINARY_TEXT_0x2368f9 ""
#define BINARY_TEXT_0x20fd70 ""
#endif

#define STORE_FILE "Platform/Droid/IAP/DroidStoreInterface.cpp"

void DroidStore_itemCallback(JNIEnv *env, jobject thiz, jobjectArray products);
void DroidStore_updateTransactionCallback(JNIEnv *env, jobject thiz, jobjectArray orders, jint result, bool restored);
void DroidStore_updateSubscriptionCallback(JNIEnv *env, jobject thiz, jobjectArray orders, jint result);
void DroidStore_initCallback(JNIEnv *env, jobject thiz, bool ready);
void DroidStore_cancelTransactionCallback(JNIEnv *env, jobject thiz, bool failed);
void DroidStore_completeRestoreCallback(JNIEnv *env, jobject thiz);

jobject gStore;
jmethodID gRequestPurchase;
jmethodID gRestorePurchases;
jmethodID gRequestProductInfo;
jmethodID gConsumeOrders;
jmethodID gAcknowledgeOrders;
jmethodID gTerminate;
jmethodID gVerifyPayload;
jmethodID gRequestSubscriptions;
jmethodID gRefreshPurchases;
DroidStoreInterface *gInterface;

CStoreInterface *CreateStoreInterface(CApp *app) { return new DroidStoreInterface(app); }

DroidStoreInterface::DroidStoreInterface(CApp *app)
    : CStoreInterface(app), store(kAmazon), type(0), restoring(false), unknown111(false) {}

DroidStoreInterface::~DroidStoreInterface() {
  if (JNIEnv *env = GetJNIEnv()) {
    if (gStore) {
      if (gTerminate) env->CallVoidMethod(gStore, gTerminate);
      env->DeleteGlobalRef(gStore);
    }
  }
}

void DroidStoreInterface::_InitStoreInterface() {
  gInterface = this;
  JNIEnv *env = GetJNIEnv();
  if (!env) return;
  jclass found;
  if (store == kAmazon) {
    found = env->FindClass("com/ninjakiwi/AmazonStore");
  } else if (store == kGoogle) {
    found = env->FindClass("com/ninjakiwi/GoogleStore");
  } else if (store == kNone) {
    found = env->FindClass("com/ninjakiwi/NoStore");
    unknown2c = false;
  } else {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x2e2, "Unsupported android store");
    return;
  }
  if (!found) return;
  type = (jclass)env->NewGlobalRef(found);
  gRequestProductInfo = env->GetMethodID(type, "requestProductInfo", "([Ljava/lang/String;[Ljava/lang/String;)I");
  gRequestPurchase = env->GetMethodID(type, "requestPurchase", "(Ljava/lang/String;Ljava/lang/String;ZZ)I");
  gRestorePurchases = env->GetMethodID(type, "requestRestorePurchases", "()I");
  gRequestSubscriptions = env->GetMethodID(type, "requestSubscriptions", "()I");
  gRefreshPurchases = env->GetMethodID(type, "refreshPurchases", "()I");
  gTerminate = env->GetMethodID(type, "terminate", "()V");
  if (store == kGoogle) {
    gConsumeOrders = env->GetMethodID(type, "consumeOrders", "([Ljava/lang/String;)I");
    gAcknowledgeOrders = env->GetMethodID(type, "acknowledgeOrders", "([Ljava/lang/String;)I");
    gVerifyPayload = env->GetMethodID(type, "verifyPayload", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)I");
  }
  if (store == kAmazon) gConsumeOrders = env->GetMethodID(type, "consumeOrders", "([Ljava/lang/String;)I");
  const JNINativeMethod methods[] = {
      {"_native_updateTransactionCallback", "([Lcom/ninjakiwi/Store$Order;IZ)V", (void *)DroidStore_updateTransactionCallback},
      {"_native_itemCallback", "([Lcom/ninjakiwi/Store$Product;)V", (void *)DroidStore_itemCallback},
      {"_native_initCallback", "(Z)V", (void *)DroidStore_initCallback},
      {"_native_updateSubscriptionCallback", "([Lcom/ninjakiwi/Store$Order;I)V", (void *)DroidStore_updateSubscriptionCallback},
      {"_native_cancelTransactionCallback", "(Z)V", (void *)DroidStore_cancelTransactionCallback},
      {"_native_completeRestoreCallback", "()V", (void *)DroidStore_completeRestoreCallback},
  };
  env->RegisterNatives(env->FindClass("com/ninjakiwi/Store"), methods, sizeof(methods) / sizeof(methods[0]));
  jmethodID constructor = env->GetMethodID(type, "<init>", "(Z)V");
  gStore = env->NewObject(type, constructor, 0);
  if (gStore) gStore = env->NewGlobalRef(gStore);
}

void DroidStoreInterface::ConsumeOrders(const std::vector<DroidStoreOrder> &orders) {
  if ((unsigned)store < 2) {
    JNIEnv *env = GetJNIEnv();
    if (!env || !gStore || !gConsumeOrders) {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x274,
                                          "0x96 Error - environment, object or pointer NULL");
      return;
    }
    jobjectArray tokens = env->NewObjectArray(orders.size(), env->FindClass("java/lang/String"), env->NewStringUTF(""));
    for (unsigned i = 0; i < orders.size(); ++i) {
      ScopedLocalRef<jstring> token(env->NewStringUTF(orders[i].token.c_str()));
      env->SetObjectArrayElement(tokens, i, token.object);
    }
    int error = env->CallIntMethod(gStore, gConsumeOrders, tokens);
    if (error)
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x285, "0x98 Error - returned error: %d", error);
  }
}

void DroidStoreInterface::AcknowledgeOrders(const std::vector<DroidStoreOrder> &orders) {
  if (store == kGoogle) {
    JNIEnv *env = GetJNIEnv();
    if (!env || !gStore || !gAcknowledgeOrders) {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x29a,
                                          "0x96 Error - environment, object or pointer NULL");
      return;
    }
    jobjectArray tokens = env->NewObjectArray(orders.size(), env->FindClass("java/lang/String"), env->NewStringUTF(""));
    for (unsigned i = 0; i < orders.size(); ++i) {
      ScopedLocalRef<jstring> token(env->NewStringUTF(orders[i].token.c_str()));
      env->SetObjectArrayElement(tokens, i, token.object);
    }
    int error = env->CallIntMethod(gStore, gAcknowledgeOrders, tokens);
    if (error)
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x2ab, "0x98 Error - returned error: %d", error);
  }
}

void DroidStoreInterface::_RestorePurchases() {
  PurchaseStarted();
  JNIEnv *env = GetJNIEnv();
  if (!env || !gStore || !gRestorePurchases || restoring) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x3a9,
                                        "RestorePurchases cannot be called. env %d, store %d, restore %d", env, gStore,
                                        gRestorePurchases);
    Fail(this, "An Error Occurred.");
  } else {
    int error = env->CallIntMethod(gStore, gRestorePurchases);
    if (error) {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x3b4, "RestorePurchases returned error: %d",
                                          error);
      Fail(this, "An Error Occurred.");
    }
  }
}

void DroidStoreInterface::CheckSubscriptions() {
  JNIEnv *env = GetJNIEnv();
  if (!env || !gStore || !gRequestSubscriptions) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x3bf,
                                        "CheckSubscriptions cannot be called. env %d, store %d, RequestSubs %d", env,
                                        gStore, gRequestSubscriptions);
    Fail(this, "An Error Occurred.");
  } else {
    int error = env->CallIntMethod(gStore, gRequestSubscriptions);
    if (error) {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x3ca, "CheckSubscriptions returned error: %d",
                                          error);
      Fail(this, "An Error Occurred.");
    }
  }
}

void DroidStoreInterface::RefreshPurchases() {
  PurchaseStarted();
  JNIEnv *env = GetJNIEnv();
  if (!env || !gStore || !gRefreshPurchases) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x3d8,
                                        "RefreshPurchases cannot be called. env %d, store %d, ResfreshPurchases %d",
                                        env, gStore, gRefreshPurchases);
    SStoreError error;
    error.code = 1;
    error.message = StringHelper::Format("RefreshPurchases cannot be called. env %d, store %d, product %d", env, gStore,
                                         gRefreshPurchases);
    Unknown20(&error);
  } else {
    int result = env->CallIntMethod(gStore, gRefreshPurchases);
    if (result) {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x3e6, "RefreshPurchases returned error: %d",
                                          result);
      SStoreError error;
      error.code = result == 2 ? 12 : 2;
      error.message = StringHelper::Format("RefreshPurchases returned error: %d", result);
      Unknown20(&error);
    }
  }
}

// Checks the signature of a made up order for one of the products.
void DroidStoreInterface::TestValidation() {
  if (store != kGoogle) return;
  if (products.empty()) return;
  int pick = rand() % products.size();
  std::string product = products[pick].platformId.c_str();
  DroidStoreOrder order;
  order.product = product;
  order.state = 0;
  order.payload = "{\"orderId\":\"4153479769294683808\",\"packageName\":\"" + name + "\",\"productId\":\"" + product +
               BINARY_TEXT(0x242e00);
  order.signature = BINARY_TEXT(0x2368f9);
  order.token = BINARY_TEXT(0x20fd70);
  order.acknowledged = true;
  restoring = ValidateSignature(order);
}

// NEAR: the block that fills ids is placed before the loop test in the original.
void DroidStoreInterface::_UpdateProductData() {
  JNIEnv *env = GetJNIEnv();
  if (!env || !gStore || !gRequestProductInfo) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x32c,
                                        "Request product data error - environment, object or pointer NULL\n env: %p\n "
                                        "gStoreObject: %p\n gRequestProductInfo: %p",
                                        env, gStore, gRequestProductInfo);
    Unknown38();
    return;
  }
  std::vector<std::string> ids, subscriptionIds;
  for (SProductDefinition &product : products) {
    if (product.subscription) subscriptionIds.push_back(product.platformId);
    else ids.push_back(product.platformId);
  }
  jobjectArray names = env->NewObjectArray(ids.size(), env->FindClass("java/lang/String"), env->NewStringUTF(""));
  jobjectArray subscriptionNames =
      env->NewObjectArray(subscriptionIds.size(), env->FindClass("java/lang/String"), env->NewStringUTF(""));
  for (unsigned i = 0; i < ids.size(); ++i) {
    ScopedLocalRef<jstring> id(env->NewStringUTF(ids[i].c_str()));
    env->SetObjectArrayElement(names, i, id.object);
  }
  for (unsigned i = 0; i < subscriptionIds.size(); ++i) {
    ScopedLocalRef<jstring> id(env->NewStringUTF(subscriptionIds[i].c_str()));
    env->SetObjectArrayElement(subscriptionNames, i, id.object);
  }
  if (env->CallIntMethod(gStore, gRequestProductInfo, names, subscriptionNames)) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x353,
                                        "Request product data error - requestProductInfo returned error");
    Unknown38();
  }
  unknown111 = true;
  TestValidation();
}

bool DroidStoreInterface::ValidateSignature(const DroidStoreOrder &order) {
  if (store != kGoogle) return true;
  JNIEnv *env = GetJNIEnv();
  if (env && gStore && gVerifyPayload) {
    ScopedLocalRef<jstring> key(env->NewStringUTF(licenseKey.c_str()));
    ScopedLocalRef<jstring> json(env->NewStringUTF(order.payload.c_str()));
    ScopedLocalRef<jstring> signature(env->NewStringUTF(order.signature.c_str()));
    return env->CallIntMethod(gStore, gVerifyPayload, key.object, json.object, signature.object) != 0;
  }
  NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x1ee, "0x84 Error - environment, object or pointer NULL");
  return false;
}

void DroidStore_initCallback(JNIEnv *env, jobject thiz, bool ready) {
  gInterface->unknown28 = true;
  gInterface->unknown29 = ready;
  gInterface->unknown2a = true;
}

static inline void Failed(CStoreInterface *store, std::string why) { store->PurchaseFailed(why); }
void DroidStoreInterface::TransactionCancelled(bool failed) {
  if (failed) Fail(this, "Cancelled");
  Failed(this, "Cancelled");
}

void DroidStore_cancelTransactionCallback(JNIEnv *env, jobject thiz, bool failed) {
  gInterface->TransactionCancelled(failed);
}

void DroidStore_completeRestoreCallback(JNIEnv *env, jobject thiz) { gInterface->Unknown48(); }

void DroidStoreInterface::UpdateSubscriptionCallback(const std::vector<DroidStoreOrder> &orders) {
  NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x138,
                                      "UpdateSubscriptionCallback:: Num Orders: %d", orders.size());
  std::map<std::string, long> active;
  for (unsigned i = 0; i < orders.size(); ++i) {
    std::string payload = "";
    bool valid = ValidatePayload(orders[i], payload);
    valid = ValidateSignature(orders[i]) && valid;
    if (valid) {
      std::string product = orders[i].product;
      std::string id = _GetGenericIDFromPlatformID(product);
      active[id] = 0;
    } else {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x15b, "UpdateSubscriptionCallback:: Subscription Product %d is Invalid. ID: %s", i, orders[i].product.c_str());
    }
  }
  app->events->Post(new CIAPSubscriptionEvent(active));
}

// NEAR: only the order of the landing pads differs.
void DroidStoreInterface::UpdateTransactionCallback(const std::vector<DroidStoreOrder> &orders, bool restored) {
  for (unsigned i = 0; i < orders.size(); ++i) {
    std::string payload = "";
    bool valid = ValidatePayload(orders[i], payload);
    bool signatureValid = ValidateSignature(orders[i]);
    std::map<std::string, std::string> values;
    values.insert(std::pair<std::string, std::string>("ID", orders[i].product));
    DGAnalytics::Get()->Purchase("Purchase Complete", values, SPrice(0, ""), 0, 2);
    switch (orders[i].state) {
      case 0: {
        SProductDefinition *product = GetProduct(orders[i].product);
        app->events->Post(new IAPCompletePurchase(product->id, payload, product->kind, product->fullPrice,
                                                  product->unknown60, product->price));
      }
      case 1:
        if (valid && signatureValid) {
          CompletePurchase(orders[i], orders[i].state == 1);
        } else {
          NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x110, "Malformed Product request");
          Unknown30();
          Failed(this, "Cancelled");
        }
        break;
      case 2:
        Failed(this, "Cancelled");
        break;
      case 4:
        Failed(this, "Pending");
        break;
      default:
        NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x125, "Unknown purchase state (%d) received for order product %s", orders[i].state,
                                            orders[i].product.c_str());
        break;
    }
  }
  if (orders.size() == 0) Failed(this, "Cancelled");
  if (store == kAmazon) ConsumeOrders(orders);
  if (store != kAmazon && restored) Unknown48();
}

const std::string GetStringField(JNIEnv *env, jobject object, jfieldID field);  // 0x781b60, const: it is copied


void DroidStore_itemCallback(JNIEnv *env, jobject thiz, jobjectArray products) {
  int count = env->GetArrayLength(products);
  jclass type = env->FindClass("com/ninjakiwi/Store$Product");
  jfieldID id = env->GetFieldID(type, "ID", "Ljava/lang/String;");
  jfieldID name = env->GetFieldID(type, "Name", "Ljava/lang/String;");
  jfieldID description = env->GetFieldID(type, "Description", "Ljava/lang/String;");
  jfieldID price = env->GetFieldID(type, "Price", "Ljava/lang/String;");
  jfieldID currency = env->GetFieldID(type, "CurrencyCode", "Ljava/lang/String;");
  for (int i = 0; i < count; ++i) {
    jobject object = env->GetObjectArrayElement(products, i);
    const std::string productId = GetStringField(env, object, id);
    SProductDefinition *product = gInterface->GetProduct(productId);
    if (product) {
      product->unknown18 = GetStringField(env, object, name);
      product->unknown30 = GetStringField(env, object, description);
      product->price = GetStringField(env, object, price);
      product->unknown60 = GetStringField(env, object, currency);
      product->unknown78 = product->price;
      product->unknown78.erase(std::remove_if(product->unknown78.begin(), product->unknown78.end(), std::not1(std::ptr_fun(::isdigit))),
                               product->unknown78.end());
    } else {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x5b, "Products on the store that are not in-game. We don't have a way to determine if they are consumable or not.");
    }
  }
  gInterface->Unknown38();
}

void DroidStore_updateTransactionCallback(JNIEnv *env, jobject thiz, jobjectArray orders, jint result, bool restored) {
  int count = env->GetArrayLength(orders);
  jclass type = env->FindClass("com/ninjakiwi/Store$Order");
  jfieldID productId = env->GetFieldID(type, "sProductID", "Ljava/lang/String;");
  jfieldID purchaseState = env->GetFieldID(type, "nPurchaseState", "I");
  jfieldID payload = env->GetFieldID(type, "sPayload", "Ljava/lang/String;");
  jfieldID signature = env->GetFieldID(type, "sSig", "Ljava/lang/String;");
  jfieldID token = env->GetFieldID(type, "sToken", "Ljava/lang/String;");
  jfieldID acknowledged = env->GetFieldID(type, "bIsAcknowledged", "Z");
  std::vector<DroidStoreOrder> list;
  for (int i = 0; i < count; ++i) {
    jobject object = env->GetObjectArrayElement(orders, i);
    DroidStoreOrder order;
    order.product = GetStringField(env, object, productId);
    order.state = result ? 2 : env->GetIntField(object, purchaseState);
    order.payload = GetStringField(env, object, payload);
    order.signature = GetStringField(env, object, signature);
    order.token = GetStringField(env, object, token);
    order.acknowledged = env->GetBooleanField(object, acknowledged) != 0;
    list.push_back(order);
  }
  gInterface->UpdateTransactionCallback(list, restored);
}

void DroidStore_updateSubscriptionCallback(JNIEnv *env, jobject thiz, jobjectArray orders, jint result) {
  int count = env->GetArrayLength(orders);
  jclass type = env->FindClass("com/ninjakiwi/Store$Order");
  jfieldID productId = env->GetFieldID(type, "sProductID", "Ljava/lang/String;");
  jfieldID purchaseState = env->GetFieldID(type, "nPurchaseState", "I");
  jfieldID payload = env->GetFieldID(type, "sPayload", "Ljava/lang/String;");
  jfieldID signature = env->GetFieldID(type, "sSig", "Ljava/lang/String;");
  jfieldID token = env->GetFieldID(type, "sToken", "Ljava/lang/String;");
  jfieldID acknowledged = env->GetFieldID(type, "bIsAcknowledged", "Z");
  std::vector<DroidStoreOrder> list;
  for (int i = 0; i < count; ++i) {
    jobject object = env->GetObjectArrayElement(orders, i);
    DroidStoreOrder order;
    order.product = GetStringField(env, object, productId);
    order.state = result ? 2 : env->GetIntField(object, purchaseState);
    order.payload = GetStringField(env, object, payload);
    order.signature = GetStringField(env, object, signature);
    order.token = GetStringField(env, object, token);
    order.acknowledged = env->GetBooleanField(object, acknowledged) != 0;
    list.push_back(order);
  }
  gInterface->UpdateSubscriptionCallback(list);
}

// The order's data has to agree with the order, and each order id is only paid out once: the app remembers it under its
// own name's preferences.
// NEAR: the same size, 46 words differ in registers and the order of two stores.
bool DroidStoreInterface::ValidatePayload(const DroidStoreOrder &order, std::string &payload) {
  if (store != kGoogle) return true;
  json_spirit::mValue value;
  if (!json_spirit::read(order.payload, value)) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x18c, "Data Invalid 0x63");
    return false;
  }
  const json_spirit::mObject object = value.get_obj();
  JSON_PropertyReader reader;
  reader.SetObject(object);
  std::string productId = "";
  reader.TryRead(productId, "productId");
  if (productId != order.product) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x19b, "Data Invalid 0xC1");
    return false;
  }
  int state = 2;
  reader.TryRead(state, "purchaseState");
  if (state != 0 || !((unsigned)order.state < 2)) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x1a5, "Data Invalid 0xD0");
    return false;
  }
  if (order.state == 1) return true;
  std::string orderId("");
  if (!reader.TryRead(orderId, "orderId")) {
    DGAnalytics::Get()->Send(CTrackingEvent("missingGoogleOrderId").Add("productId", productId), true, 0, 2);
    return true;
  } else {
    payload = orderId;
    CJavaClass activity(GetActivity());
    std::string prefs = "com.ninjakiwi";
    if (!activity.Call("getBundleName", "()Ljava/lang/String;", &prefs)) {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x1c3, "Invalid bundle");
    }
    prefs = prefs + ".prefs";
    JNIEnv *env = GetJNIEnv();
    ScopedLocalRef<jstring> key(env->NewStringUTF(orderId.c_str()));
    ScopedLocalRef<jstring> file(env->NewStringUTF(prefs.c_str()));
    int used;
    activity.Call("getValueFromKey", "(Ljava/lang/String;Ljava/lang/String;I)I", &used, file.object, key.object, -1);
    bool fresh = used == -1;
    if (fresh) {
      used = rand() % 200 + 1;
      activity.Call("storeKeyValuePair", "(Ljava/lang/String;Ljava/lang/String;I)V", (void *)0, file.object, key.object,
                    used);
    } else {
      NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x1d5, "Data Invalid 0xE8");
    }
    return fresh;
  }
}

// The original's __PRETTY_FUNCTION__ calls the product type SProductInfo; here it is still SProductDefinition, the
// name CStoreInterface uses.
#define BUY_FUNCTION "virtual bool DroidStoreInterface::_BuyProduct(const SProductInfo &, const std::string &)"
bool DroidStoreInterface::_BuyProduct(const SProductDefinition &product, const std::string &item) {
  PurchaseStarted();
  app->events->Post(new IAPBeginPurchase(product.id, product.kind, product.fullPrice, product.unknown60, product.price));
  JNIEnv *env = GetJNIEnv();
  if (!env || !gStore || !gRequestPurchase || restoring || !unknown111) {
    SStoreError error;
    error.unknown0 = product.id;
    error.code = 1;
    error.unknown20 = "";
    error.unknown38 = "";
    error.message = StringHelper::Format("BuyProduct cannot be called. env %d, store %d, product %d", env, gStore,
                                         gRequestPurchase);
    NKAssertReporter::Instance().Report(STORE_FILE, BUY_FUNCTION, 0x36e, error.message.c_str());
    app->events->Post(new IAPFailPurchase(product.id, "", "SystemNotReady"));
    Unknown20(&error);
    return false;
  }
  jstring developerPayload;
  if (store == kGoogle) {
    std::string text = gPayloadSalt + product.platformId;
    md5wrapper md5;
    std::string hash = md5.getHashFromString(text);
    developerPayload = env->NewStringUTF(hash.c_str());
  } else {
    developerPayload = env->NewStringUTF(item.c_str());
  }
  ScopedLocalRef<jstring> platformId(env->NewStringUTF(product.platformId.c_str()));
  bool subscription = product.subscription, other = product.unknownca;
  int result = env->CallIntMethod(gStore, gRequestPurchase, platformId.object, developerPayload, subscription,
                                  other);
  env->DeleteLocalRef(developerPayload);
  bool success = result == 0;
  if (!success) {
    SStoreError error;
    error.unknown0 = product.id;
    error.code = result == 2 ? 12 : 2;
    error.unknown20 = "";
    error.unknown38 = "";
    error.message = StringHelper::Format("BuyProduct returned error: %d", result);
    NKAssertReporter::Instance().Report(STORE_FILE, BUY_FUNCTION, 0x395, error.message.c_str());
    app->events->Post(new IAPFailPurchase(product.id, "", "SystemFailure"));
    Unknown20(&error);
  }
  return success;
}

bool DroidStoreInterface::CompletePurchase(const DroidStoreOrder &order, bool restored) {
  NKRequestPaymentVerifyAndroid request;
  request.receipt = order.payload;
  request.signature = order.signature;
  request.isRestore = restored;
  request.itemid = order.product;
  request.nexusCreator = unknown90;
  SProductDefinition *product = GetProduct(order.product);
  if (product) {
    request.currency = product->unknown60;
    if (!product->unknown78.empty()) request.price = std::stoi(product->unknown78);
  }
  NKManager::Get()->GetModules()->GetIAPVerification()->VerifyAndroid(
      request, boost::bind(&DroidStoreInterface::OnPurchaseVerified, this, order, _1, _2));
  return true;
}

void DroidStoreInterface::OnPurchaseVerified(DroidStoreInterface *store, DroidStoreOrder order, const NKError *error,
                                             NKResponsePaymentVerifyAndroid response) {
  if (!store->unknown2b) {
    store->ProductPurchased(order.product);
    store->CompleteOrder(order);
    return;
  }
  bool accepted = Accepted(error);
  if (response.receipt.valid && accepted) {
    if ((unsigned)order.state < 2) {
      store->ProductPurchased(order.product);
      store->CompleteOrder(order);
    } else {
      Failed(store, "Cancelled");
    }
  } else {
    store->Unknown30();
    Failed(store, "Cancelled");
  }
}

void DroidStoreInterface::CompleteOrder(const DroidStoreOrder &order) {
  SProductDefinition *product = GetProduct(order.product);
  if (!product) return;
  if (product->consumable) {
    ConsumeOrders(std::vector<DroidStoreOrder>(1, order));
  } else if (store == kGoogle && !order.acknowledged) {
    AcknowledgeOrders(std::vector<DroidStoreOrder>(1, order));
  }
}
