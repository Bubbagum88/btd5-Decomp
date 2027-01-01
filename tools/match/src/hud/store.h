// What the game buys with real money. CStoreInterface and CStoreInterfaceDelegate are in the binary, most names of the
// functions are ours.
#pragma once
#include <string>

struct SProductInfo;
class CStoreInterfaceDelegate {
public:
  virtual ~CStoreInterfaceDelegate() {}
  virtual void PurchaseStarted() {}                              // names by what the upgrade panel does in them
  virtual void PurchaseEnded() {}
  virtual void PurchaseFailed(const SProductInfo &product) {}
  virtual void ProductPurchased(std::string id) {}               // in the binary
  virtual void PurchaseCancelled(std::string id) {}
  virtual void PurchasesRestored() {}
  virtual void RestoreEnded() {}
  virtual void RestoreFailed() {}
};
class CStoreInterface {
public:
  enum { NOT_ALLOWED = 3, READY = 4 };                           // a guess, by the messages
  int GetState();                                                // 0x83ab24
  SProductInfo *Find(const std::string &id);                     // 0x83afb8
  void BuyProduct(const std::string &id, const std::string &screen, const std::string &item);  // 0x83abc0, in the binary
  void AddDelegate(CStoreInterfaceDelegate *d);                  // 0x83b8a4
  void RemoveDelegate(CStoreInterfaceDelegate *d);               // 0x83ba1c
  void OnProductPurchased(const std::string &platformId);        // 0x83b768
  void RestorePurchases();                                       // 0x83b898

  char pad0[0x2c];
  bool isAvailable;                                              // +0x2c, a guess
};
