// BTD5
// MATCH 0x791c2c _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA3_KcRKS6_Lb0EEEOT_OT0_
// MATCH 0x794cf4 _ZN15CStoreInterface8Unknown3Ev
// MATCH 0x839fbc __cxx_global_array_dtor.23
// MATCH 0x83a0e0 __cxx_global_array_dtor.45
// MATCH 0x83a36c _GLOBAL__sub_I_StoreInterface.cpp
// MATCH 0x83a8b8 _ZN15CStoreInterfaceC2EP4CApp
// MATCH 0x83a9dc _ZN15CStoreInterfaceD2Ev
// MATCH 0x83aafc _ZN15CStoreInterfaceD0Ev
// MATCH 0x83ab00 _ZN15CStoreInterface7SetNameENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x83ab24 _ZN15CStoreInterface8GetStateEv
// MATCH 0x83ab74 _ZN15CStoreInterface11SetProductsERKNSt6__ndk16vectorI18SProductDefinitionNS0_9allocatorIS2_EEEE
// MATCH 0x83abc0 _ZN15CStoreInterface10BuyProductERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_
// MATCH 0x83afb8 _ZN15CStoreInterface10GetProductERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x83b6a4 _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA19_KcRKS6_Lb0EEEOT_OT0_
// MATCH 0x83b768 _ZN15CStoreInterface18OnProductPurchasedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x83b7c0 _ZN15CStoreInterface16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x83b898 _ZN15CStoreInterface16RestorePurchasesEv
// MATCH 0x83b8a4 _ZN15CStoreInterface11AddDelegateEP14IStoreDelegate
// MATCH 0x83ba1c _ZN15CStoreInterface14RemoveDelegateEP14IStoreDelegate
// MATCH 0x83bab8 _ZN15CStoreInterface15PurchaseStartedEv
// MATCH 0x83bb40 _ZN15CStoreInterface14PurchaseFailedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x83bc10 _ZN15CStoreInterface9Unknown20EPv
// MATCH 0x83bca0 _ZN15CStoreInterface9Unknown38Ev
// MATCH 0x83bd28 _ZN15CStoreInterface9Unknown40ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x83bdf8 _ZN15CStoreInterface9Unknown48Ev
// MATCH 0x83be80 _ZN15CStoreInterface9Unknown30Ev
// MATCH 0x83bf08 _ZN15CStoreInterface9_IsOnlineEv
// MATCH 0x83bf60 _ZN15CStoreInterface27_GetGenericIDFromPlatformIDERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x83bfc4 _ZN15CStoreInterface16RefreshPurchasesEv
// MATCH 0x83bfc8 _ZN15CStoreInterface18CheckSubscriptionsEv
// MATCH 0x83bfcc _ZN15CStoreInterface8Unknown5Ev
// MATCH 0x83bfd4 _ZNSt6__ndk16vectorI18SProductDefinitionNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x839e98 __cxx_global_array_dtor
// The part of the store that is the same on every platform. The file name IAP/StoreInterface.cpp is in the binary.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <algorithm>
#include <cctype>
#include <map>
#include "analytics.h"
#include "app.h"
#include "assert_reporter.h"
#include "store_interface.h"
#include "system_info.h"

bool _NKAssert(bool condition, const char *message, const char *file, const char *function, int line);  // 0x752920

#define STORE_FILE "IAP/StoreInterface.cpp"

CStoreInterface::CStoreInterface(CApp *app)
    : app(app), unknown28(false), unknown29(false), unknown2a(false), unknown2b(false), unknown2c(true), unknown90("") {}

CStoreInterface::~CStoreInterface() {}

void CStoreInterface::SetName(std::string name) {
  this->name = name;
  _InitStoreInterface();
}

int CStoreInterface::GetState() {
  bool online = _IsOnline();
  int state = online ? 4 : 3;
  if (!unknown2a) state = 2;
  if (!unknown29) state = 1;
  if (!unknown28) state = 0;
  return state;
}

void CStoreInterface::SetProducts(const std::vector<SProductDefinition> &list) {
  if (list.size() != 0) products = list;
  _UpdateProductData();
}

bool CStoreInterface::BuyProduct(const std::string &id, const std::string &screen, const std::string &item) {
  if (app->GetReachability() == 0) {
    ShowMessageBox("An Internet Connection is required. Please Connect and try again.", "No Connection");
    return false;
  }
  SProductDefinition *product = GetProduct(id);
  if (!product) {
    NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x93,
                                        "Tried to purchase invalid product ID %s.", id.c_str());
    return false;
  }
  std::map<std::string, std::string> values;
  values.insert(std::pair<std::string, std::string>("ID", id));
  values.insert(std::pair<std::string, std::string>("Originating Screen", screen));
  DGAnalytics::Get()->Purchase("Purchase Started", values, SPrice(0, ""), 0, 2);
  return _BuyProduct(*product, item);
}

// The product with this id or this platform id, compared without case.
SProductDefinition *CStoreInterface::GetProduct(const std::string &id) {
  std::string wanted = id;
  std::transform(wanted.begin(), wanted.end(), wanted.begin(), ::tolower);
  std::string platformId;
  std::string genericId;
  for (size_t i = 0; i < products.size(); ++i) {
    platformId = products[i].platformId;
    std::transform(platformId.begin(), platformId.end(), platformId.begin(), ::tolower);
    genericId = products[i].id;
    std::transform(genericId.begin(), genericId.end(), genericId.begin(), ::tolower);
    if (wanted == platformId || wanted == genericId) return &products[i];
  }
  return 0;
}

void CStoreInterface::OnProductPurchased(const std::string &platformId) { ProductPurchased(platformId); }

void CStoreInterface::ProductPurchased(std::string platformId) {
  SProductDefinition *product = GetProduct(platformId);
  if (!product) return;
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->ProductPurchased(product->id);
  }
}

void CStoreInterface::RestorePurchases() { _RestorePurchases(); }

void CStoreInterface::AddDelegate(IStoreDelegate *delegate) {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  if (std::find(delegates.begin(), delegates.end(), delegate) == delegates.end()) delegates.push_back(delegate);
}

void CStoreInterface::RemoveDelegate(IStoreDelegate *delegate) {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  std::vector<IStoreDelegate *>::iterator found = std::find(delegates.begin(), delegates.end(), delegate);
  if (found != delegates.end()) delegates.erase(found);
}

void CStoreInterface::PurchaseStarted() {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->PurchaseStarted();
  }
}

void CStoreInterface::PurchaseFailed(const std::string &id) {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->PurchaseFailed(id);
  }
}

void CStoreInterface::Unknown20(void *value) {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->Unknown20(value);
  }
}

void CStoreInterface::Unknown38() {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->Unknown38();
  }
}

void CStoreInterface::Unknown40(const std::string &id) {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->Unknown40(id);
  }
}

void CStoreInterface::Unknown48() {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->Unknown48();
  }
}

void CStoreInterface::Unknown30() {
  boost::unique_lock<boost::recursive_mutex> lock(mutex);
  for (std::vector<IStoreDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    (*i)->Unknown30();
  }
}

bool CStoreInterface::_IsOnline() {
  if (app) return app->GetReachability() != 0;
  NKAssertReporter::Instance().Report(STORE_FILE, __PRETTY_FUNCTION__, 0x19c, "StoreInterface has no app!");
  return false;
}

std::string CStoreInterface::_GetGenericIDFromPlatformID(std::string &platformId) {
  SProductDefinition *product = GetProduct(platformId);
  if (product) return product->id;
  _NKAssert(false, "Platform IAP ID not found in product list", STORE_FILE, __PRETTY_FUNCTION__, 0x1ae);
  return platformId;
}
