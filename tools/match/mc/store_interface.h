// The app stores' side of buying. CStoreInterface and CStoreInterfaceDelegate are in the binary, the rest of the names are ours.
#pragma once
#include <string>
#include <vector>

struct SProductInfo {
  SProductInfo(std::string productId, std::string storeName, bool isConsumable,
               std::string fallbackPrice, bool unknownC9 = false, int unknownA8 = 0, bool unknownCA = false) {
    id = productId;
    storeId = storeName;
    consumable = isConsumable;
    price = fallbackPrice;
    priceAgain = fallbackPrice;
    this->unknownA8 = unknownA8;
    this->unknownC9 = unknownC9;
    this->unknownCA = unknownCA;
  }
  std::string id;           // +0x0
  std::string title;        // +0x18
  std::string description;  // +0x30
  std::string price;        // +0x48
  std::string unknown60;
  std::string unknown78;
  std::string priceAgain;   // +0x90
  int unknownA8;
  std::string storeId;      // +0xb0, the store's own name for it
  bool consumable;          // +0xc8
  bool unknownC9;
  bool unknownCA;
};

class CStoreInterfaceDelegate {
public:
  virtual ~CStoreInterfaceDelegate() {}
  virtual void Unknown2() {}
  virtual void Unknown3() {}
  virtual void Unknown4() {}
  virtual void Unknown5() {}
  virtual void Unknown6() {}
  virtual void LoadLocalizedTitles() {}
  virtual void Unknown8() {}
  virtual void Unknown9() {}
};

class CStoreInterface {
public:
  void AddDelegate(CStoreInterfaceDelegate *delegate);        // 0xd79bb8
  void RemoveDelegate(CStoreInterfaceDelegate *delegate);     // 0xd79c88
  SProductInfo *FindProduct(const std::string &id);           // 0xd795c0
  void RestorePurchases();                                    // 0xd79bac
  void RequestProducts(const std::vector<SProductInfo> &all);  // 0xc78fb8
};
