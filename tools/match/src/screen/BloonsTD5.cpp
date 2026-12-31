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
// MATCH 0x384acc _ZN14CBloonsTD5Game5SetupEv
// MATCH 0x387dac _ZN13CTowerManagerC2Ev
// MATCH 0x387eb0 _ZN14CWeaponFactoryC2ENSt6__ndk110shared_ptrI12SFactoryDataI11SWeaponInfoEEE
// MATCH 0x38b75c _ZN13CBloonFactoryC2Ev
// MATCH 0x38cb9c _ZN15CUpgradeFactoryC2Ev
// MATCH 0x38cc9c _ZN17CSpecialtyFactoryC2Ev
// MATCH 0x38cd98 _ZN11CLabFactoryC2Ev
// MATCH 0x38ce98 _ZN20CBloonAbilityFactoryC2Ev
// MATCH 0x38d794 _ZNSt6__ndk110shared_ptrI12SFactoryDataI10STowerInfoEED2Ev
// MATCH 0x38dfe8 _ZN5boost11make_sharedI9CAssetBagJRP19CGameSystemPointersRA14_KcEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x38e1b8 _ZN14CTrackingEventlsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x38e31c _ZN12StringHelper6FormatIJPKciEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x38e544 _ZN14CBloonsTD5Game13SetupLanguageEv
// MATCH 0x38e78c _ZN18SProductDefinitionC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_bS6_bib
// MATCH 0x38e920 _ZN18SProductDefinitionD2Ev
// MATCH 0x38e9ec _ZN5boost10shared_ptrI10SFontPagesED2Ev
// MATCH 0x38ea4c _ZN5boost9function1IvbED2Ev
// MATCH 0x38ea8c _ZN14CBloonsTD5Game14SettingsLoadedEPK7NKError
// MATCH 0x38ec08 _ZN5boost9function1IvPK7NKErrorED2Ev
// MATCH 0x38ec48 _ZN14CTrackingEvent3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x38eda0 _ZN14CTrackingEvent3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi
// MATCH 0x38ef88 _ZNSt6__ndk16vectorI18SProductDefinitionNS_9allocatorIS1_EEED2Ev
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
// MATCH 0x391470 _ZN14CBloonsTD5Game16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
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
// MATCH 0x39c2cc _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_ED2Ev
// MATCH 0x39c300 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISJ_EERKT_
// MATCH 0x39c414 _ZN18CBTD5SpecialEventsD0Ev
// MATCH 0x39c42c _ZN18CBTD5SpecialEvents6CreateERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIS6_N11json_spirit10Value_implINSA_10Config_mapIS6_EEEENS0_4lessIS6_EENS4_INS0_4pairIS7_SE_EEEEEE
// MATCH 0x39c7fc _ZN19CMonkeyMoneyUpdatedD0Ev
// MATCH 0x39c808 _ZN22CFakeSubPurchasedEventD0Ev
// MATCH 0x39c80c _ZN15CNetworkMessageD0Ev
// MATCH 0x39c83c _ZN15CNetworkMessage3vf2Ev
// MATCH 0x39c844 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE30__emplace_hint_unique_key_argsIS7_JRKNS_4pairIKS7_mEEEEENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEENS_21__tree_const_iteratorIS8_SP_lEERKT_DpOT0_
// MATCH 0x39cd24 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x39cd70 _ZNSt6__ndk13mapImjNS_4lessImEENS_9allocatorINS_4pairIKmjEEEEE6insertINS_20__map_const_iteratorINS_21__tree_const_iteratorINS_12__value_typeImjEEPNS_11__tree_nodeISD_PvEElEEEEEEvT_SK_
// MATCH 0x39ce90 _ZNSt6__ndk16__treeINS_12__value_typeImjEENS_19__map_value_compareImS2_NS_4lessImEELb1EEENS_9allocatorIS2_EEE12__find_equalImEERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_SC_EElEERPNS_15__tree_end_nodeISE_EESF_RKT_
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
// MATCH 0x39d46c _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x39d4a4 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x39d4dc _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x39d508 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x39d524 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x39d52c _ZNSt6__ndk16vectorI18SProductDefinitionNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x39d828 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf1Iv14CBloonsTD5GamePK7NKErrorEENS3_5list2INS3_5valueIPS7_EENS_3argILi1EEEEEEEE6manageERKNS1_15function_bufferERSL_NS1_30functor_manager_operation_typeE
// MATCH 0x39d8d8 _ZN5boost6detail8function26void_function_obj_invoker1INS_3_bi6bind_tIvNS_4_mfi3mf1Iv14CBloonsTD5GamePK7NKErrorEENS3_5list2INS3_5valueIPS7_EENS_3argILi1EEEEEEEvSA_E6invokeERNS1_15function_bufferESA_
// MATCH 0x39d8f4 _ZNSt6__ndk16__treeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_4lessIS6_EENS4_IS6_EEE7destroyEPNS_11__tree_nodeIS6_PvEE
// MATCH 0x39d990 _ZN5boost6detail7variant13forced_returnIPNSt6__ndk13mapINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEN11json_spirit10Value_implINSB_10Config_mapISA_EEEENS3_4lessISA_EENS8_INS3_4pairIKSA_SF_EEEEEEEET_v
// MATCH 0x39d998 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEERKT_
// MATCH 0x39daa8 _Z13GetLicenseKeyv
// MATCH 0x39c91c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEmEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_SH_EElEERPNS_15__tree_end_nodeISJ_EESK_RKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "app.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "sprite.h"
#include "special_events.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/make_shared.hpp>
#include <boost/optional.hpp>
#include <boost/unordered_map.hpp>
#include <boost/scoped_ptr.hpp>
#include <memory>
#include <set>

// A text at this address of the original, which match.py fills in: keys of the game's accounts stay out of git.
#define BINARY_TEXT(address) BINARY_TEXT_##address
#ifndef BINARY_TEXT_0x20ee6d
#define BINARY_TEXT_0x20ee6d ""
#define BINARY_TEXT_0x1f7aed ""
#define BINARY_TEXT_0x21465a ""
#define BINARY_TEXT_0x211711 ""
#define BINARY_TEXT_0x22e20e ""
#endif
class NKError;
class CHttp;

typedef std::vector<float> Floats;
struct STowerInfo {
  char pad0[0x78];
  Floats upgradeXP;                       // +0x78, name is a guess
  Floats levelXP;                         // +0x90, name is a guess
};
template <class InfoType> struct SFactoryData;
class CTowerFactory {
public:
  CTowerFactory(std::shared_ptr<SFactoryData<STowerInfo> > shared);  // 0x3d2e30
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
  char pad11b[0x160 - 0x11b];
};
typedef std::map<unsigned long, unsigned> TowerCounts;  // type -> how many were placed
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
  CPlayerProfile();                                            // 0x474008
  void SetFile(std::string name) { file = name; }
  // From 10000 * major + 100 * minor + patch.
  void SetVersion(int v) {
    major = v / 10000;
    v -= 10000 * major;
    minor = v / 100;
    v -= 100 * minor;
    patch = v;
  }
  bool HasPurchase(std::string product);                       // 0x4a641c, name is a guess
  void SetSubscriptions(const Subscriptions &s);               // 0x4a657c
  void SetLanguage(const std::string &code);                   // 0x4a7dd0
  unsigned long GetTowerToLevel() const { return towerToLevel; }
  char pad0[0x18];
  int major, minor, patch;                // +0x18
  unsigned long rank;                     // +0x28
  double rankXP;                          // +0x30, name is a guess
  char pad38[0x40 - 0x38];
  double nextRankXP;                      // +0x40
  char pad48[0x1a8 - 0x48];
  unsigned long towerToLevel;             // +0x1a8, which tower the bought level is for
  char pad1b0[0x228 - 0x1b0];
  unsigned long monkeyMoney;              // +0x228
  char pad230[8];
  TowerCounts towers;                     // +0x238
  char pad250[0x280 - 0x250];
  Subscriptions subscriptions;            // +0x280, when they end
  char pad298[0x2b0 - 0x298];
  std::string language;                   // +0x2b0
  char pad2c8[0x3d0 - 0x2c8];
  std::string file;                       // +0x3d0
  char pad3e8[0x6e0 - 0x3e8];
  bool hasTimeOffset;                     // +0x6e0
  bool hasTime;                           // +0x6e1
  unsigned long timeOffset;               // +0x6e8, server's minus ours
  unsigned long time;                     // +0x6f0, the last one seen
  char pad6f8[0x700 - 0x6f8];
  unsigned long unknown700;
};
#define SKU_MANAGER(Name, size) class Name { public: Name(); void SetupSKUData(); char pad0[size]; }
SKU_MANAGER(CBossManager, 0x128);   // 0x40b210
class CBloonvasionManager {
public:
  CBloonvasionManager();                  // 0x4058bc
  void SetupSKUData();
  void LoadEvents();                      // 0x409530, name is a guess
  void Restart();                         // 0x406dc8, name is a guess
  char pad0[0xb0];
};
SKU_MANAGER(CPreferredMonkeyManager, 0x48);  // 0x42d09c
SKU_MANAGER(CMonkeyTeamManager, 0x48);  // 0x41f5f0
SKU_MANAGER(CTheCrucibleManager, 0xa0);  // 0x43a56c
SKU_MANAGER(CMixNMatchManager, 0xe8);  // 0x41a43c
struct SAdReward {
  std::string type, name;
  int amount;                             // +0x30
};
struct SAdNumbers { int unknown0, unknown4; };
struct SAdFlags { bool unknown0, unknown1; };
class CAdManager {
public:
  CAdManager(CApp *app, CEventManager *events);        // 0x747834
  void SetKey(std::string k) { key = k; }
  void Update();                                       // 0x747cf8, name is a guess
  void Pause();                                        // 0x748378, name is a guess
  void Resume();                                       // 0x748414, name is a guess
  void Init(std::string name, IBasePointers *systems, int device);  // 0x7484b0
  void AddReward(const SAdReward &reward);             // 0x748730
  void Start(const json_spirit::mObject &settings, std::string version, SAdNumbers n, SAdFlags f);  // 0x7491f4
  bool IsTest();                                       // 0x749a18, name is a guess
  char pad0[0x70];
  std::vector<void *> networks;           // +0x70, name is a guess
  char pad88[0x110 - 0x88];
  std::string key;                        // +0x110
};
class CSocial {
public:
  virtual ~CSocial();
  virtual void Init();                    // slot 2, name is a guess
  virtual void SetApp(CApp *app);         // slot 3, name is a guess
  virtual void vf4();
  virtual void vf5();
  virtual void Update(const float &dt);   // slot 6
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11(bool on);
  void SetClientID(std::string id) { clientID = id; }
  char pad8[0xb4 - 0x8];
  int unknownb4;
  std::string clientID;                   // +0xb8
};
class CSaves {
public:
  void Setup(std::string folder, IBasePointers *systems);  // 0x760814, name is a guess
  void Update(float dt);                  // 0x760868
};
class CStore {
public:
  CStore();                               // 0x413c24
  void SetMoneySaver(bool on);            // 0x413c2c, name is a guess
  void *unknown0;
};
class CWeaponTaskManager { public: CWeaponTaskManager(); char pad0[0x48]; };               // 0x44669c
class CLinkCloud { public: CLinkCloud(CFileSystem *files); char pad0[0x98]; };             // 0x7cf814
class CBloonManager { public: CBloonManager(); char pad0[0x30f0]; };                       // 0x3ff4f8
class CEffectManager { public: CEffectManager(); char pad0[0x68]; };                       // 0x4310c0, name is a guess
class CPathManager { public: CPathManager(); char pad0[0x100]; };                          // 0x559244
class CAircraftManager { public: CAircraftManager(); char pad0[0x120]; };                  // 0x3fc78c
class CManualWeaponManager { public: CManualWeaponManager(); char pad0[0x50]; };           // 0x52f42c
class CObjectives { public: CObjectives(); void Reload(); char pad0[0x2c8]; };             // 0x422e18, 0x423070, names are guesses
class CUnknownManager { public: CUnknownManager(); void *unknown0; };                      // 0x418c28
class CDailyQuestManager { public: CDailyQuestManager(); void LoadQuestData(); char pad0[0x60]; };  // 0x40e838, 0x40ef78
class CDailyRewardsManager { public: CDailyRewardsManager(); void LoadData(); char pad0[0x20]; };   // 0x412784, 0x412790
class CRoundFactory { public: CRoundFactory(); char pad0[0xb0]; };                         // 0x3cabe0
class CSocialLeaderboard { public: CSocialLeaderboard(); char pad0[0xc8]; };               // 0x3a9a20
class BloonAbilityList { public: BloonAbilityList(); char pad0[0x20]; };                   // 0x3fdcb4

// The time that a list or folder was read, and the rest of CBaseDataList, are in src/loaders/base_data_list.h.
struct SProjectileSkinInfo;
template <class InfoType> class CBaseDataList {
public:
  CBaseDataList() : ready(false), nameKey("name") {}
  virtual ~CBaseDataList();
  bool BuildFromFolderData(std::string folder, CGameSystemPointers *systems);  // 0x38d7d4
  std::vector<std::string> files;         // +0x8, name is a guess
  bool ready;
  boost::unordered_map<std::string, InfoType *> infos;  // +0x28
  std::vector<InfoType *> inOrder;        // +0x58
  std::string nameKey;                    // +0x70
  std::string checksum;                   // +0x88
};
class CProjectileSkinDataList : public CBaseDataList<SProjectileSkinInfo> {
public:
  CProjectileSkinDataList() { nameKey = "ID"; }
  virtual ~CProjectileSkinDataList();
};
class IAnalytics { public: virtual ~IAnalytics(); };
class CAnalyticsQueue { public: virtual ~CAnalyticsQueue(); };
class DGAnalytics_Redshift : public CAnalyticsQueue, public IAnalytics {
public:
  DGAnalytics_Redshift(CHttp *http, CEventManager *events, bool unknown3, bool unknown4, bool unknown5);  // 0x772d40
  virtual ~DGAnalytics_Redshift();
  void SetServer(std::string url, std::string game, std::string key);  // 0x77327c, name is a guess
  void SetTable(std::string name, int kind);                         // 0x773330, name is a guess
  char pad10[0x1e0 - 0x10];
  int sessionID;                          // +0x1e0
  char pad1e4[0x280 - 0x1e4];
};
class CNews;

class CTowerManager; class CWeaponFactory; class CBloonFactory; class CUpgradeFactory; class CSpecialtyFactory; class CLabFactory;
class CBloonAbilityFactory;
class CGameSystemPointers : public IBasePointers {
public:
  CGameSystemPointers(const IBasePointers &base, CPlayerProfile *profile, CLinkCloud *links, CAdManager *ads, CBloonManager *bloons,
                      CWeaponTaskManager *tasks, CTowerManager *towers, CEffectManager *effects, CPathManager *paths,
                      CAircraftManager *aircraft, CManualWeaponManager *manualWeapons, CObjectives *objectives,
                      CUnknownManager *unknown, CDailyQuestManager *quests, CDailyRewardsManager *rewards,
                      CTowerFactory *towerFactory, CWeaponFactory *weaponFactory, CBloonFactory *bloonFactory,
                      CRoundFactory *roundFactory, CUpgradeFactory *upgradeFactory, CSpecialtyFactory *specialtyFactory,
                      CLabFactory *labFactory, CSocialLeaderboard *leaderboard, BloonAbilityList *abilities,
                      CBloonAbilityFactory *abilityFactory, CBossManager *bosses, CBloonvasionManager *bloonvasion,
                      CPreferredMonkeyManager *preferredMonkeys, CTheCrucibleManager *crucible, CMixNMatchManager *mixNMatch,
                      CMonkeyTeamManager *monkeyTeams, CStore *store);  // 0x39f084
  virtual ~CGameSystemPointers();
  void Connect();                         // 0x39fc50, name is a guess
  void SetProjectileSkins(CProjectileSkinDataList *l) { projectileSkins = l; }
  void SetTowerSkins(CProjectileSkinDataList *l) { towerSkins = l; }
  void SetAnalytics(DGAnalytics_Redshift *a) { analytics = a; }
  char pade0[0x118 - 0xe0];
  CObjectives *objectives;                // +0x118, name is a guess
  CUnknownManager *unknown120;
  CDailyQuestManager *quests;             // +0x128
  CDailyRewardsManager *rewards;          // +0x130
  CTowerFactory *towerFactory;            // +0x138
  char pad140[0x180 - 0x140];
  CPlayerProfile *profile;                // +0x180
  char pad188[0x1a0 - 0x188];
  CSaves *saves;                          // +0x1a0
  CAdManager *ads;                        // +0x1a8
  char pad1b0[0x1c0 - 0x1b0];
  CNews *news;                            // +0x1c0
  DGAnalytics_Redshift *analytics;        // +0x1c8
  char pad1d0[0x1d8 - 0x1d0];
  CBossManager *bosses;                   // +0x1d8
  CBloonvasionManager *bloonvasion;       // +0x1e0
  CTheCrucibleManager *crucible;          // +0x1e8
  CMixNMatchManager *mixNMatch;           // +0x1f0
  CPreferredMonkeyManager *preferredMonkeys;  // +0x1f8
  CMonkeyTeamManager *monkeyTeams;        // +0x200
  CStore *moneyStore;                     // +0x208
  CProjectileSkinDataList *projectileSkins;  // +0x210
  CProjectileSkinDataList *towerSkins;    // +0x218
  char pad220[0x230 - 0x220];
};
#include "factories.h"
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
  void Setup(CGameSystemPointers *systems, const std::string &game);  // 0x435a28, name is a guess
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
  bool Setup(const IBasePointers &systems, const int &app, const int &sku, const std::vector<std::string> &names,
             const std::string &folder, boost::function<void(const NKError *)> done);  // 0x80b7ac, name is a guess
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
  void Init(const int &app, const int &sku, const std::string &key, int unknown4, CFileSystem *files, CTextureManager *textures,
            CEventManager *events, const std::string &store, boost::function<void(bool)> done);  // 0x7f6788, what `done` gets is not known (not void(): that destructor is 0x767738), name is a guess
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
class ScriptingSystem {
public:
  ScriptingSystem(const IBasePointers &systems);  // 0x82e8dc
  ~ScriptingSystem();                     // 0x82eaf0
  void *unknown0;
  void *state;                            // +0x8, Lua's
  char pad10[0x38 - 0x10];
};
class CNews {
public:
  CNews(CFileSystem *files, CTextureManager *textures);  // 0x3a3dcc
  ~CNews();                               // 0x3a3ea4
  void Load(const std::string &game, const int &version);  // 0x3a3fcc, name is a guess
  char pad0[0x90];
  void EventsChanged();                   // 0x3a4b3c, name is a guess
};
class CLoc {
public:
  bool LoadLanguage(const std::string &code, bool unknown);  // name in the binary
  void SetLanguage(const std::string &code, bool unknown);   // name in the binary
  std::string GetText(unsigned id, const struct SLanguage *language);  // 0x7d5b10
  std::string GetTimeText(int seconds, bool unknown, int unknown2);  // 0x7d6854, name is a guess
  char pad0[0x54];
  int unknown54;                          // set to 0 every second
};
// What shows the distance between two fingers.
class CRuler : public CBasePositionableObject {
public:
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
// A thing in the shop.
struct SProductDefinition {
  SProductDefinition(std::string i, std::string s, bool c, std::string p, bool sub, int k, bool u) {
    id = i;
    sku = s;
    consumable = c;
    price = p;
    fullPrice = p;
    kind = k;
    subscription = sub;
    unknownca = u;
  }  // 0x38e78c
  std::string id, unknown18, unknown30, price, unknown60, unknown78, fullPrice;
  int kind;                               // +0xa8
  std::string sku;                        // +0xb0
  bool consumable, subscription, unknownca;  // +0xc8
};
class DroidStoreInterface : public CStoreInterface {
public:
  virtual ~DroidStoreInterface();
  void SetLicenseKey(const std::string &k) { licenseKey = k; }
  char pad8[0xe8 - 0x8];
  int unknowne8;
  long unknownf0;
  std::string licenseKey;                 // +0xf8
};
class CAssetBag {
public:
  enum eAssetType {};
  CAssetBag(IBasePointers *systems, std::string name);
  virtual ~CAssetBag();                   // the original counts 0xc0 bytes
  void StartUsing(const eAssetType &type, const std::string &name);  // 0x753f34
  void *unknown8[0xb8 / 8];
};
class CTimerTrackerGraph { public: CTimerTrackerGraph(boost::shared_ptr<CFont> font); char pad0[200]; class ITimerListener { public: long unknown0; } listener; char padd0[0x118 - 0xd0]; };  // 0x85b7c0
class CTimerTracker { public: void AddListener(CTimerTrackerGraph::ITimerListener *listener); };  // 0x85b1bc, name is a guess
class CInterface { public: virtual ~CInterface(); };
class InviteCodeInterface : public CInterface { public: InviteCodeInterface(CEventManager *events); char pad8[0xe8 - 0x8]; };  // 0x705efc
class CBaseScreen;
CBaseScreen *GetScreenForParadigm(const std::string &name, int device, CGameSystemPointers *systems);  // 0x59bfd8, a CBloonsBaseScreen
class CTextureManager { public: void LoadTexture(const std::string &name, int method); };  // 0x84e3e4
class CDevice {
public:
  static CDevice *Get();                  // 0x7a4e2c
  void GetStore(std::string &system, std::string &store);  // 0x7a4dd4, "android" and "google"
  char pad0[0x40];
  int kind;                               // +0x40
};
struct SOption {
  SOption(bool on) {
    value = new bool(on);
    type = 6;
  }
  int type;
  void *value;
};
class COptions {
public:
  static COptions *Get();                 // 0x826e4c
  void Set(const SOption &option);        // 0x826e9c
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
std::string GetDeviceName();               // 0x77cae0, name is a guess
std::string GetSystemVersion();            // 0x77ccf8, name is a guess
std::string GetSystemLanguage();           // 0x77d170, name is a guess
const char *GetMarketName();                // 0x74e4f8, "google", name is a guess
void SetHttp(CHttp *http);                 // 0x7e1564
void SetDownloadFiles(CFileSystem *files); // 0x810a7c
void RegisterScripts(void *state);         // 0x596b94, name is a guess
// The original calls it as something that may throw or be replaced, so not as a plain inline function. Weak is a guess.
__attribute__((weak)) inline const char *GetLicenseKey() { return BINARY_TEXT(0x22e20e); }  // 0x39daa8, name is a guess
class CLinearTasks { public: void Init(CFileSystem *files, CEventManager *events); };  // 0x7e286c
extern CLinearTasks linearTasks;           // 0xbf90e0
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
  virtual bool Setup();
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
  void SettingsLoaded(const NKError *error);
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

struct SShopItem {
  int index;
  const char *id;
  int consumable;
  const char *price, *sku;
  int subscription;
};
#define ITEM(index, id, consumable, price, subscription) {index, id, consumable, price, id, subscription}
#define SKIN(index, name) ITEM(index, "btd5_towerskin_" name, 0, "1.99", 0), ITEM(index + 1, "btd5_towerskin_" name "_sale", 0, "0.99", 0)
static const SShopItem shopItems[] = {     // 0xb01fc0
  ITEM(0, "btd5monkeymoney", 1, "0.99", 0), ITEM(1, "btd5stashomonkeymoney", 1, "1.99", 0),
  ITEM(2, "btd5bundleomonkeymoney", 1, "2.99", 0), ITEM(3, "btd5pileomonkeymoney", 1, "4.99", 0),
  ITEM(4, "btd5vaultomonkeymoney", 1, "19.99", 0), ITEM(5, "btd5mountainomonkeymoney", 1, "49.99", 0),
  ITEM(6, "btd5pileomonkeymoney_sale", 1, "2.99", 0), ITEM(7, "btd5vaultomonkeymoney_sale", 1, "11.99", 0),
  ITEM(8, "btd5towerlevelup", 1, "0.99", 0), ITEM(9, "btd5rankup", 1, "0.99", 0),
  ITEM(10, "btd5handfulotokens", 1, "0.99", 0), ITEM(11, "btd5stashotokens", 1, "1.99", 0),
  ITEM(12, "btd5bundleotokens", 1, "2.99", 0), ITEM(13, "btd5pileotokens", 1, "4.99", 0),
  ITEM(14, "btd5vaultotokens", 1, "9.99", 0), ITEM(15, "btd5monkeymoneysaver", 1, "4.99", 0),
  ITEM(16, "btd5doublecashmode", 0, "9.99", 0), ITEM(17, "btd5healthybananas", 0, "0.99", 0),
  ITEM(18, "btd5biggerbeacons", 0, "0.99", 0), ITEM(19, "btd5supercombopack", 0, "14.99", 0),
  SKIN(20, "dartmonkey_medieval"), SKIN(22, "dartmonkey_halloween"), SKIN(24, "ninjamonkey_samurai"),
  SKIN(26, "monkeyapprentice_sorcerer"), SKIN(28, "bombtower_military"), SKIN(30, "snipermonkey_hunter"),
  SKIN(32, "boomerangthrower_tribal"), SKIN(34, "bananafarm_candy"), SKIN(36, "monkeyace_topgun"),
  SKIN(38, "mortartower_fireworks"), SKIN(40, "monkeybuccaneer_navy"), SKIN(42, "monkeysub_steampunk"),
  SKIN(44, "helipilot_ufo"), SKIN(46, "dartmonkey_classic"), SKIN(48, "tacktower_classic"), SKIN(50, "bombtower_classic"),
  SKIN(52, "icetower_classic"), SKIN(54, "supermonkey_classic"),
  ITEM(56, "btd5doublecash_sub", 0, "7.99", 1), ITEM(57, "btd5monkeymoneybooster_sub", 0, "9.99", 1)};

bool CBloonsTD5Game::Setup() {
  srand(time(0));
  void *archive = files->Open(files->GetPath(3, "Assets/BTD5.jet"), 0, 1);
  if (archive) {
    files->sources.Add(0, files->GetPath(3, "Assets/BTD5.jet"));
    CApp::Setup();
    systems = new CGameSystemPointers(
        *this, new CPlayerProfile, new CLinkCloud(files), new CAdManager(this, events), new CBloonManager, new CWeaponTaskManager,
        new CTowerManager, new CEffectManager, new CPathManager, new CAircraftManager, new CManualWeaponManager, new CObjectives,
        new CUnknownManager, new CDailyQuestManager, new CDailyRewardsManager,
        new CTowerFactory(std::shared_ptr<SFactoryData<STowerInfo> >()), new CWeaponFactory(CWeaponFactory::DataPtr()),
        new CBloonFactory, new CRoundFactory, new CUpgradeFactory, new CSpecialtyFactory, new CLabFactory, new CSocialLeaderboard,
        new BloonAbilityList, new CBloonAbilityFactory, new CBossManager, new CBloonvasionManager, new CPreferredMonkeyManager,
        new CTheCrucibleManager, new CMixNMatchManager, new CMonkeyTeamManager, new CStore);
    systems->SetProjectileSkins(new CProjectileSkinDataList);
    systems->projectileSkins->BuildFromFolderData("Assets/JSON/ProjectileSkinDefinitions/", systems);
    systems->SetTowerSkins(new CProjectileSkinDataList);
    systems->towerSkins->BuildFromFolderData("Assets/JSON/TowerSkinDefinitions/", systems);
    scripting.reset(new ScriptingSystem(*systems));
    systems->scripting = scripting.get();
    RegisterScripts(scripting->state);
    SetupSprites();
    assets = boost::make_shared<CAssetBag>(systems, "BloonsTD5.cpp");
    assets->StartUsing(CAssetBag::eAssetType(0), "error");
    systems->profile->SetFile("Profile.save");
    systems->profile->SetVersion(version.GetNumber());
    systems->Connect();
    systems->bloonvasion->LoadEvents();
    systems->bloonvasion->Restart();
    {
      std::string store = "undefinded";
      store = "Android";
      systems->SetAnalytics(new DGAnalytics_Redshift(http, events, true, true, true));
      systems->analytics->SetServer("https://analytics.ninjakiwi.com", "btd5", BINARY_TEXT(0x20ee6d));
      systems->analytics->SetTable("framework", 1);
      systems->analytics->SetTable("link", 2);
      CTracking::Get()->AddBackend(systems->analytics, BINARY_TEXT(0x20ee6d), info->version, true);
      CTracking::Get()->SetSessionID(systems->analytics->sessionID);
      CTracking::Get()->Send(CTrackingEvent("gameLoad")
                                 << "client_version" << StringHelper::Format("%s:%i", info->version.GetName().c_str(), info->version.build)
                                 << "platform" << store << "device" << GetDeviceName() << "device_id" << CTracking::Get()->GetDeviceID()
                                 << "ip_address" << "" << "os_language" << GetSystemLanguage(),
                             true, 0, 2);
    }
    SetupLanguage();
    vf31();
    std::vector<SProductDefinition> products;
    DroidStoreInterface *droid = dynamic_cast<DroidStoreInterface *>(store);
    droid->unknowne8 = 0;
    social->unknownb4 = 1;
    social->SetClientID(BINARY_TEXT(0x1f7aed));
    droid->SetLicenseKey(GetLicenseKey());
    systems->store->AddDelegate(this);
    systems->store->SetName("");
    for (int i = 0; i < 58; ++i) {
      const SShopItem &item = shopItems[i];
      products.push_back(SProductDefinition(item.id, item.sku, item.consumable == 1, item.price, item.subscription == 1, 0, false));
    }
    font = fonts->Get("oetztype_20_black_stroke");
    textures->LoadTexture(font->GetPages()->textures[0]->name, 1);
    int unknown = 0;
    text1 = new CTextObject(font, "");
    text2 = new CTextObject(font, "");
    timerGraph = new CTimerTrackerGraph(font);
    timers->AddListener(timerGraph ? &timerGraph->listener : 0);
    news = new CNews(systems->files, systems->textures);
    systems->news = news;
    news->Load("BTD5", version.GetNumber());
    screens->Add(GetScreenForParadigm("DGSplashScreen", CDevice::Get()->kind, systems), 0, -1.0f, 0);
    {
      const int app = 9, sku = 901;
      SetHttp(http);
      SetDownloadFiles(files);
      std::string platform = GetMarketName();
      CNinjaKiwi::Get()->Init(app, sku, BINARY_TEXT(0x21465a), 3, files, textures, events, platform, boost::function<void(bool)>());
      CNinjaKiwi::Get()->SetActive(true);
      store->SetProducts(products);
      CAdManager *ads = systems->ads;
      if (ads) ads->SetKey(BINARY_TEXT(0x211711));
      social->Init();
      social->SetApp(this);
      social->vf11(false);
      AddInterface(5, new InviteCodeInterface(systems->events));
      std::vector<std::string> names;
      std::string name = version.GetName();
      std::string number = version.ToString();
      std::string system, market;
      CDevice::Get()->GetStore(system, market);
      if (system.length() != 0) {
        if (market.length() != 0) names.push_back(version.GetName() + "-" + system + "-" + market);
        names.push_back(version.GetName() + "-" + system);
      }
      names.push_back(version.GetName());
      if (name != number) names.push_back(number);
      names.push_back("Default");
      CObserver<NKSKUSettingsAvailableEvent>::Observe(events);
      CObserver<NKSKUSettingsCacheAvailableEvent>::Observe(events);
      CObserver<NKSKUSettingsUpdatedEvent>::Observe(events);
      CObserver<NKLinearTasks::CNKRetrievedUDIDEvent>::Observe(events);
      linearTasks.Init(files, events);
      CSkuSettings::Get()->Setup(*this, app, sku, names, "Assets", boost::bind(&CBloonsTD5Game::SettingsLoaded, this, _1));
      std::string game = "bloonstd5";
      std::string device = GetDeviceName();
      std::string systemVersion = GetSystemVersion();
      std::string language = GetSystemLanguage();
      CTracking::Get()->Send(CTrackingEvent("DeviceInfo").Add("game", game).Add("devicename", device).Add("OSver", systemVersion)
                                 .Add("lang", language).Add("appID", app).Add("skuID", sku), true, 6, 2);
    }
    systems->saves->Setup("CloudSave", systems);
    CMultipliers::Get()->Setup(systems, "BTD5GGL");
    {
      CSpecialEvents *specials = new CBTD5SpecialEvents();
      CObserver<CSpecialsLoadedEvent>::Observe(systems->events);
      CObserver<CAdRewardEvent>::Observe(systems->events);
      if (CSpecialEvents::Get()->IsSaved(files)) CSpecialEvents::Get()->LoadSaved(files);
    }
    CObserver<CIAPSubscriptionEvent>::Observe(systems->events);
    systems->quests->LoadQuestData();
    systems->rewards->LoadData();
    CTracking::Get()->Send(CTrackingEvent("Game Run").Add("Game Language", language), true, 0, 2);
    files->sources.SetReady(true);
    COptions::Get()->Set(SOption(true));
    ready = true;
  }
  return archive != 0;
}

void CBloonsTD5Game::SetupLanguage() {
  std::string saved = systems->profile->language;
  std::string device = GetSystemLanguage();
  if (saved.length() == 0) {
    language = device;
    CTracking::Get()->Send(CTrackingEvent("Initial Language Setup").Add("Device Language", device), true, 0, 2);
    systems->profile->SetLanguage(language);
    systems->profile->Save(files, true, true);
  } else {
    language = saved;
  }
  if (loc->LoadLanguage(language, true)) loc->SetLanguage(language, true);
}

void CBloonsTD5Game::SettingsLoaded(const NKError *error) {
  systems->bosses->SetupSKUData();
  systems->bloonvasion->SetupSKUData();
  json_spirit::mValue list = CSkuSettings::Get()->GetValue("events", false);
  if (list.type() == json_spirit::array_type) {
    CSpecialEvents::Get()->LoadSpecialEventList(list);
    CSpecialEvents::Get()->Save(files, list);
  }
  systems->preferredMonkeys->SetupSKUData();
  systems->monkeyTeams->SetupSKUData();
  systems->crucible->SetupSKUData();
  systems->mixNMatch->SetupSKUData();
  systems->objectives->Reload();
  if (news) news->EventsChanged();
  ReadUrls();
  ReadFastTime();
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
    unknown25c = systems->loc->unknown54;
    systems->loc->unknown54 = 0;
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
  TowerCounts all = systems->profile->towers;
  for (TowerCounts::iterator i = all.begin(); i != all.end(); ++i) {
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
    ads->Init("BTD5GGL", systems, device);
    json_spirit::mValue settings = CSkuSettings::Get()->GetValue("adManager", false);
    if (settings.type() == json_spirit::obj_type) {
      SAdNumbers numbers = {1, 1};
      SAdFlags flags = {true, ads->IsTest()};
      ads->Start(settings.get_obj(), systems->info->version.name, numbers, flags);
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
