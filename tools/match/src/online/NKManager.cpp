// The state of the online service. File name chosen, class names from the binary.
// MATCH 0x7f62a0 _GLOBAL__sub_I_NKManager.cpp
// MATCH 0x7f6700 _ZN9NKManagerC2Ev
// MATCH 0x7f6788 _ZN9NKManager4InitERKiS1_RKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEiP11CFileSystemP15CTextureManagerPvSA_RKN5boost8functionIFvbEEE
// MATCH 0x7f69b4 _ZN9NKManager11GetSettingsEv
// MATCH 0x7f6a10 _ZN9NKManager13GetCrossPromoEv
// MATCH 0x7f6a18 _ZN9NKManager10GetModulesEv
// MATCH 0x7f6a20 _ZN9NKManager9GetSecretEv
// MATCH 0x7f6a28 _ZN9NKManager8GetAppIDEv
// MATCH 0x7f6a30 _ZN9NKManager8GetSkuIDEv
// MATCH 0x7f6a38 _ZN9NKManager8SyncTimeEb
// MATCH 0x7f6a54 _ZN9NKManager11RequestTimeEv
// MATCH 0x7f6b30 _ZN9NKManager12OnServerTimeEPK7NKError21NKResponseUtilityTime
// MATCH 0x7f6b7c _ZN5boost9function2IvPK7NKError21NKResponseUtilityTimeED2Ev
// MATCH 0x7f6bbc _ZN9NKManager12GetLocalTimeEv
// MATCH 0x7f6ce8 _ZN9NKManager12IsTimeSyncedEv
// MATCH 0x7f6cf0 _ZN9NKManager7GetTimeEv
// MATCH 0x7f6d38 _ZN20SNKManagerBlackboardD2Ev
// MATCH 0x7f6df8 _ZN20SNKManagerBlackboardD0Ev
// MATCH 0x7f6e10 _ZN15NKModuleUtilityD0Ev
// MATCH 0x7f6e28 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf2Iv9NKManagerPK7NKError21NKResponseUtilityTimeEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSH_ILi2EEEEEEEE6manageERKNS1_15function_bufferERSN_NS1_30functor_manager_operation_typeE
// MATCH 0x7f6ed8 _ZN5boost6detail8function26void_function_obj_invoker2INS_3_bi6bind_tIvNS_4_mfi3mf2Iv9NKManagerPK7NKError21NKResponseUtilityTimeEENS3_5list3INS3_5valueIPS7_EENS_3argILi1EEENSH_ILi2EEEEEEEvSA_SB_E6invokeERNS1_15function_bufferESA_SB_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <boost/date_time/posix_time/posix_time.hpp>
#include "nk_manager.h"

NKManager *NKManager::instance = NULL;
int NKManager::unsyncedReads = 0;

// 0x7f6700
NKManager::NKManager()
    : files(NULL), ready(false), synced(false), syncing(false), settings(NULL), crossPromo(NULL), modules(NULL), blackboard(NULL), unknown78("") {
  startTime = time(NULL);
}

// 0x7f6788
void NKManager::Init(const int &app, const int &sku, const std::string &s, int environment, CFileSystem *f, CTextureManager *textures, void *unknown8,
                     const std::string &platform, const NKSKUSettings::LoadCallback &callback) {
  appID = app;
  skuID = sku;
  secret = s;
  files = f;
  live = environment != 3;
  blackboard = new SNKManagerBlackboard();
  modules = new NKModules();
  ready = true;
  crossPromo = new NKCrossPromo(this, &fileClient, f, textures, platform);
  GetSettings()->Load(app, sku, s, unknown8, environment, callback);
}

// 0x7f69b4
NKSKUSettings *NKManager::GetSettings() {
  if (settings == NULL) settings = new NKSKUSettings();
  return settings;
}

NKCrossPromo *NKManager::GetCrossPromo() { return crossPromo; }  // 0x7f6a10
NKModules *NKManager::GetModules() { return modules; }           // 0x7f6a18
const std::string &NKManager::GetSecret() { return secret; }     // 0x7f6a20
int NKManager::GetAppID() { return appID; }                      // 0x7f6a28
int NKManager::GetSkuID() { return skuID; }                      // 0x7f6a30

// 0x7f6a38
void NKManager::SyncTime(bool again) {
  if (syncing) return;
  if (again) synced = false;
  attempts = 0;
  RequestTime();
}

// 0x7f6a54
void NKManager::RequestTime() {
  syncing = true;
  modules->GetUtility()->GetTime(NKRequestUtilityTime(), boost::bind(&NKManager::OnServerTime, this, _1, _2));
}

// 0x7f6b30: three tries
void NKManager::OnServerTime(const NKError *error, NKResponseUtilityTime answer) {
  syncing = false;
  if (error) {
    if (attempts++ < 2) RequestTime();
  } else {
    serverTime = answer.date.time;
    localTime = GetLocalTime();
    synced = true;
  }
}

// 0x7f6bbc: milliseconds since 1970
int64_t NKManager::GetLocalTime() {
  boost::posix_time::ptime start(boost::gregorian::date(1970, 1, 1));
  return (boost::posix_time::microsec_clock::universal_time() - start).total_milliseconds();
}

bool NKManager::IsTimeSynced() { return synced; }  // 0x7f6ce8

// 0x7f6cf0: the server's time, or the device's until it is known
int64_t NKManager::GetTime() {
  int64_t now = GetLocalTime();
  if (synced) {
    unsyncedReads = 0;
    return serverTime + now - localTime;
  }
  ++unsyncedReads;
  return now;
}
