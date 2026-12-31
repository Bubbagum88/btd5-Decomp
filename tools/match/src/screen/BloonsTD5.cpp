// CBloonsTD5Game (Game/BloonsTD5.cpp): the application. Sets up all the systems, runs them every frame, and handles what is bought.
// CBloonsTD5Game, ProductPurchased, SetSubscriptionContent, DidReceiveMemoryWarning and CNetworkMessage are in the binary.
// MATCH 0x383fd4 _Z11GetStoreUrlv
// MATCH 0x384020 _Z15GetBloonsTD6Urlv
// MATCH 0x384030 _Z16GetMonkeyCityUrlv
// MATCH 0x38407c _ZN14CBloonsTD5GameC2Ev
// MATCH 0x384400 _ZN5boost10scoped_ptrI15ScriptingSystemED2Ev
// MATCH 0x384428 _ZN5boost10shared_ptrI9CAssetBagED2Ev
// MATCH 0x384488 _ZN14CBloonsTD5GameD2Ev
// MATCH 0x384814 _ZThn392_N14CBloonsTD5GameD1Ev
// MATCH 0x38481c _ZThn400_N14CBloonsTD5GameD1Ev
// MATCH 0x384824 _ZThn416_N14CBloonsTD5GameD1Ev
// MATCH 0x38482c _ZThn432_N14CBloonsTD5GameD1Ev
// MATCH 0x384834 _ZThn448_N14CBloonsTD5GameD1Ev
// MATCH 0x38483c _ZThn464_N14CBloonsTD5GameD1Ev
// MATCH 0x384844 _ZThn480_N14CBloonsTD5GameD1Ev
// MATCH 0x38484c _ZThn496_N14CBloonsTD5GameD1Ev
// MATCH 0x384854 _ZN14CBloonsTD5GameD0Ev
// MATCH 0x38486c _ZThn392_N14CBloonsTD5GameD0Ev
// MATCH 0x384888 _ZThn400_N14CBloonsTD5GameD0Ev
// MATCH 0x3848a4 _ZThn416_N14CBloonsTD5GameD0Ev
// MATCH 0x3848c0 _ZThn432_N14CBloonsTD5GameD0Ev
// MATCH 0x3848dc _ZThn448_N14CBloonsTD5GameD0Ev
// MATCH 0x3848f8 _ZThn464_N14CBloonsTD5GameD0Ev
// MATCH 0x384914 _ZThn480_N14CBloonsTD5GameD0Ev
// MATCH 0x384930 _ZThn496_N14CBloonsTD5GameD0Ev
// MATCH 0x38494c _ZN14CBloonsTD5Game6CreateEv
// MATCH 0x384988 _ZN14CBloonsTD5Game10UpdateTimeEv
// MATCH 0x38eff0 _ZN14CBloonsTD5Game6UpdateEv
// MATCH 0x38f414 _ZN14CBloonsTD5Game12CheckNetworkEv
// MATCH 0x38f580 _ZN14CBloonsTD5Game23DidReceiveMemoryWarningEv
// MATCH 0x38f5ac _ZN14CBloonsTD5Game3vf7Ev
// MATCH 0x38f5b0 _ZN14CBloonsTD5Game12SetupSpritesEv
// MATCH 0x38f5b4 _ZN14CBloonsTD5Game2OnEP20CSpecialsLoadedEventPb
// MATCH 0x38f5b8 _ZN14CBloonsTD5Game9MoveProXPEv
// MATCH 0x38f9c4 _ZThn400_N14CBloonsTD5Game2OnEP20CSpecialsLoadedEventPb
// MATCH 0x38f9cc _ZN14CBloonsTD5Game2OnEP14CAdRewardEventPb
// MATCH 0x38fa94 _ZNSt6__ndk1eqIcNS_11char_traitsIcEENS_9allocatorIcEEEEbRKNS_12basic_stringIT_T0_T1_EEPKS6_
// MATCH 0x38fb08 _ZThn416_N14CBloonsTD5Game2OnEP14CAdRewardEventPb
// MATCH 0x38fb10 _ZN14CBloonsTD5Game8ReadUrlsEv
// MATCH 0x38fd30 _ZN14CBloonsTD5Game12ReadFastTimeEv
// MATCH 0x38ff08 _ZN14CBloonsTD5Game2OnEP27NKSKUSettingsAvailableEventPb
// MATCH 0x38ff24 _ZN14CBloonsTD5Game18DownloadCrossPromoEv
// MATCH 0x3900dc _ZThn432_N14CBloonsTD5Game2OnEP27NKSKUSettingsAvailableEventPb
// MATCH 0x3900f8 _ZN14CBloonsTD5Game2OnEPN13NKLinearTasks21CNKRetrievedUDIDEventEPb
// MATCH 0x3900fc _ZN14CBloonsTD5Game8StartAdsEv
// MATCH 0x3903ec _ZThn496_N14CBloonsTD5Game2OnEPN13NKLinearTasks21CNKRetrievedUDIDEventEPb
// MATCH 0x3903f4 _ZN14CBloonsTD5Game2OnEP32NKSKUSettingsCacheAvailableEventPb
// MATCH 0x390450 _ZThn448_N14CBloonsTD5Game2OnEP32NKSKUSettingsCacheAvailableEventPb
// MATCH 0x3904ac _ZN14CBloonsTD5Game2OnEP25NKSKUSettingsUpdatedEventPb
// MATCH 0x3905f8 _ZThn464_N14CBloonsTD5Game2OnEP25NKSKUSettingsUpdatedEventPb
// MATCH 0x390600 _ZN14CBloonsTD5Game2OnEP21CIAPSubscriptionEventPb
// MATCH 0x390608 _ZN14CBloonsTD5Game19UpdateSubscriptionsERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEmNS0_4lessIS7_EENS5_INS0_4pairIKS7_mEEEEEE
// MATCH 0x390ad4 _ZThn480_N14CBloonsTD5Game2OnEP21CIAPSubscriptionEventPb
// MATCH 0x390ae0 _ZN14CBloonsTD5Game22SetSubscriptionContentERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x390cf0 _ZN9SAdRewardD2Ev
// MATCH 0x390d24 _ZN13CTowerFactory7GetInfoEm
// MATCH 0x390ec4 _ZN14CBloonsTD5Game27ApplicationWillResignActiveEv
// MATCH 0x390f48 _ZN14CBloonsTD5Game3vf9Ev
// MATCH 0x390f64 _ZN14CBloonsTD5Game26ApplicationDidBecomeActiveEv
// MATCH 0x390fec _ZN14CBloonsTD5Game17PurchasesRestoredEv
// MATCH 0x391018 _ZThn392_N14CBloonsTD5Game17PurchasesRestoredEv
// MATCH 0x39104c _ZN14CBloonsTD5Game14GetMonkeyMoneyENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x39127c _ZN14CBloonsTD5Game9GetTokensENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// NEAR  0x391470 _ZN14CBloonsTD5Game16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3923c0 _ZN14CBloonsTD5Game17UnlockAllUpgradesEv
// MATCH 0x39252c _ZNKSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE4findEPKcm
// MATCH 0x392610 _ZThn392_N14CBloonsTD5Game16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x392618 _ZN14CBloonsTD5Game14PurchaseFailedERK12SProductInfo
// MATCH 0x3926dc _ZThn392_N14CBloonsTD5Game14PurchaseFailedERK12SProductInfo
// MATCH 0x3926e4 _ZN14CBloonsTD5Game4vf29Ev
// MATCH 0x3926e8 _ZN15CNetworkMessageD2Ev
// MATCH 0x39270c _ZN14CBloonsTD5Game7GetNameEv
// MATCH 0x392728 _ZN4CApp4vf14Ev
// MATCH 0x39272c _ZN4CApp4vf21Ev
// MATCH 0x392734 _ZN4CApp4vf23Ev
// MATCH 0x39273c _ZN4CApp4vf24Ev
// MATCH 0x392744 _ZN4CApp18DownloadMissingDLCEv
// MATCH 0x392768 _ZN4CApp4vf26Ev
// MATCH 0x39276c _ZN4CApp4vf27Ev
// MATCH 0x392774 _ZN4CApp19SetRequiredDLCStateENS_17eRequiredDLCStateE
// MATCH 0x392798 _ZN14CBloonsTD5Game14ProductsLoadedEv
// MATCH 0x39279c _ZN14CBloonsTD5Game14ProductsFailedEv
// MATCH 0x3927a0 _ZN14CBloonsTD5Game17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3927a4 _ZN14CBloonsTD5Game13RestoreFailedEv
// MATCH 0x3927a8 _ZN14CBloonsTD5Game8Unknown9Ev
// MATCH 0x3927ac _ZThn392_N14CBloonsTD5Game14ProductsLoadedEv
// MATCH 0x3927b0 _ZThn392_N14CBloonsTD5Game14ProductsFailedEv
// MATCH 0x3927b4 _ZThn392_N14CBloonsTD5Game17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3927b8 _ZThn392_N14CBloonsTD5Game13RestoreFailedEv
// MATCH 0x3927bc _ZThn392_N14CBloonsTD5Game8Unknown9Ev
// MATCH 0x3927c0 _ZN9CObserverI20CSpecialsLoadedEventE7ReceiveEP6IEventPb
// MATCH 0x392800 _ZN9CObserverI20CSpecialsLoadedEventE11ManagerGoneEv
// MATCH 0x392808 _ZN9CObserverI20CSpecialsLoadedEventE2OnEPS0_
// MATCH 0x39280c _ZN9CObserverI14CAdRewardEventE7ReceiveEP6IEventPb
// MATCH 0x39284c _ZN9CObserverI14CAdRewardEventE11ManagerGoneEv
// MATCH 0x392854 _ZN9CObserverI14CAdRewardEventE2OnEPS0_
// MATCH 0x392858 _ZN9CObserverI27NKSKUSettingsAvailableEventE7ReceiveEP6IEventPb
// MATCH 0x392898 _ZN9CObserverI27NKSKUSettingsAvailableEventE11ManagerGoneEv
// MATCH 0x3928a0 _ZN9CObserverI27NKSKUSettingsAvailableEventE2OnEPS0_
// MATCH 0x3928a4 _ZN9CObserverI32NKSKUSettingsCacheAvailableEventE7ReceiveEP6IEventPb
// MATCH 0x3928e4 _ZN9CObserverI32NKSKUSettingsCacheAvailableEventE11ManagerGoneEv
// MATCH 0x3928ec _ZN9CObserverI32NKSKUSettingsCacheAvailableEventE2OnEPS0_
// MATCH 0x3928f0 _ZN9CObserverI25NKSKUSettingsUpdatedEventE7ReceiveEP6IEventPb
// MATCH 0x392930 _ZN9CObserverI25NKSKUSettingsUpdatedEventE11ManagerGoneEv
// MATCH 0x392938 _ZN9CObserverI25NKSKUSettingsUpdatedEventE2OnEPS0_
// MATCH 0x39293c _ZN9CObserverI21CIAPSubscriptionEventE7ReceiveEP6IEventPb
// MATCH 0x39297c _ZN9CObserverI21CIAPSubscriptionEventE11ManagerGoneEv
// MATCH 0x392984 _ZN9CObserverI21CIAPSubscriptionEventE2OnEPS0_
// MATCH 0x392988 _ZN9CObserverIN13NKLinearTasks21CNKRetrievedUDIDEventEE7ReceiveEP6IEventPb
// MATCH 0x3929c8 _ZN9CObserverIN13NKLinearTasks21CNKRetrievedUDIDEventEE11ManagerGoneEv
// MATCH 0x3929d0 _ZN9CObserverIN13NKLinearTasks21CNKRetrievedUDIDEventEE2OnEPS1_
// MATCH 0x3929d4 _ZN19CEveryplayInterfaceD2Ev
// MATCH 0x3929d8 _ZN19CEveryplayInterfaceD0Ev
// MATCH 0x3929dc _ZN19CEveryplayInterface11SetDelegateEP18IEveryplayDelegate
// MATCH 0x3929e4 _ZN19CEveryplayInterface3vf3Ev
// MATCH 0x3929e8 _ZN19CEveryplayInterface3vf4Ev
// MATCH 0x3929ec _ZN19CEveryplayInterface3vf5Ev
// MATCH 0x3929f0 _ZN19CEveryplayInterface3vf6Ev
// MATCH 0x3929f4 _ZN19CEveryplayInterface3vf7Ev
// MATCH 0x3929f8 _ZN19CEveryplayInterface3vf8Ev
// MATCH 0x392a00 _ZN19CEveryplayInterface3vf9Ev
// MATCH 0x392a08 _ZN19CEveryplayInterface4vf10Ev
// MATCH 0x392a0c _ZN19CEveryplayInterface4vf11Ev
// MATCH 0x392a14 _ZN19CEveryplayInterface4vf12Ev
// MATCH 0x392a18 _ZN19CEveryplayInterface4vf13Ev
// MATCH 0x392a1c _ZN19CEveryplayInterface4vf14Ev
// MATCH 0x392a20 _ZN19CEveryplayInterface4vf15Ev
// MATCH 0x392a24 _ZN19CEveryplayInterface4vf16Ev
// MATCH 0x392a2c _ZN19CEveryplayInterface4vf17Ev
// MATCH 0x392a30 _ZN19CEveryplayInterface4vf18Ev
// MATCH 0x392a34 _ZN19CEveryplayInterface4vf19Ev
// MATCH 0x392a3c _ZN19CEveryplayInterface4vf20Ev
// MATCH 0x392a40 _ZN19CEveryplayInterface4vf21Ev
// MATCH 0x392a48 _ZN19CEveryplayInterface4vf22Ev
// MATCH 0x392a74 _ZN19CEveryplayInterface4vf23Ev
// MATCH 0x392a7c _ZN19CEveryplayInterface4vf24Ev
// MATCH 0x392a80 _ZN19CEveryplayInterface4vf25Ev
// MATCH 0x392a88 _ZN19CEveryplayInterface4vf26Ev
// MATCH 0x392a8c _ZN19CEveryplayInterface4vf27Ev
// MATCH 0x392a94 _ZN19CEveryplayInterface4vf28Ev
// MATCH 0x392a98 _ZN19CEveryplayInterface4vf29Ev
// MATCH 0x392a9c _ZN19CEveryplayInterface4vf30Ev
// MATCH 0x392aa0 _ZN19CEveryplayInterface4vf31Ev
// MATCH 0x392aa4 _ZN19CEveryplayInterface4vf32Ev
// MATCH 0x392aa8 _ZN19CEveryplayInterface4vf33Ev
// MATCH 0x392aac _ZN19CEveryplayInterface4vf34Ev
// MATCH 0x392ab0 _ZN19CEveryplayInterface4vf35Ev
// MATCH 0x392ab4 _ZN19CEveryplayInterface4vf36Ev
// MATCH 0x392ab8 _ZN19CEveryplayInterface4vf37Ev
// MATCH 0x392abc _ZN19CEveryplayInterface4vf38Ev
// MATCH 0x392ac0 _ZN19CEveryplayInterface4vf39Ev
// MATCH 0x392acc _ZN19CEveryplayInterface4vf40Ev
// MATCH 0x392ad4 _ZN19CEveryplayInterface4vf41Ev
// MATCH 0x392adc _ZN19CEveryplayInterface4vf42Ev
// MATCH 0x392ae4 _ZN19CEveryplayInterface4vf43Ev
// MATCH 0x392aec _ZN19CEveryplayInterface4vf44Ev
// MATCH 0x392af0 _ZN19CEveryplayInterface4vf45Ev
// NEAR  0x392e5c _ZN6IEvent7CanWaitEv
// NEAR  0x393584 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEjEEvRNS3_13basic_ostreamIT_T0_EEPKv
// NEAR  0x394884 _ZN5boost6detail18sp_counted_impl_pdIPNS_2io18basic_altstringbufIcNSt6__ndk111char_traitsIcEENS4_9allocatorIcEEEENS2_22basic_oaltstringstreamIcS6_S8_E5No_OpEE7disposeEv
// MATCH 0x39c300 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISO_EERKT_
// MATCH 0x39c414 _ZN5boost7bad_getD0Ev
// MATCH 0x39c7fc _ZN19CMonkeyMoneyUpdatedD0Ev
// MATCH 0x39c808 _ZN22CFakeSubPurchasedEventD0Ev
// MATCH 0x39c80c _ZN15CNetworkMessageD0Ev
// MATCH 0x39c83c _ZN15CNetworkMessage3vf2Ev
// MATCH 0x39c844 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE30__emplace_hint_unique_key_argsIS7_JRKNS_4pairIKS7_mEEEEENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEENS_21__tree_const_iteratorIS8_SP_lEERKT_DpOT0_
// MATCH 0x39cd24 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x39cd70 _ZNSt6__ndk13mapImfNS_4lessImEENS_9allocatorINS_4pairIKmfEEEEE6insertINS_20__map_const_iteratorINS_21__tree_const_iteratorINS_12__value_typeImfEEPNS_11__tree_nodeISD_PvEElEEEEEEvT_SK_
// MATCH 0x39ce90 _ZNSt6__ndk16__treeINS_12__value_typeImfEENS_19__map_value_compareImS2_NS_4lessImEELb1EEENS_9allocatorIS2_EEE12__find_equalImEERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_SC_EElEERPNS_15__tree_end_nodeISE_EESF_RKT_
// MATCH 0x39d0d0 _ZN9CObserverI20CSpecialsLoadedEventED2Ev
// MATCH 0x39d10c _ZN9CObserverI20CSpecialsLoadedEventED0Ev
// MATCH 0x39d148 _ZN9CObserverI20CSpecialsLoadedEventE2OnEPS0_Pb
// MATCH 0x39d154 _ZN9CObserverI14CAdRewardEventED2Ev
// MATCH 0x39d190 _ZN9CObserverI14CAdRewardEventED0Ev
// MATCH 0x39d1cc _ZN9CObserverI14CAdRewardEventE2OnEPS0_Pb
// MATCH 0x39d1d8 _ZN9CObserverI27NKSKUSettingsAvailableEventED2Ev
// MATCH 0x39d214 _ZN9CObserverI27NKSKUSettingsAvailableEventED0Ev
// MATCH 0x39d250 _ZN9CObserverI27NKSKUSettingsAvailableEventE2OnEPS0_Pb
// MATCH 0x39d25c _ZN9CObserverI32NKSKUSettingsCacheAvailableEventED2Ev
// MATCH 0x39d298 _ZN9CObserverI32NKSKUSettingsCacheAvailableEventED0Ev
// MATCH 0x39d2d4 _ZN9CObserverI32NKSKUSettingsCacheAvailableEventE2OnEPS0_Pb
// MATCH 0x39d2e0 _ZN9CObserverI25NKSKUSettingsUpdatedEventED2Ev
// MATCH 0x39d31c _ZN9CObserverI25NKSKUSettingsUpdatedEventED0Ev
// MATCH 0x39d358 _ZN9CObserverI25NKSKUSettingsUpdatedEventE2OnEPS0_Pb
// MATCH 0x39d364 _ZN9CObserverI21CIAPSubscriptionEventED2Ev
// MATCH 0x39d3a0 _ZN9CObserverI21CIAPSubscriptionEventED0Ev
// MATCH 0x39d3dc _ZN9CObserverI21CIAPSubscriptionEventE2OnEPS0_Pb
// MATCH 0x39d3e8 _ZN9CObserverIN13NKLinearTasks21CNKRetrievedUDIDEventEED2Ev
// MATCH 0x39d424 _ZN9CObserverIN13NKLinearTasks21CNKRetrievedUDIDEventEED0Ev
// MATCH 0x39d460 _ZN9CObserverIN13NKLinearTasks21CNKRetrievedUDIDEventEE2OnEPS1_Pb
// MATCH 0x39d524 _ZN5boost6detail18sp_counted_impl_pdIPNS_2io18basic_altstringbufIcNSt6__ndk111char_traitsIcEENS4_9allocatorIcEEEENS2_22basic_oaltstringstreamIcS6_S8_E5No_OpEE19get_untyped_deleterEv
// MATCH 0x39d8f4 _ZNSt6__ndk16__treeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_4lessIS6_EENS4_IS6_EEE7destroyEPNS_11__tree_nodeIS6_PvEE
// NEAR  0x39d990 __clang_call_terminate
// MATCH 0x39d998 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "app.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "sprite.h"
#include <boost/scoped_ptr.hpp>
#include <memory>
#include <set>

typedef std::vector<float> Floats;
struct STowerInfo {
  char pad0[0x78];
  Floats upgradeXP;                       // +0x78, name is a guess
  Floats levelXP;                         // +0x90, name is a guess
};
class CTowerFactory {
public:
  virtual ~CTowerFactory();
  virtual void vf2();
  virtual STowerInfo *GetInfo(std::string file);  // slot 3
  STowerInfo *GetInfo(unsigned long type) { return GetInfo(names.Name(0, type) + ".tower"); }  // 0x390d24
  bool IsPro(unsigned long type) const;                 // 0x3dee10
  unsigned long GetNonProVersion(unsigned long type);   // 0x3df518
  void StopCaching();                                   // 0x3de0b4
  void AnnounceUnlocks(unsigned long rank);             // 0x3e2820
  char pad8[0x80 - 0x8];
  CFlagStringConvertor names;                           // +0x80
  char pada0[0x11a - 0x80 - sizeof(CFlagStringConvertor)];
  bool unknown11a;
};
typedef std::map<unsigned long, float> TowerXP;
typedef std::map<std::string, unsigned long> Subscriptions;
class CPlayerProfile {
public:
  bool Save(CFileSystem *files, bool now, bool upload);        // 0x48ab5c
  const float &GetTowerXP(const unsigned long &type) const;    // 0x475828
  bool HasPremium(const std::string &product) const;           // 0x476008
  void SetPremium(const std::string &product, bool on);        // 0x476120
  void AddRankXP(const float &xp);                             // 0x477b94
  bool HasTower(unsigned long type) const;                     // 0x4759b0
  void GiveFreeTower(unsigned long type);                      // 0x4778ac
  void AddTowerXP(float xp, unsigned long type);               // 0x478110
  void MoveTowerXP(unsigned long from, unsigned long to);      // 0x47da34, name is a guess
  void UnlockUpgrade(const unsigned long &type, int path, int level);  // 0x489bd0
  void AddMonkeyMoney(unsigned amount, bool announce);         // 0x4a5898
  void AddTokens(unsigned amount);                             // 0x4a5910
  void UpgradesUnlocked(const unsigned long &type);            // 0x4a6064, name is a guess
  void AddPurchase(std::string product);                       // 0x4a638c, name is a guess
  bool HasPurchase(std::string product);                       // 0x4a641c, name is a guess
  void SetSubscriptions(const Subscriptions &s);               // 0x4a657c
  void SetLanguage(const std::string &code);                   // 0x4a7dd0
  unsigned long GetTowerToLevel() const { return towerToLevel; }
  char pad0[0x28];
  unsigned long rank;                     // +0x28
  double rankXP;                          // +0x30, name is a guess
  char pad38[0x40 - 0x38];
  double nextRankXP;                      // +0x40
  char pad48[0x1a8 - 0x48];
  unsigned long towerToLevel;             // +0x1a8, which tower the bought level is for
  char pad1b0[0x228 - 0x1b0];
  unsigned long monkeyMoney;              // +0x228
  char pad230[8];
  TowerXP towerXP;                        // +0x238
  char pad250[0x280 - 0x250];
  Subscriptions subscriptions;            // +0x280, when they end
  char pad298[0x2b0 - 0x298];
  std::string language;                   // +0x2b0
  char pad2c8[0x6e0 - 0x2c8];
  bool hasTimeOffset;                     // +0x6e0
  bool hasTime;                           // +0x6e1
  unsigned long timeOffset;               // +0x6e8, server's minus ours
  unsigned long time;                     // +0x6f0, the last one seen
  char pad6f8[0x700 - 0x6f8];
  unsigned long unknown700;
};
#define SKU_MANAGER(Name) class Name { public: void SetupSKUData(); }
SKU_MANAGER(CBossManager);
SKU_MANAGER(CBloonvasionManager);
SKU_MANAGER(CPreferredMonkeyManager);
SKU_MANAGER(CMonkeyTeamManager);
SKU_MANAGER(CTheCrucibleManager);
SKU_MANAGER(CMixNMatchManager);
struct SAdReward {
  std::string type, name;
  int amount;                             // +0x30
};
struct SAdNumbers { int unknown0, unknown4; };
struct SAdFlags { bool unknown0, unknown1; };
class CAdManager {
public:
  void Update();                                       // 0x747cf8, name is a guess
  void Pause();                                        // 0x748378, name is a guess
  void Resume();                                       // 0x748414, name is a guess
  void Init(std::string name, class CBaseSystems *systems, int device);  // 0x7484b0
  void AddReward(const SAdReward &reward);             // 0x748730
  void Start(const json_spirit::mObject &settings, std::string version, SAdNumbers n, SAdFlags f);  // 0x7491f4
  bool IsTest();                                       // 0x749a18, name is a guess
  char pad0[0x70];
  std::vector<void *> networks;           // +0x70, name is a guess
};
struct SFrameStats { char pad0[0x54]; int unknown54; };
class CSocial {
public:
  virtual ~CSocial();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void Update(const float &dt);   // slot 6
};
class CSaves { public: void Update(float dt); };  // 0x760868
class CStore { public: void SetMoneySaver(bool on); };  // 0x413c2c, name is a guess
class CBaseSystems { public: long unknown0; };
class CGameSystemPointers {
public:
  virtual ~CGameSystemPointers();
  CBaseSystems base;                      // +0x8
  char pad10[0x20 - 0x10];
  SAppInfo *info;                         // +0x20
  char pad28[8];
  CFileSystem *files;                     // +0x30
  CScreenManager *screens;                // +0x38
  char pad40[0x58 - 0x40];
  CStoreInterface *store;                 // +0x58
  CSocial *social;                        // +0x60
  char pad68[0xb8 - 0x68];
  SFrameStats *stats;                     // +0xb8
  char padc0[8];
  CEventManager *events;                  // +0xc8
  char padd0[0x138 - 0xd0];
  CTowerFactory *towerFactory;            // +0x138
  char pad140[0x180 - 0x140];
  CPlayerProfile *profile;                // +0x180
  char pad188[0x1a0 - 0x188];
  CSaves *saves;                          // +0x1a0
  CAdManager *ads;                        // +0x1a8
  char pad1b0[0x1d8 - 0x1b0];
  CBossManager *bosses;                   // +0x1d8
  CBloonvasionManager *bloonvasion;       // +0x1e0
  CTheCrucibleManager *crucible;          // +0x1e8
  CMixNMatchManager *mixNMatch;           // +0x1f0
  CPreferredMonkeyManager *preferredMonkeys;  // +0x1f8
  CMonkeyTeamManager *monkeyTeams;        // +0x200
  CStore *moneyStore;                     // +0x208
};
class CMusic {
public:
  static CMusic *Get();                   // 0x415970
  void Update(float dt);                  // 0x415c00
  void Pause();                           // 0x41603c
  void Resume();                          // 0x416048
};
class CMultipliers {
public:
  static CMultipliers *Get();             // 0x435530
  float Find(int kind);                   // 0x43594c
  void Refresh();                         // 0x435a70
  void LoadEvents();                      // 0x436284, name is a guess
};
class CSkuSettings {
public:
  static CSkuSettings *Get();             // 0x80b760
  json_spirit::mValue GetValue(const std::string &name, bool inherit);  // 0x80b774
  bool IsLoading();                       // 0x80b77c, name is a guess
  int GetServer();                        // 0x80b788, name is a guess
  bool HasFailed();                       // 0x80b794, name is a guess
  bool IsLoaded();                        // 0x80b7a0, name is a guess
  void Load(int server);                  // 0x80b8a4, name is a guess
};
class NKCrossPromo {
public:
  void Download(const std::string &folder);  // 0x7ddd5c
  bool started, finished;
};
// Ninja Kiwi's services: the server's time and the adverts for the other games.
class CNinjaKiwi {
public:
  CNinjaKiwi();                           // 0x7f6700
  static CNinjaKiwi *Get() {
    if (!instance) instance = new CNinjaKiwi;
    return instance;
  }
  void LoadCrossPromo();                  // 0x7f69b4, name is a guess
  NKCrossPromo *GetCrossPromo();          // 0x7f6a10
  void SetActive(bool active);            // 0x7f6a38
  unsigned long GetLocalTime();           // 0x7f6bbc, name is a guess
  bool HasTime();                         // 0x7f6ce8
  unsigned long GetTime();                // 0x7f6cf0
  void Pause() { active = false; }
  static CNinjaKiwi *instance;            // 0xbf9e20
  char pad0[0x50];
  bool active;                            // +0x50
  char pad51[0x90 - 0x51];
};
class CDownloads {
public:
  static CDownloads *Get();               // 0x8103f0
  const std::string GetFolder();              // 0x7e16d8
};
class CSpecialEvents {
public:
  static CSpecialEvents *Get();           // 0x833428
  std::set<std::string> LoadSpecialEventList(const json_spirit::mValue &list);  // 0x833448
  void Save(CFileSystem *files, const json_spirit::mValue &list);  // 0x834858
};
class ScriptingSystem {
public:
  ~ScriptingSystem();                     // 0x82eaf0
};
class CNews {
public:
  ~CNews();                               // 0x3a3ea4
  void EventsChanged();                   // 0x3a4b3c, name is a guess
};
class CLoc {
public:
  std::string GetText(unsigned id, const struct SLanguage *language);  // 0x7d5b10
  std::string GetTimeText(int seconds, bool unknown, int unknown2);  // 0x7d6854, name is a guess
};
// What shows the distance between two fingers.
class CRuler : public CBasePositionableObject {
public:
  virtual void vf32();
  virtual const Vec2 &GetPosition() const;  // slot 33
  void Restart();                         // 0x82cce8, name is a guess
};
class CBaseScreen { public: virtual ~CBaseScreen(); };
class CTransitionScreen : public CBaseScreen { public: virtual ~CTransitionScreen(); };

class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(CPlayerProfile *p) : amount(p->monkeyMoney) {}
  virtual bool CanWait() { return false; }
  unsigned long amount;
};
class CFakeSubPurchasedEvent : public IEvent {};
class CSpecialsLoadedEvent : public IEvent {};
class CAdRewardEvent : public IEvent {
public:
  std::string type;                       // +0x8
  char pad20[0x38 - 0x20];
  int amount;                             // +0x38
};
class NKSKUSettingsAvailableEvent : public IEvent {};
class NKSKUSettingsCacheAvailableEvent : public IEvent {};
class NKSKUSettingsUpdatedEvent : public IEvent {};
class CIAPSubscriptionEvent : public IEvent {
public:
  char pad8[0x28 - 0x8];
  Subscriptions active;                   // +0x28
};
namespace NKLinearTasks { class CNKRetrievedUDIDEvent : public IEvent {}; }
struct SProductInfo {
  char pad0[0x20];
  std::string name;                       // +0x20
};

void ShowMessage(std::string title, std::string text);  // 0x77cea0
void StartClock();                         // 0x77c5a0
int GetDeviceKind();                      // 0x77d368, name is a guess
void ConnectionTick();                     // 0x7910b4
void TranslateNetworkMessage(CEventManager *events, const CNetworkMessage &message);  // 0x3b022c
void ReportNetworkFailure(void *&failure);  // 0x3a068c
std::string ReplaceAll(const std::string &text, const std::string &from, const std::string &to);  // 0x83c254

// Settings of the framework, for games that were made before a change.
class LegacyFeatures {
public:
  static bool LockCheck() {
    if (locked) return Problem(0, "Tried to change locked legacy features", "$BUILD/LegacyFeatures.h", __PRETTY_FUNCTION__, 0xba);
    return true;
  }
#define FEATURE(T, name) static void Set_##name(T v) { if (LockCheck()) name = v; } static T name;
  static bool locked;                     // 0xbe87a0
  FEATURE(bool, unknown1)                 // 0xbe87a1
  FEATURE(int, unknown4)                  // 0xbe87a4
  FEATURE(bool, unknown8)                 // 0xbe87a8
  FEATURE(bool, unknown9)                 // 0xbe87a9
  FEATURE(bool, unknownb)                 // 0xbe87ab
  FEATURE(bool, unknownc)                 // 0xbe87ac
};
extern bool unknownb6a630, unknownb6a631;
extern bool useFastTime;                   // 0xb6a632

std::string GetStoreUrl() { return "https://play.google.com/store/apps/details?id=com.ninjakiwi.bloonstd5"; }
std::string bloonsTD6Url;                  // 0xb844a0
std::string GetBloonsTD6Url() { return bloonsTD6Url; }
std::string GetMonkeyCityUrl() { return "https://play.google.com/store/apps/details?id=com.ninjakiwi.monkeycity"; }

class CBloonsTD5Game : public CApp, public IStoreDelegate,
                       public CObserver<CSpecialsLoadedEvent>, public CObserver<CAdRewardEvent>,
                       public CObserver<NKSKUSettingsAvailableEvent>, public CObserver<NKSKUSettingsCacheAvailableEvent>,
                       public CObserver<NKSKUSettingsUpdatedEvent>, public CObserver<CIAPSubscriptionEvent>,
                       public CObserver<NKLinearTasks::CNKRetrievedUDIDEvent> {
public:
  CBloonsTD5Game();
  virtual ~CBloonsTD5Game();
  virtual std::string GetName() { return "btd5"; }
  virtual void Setup();
  virtual void Create();
  virtual void Update();
  virtual void vf7();
  virtual void ApplicationWillResignActive();
  virtual void vf9();
  virtual void ApplicationDidBecomeActive();
  virtual void DidReceiveMemoryWarning();
  virtual void vf29() { ConnectionTick(); }
  virtual void SetupSprites();
  virtual void UpdateTime();
  virtual void ProductsLoaded() {}
  virtual void ProductsFailed() {}
  virtual void PurchaseFailed(const SProductInfo &product);
  virtual void PurchaseCancelled(std::string id) {}
  virtual void RestoreFailed() {}
  virtual void Unknown9() {}
  virtual void PurchasesRestored();
  virtual void ProductPurchased(std::string id);
  virtual void On(CSpecialsLoadedEvent *event, bool *stop);
  virtual void On(CAdRewardEvent *event, bool *stop);
  virtual void On(NKSKUSettingsAvailableEvent *event, bool *stop);
  virtual void On(NKSKUSettingsCacheAvailableEvent *event, bool *stop);
  virtual void On(NKSKUSettingsUpdatedEvent *event, bool *stop);
  virtual void On(CIAPSubscriptionEvent *event, bool *stop);
  virtual void On(NKLinearTasks::CNKRetrievedUDIDEvent *event, bool *stop);

  void SetupLanguage();
  void CheckNetwork();
  void MoveProXP();
  void ReadUrls();
  void ReadFastTime();
  void DownloadCrossPromo();
  void StartAds();
  void UpdateSubscriptions(const Subscriptions &active);
  void SetSubscriptionContent(const std::string &id, bool on);
  int GetMonkeyMoney(std::string id);
  int GetTokens(std::string id);
  void UnlockAllUpgrades();

  boost::shared_ptr<class CAssetBag> assets;  // +0x200
  CGameSystemPointers *systems;           // +0x210
  CNews *news;                            // +0x218
  boost::shared_ptr<CFont> font;          // +0x220
  CTextObject *text1, *text2;             // +0x230
  boost::scoped_ptr<ScriptingSystem> scripting;  // +0x240
  bool ready;                             // +0x248
  bool hasSkuSettings;                    // +0x249
  int fps;                                // +0x24c
  int frames;                             // +0x250
  float second;                           // +0x254
  int totalFrames;                        // +0x258, name is a guess
  int unknown25c;
  float nextSubscriptionCheck;            // +0x260, seconds
  std::string language;                   // +0x268
  std::string unknown280;
  float skuRetry;                         // +0x298, seconds
  bool saveSoon;                          // +0x29c
  int fingerFrames;                       // +0x2a0
  CRuler *ruler;                          // +0x2a8, name is a guess
};

CBloonsTD5Game::CBloonsTD5Game()
    : systems(0), news(0), ready(false), hasSkuSettings(false), fps(0), frames(0), second(0), totalFrames(0),
      unknown25c(0), nextSubscriptionCheck(2), skuRetry(10), saveSoon(false), fingerFrames(0), ruler(0) {
  LegacyFeatures::Set_unknown1(true);
  LegacyFeatures::Set_unknown4(1);
  if (LegacyFeatures::LockCheck()) unknownb6a630 = false;
  if (LegacyFeatures::LockCheck()) unknownb6a631 = false;
  LegacyFeatures::Set_unknown8(true);
  LegacyFeatures::Set_unknown9(true);
  LegacyFeatures::Set_unknownb(true);
  LegacyFeatures::Set_unknownc(true);
}

CBloonsTD5Game::~CBloonsTD5Game() {
  systems->store->RemoveDelegate(this);
  systems->towerFactory->StopCaching();
  CTracking::Get()->Flush();
  if (news) {
    delete news;
    news = 0;
  }
  if (systems) {
    delete systems;
    systems = 0;
  }
}

void CBloonsTD5Game::Create() {
  everyplay = new CEveryplayInterface;
  CApp::Create();
  StartClock();
}

void CBloonsTD5Game::UpdateTime() {
  CPlayerProfile *profile = systems->profile;
  timeStep.unknown20 = profile->unknown700;
  if (CNinjaKiwi::Get()->HasTime()) {
    unsigned long now = CNinjaKiwi::Get()->GetTime();
    if (!profile->hasTimeOffset) {
      profile->timeOffset = now - profile->time;
      profile->hasTimeOffset = true;
    }
    timeStep.now = now - profile->timeOffset;
    profile->hasTime = true;
    profile->time = timeStep.now;
  } else {
    if (!profile->hasTime) {
      timeStep.now = profile->time;
      profile->hasTime = true;
    }
    timeStep.now += (unsigned long)(timeStep.dt * 1000);
    profile->time = timeStep.now;
  }
}

inline bool operator==(const Vec2 &a, const Vec2 &b) { return a.x == b.x && a.y == b.y; }
static Vec2 drag[2];                       // 0xb84284, from and to
#define from drag[0]
#define to drag[1]
void CBloonsTD5Game::Update() {
  if (input->IsKey(264, 1)) screens->Back();
  CApp::Update();
  CSkuSettings *settings = CSkuSettings::Get();
  if (!hasSkuSettings && !settings->IsLoaded()) {
    if (GetNetworkState()) {
      skuRetry -= timeStep.dt;
      if (skuRetry <= 0) {
        settings->Load(settings->GetServer() + 1);
        skuRetry = 10;
      }
    } else if (!settings->IsLoading() && !settings->HasFailed()) {
      settings->Load(3);
    }
  }
  systems->saves->Update(timeStep.dt);
  systems->social->Update(timeStep.dt);
  CMusic::Get()->Update(timeStep.dt);
  systems->events->Update();
  second += timeStep.dt;
  ++frames;
  ++totalFrames;
  if (second > 1) {
    systems->ads->Update();
    fps = frames;
    frames = 0;
    second = 0;
    unknown25c = systems->stats->unknown54;
    systems->stats->unknown54 = 0;
  }
  CheckNetwork();
  if (ruler) {
    if (input->HasMouse()) {
      if (input->IsMouse(114, 1)) {
        from = input->GetPosition(0, 2);
        to = from;
        ruler->SetPosition(from);
        ruler->visible = true;
      } else if (input->IsMouse(114, 4)) {
        if (from == to) {
          ruler->visible = false;
          ruler->SetSize(Vec2(0, 0));
        }
      } else if (input->IsMouse(114, 8)) {
        to = input->GetPosition(0, 2);
        ruler->SetPosition(from);
        ruler->SetSize(Vec2(to.x - from.x, to.y - from.y));
      }
      if (input->IsTouched(0, 1)) {
        ruler->visible = false;
        ruler->SetSize(Vec2(0, 0));
      }
    } else {
      if (input->IsTouched(0, 1)) {
        Vec2 at = input->GetPosition(0, 0);
        const Vec2 &old = ruler->GetPosition();
        if (at.x != old.x || at.y != old.y) {
          fingerFrames = 0;
          ruler->SetPosition(at);
          ruler->visible = false;
        }
        ++fingerFrames;
        if (fingerFrames == 3) {
          ruler->Restart();
          ruler->visible = true;
        }
      }
      if (ruler->visible && input->IsTouched(0, 2)) {
        Vec2 a = input->GetPosition(0, 0);
        Vec2 b = input->GetPosition(0, 1);
        ruler->SetPosition(a);
        ruler->SetSize(Vec2(b.x - a.x, b.y - a.y));
      }
    }
  }
  if (saveSoon) {
    saveSoon = false;
    systems->profile->Save(files, true, true);
  }
}
#undef from
#undef to

void CBloonsTD5Game::CheckNetwork() {
  if (!connection || !connection->IsAlive()) return;
  CTransitionScreen *transition = systems->screens->Find<CTransitionScreen>("TransitionScreen");
  if (transition) return;
  CNetworkMessage message;
  while (connection->Receive(message)) TranslateNetworkMessage(events, message);
  void *failure = 0;
  if (connection->ReceiveFailure(failure)) ReportNetworkFailure(failure);
}

#define LOG(line, ...) Logger::Get().Log("Game/BloonsTD5.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

void CBloonsTD5Game::DidReceiveMemoryWarning() { LOG(0x3fb, "Memory Warning!"); }
void CBloonsTD5Game::vf7() {}
void CBloonsTD5Game::SetupSprites() { CApp::SetupSprites(); }

void CBloonsTD5Game::On(CSpecialsLoadedEvent *event, bool *stop) { MoveProXP(); }

// The XP of a tower and of its Pro version is one thing: puts it where the settings want it.
void CBloonsTD5Game::MoveProXP() {
  float toPro = CMultipliers::Get()->Find(0x70);
  TowerXP all = systems->profile->towerXP;
  for (TowerXP::iterator i = all.begin(); i != all.end(); ++i) {
    if (toPro > 0.5f) {
      if (!systems->towerFactory->IsPro(i->first)) {
        std::string name = systems->towerFactory->names.Name(0, i->first);
        unsigned long pro = systems->towerFactory->names.Find(0, name + "Pro");
        if (pro) systems->profile->MoveTowerXP(i->first, pro);
      }
    } else if (systems->towerFactory->IsPro(i->first)) {
      unsigned long type = systems->towerFactory->GetNonProVersion(i->first);
      STowerInfo *info = systems->towerFactory->GetInfo(type);
      if (info) {
        float xp = systems->profile->GetTowerXP(type);
        if (xp < info->upgradeXP[1]) systems->profile->MoveTowerXP(i->first, type);
      }
    }
  }
}

void CBloonsTD5Game::On(CAdRewardEvent *event, bool *stop) {
  if (event->type == "monkeymoney") {
    systems->profile->AddMonkeyMoney(event->amount, false);
    systems->events->Dispatch(new CMonkeyMoneyUpdated(systems->profile));
    systems->profile->Save(systems->files, true, true);
  }
}

void CBloonsTD5Game::ReadUrls() {
  json_spirit::mValue settings = CSkuSettings::Get()->GetValue("settings", false);
  JSON_PropertyReader reader;
  if (!settings.is_null()) {
    reader.SetObject(settings.get_obj());
    json_spirit::mObject urls;
    if (reader.TryRead(urls, "urls")) {
      reader.SetObject(urls);
      reader.TryRead(bloonsTD6Url, "btd6");
    }
  }
}

void CBloonsTD5Game::ReadFastTime() {
  json_spirit::mValue settings = CSkuSettings::Get()->GetValue("settings", false);
  JSON_PropertyReader reader;
  if (!settings.is_null()) {
    reader.SetObject(settings.get_obj());
    bool fast = false;
    reader.TryRead(fast, "use_fast_time");
    useFastTime = fast;
  }
}

void CBloonsTD5Game::On(NKSKUSettingsAvailableEvent *event, bool *stop) {
  hasSkuSettings = true;
  CMultipliers::Get()->LoadEvents();
  DownloadCrossPromo();
}

void CBloonsTD5Game::DownloadCrossPromo() {
  CNinjaKiwi *kiwi = CNinjaKiwi::Get();
  NKCrossPromo *promo = kiwi->GetCrossPromo();
  if (promo && !promo->finished && !promo->started) {
    kiwi->LoadCrossPromo();
    promo->Download(CDownloads::Get()->GetFolder() + "/appdocs/4/appdocs/xpromo");
  }
}

void CBloonsTD5Game::On(NKLinearTasks::CNKRetrievedUDIDEvent *event, bool *stop) { StartAds(); }

void CBloonsTD5Game::StartAds() {
  int device = GetDeviceKind();
  CAdManager *ads = systems->ads;
  if (ads->networks.size() == 0) {
    CObserver<CAdRewardEvent>::Observe(systems->events);
    SAdReward reward = {"monkeymoney", "Rewards", 1};
    ads->AddReward(reward);
    ads->Init("BTD5GGL", systems ? &systems->base : 0, device);
    json_spirit::mValue settings = CSkuSettings::Get()->GetValue("adManager", false);
    if (settings.type() == json_spirit::obj_type) {
      SAdNumbers numbers = {1, 1};
      SAdFlags flags = {true, ads->IsTest()};
      ads->Start(settings.get_obj(), systems->info->version, numbers, flags);
    }
  }
}

void CBloonsTD5Game::On(NKSKUSettingsCacheAvailableEvent *event, bool *stop) {
  systems->bosses->SetupSKUData();
  systems->bloonvasion->SetupSKUData();
  systems->preferredMonkeys->SetupSKUData();
  systems->monkeyTeams->SetupSKUData();
  systems->crucible->SetupSKUData();
  systems->mixNMatch->SetupSKUData();
  ReadUrls();
  ReadFastTime();
}

void CBloonsTD5Game::On(NKSKUSettingsUpdatedEvent *event, bool *stop) {
  json_spirit::mValue list = CSkuSettings::Get()->GetValue("events", false);
  if (list.type() == json_spirit::array_type) {
    CSpecialEvents::Get()->LoadSpecialEventList(list);
    CSpecialEvents::Get()->Save(files, list);
    CMultipliers::Get()->LoadEvents();
    if (news) news->EventsChanged();
  }
  DownloadCrossPromo();
  systems->preferredMonkeys->SetupSKUData();
  systems->monkeyTeams->SetupSKUData();
  ReadUrls();
  ReadFastTime();
}

void CBloonsTD5Game::On(CIAPSubscriptionEvent *event, bool *stop) { UpdateSubscriptions(event->active); }

void CBloonsTD5Game::UpdateSubscriptions(const Subscriptions &running) {
  bool hasTime = CNinjaKiwi::Get()->HasTime();
  unsigned long now = hasTime ? CNinjaKiwi::Get()->GetTime() : CNinjaKiwi::Get()->GetLocalTime();
  Subscriptions active = running;
  now -= 60000;
  Subscriptions known = systems->profile->subscriptions;
  for (Subscriptions::iterator i = known.begin(); i != known.end(); ++i) {
    if (active.find(i->first) == active.end()) {
      std::string ago = loc->GetTimeText((now - i->second) / 1000.0, false, 100);
      if (hasTime) SetSubscriptionContent(i->first, false);
    }
  }
  unsigned long next = 120000;
  for (Subscriptions::iterator i = active.begin(); i != active.end();) {
    double left = i->second - now;
    if (left < next) next = left;
    std::string in = loc->GetTimeText(left / 1000.0, false, 100);
    bool isNew = known.find(i->first) == known.end();  // the result is never used
    SetSubscriptionContent(i->first, true);
    ++i;
  }
  float seconds = next;
  systems->profile->SetSubscriptions(active);
  seconds /= 1000;
  if (seconds < nextSubscriptionCheck || nextSubscriptionCheck <= 0) nextSubscriptionCheck = seconds;
  systems->profile->Save(files, true, true);
}

void CBloonsTD5Game::SetSubscriptionContent(const std::string &id, bool on) {
  if (id == "btd5doublecash_sub") {
    if (on) {
      systems->profile->AddPurchase("btd5doublecashmode");
      systems->profile->SetPremium("btd5doublecashmode", true);
      systems->towerFactory->unknown11a = true;
    }
  } else if (id == "btd5monkeymoneybooster_sub") {
    if (systems->profile->HasPremium(id) != on) {
      systems->profile->SetPremium(id, on);
      systems->towerFactory->unknown11a = true;
      CMultipliers::Get()->Refresh();
    }
  } else {
    LOG(0x810, "Unhandled subscription id: %s.", id.c_str());
  }
}

void CBloonsTD5Game::ApplicationWillResignActive() {
  CMusic::Get()->Pause();
  CApp::ApplicationWillResignActive();
  if (systems) systems->ads->Pause();
  CNinjaKiwi::Get()->Pause();
}
void CBloonsTD5Game::vf9() {
  CMusic::Get()->Resume();
  CApp::vf9();
}
void CBloonsTD5Game::ApplicationDidBecomeActive() {
  CApp::ApplicationDidBecomeActive();
  CMusic::Get()->Resume();
  if (systems) systems->ads->Resume();
  CNinjaKiwi::Get()->SetActive(true);
}

void CBloonsTD5Game::PurchasesRestored() {
  if (store->GetState() == 4) store->SetReady();
}

int CBloonsTD5Game::GetMonkeyMoney(std::string id) {
  if (id == "btd5monkeymoney") return 500;
  if (id == "btd5stashomonkeymoney") return 1500;
  if (id == "btd5bundleomonkeymoney") return 2500;
  if (id == "btd5pileomonkeymoney" || id == "btd5pileomonkeymoney_sale") return 4250;
  if (id == "btd5vaultomonkeymoney" || id == "btd5vaultomonkeymoney_sale") return 18000;
  if (id == "btd5mountainomonkeymoney") return 50000;
  if (id == "btd5supercombopack") return 5000;
  return 0;
}

int CBloonsTD5Game::GetTokens(std::string id) {
  if (id == "btd5handfulotokens") return 5;
  if (id == "btd5stashotokens") return 12;
  if (id == "btd5bundleotokens") return 18;
  if (id == "btd5pileotokens") return 30;
  if (id == "btd5vaultotokens") return 65;
  if (id == "btd5supercombopack") return 30;
  return 0;
}

#define MAX(a, b) ((a) < (b) ? (b) : (a))
void CBloonsTD5Game::ProductPurchased(std::string id) {
  if (id == "btd5towerlevelup") {
    if (systems->profile->GetTowerToLevel()) {
      STowerInfo *info = systems->towerFactory->GetInfo(systems->profile->GetTowerToLevel());
      float all = info->levelXP.back();
      float xp = MAX(all - systems->profile->GetTowerXP(systems->profile->GetTowerToLevel()), 0);
      systems->profile->AddTowerXP(xp, systems->profile->GetTowerToLevel());
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 0, 0);
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 0, 1);
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 0, 2);
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 0, 3);
      systems->profile->UpgradesUnlocked(systems->profile->GetTowerToLevel());
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 1, 0);
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 1, 1);
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 1, 2);
      systems->profile->UnlockUpgrade(systems->profile->GetTowerToLevel(), 1, 3);
      systems->profile->UpgradesUnlocked(systems->profile->GetTowerToLevel());
      systems->profile->towerToLevel = 0;
    }
  } else if (id == "btd5rankup") {
    if ((float)systems->profile->nextRankXP > (float)systems->profile->rankXP)
      systems->profile->AddRankXP((float)systems->profile->nextRankXP - (float)systems->profile->rankXP);
    systems->towerFactory->AnnounceUnlocks(systems->profile->rank);
  } else if (id == "btd5monkeymoney" || id == "btd5stashomonkeymoney" || id == "btd5bundleomonkeymoney" ||
             id == "btd5pileomonkeymoney" || id == "btd5pileomonkeymoney_sale" || id == "btd5vaultomonkeymoney" ||
             id == "btd5vaultomonkeymoney_sale" || id == "btd5mountainomonkeymoney") {
    int amount = GetMonkeyMoney(id);
    systems->profile->AddMonkeyMoney(amount, false);
  } else if (id == "btd5handfulotokens" || id == "btd5stashotokens" || id == "btd5bundleotokens" || id == "btd5pileotokens" ||
             id == "btd5vaultotokens") {
    int amount = GetTokens(id);
    systems->profile->AddTokens(amount);
  } else if (id == "btd5monkeymoneysaver") {
    systems->moneyStore->SetMoneySaver(true);
    systems->events->Dispatch(new CFakeSubPurchasedEvent);
  } else if (id == "btd5doublecashmode") {
    systems->profile->AddPurchase("btd5doublecashmode");
    systems->profile->SetPremium("btd5doublecashmode", true);
    systems->towerFactory->unknown11a = true;
  } else if (id == "btd5healthybananas") {
    systems->profile->AddPurchase("btd5healthybananas");
    systems->profile->SetPremium("btd5healthybananas", true);
    systems->towerFactory->unknown11a = true;
  } else if (id == "btd5biggerbeacons") {
    systems->profile->AddPurchase("btd5biggerbeacons");
    systems->profile->SetPremium("btd5biggerbeacons", true);
    systems->towerFactory->unknown11a = true;
  } else if (id == "btd5supercombopack") {
    bool had = systems->profile->HasPurchase("btd5supercombopack");
    systems->profile->AddPurchase("btd5supercombopack");
    systems->profile->AddPurchase("btd5healthybananas");
    systems->profile->AddPurchase("btd5biggerbeacons");
    systems->towerFactory->unknown11a = true;
    UnlockAllUpgrades();
    if (!had) {
      int money = GetMonkeyMoney(id);
      systems->profile->AddMonkeyMoney(money, false);
      int tokens = GetTokens(id);
      systems->profile->AddTokens(tokens);
      if (systems->profile->HasTower(1ul << 36)) {
        for (int i = 0; i < 20; ++i) systems->profile->GiveFreeTower(1ul << 37);
      } else {
        for (int i = 0; i < 20; ++i) systems->profile->GiveFreeTower(1ul << 36);
      }
    }
  } else if (id == "btd5doublecash_sub" || id == "btd5monkeymoneybooster_sub") {
    nextSubscriptionCheck = 0.5f;
  } else if (id.find("_towerskin_") != std::string::npos) {
    std::string skin = ReplaceAll(id, "_sale", "");
    if (skin == "btd5_towerskin_dartmonkey_medieval" ||
        skin == "btd5_towerskin_dartmonkey_halloween" || skin == "btd5_towerskin_ninjamonkey_samurai" ||
        skin == "btd5_towerskin_bombtower_military" || skin == "btd5_towerskin_monkeyapprentice_sorcerer" ||
        skin == "btd5_towerskin_bananafarm_candy" || skin == "btd5_towerskin_snipermonkey_hunter" ||
        skin == "btd5_towerskin_boomerangthrower_tribal" || skin == "btd5_towerskin_monkeyace_topgun" ||
        skin == "btd5_towerskin_mortartower_fireworks" || skin == "btd5_towerskin_monkeybuccaneer_navy" ||
        skin == "btd5_towerskin_monkeysub_steampunk" || skin == "btd5_towerskin_helipilot_ufo" ||
        skin == "btd5_towerskin_icetower_classic" || skin == "btd5_towerskin_bombtower_classic" ||
        skin == "btd5_towerskin_tacktower_classic" || skin == "btd5_towerskin_dartmonkey_classic" ||
        skin == "btd5_towerskin_supermonkey_classic") {
      if (!systems->profile->HasPurchase(skin)) {
        systems->profile->AddPurchase(skin);
        systems->profile->SetPremium(skin, true);
      }
    } else {
      LOG(0x7e6, "Unsupported tower skin: '%s' (non-sale: '%s').", id.c_str(), skin.c_str());
    }
  } else {
    LOG(0x7ec, "Product %s purchased without corresponding ID in app.", id.c_str());
  }
  saveSoon = true;
}

void CBloonsTD5Game::UnlockAllUpgrades() {
  for (unsigned long t = 2; t < 1ul << 24; t <<= 1) {
    STowerInfo *info = systems->towerFactory->GetInfo(t);
    if (!info->levelXP.empty()) {
      float xp = systems->profile->GetTowerXP(t);
      if (xp < info->levelXP.back()) systems->profile->AddTowerXP(info->levelXP.back() - xp, t);
    }
  }
  for (unsigned long t = 2; t < 1ul << 24; t <<= 1) {
    systems->profile->UnlockUpgrade(t, 0, 0);
    systems->profile->UnlockUpgrade(t, 0, 1);
    systems->profile->UnlockUpgrade(t, 0, 2);
    systems->profile->UnlockUpgrade(t, 0, 3);
    systems->profile->UnlockUpgrade(t, 1, 0);
    systems->profile->UnlockUpgrade(t, 1, 1);
    systems->profile->UnlockUpgrade(t, 1, 2);
    systems->profile->UnlockUpgrade(t, 1, 3);
  }
}

void CBloonsTD5Game::PurchaseFailed(const SProductInfo &product) { ShowMessage(product.name, loc->GetText(3143, 0)); }
