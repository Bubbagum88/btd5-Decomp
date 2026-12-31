// Buying with real money: the list of products, the state of the store and who is told about purchases.
// CStoreInterface, SProductDefinition, BuyProduct, _IsOnline and _GetGenericIDFromPlatformID are in the binary,
// RefreshPurchases, CheckSubscriptions and the four pure functions are named in the Android store. There the product
// type is called SProductInfo; the destructor symbol says SProductDefinition. The other names are ours.
#pragma once
#include <string>
#include <vector>
#include <boost/thread/recursive_mutex.hpp>

class CApp;

struct SProductDefinition {
  std::string id, unknown18, unknown30, price, unknown60, unknown78, fullPrice;
  int kind;                                  // +0xa8
  std::string platformId;                    // +0xb0, the id the platform's store uses
  bool consumable, subscription, unknownca;  // +0xc8
};

class IStoreDelegate {
public:
  virtual ~IStoreDelegate() {}
  virtual void PurchaseStarted() {}
  virtual void PurchaseFailed(std::string id) {}
  virtual void Unknown20(void *value) {}
  virtual void ProductPurchased(std::string id) {}
  virtual void Unknown30() {}
  virtual void Unknown38() {}
  virtual void Unknown40(std::string id) {}
  virtual void Unknown48() {}
};

class CStoreInterface {
public:
  CStoreInterface(CApp *app);  // 0x83a8b8
  virtual ~CStoreInterface() = 0;  // 0x83a9dc
  virtual void RefreshPurchases() {}       // 0x83bfc4
  virtual bool Unknown3() { return false; }  // 0x794cf4
  virtual void CheckSubscriptions() {}       // 0x83bfc8
  virtual bool Unknown5() { return false; }  // 0x83bfcc
  virtual void _InitStoreInterface() = 0;
  virtual void _UpdateProductData() = 0;
  virtual bool _BuyProduct(const SProductDefinition &product, const std::string &item) = 0;
  virtual void _RestorePurchases() = 0;
  virtual bool _IsOnline();                                               // 0x83bf08
  virtual std::string _GetGenericIDFromPlatformID(std::string &platformId);  // 0x83bf60

  void SetName(std::string name);                                         // 0x83ab00
  int GetState();                                                         // 0x83ab24
  void SetProducts(const std::vector<SProductDefinition> &list);          // 0x83ab74
  bool BuyProduct(const std::string &id, const std::string &screen, const std::string &item);  // 0x83abc0
  SProductDefinition *GetProduct(const std::string &id);                  // 0x83afb8
  void OnProductPurchased(const std::string &platformId);                 // 0x83b768
  void ProductPurchased(std::string platformId);                          // 0x83b7c0
  void RestorePurchases();                                                        // 0x83b898
  void AddDelegate(IStoreDelegate *delegate);                             // 0x83b8a4
  void RemoveDelegate(IStoreDelegate *delegate);                          // 0x83ba1c
  void PurchaseStarted();                                                 // 0x83bab8
  void PurchaseFailed(const std::string &id);                             // 0x83bb40
  void Unknown20(void *value);                                            // 0x83bc10
  void Unknown38();                                                       // 0x83bca0
  void Unknown40(const std::string &id);                                  // 0x83bd28
  void Unknown48();                                                       // 0x83bdf8
  void Unknown30();                                                       // 0x83be80

  std::vector<SProductDefinition> products;  // +0x8
  CApp *app;                                 // +0x20
  bool unknown28, unknown29, unknown2a, unknown2b;
  bool unknown2c;                            // +0x2c
  std::string unknown30, unknown48, name;    // +0x30, +0x48, +0x60
  std::vector<SProductDefinition> unknown78; // +0x78
  std::string unknown90;                     // +0x90
  std::vector<IStoreDelegate *> delegates;   // +0xa8
  boost::recursive_mutex mutex;              // +0xc0
};
