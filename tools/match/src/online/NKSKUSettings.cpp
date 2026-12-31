// The game's way to the settings that the server sends for this version of the app. Class name from its events.
// MATCH 0x80b100 _GLOBAL__sub_I_NKSKUSettings.cpp
// MATCH 0x80b700 _ZN13NKSKUSettingsD2Ev
// MATCH 0x80b760 _ZN13NKSKUSettings3GetEv
// MATCH 0x80b76c _ZN13NKSKUSettings6GetAllEv
// MATCH 0x80b774 _ZN13NKSKUSettings8GetValueERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x80b77c _ZN13NKSKUSettings8IsLoadedEv
// MATCH 0x80b788 _ZN13NKSKUSettings16GetFailedAttemptEv
// MATCH 0x80b794 _ZN13NKSKUSettings13IsCacheLoadedEv
// MATCH 0x80b7a0 _ZN13NKSKUSettings9IsLoadingEv
// MATCH 0x80b7ac _ZN13NKSKUSettings4LoadERK8SSystemsRKiS4_RKNSt6__ndk16vectorINS5_12basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEENSA_ISC_EEEERKSC_N5boost9function1IvPK7NKErrorEE
// MATCH 0x80b8a4 _ZN13NKSKUSettings5RetryEj
// MATCH 0x80b8ac _ZN5boost6detail20sp_pointer_constructI17NKSKUSettingsImplS2_EEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x80b970 _ZN5boost6detail17sp_counted_impl_pI17NKSKUSettingsImplED0Ev
// MATCH 0x80b974 _ZN5boost6detail17sp_counted_impl_pI17NKSKUSettingsImplE7disposeEv
// MATCH 0x80b99c _ZN5boost6detail17sp_counted_impl_pI17NKSKUSettingsImplE11get_deleterERKSt9type_info
// MATCH 0x80b9a4 _ZN5boost6detail17sp_counted_impl_pI17NKSKUSettingsImplE19get_untyped_deleterEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "nk_sku_settings.h"

NKSKUSettings NKSKUSettings::instance;

// 0x80b760
NKSKUSettings *NKSKUSettings::Get() { return &instance; }

// 0x80b76c
const json_spirit::mObject &NKSKUSettings::GetAll() { return impl->settings; }

// 0x80b774
json_spirit::mValue NKSKUSettings::GetValue(const std::string &name, bool useCache) { return impl->GetValue(name, useCache); }

// 0x80b77c
bool NKSKUSettings::IsLoaded() { return impl->loaded; }

// 0x80b788
uint32_t NKSKUSettings::GetFailedAttempt() { return impl->attempt; }

// 0x80b794
bool NKSKUSettings::IsCacheLoaded() { return impl->cacheLoaded; }

// 0x80b7a0
bool NKSKUSettings::IsLoading() { return impl->loading; }

// 0x80b7ac
bool NKSKUSettings::Load(const SSystems &systems, const int &appID, const int &skuID, const std::vector<std::string> &skus, const std::string &folder,
                         NKSKUSettingsImpl::LoadCallback callback) {
  return impl->Load(systems, appID, skuID, skus, folder, callback);
}

// 0x80b8a4
void NKSKUSettings::Retry(uint32_t attempt) { impl->Retry(attempt); }
