// The Android store: in-app purchases through GoogleStore or AmazonStore on the Java side. DroidStoreInterface,
// DroidStoreOrder and the method signatures in the asserts are in the binary, member names are ours.
#pragma once
#include <jni.h>
#include <string>
#include <vector>
#include "nk_iap.h"
#include "store_interface.h"

// A purchase as the Java side hands it over.
struct DroidStoreOrder {
  std::string product;                  // +0, the names of the Java fields
  int state;                            // +0x18
  std::string payload, signature, token;   // +0x20, +0x38, +0x50
  bool acknowledged;
};
static_assert(sizeof(DroidStoreOrder) == 0x70, "size read from the order loops");

class DroidStoreInterface : public CStoreInterface {
public:
  enum eStore { kGoogle, kAmazon, kNone };

  explicit DroidStoreInterface(CApp *app);
  virtual ~DroidStoreInterface();
  virtual void RefreshPurchases();                                  // 0x794a3c
  virtual void CheckSubscriptions();                                // 0x7948d0
  virtual void _InitStoreInterface();                               // 0x793230
  virtual void _UpdateProductData();                                // 0x793638
  virtual bool _BuyProduct(const SProductDefinition &product, const std::string &item);  // 0x793b24
  virtual void _RestorePurchases();                                 // 0x794758

  void ConsumeOrders(const std::vector<DroidStoreOrder> &orders);      // 0x7921a4
  void AcknowledgeOrders(const std::vector<DroidStoreOrder> &orders);  // 0x793004
  bool ValidateSignature(const DroidStoreOrder &order);             // 0x791a5c
  void TestValidation();                                              // 0x7924d0, name is ours
  void TransactionCancelled(bool failed);                             // 0x790fe0, name is ours
  void UpdateSubscriptionCallback(const std::vector<DroidStoreOrder> &orders);  // 0x790c38
  bool ValidatePayload(const DroidStoreOrder &order, std::string &payload);     // 0x7911c4
  void UpdateTransactionCallback(const std::vector<DroidStoreOrder> &orders, bool restored);  // 0x790278
  bool CompletePurchase(const DroidStoreOrder &order, bool restored);            // 0x791e2c, name is ours
  static void OnPurchaseVerified(DroidStoreInterface *store, DroidStoreOrder order, const NKError *error,
                                 NKResponsePaymentVerifyAndroid response);       // 0x792a18, name is ours
  void CompleteOrder(const DroidStoreOrder &order);                              // 0x792f0c, name is ours
  void SetLicenseKey(const std::string &key) { licenseKey = key; }

  int store;                // +0xe8, an eStore
  jclass type;              // +0xf0
  std::string licenseKey;   // +0xf8
  bool restoring;           // +0x110, also the result of the last TestValidation
  bool unknown111;
};
