// The Android store: in-app purchases through GoogleStore or AmazonStore on the Java side. DroidStoreInterface,
// DroidStoreOrder and the method signatures in the asserts are in the binary, member names are ours.
#pragma once
#include <jni.h>
#include <string>
#include <vector>
#include "store_interface.h"

// Only the parts that this file reads are laid out.
struct DroidStoreOrder {
  std::string unknown0, unknown18, unknown30;
  int unknown48;
  std::string token;  // +0x50
  int unknown68;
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
  void SetLicenseKey(const std::string &key) { licenseKey = key; }

  int store;                // +0xe8, an eStore
  jclass type;              // +0xf0
  std::string licenseKey;   // +0xf8
  bool restoring;           // +0x110
  bool unknown111;
};
