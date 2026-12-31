// What each seasonal event reads from the server's text (Game/BTD5SpecialEvents.cpp): its maps, towers, rounds and rewards.
// MATCH 0x3745c4 _ZN18CBTD5SpecialEvents16CollectibleEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x375b44 _ZN19JSON_PropertyReader4ReadIiEEvRNSt6__ndk16vectorIT_NS1_9allocatorIS3_EEEENS1_12basic_stringIcNS1_11char_traitsIcEENS4_IcEEEE
// MATCH 0x375dc8 _ZN19JSON_PropertyReader7TryReadINSt6__ndk16vectorIiNS1_9allocatorIiEEEEEEbRT_NS1_12basic_stringIcNS1_11char_traitsIcEENS3_IcEEEE
// MATCH 0x375f28 _ZN19JSON_PropertyReader7TryReadINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEEbRT_S8_
// MATCH 0x3760e0 _ZN19JSON_PropertyReader7TryReadINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEbRT_S7_
// MATCH 0x376298 _ZN19JSON_PropertyReader7TryReadIbEEbRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x376450 _ZN19JSON_PropertyReader7TryReadIiEEbRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x376608 _ZNSt6__ndk16vectorINS0_INS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEEENS4_IS8_EEED2Ev
// MATCH 0x3766e0 _ZNSt6__ndk16vectorINS_3mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SC_EEEEEENS5_ISJ_EEED2Ev
// MATCH 0x376750 _ZNK18CBTD5SpecialEvents16CollectibleEvent10IsMapOnDayERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEj
// MATCH 0x37687c _ZNK18CBTD5SpecialEvents16CollectibleEvent6GetDayEm
// MATCH 0x3768bc _ZNK18CBTD5SpecialEvents16CollectibleEvent12GetValueTextEiP4CLoc
// MATCH 0x3769dc _ZN12StringHelper6FormatIJiPKcEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x376c04 _ZNK18CBTD5SpecialEvents16CollectibleEvent10GetRewardsE15eGameDifficulty
// MATCH 0x376c4c _ZNK18CBTD5SpecialEvents16CollectibleEvent14GetRefreshTimeE15eGameDifficulty
// MATCH 0x376c74 _ZN18CBTD5SpecialEvents16BloonvasionEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x37723c _ZN19JSON_PropertyReader7TryReadINSt6__ndk16vectorINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEENS6_IS8_EEEEEEbRT_S8_
// MATCH 0x37739c _ZN12StringHelper6FormatIJjEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_DpT_
// MATCH 0x377594 _ZN18CBTD5SpecialEvents16BloonvasionEvent3DayD2Ev
// MATCH 0x377660 _ZNSt6__ndk16vectorIN18CBTD5SpecialEvents16BloonvasionEvent3DayENS_9allocatorIS3_EEED2Ev
// MATCH 0x3776e0 _ZN18CBTD5SpecialEvents9BossEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x3780a8 _ZN19JSON_PropertyReader7TryReadImEEbRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x378260 _ZNK18CBTD5SpecialEvents9BossEvent6IsBossERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0x3785c0 _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE9push_backERKS6_
// MATCH 0x37860c _ZNK18CBTD5SpecialEvents9BossEvent7GetBossEj
// MATCH 0x378658 _ZNK18CBTD5SpecialEvents9BossEvent10HasOneBossEv
// MATCH 0x37866c _ZN18CBTD5SpecialEvents14BloonHuntEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x3799ac _ZN19JSON_PropertyReader7TryReadIjEEbRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x379b0c _ZNK18CBTD5SpecialEvents14BloonHuntEvent23IsRewardAvailableForMapENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEj
// MATCH 0x379c64 _ZNK18CBTD5SpecialEvents14BloonHuntEvent7GetDropE15eGameDifficulty
// MATCH 0x379c78 _ZNK18CBTD5SpecialEvents14BloonHuntEvent12GetAvailableE15eGameDifficulty
// MATCH 0x379c88 _ZNK18CBTD5SpecialEvents14BloonHuntEvent33GetRandomAgentRewardForDifficultyE15eGameDifficultyP19CGameSystemPointers
// MATCH 0x379d78 _ZNK20CFlagStringConvertor4FindEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x379e9c _ZN18CBTD5SpecialEvents16LeaderboardEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x37b370 _ZN19JSON_PropertyReader7TryReadIfEEbRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x37b4d0 _ZN18CBTD5SpecialEvents20PreferredMonkeyEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x37c92c _ZN20CFlagStringConvertor16RegisterCategoryEjPKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEjNS_4KindE
// MATCH 0x37cb88 _ZN19JSON_PropertyReader14TryReadElementINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEbRT_i
// MATCH 0x37cc2c _ZN20CFlagStringConvertorD2Ev
// MATCH 0x37cc48 _ZN18CBTD5SpecialEvents16TheCrucibleEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x37d168 _ZN18CBTD5SpecialEvents14MixNMatchEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x37d9e0 _ZN18CBTD5SpecialEvents15MonkeyTeamEventC2ERKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x37e3b0 _Z7IndexOfINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEiRKNS0_6vectorIT_NS4_IS8_EEEES8_
// MATCH 0x37e4b8 _ZN18CBTD5SpecialEvents16CollectibleEventD2Ev
// MATCH 0x37e714 _ZN18CBTD5SpecialEvents16CollectibleEventD0Ev
// MATCH 0x37e72c _ZN18CBTD5SpecialEvents16BloonvasionEventD2Ev
// MATCH 0x37e7bc _ZN18CBTD5SpecialEvents16BloonvasionEventD0Ev
// MATCH 0x37e854 _ZN18CBTD5SpecialEvents9BossEventD2Ev
// MATCH 0x37e988 _ZN18CBTD5SpecialEvents9BossEventD0Ev
// MATCH 0x37e9a0 _ZN18CBTD5SpecialEvents14BloonHuntEventD2Ev
// MATCH 0x37ebc0 _ZN18CBTD5SpecialEvents14BloonHuntEventD0Ev
// MATCH 0x37ebd8 _ZN18CBTD5SpecialEvents16LeaderboardEventD2Ev
// MATCH 0x37ee40 _ZN18CBTD5SpecialEvents16LeaderboardEventD0Ev
// MATCH 0x37ee58 _ZN18CBTD5SpecialEvents20PreferredMonkeyEventD2Ev
// MATCH 0x37ef80 _ZN18CBTD5SpecialEvents20PreferredMonkeyEventD0Ev
// MATCH 0x37ef98 _ZN18CBTD5SpecialEvents16TheCrucibleEventD2Ev
// MATCH 0x37f020 _ZN18CBTD5SpecialEvents16TheCrucibleEventD0Ev
// MATCH 0x37f0b0 _ZN18CBTD5SpecialEvents14MixNMatchEventD2Ev
// MATCH 0x37f1c8 _ZN18CBTD5SpecialEvents14MixNMatchEventD0Ev
// MATCH 0x37f1e0 _ZN18CBTD5SpecialEvents15MonkeyTeamEventD2Ev
// MATCH 0x37f2f8 _ZN18CBTD5SpecialEvents15MonkeyTeamEventD0Ev
// MATCH 0x37f310 _ZNSt6__ndk13mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS7_10Config_mapIS6_EEEENS_4lessIS6_EENS4_INS_4pairIKS6_SB_EEEEEC2ERKSI_
// MATCH 0x37f450 _ZN14CSpecialEvents12SpecialEventD2Ev
// MATCH 0x37f59c _ZN14CSpecialEvents12SpecialEventD0Ev
// MATCH 0x37f5b4 _ZNK20CFlagStringConvertor14GetCategoryPtrEj
// MATCH 0x37f704 _ZN20CFlagStringConvertorD0Ev
// MATCH 0x37f730 _ZN20CFlagStringConvertor13ValidateStateENS_11tCategoriesE
// MATCH 0x37f970 _ZN12StringHelper6FormatIJiEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_DpT_
// MATCH 0x37fb68 _ZNSt6__ndk14pairIjN20CFlagStringConvertor9tCategoryEED2Ev
// MATCH 0x37fbe4 _ZN20CFlagStringConvertor9tCategoryC2ERKS0_
// MATCH 0x37fd00 _ZN5boost16exception_detail10clone_baseD2Ev
// MATCH 0x37fd04 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEiEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x37fd0c _ZN20CFlagStringConvertor9tCategoryD2Ev
// MATCH 0x37fd88 _ZN20CFlagStringConvertor9tCategoryC2ERKNS_4KindERKNSt6__ndk16vectorINS4_12basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEENS9_ISB_EEEE
// MATCH 0x37fea4 _ZNSt6__ndk16__treeINS_12__value_typeIjN20CFlagStringConvertor9tCategoryEEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x37ff30 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEjEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x37ff34 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEjEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x37ff3c _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// MATCH 0x3800e0 _ZNSt6__ndk114__split_bufferINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS4_IS6_EEED2Ev
// MATCH 0x380144 _ZN19JSON_PropertyReader9ReadValueINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEEvRT_S8_
// MATCH 0x3802b8 _Z18GetValueFromObjectINSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEEbPKSJ_RT_S7_
// MATCH 0x380428 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIKSW_EEEEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1W_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x380478 _ZN5boost6detail7variant13forced_returnIPKNSt6__ndk13mapINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEN11json_spirit10Value_implINSB_10Config_mapISA_EEEENS3_4lessISA_EENS8_INS3_4pairIKSA_SF_EEEEEEEET_v
// MATCH 0x380480 _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE9get_int64Ev
// MATCH 0x38052c _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE10get_uint64Ev
// MATCH 0x3805c4 _ZN5boost15throw_exceptionINS_7bad_getEEEvRKT_
// MATCH 0x3806c8 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIKmEEEEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1W_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x380708 _ZN5boost6detail7variant13forced_returnIPKmEET_v
// MATCH 0x380710 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED1Ev
// MATCH 0x380754 _ZN5boost16exception_detail19error_info_injectorINS_7bad_getEED2Ev
// MATCH 0x380798 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED0Ev
// MATCH 0x3807e4 _ZNK5boost7bad_get4whatEv
// MATCH 0x3807f0 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE5cloneEv
// MATCH 0x3808cc _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE7rethrowEv
// MATCH 0x380918 _ZThn8_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED1Ev
// MATCH 0x380960 _ZThn8_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED0Ev
// MATCH 0x3809b0 _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE5cloneEv
// MATCH 0x380ab8 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE7rethrowEv
// MATCH 0x380b0c _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED1Ev
// MATCH 0x380b58 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED0Ev
// MATCH 0x380bac _ZN5boost16exception_detail19error_info_injectorINS_7bad_getEED0Ev
// MATCH 0x380bf8 _ZThn8_N5boost16exception_detail19error_info_injectorINS_7bad_getEED1Ev
// MATCH 0x380c40 _ZThn8_N5boost16exception_detail19error_info_injectorINS_7bad_getEED0Ev
// MATCH 0x380c90 _ZN5boost7bad_getD0Ev
// MATCH 0x380ca8 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEEC1ERKS5_
// MATCH 0x380d48 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIKlEEEEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1W_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x380d8c _ZN5boost6detail7variant13forced_returnIPKlEET_v
// MATCH 0x380d94 _ZN19JSON_PropertyReader16ReadElementValueINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEEvRT_i
// MATCH 0x380f04 _Z17GetValueFromArrayINSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEEbPKNS0_6vectorISC_NS5_ISC_EEEERT_i
// MATCH 0x3810a0 _ZNSt6__ndk16vectorINS_3mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SC_EEEEEENS5_ISJ_EEE21__push_back_slow_pathIRKSJ_EEvOT_
// MATCH 0x381280 _ZNSt6__ndk114__split_bufferINS_3mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SC_EEEEEERNS5_ISJ_EEED2Ev
// MATCH 0x3812d4 _ZNSt6__ndk16vectorINS0_INS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEEENS4_IS8_EEE21__push_back_slow_pathIRKS8_EEvOT_
// MATCH 0x3814d4 _ZNSt6__ndk19allocatorINS_6vectorINS_12basic_stringIcNS_11char_traitsIcEENS0_IcEEEENS0_IS6_EEEEE9constructIS8_JRKS8_EEEvPT_DpOT0_
// MATCH 0x3815e4 _ZNSt6__ndk114__split_bufferINS_6vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS5_IS7_EEEERNS5_IS9_EEED2Ev
// MATCH 0x38169c _ZN19JSON_PropertyReader9ReadValueINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEvRT_S7_
// MATCH 0x381828 _Z18GetValueFromObjectINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEbPKNS0_3mapIS6_N11json_spirit10Value_implINS8_10Config_mapIS6_EEEENS0_4lessIS6_EENS4_INS0_4pairIKS6_SC_EEEEEERT_S6_
// MATCH 0x381968 _ZN19JSON_PropertyReader9ReadValueIbEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x381ab4 _Z18GetValueFromObjectIbEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
// MATCH 0x381b88 _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE8get_boolEv
// MATCH 0x381c04 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIKbEEEEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1W_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x381c48 _ZN5boost6detail7variant13forced_returnIPKbEET_v
// MATCH 0x381c50 _ZN19JSON_PropertyReader9ReadValueIiEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x381d9c _Z18GetValueFromObjectIiEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
// MATCH 0x381e80 _ZNSt6__ndk19allocatorIN18CBTD5SpecialEvents16BloonvasionEvent3DayEE7destroyEPS3_
// MATCH 0x381f4c _ZN19JSON_PropertyReader4ReadINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEvRNS1_6vectorIT_NS5_IS9_EEEES7_
// MATCH 0x3821ac _ZNSt6__ndk16vectorIN18CBTD5SpecialEvents16BloonvasionEvent3DayENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
// MATCH 0x382380 _ZN18CBTD5SpecialEvents16BloonvasionEvent3DayC2ERKS1_
// MATCH 0x3824e8 _ZNSt6__ndk114__split_bufferIN18CBTD5SpecialEvents16BloonvasionEvent3DayERNS_9allocatorIS3_EEED2Ev
// MATCH 0x38253c _ZN19JSON_PropertyReader9ReadValueImEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x382688 _Z18GetValueFromObjectImEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <cstdlib>
#define SOURCE "Game/BTD5SpecialEvents.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "special_events.h"

static const std::string kBosses[] = {"Blastapopoulos", "Bloonarius", "Vortex", "Dreadbloon"};
static const char *const kDifficulties[] = {"easy", "medium", "hard", "impoppable"};

extern const std::string kTowerTypes[] __attribute__((visibility("default")));  // 0xb8a278
extern const unsigned kTowerTypeCount __attribute__((visibility("default")));   // 0xb6a238, 60
void Split(const std::string &text, const std::string &by, std::vector<std::string> &out);  // 0x83d480
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define CAUGHT(line, text) catch (const std::exception &e) { LOG(line, text, e.what()); }

class CLoc {
public:
  std::string GetText(const std::string &key, const SLanguage *language = 0) const;  // 0x7d56e8
};
struct CTowerFactory {
  char pad0[0x80];
  CFlagStringConvertor names;                      // +0x80
};
class CGameSystemPointers {
public:
  char pad0[0x138];
  CTowerFactory *towerFactory;                     // +0x138
};

CBTD5SpecialEvents::CollectibleEvent::CollectibleEvent(const json_spirit::mObject &json)
    : SpecialEvent(json), canShowInCoop(false), usesDailyMaps(true), expiryTimer(14400) {
  introSheet = "easter_update";
  introTexture = "easter_update";
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    json_spirit::mObject value;
    reader.Read(value, "value");
    reader.SetObject(value);
    json_spirit::mObject data;
    reader.Read(data, "rewarddata");
    reader.SetObject(data);
    reader.Read(rewardLevels, "reward_levels");
    reader.TryRead(rewardsForDifficulty, "rewardsForDifficulty");
    reader.TryRead(refreshTimeForDifficulty, "refreshTimeForDifficulty");
    json_spirit::mArray list;
    reader.Read(list, "rewards");
    for (size_t i = 0; i < list.size(); i++) {
      reader.SetArray(list);
      json_spirit::mObject reward;
      reader.ReadElement(reward, i);
      rewardData.push_back(reward);
    }
    reader.SetObject(value);
    json_spirit::mArray days;
    reader.Read(days, "mapsOnDayIndex");
    for (size_t i = 0; i < days.size(); i++) {
      reader.SetArray(days);
      json_spirit::mObject day;
      reader.ReadElement(day, i);
      reader.SetObject(day);
      json_spirit::mArray maps;
      reader.Read(maps, "Maps");
      std::vector<std::string> names;
      for (size_t j = 0; j < maps.size(); j++) {
        reader.SetArray(maps);
        std::string name;
        reader.ReadElement(name, j);
        names.push_back(name.c_str());
      }
      mapsOnDay.push_back(names);
    }
    reader.SetObject(value);
    {
      json_spirit::mObject display;
      reader.TryRead(display, "displayData");
      reader.SetObject(display);
      reader.TryRead(title, "titleStringID");
      reader.TryRead(intro, "introStringID");
      reader.TryRead(buttonText, "buttonTextID");
      reader.TryRead(valueSingle, "valueDescIDSingle");
      reader.TryRead(valueMultiple, "valueDescIDMultiple");
      reader.TryRead(introSheet, "introSheet");
      reader.TryRead(introTexture, "introTexture");
    }
    reader.SetObject(value);
    reader.TryRead(uiIcon, "uiicon");
    reader.TryRead(mapIcon, "mapIcon");
    reader.TryRead(texture, "texture");
    reader.TryRead(layout, "uiLayoutLocation");
    reader.TryRead(usesDailyMaps, "UsesDailyMaps");
    reader.TryRead(canShowInCoop, "canShowInCoop");
    reader.TryRead(expiryTimer, "ExpiryTimer");
  }
  CAUGHT(148, "JSON Error : CollectibleEvent : %s")
}

bool CBTD5SpecialEvents::CollectibleEvent::IsMapOnDay(const std::string &map, unsigned day) const {
  size_t i = day;
  if (i >= mapsOnDay.size()) i %= mapsOnDay.size();
  const std::vector<std::string> &maps = mapsOnDay[i];
  return std::find(maps.begin(), maps.end(), map) != maps.end();
}

int CBTD5SpecialEvents::CollectibleEvent::GetDay(unsigned long time) const {
  if (time >= start && time <= end) return (unsigned long)(int)(time - start) / 86400000;
  return -1;
}

std::string CBTD5SpecialEvents::CollectibleEvent::GetValueText(int count, CLoc *loc) const {
  return StringHelper::Format("%u %s", count, (count == 1 ? loc->GetText(valueSingle) : loc->GetText(valueMultiple)).c_str());
}

unsigned CBTD5SpecialEvents::CollectibleEvent::GetRewards(eGameDifficulty difficulty) const {
  if (rewardsForDifficulty.size() > 0 && (size_t)(int)difficulty < rewardsForDifficulty.size()) return rewardsForDifficulty[(int)difficulty];
  switch ((int)difficulty) {
  case 0: return 1;
  case 1: return 2;
  case 2: return 3;
  case 3: return 5;
  }
  return 0;
}

int CBTD5SpecialEvents::CollectibleEvent::GetRefreshTime(eGameDifficulty difficulty) const {
  if (refreshTimeForDifficulty.size() > 0 && (size_t)(int)difficulty < refreshTimeForDifficulty.size()) return refreshTimeForDifficulty[(int)difficulty];
  return 3600;
}

CBTD5SpecialEvents::BloonvasionEvent::BloonvasionEvent(const json_spirit::mObject &json) : SpecialEvent(json) {
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    reader.TryRead(track, "track");
    reader.TryRead(extraRules, "extraRules");
    unsigned number = 1;
    bool more;
    do {
      Day day;
      more = reader.TryRead(day.rewards, StringHelper::Format("rewards_data_%d", number)) &&
             reader.TryRead(day.allowedTowers, StringHelper::Format("allowed_towers_%d", number));
      if (more) {
        bool hasRewards = day.rewards.size() > 0 && !day.rewards[0].empty();
        bool hasTowers = day.allowedTowers.size() > 0 && !day.allowedTowers[0].empty();
        if (hasRewards && hasTowers) {
          days.push_back(day);
          if (day.rewards.size() != 7)
            LOG(284, "Incorrect bloonvasion reward count for day %d: %d rewards found.  Event: '%s'", number,
                day.rewards.size(), id.c_str());
        }
        number++;
      }
    } while (more);
  }
  CAUGHT(298, "JSON Error : BloonvasionEvent : %s")
}

bool CBTD5SpecialEvents::BossEvent::IsBoss(const std::string &name) const {
  for (int i = 0; i < 4; i++)
    if (name == kBosses[i]) return true;
  return false;
}

CBTD5SpecialEvents::BossEvent::BossEvent(const json_spirit::mObject &json)
    : SpecialEvent(json) {
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    reader.TryRead(newsData, "newsData");
    reader.TryRead(wrapAttackData, "wrapAttackData");
    reader.TryRead(wrapRewardsData, "wrapRewardsData");
    reader.TryRead(secondsAvailable, "timeAvailableInSecs");
    reader.TryRead(mapSelection, "mapSelection");
    json_spirit::mArray active;
    if (reader.TryRead(active, "bossesActive")) {
      for (size_t i = 0; i < active.size(); i++) {
        reader.SetArray(active);
        std::string name;
        reader.ReadElement(name, i);
        if (!IsBoss(name))
          Problem(0, StringHelper::Format("Invalid boss name: %s from SKU", name.c_str()).c_str(), SOURCE, __PRETTY_FUNCTION__, 340);
        else
          bosses.push_back(name);
      }
      reader.SetObject(metadata);
    }
    json_spirit::mArray attacks;
    if (reader.TryRead(attacks, "attackData")) {
      for (size_t i = 0; i < attacks.size(); i++) {
        reader.SetArray(attacks);
        std::string name;
        reader.ReadElement(name, i);
        attackData.push_back(name);
      }
      reader.SetObject(metadata);
    }
    json_spirit::mArray rewards;
    if (reader.TryRead(rewards, "rewardsData")) {
      for (size_t i = 0; i < rewards.size(); i++) {
        reader.SetArray(rewards);
        std::string name;
        reader.ReadElement(name, i);
        rewardsData.push_back(name);
      }
      reader.SetObject(metadata);
    } else {
      Problem(0, "No rewards specified for boss event!", SOURCE, __PRETTY_FUNCTION__, 376);
    }
  }
  CAUGHT(382, "JSON Error : CBossEvent : %s")
}

std::string CBTD5SpecialEvents::BossEvent::GetBoss(unsigned number) const {
  if (bosses.size() == 1) return bosses[0];
  int i = number;
  if (number >= bosses.size()) i = number % bosses.size();
  return bosses[i];
}

bool CBTD5SpecialEvents::BossEvent::HasOneBoss() const { return bosses.size() == 1; }

CBTD5SpecialEvents::BloonHuntEvent::BloonHuntEvent(const json_spirit::mObject &json)
    : SpecialEvent(json) {
  bloonType = "Golden";
  rankUnlock = 25;
  roundMin = 30;
  roundMax = 40;
  respawnSeconds = 14400;
  for (int i = 0; i < 4; i++) {
    tiers[i].available = 150;
    tiers[i].drop = std::pair<float, float>(7, 15);
  }
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    reader.TryRead(bloonType, "bloonType");
    reader.TryRead(rankUnlock, "rankUnlock");
    reader.TryRead(roundMin, "roundRangeMin");
    reader.TryRead(roundMax, "roundRangeMax");
    reader.TryRead(additionalRules, "additionalRules");
    if (roundMax < roundMin) {
      LOG(477, "Bloon Hunt :  Invalid max round set");
      roundMax = roundMin + 1;
    }
    reader.TryRead(respawnSeconds, "respawnTimerSecs");
    reader.SetObject(metadata);
    {
      json_spirit::mArray rotation;
      if (reader.TryRead(rotation, "mapsRotation")) {
        for (size_t i = 0; i < rotation.size(); i++) {
          reader.SetArray(rotation);
          json_spirit::mObject day;
          reader.ReadElement(day, i);
          reader.SetObject(day);
          json_spirit::mArray maps;
          reader.Read(maps, "Maps");
          std::vector<std::string> names;
          for (size_t j = 0; j < maps.size(); j++) {
            reader.SetArray(maps);
            std::string name;
            reader.ReadElement(name, j);
            names.push_back(name.c_str());
          }
          mapsRotation.push_back(names);
        }
      } else {
        LOG(517, "Bloon Hunt :  No maps set for event! ");
      }
    }
    reader.SetObject(metadata);
    json_spirit::mObject all;
    reader.Read(all, "rewardTiers");
    for (int i = 0; i < 4; i++) {
      reader.SetObject(all);
      json_spirit::mObject tier;
      const char *difficulty = kDifficulties[i];
      if (reader.TryRead(tier, difficulty)) {
        reader.SetObject(tier);
        tiers[i].available = 150;
        unsigned low = 7, high = 15;
        reader.TryRead(low, "mmMinDrop");
        reader.TryRead(high, "mmMaxDrop");
        tiers[i].drop = std::pair<float, float>(low, high);
        reader.TryRead(tiers[i].available, "mmAvailable");
        json_spirit::mArray agents;
        if (reader.TryRead(agents, "agents")) {
          for (size_t j = 0; j < agents.size(); j++) {
            reader.SetArray(agents);
            std::string name;
            reader.ReadElement(name, j);
            tiers[i].agents.push_back(name);
          }
        }
      } else {
        tiers[i].drop = std::pair<float, float>(7, 15);
        tiers[i].available = 150;
        LOG(568, "Bloon Hunt :  Rewards not found for difficulty (%s)", difficulty);
      }
    }
  }
  CAUGHT(575, "JSON Error : BloonHuntEvent : %s")
}

bool CBTD5SpecialEvents::BloonHuntEvent::IsRewardAvailableForMap(std::string map, uint32 day) const {
  if (day >= mapsRotation.size()) day %= mapsRotation.size();
  if (mapsRotation.size() == 0) {
    LOG(600, "No maps in rotation for event");
    return false;
  }
  return std::find(mapsRotation[day].begin(), mapsRotation[day].end(), map) != mapsRotation[day].end();
}

std::pair<float, float> CBTD5SpecialEvents::BloonHuntEvent::GetDrop(eGameDifficulty difficulty) const {
  return tiers[difficulty].drop;
}

unsigned CBTD5SpecialEvents::BloonHuntEvent::GetAvailable(eGameDifficulty difficulty) const { return tiers[difficulty].available; }

uint64 CBTD5SpecialEvents::BloonHuntEvent::GetRandomAgentRewardForDifficulty(eGameDifficulty difficulty, CGameSystemPointers *systems) const {
  int index = rand() % tiers[difficulty].agents.size();
  std::string name = tiers[difficulty].agents[index];
  uint64_t agent = systems->towerFactory->names.Find(0, name);
  if (!agent) LOG(632, "Couldnt find the tower specified when adding reward data: %s", name.c_str());
  return agent;
}

CBTD5SpecialEvents::LeaderboardEvent::LeaderboardEvent(const json_spirit::mObject &json) : SpecialEvent(json) {
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    json_spirit::mObject towerList, bloonList, trackList, difficultyList;
#define READ_KEYS(object, name, list)                                                                    \
    if (reader.TryRead(object, name)) {                                                                  \
      reader.SetObject(object);                                                                          \
      for (json_spirit::mObject::iterator i = object.begin(); i != object.end(); ++i) {                  \
        std::string key = i->first;                                                                      \
        bool on = false;                                                                                 \
        reader.TryRead(on, key);                                                                         \
        if (on) list.push_back(key);                                                                     \
      }                                                                                                  \
      reader.SetObject(metadata);                                                                        \
    }
    READ_KEYS(towerList, "Towers", towers)
    READ_KEYS(bloonList, "Bloons", bloons)
    READ_KEYS(trackList, "TrackType", trackTypes)
    for (int i = 0; i < 4; i++) difficulties[i] = false;
    if (reader.TryRead(difficultyList, "Difficulty")) {
      reader.SetObject(difficultyList);
      for (json_spirit::mObject::iterator i = difficultyList.begin(); i != difficultyList.end(); ++i) {
        bool on = false;
        reader.TryRead(on, i->first);
        if (on) {
          if (i->first == "Easy") difficulties[0] = true;
          else if (i->first == "Medium") difficulties[1] = true;
          else if (i->first == "Hard") difficulties[2] = true;
          else if (i->first == "Impoppable") difficulties[3] = true;
        }
      }
      reader.SetObject(metadata);
    }
    json_spirit::mObject percentileList;
    if (reader.TryRead(percentileList, "Percentiles")) {
      reader.SetObject(percentileList);
#define READ_PERCENTILE(name) at = 0; reader.TryRead(at, name); percentiles.push_back(at);
      float at;
      READ_PERCENTILE("Impoppable")
      READ_PERCENTILE("Gold")
      READ_PERCENTILE("Silver")
      READ_PERCENTILE("Bronze")
      reader.SetObject(metadata);
    }
    json_spirit::mArray rewards;
#define READ_REWARDS(name, list)                        \
    if (reader.TryRead(rewards, name)) {                \
      for (size_t i = 0; i < rewards.size(); i++) {     \
        reader.SetArray(rewards);                       \
        std::string reward;                             \
        reader.ReadElement(reward, i);                  \
        list.push_back(reward);                         \
      }                                                 \
      reader.SetObject(metadata);                       \
    }
    READ_REWARDS("ImpoppableRewards", impoppableRewards)
    READ_REWARDS("GoldRewards", goldRewards)
    READ_REWARDS("SilverRewards", silverRewards)
    READ_REWARDS("BronzeRewards", bronzeRewards)
  }
  CAUGHT(837, "JSON Error : LeaderboardEvent : %s")
}

static const uint64_t kFirstTower = 2, kEndTower = 1 << 24;
static const uint64_t kNotATower = 0x80000, kNotATowerEither = 0x100000;

CBTD5SpecialEvents::PreferredMonkeyEvent::PreferredMonkeyEvent(const json_spirit::mObject &json)
    : SpecialEvent(json) {
  rankUnlock = 25;
  counts.push_back(1);
  towers.clear();
  minRequired = 1;
  maxRequired = 1;
  maxTotalRequired = 6;
  addBuilding = 0;
  refreshHours = 24;
  discount = 20;
  upgradeDiscount = 20;
  rewardMultiplier = 2;
  buildingBonus = 0.1f;
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    reader.TryRead(rankUnlock, "RankUnlock");
    reader.TryRead(mapSelectors, "Map_Selectors");
    std::string blacklist;
    if (reader.TryRead(blacklist, "Map_Blacklist")) Split(blacklist, ",", mapBlacklist);
    json_spirit::mObject countList;
    if (reader.TryRead(countList, "Random_Preferred_Monkey_Count")) {
      reader.SetObject(countList);
      counts.clear();
      for (unsigned i = 1; i <= 3; i++) {
        bool on = false;
        bool found = reader.TryRead(on, StringHelper::Format("%d", i));
        if (found && on) counts.push_back(int(i));
      }
      reader.SetObject(metadata);
    }
    if (counts.size() == 0 && !Problem(0, "Received no preferred monkey counts!", SOURCE, __PRETTY_FUNCTION__, 915)) counts.push_back(1);
    CFlagStringConvertor names;
    names.RegisterCategory(0, kTowerTypes, kTowerTypeCount, CFlagStringConvertor::kFlags);
    std::string tower = "";
    if (reader.TryRead(tower, "Tower") && !tower.empty()) {
      towers.push_back(tower);
    } else {
      json_spirit::mArray pool;
      if (reader.TryRead(pool, "Random_Tower_Pool")) {
        reader.SetArray(pool);
        for (unsigned i = 0; i < pool.size(); i++) {
          std::string name;
          if (reader.TryReadElement(name, i) && !name.empty()) towers.push_back(name);
        }
        reader.SetObject(metadata);
      }
    }
    for (unsigned i = 0; i < towers.size();) {
      if (!names.Find(0, towers[i])) {
        LOG(960, "Invalid tower type: '%s', removing from pool.", towers[i].c_str());
        towers.erase(towers.begin() + i);
      } else {
        i++;
      }
    }
    if (towers.size() == 0) {
      for (uint64_t i = kFirstTower; i < kEndTower; i <<= 1)
        if (i != kNotATower && i != kNotATowerEither) {
          std::string name = names.Name(0, i);
          towers.push_back(name);
        }
    }
    std::string building;
    if (reader.TryRead(building, "Add_Preferred_Building")) {
      if (building == "never") addBuilding = 0;
      else if (building == "always") addBuilding = 1;
      else if (building == "random") addBuilding = 2;
    }
    float percent = 0;
    if (reader.TryRead(percent, "Preferred_Monkey_Discount_Percent")) discount = percent * 0.01f;
    float upgradePercent = 0;
    if (reader.TryRead(upgradePercent, "Preferred_Monkey_Upgrades_Discount_Percent")) upgradeDiscount = upgradePercent * 0.01f;
    float bonusPercent = 0;
    if (reader.TryRead(bonusPercent, "Preferred_Building_Bonus_Percent")) buildingBonus = bonusPercent * 0.01f;
    reader.TryRead(minRequired, "Min_Individual_Required_Monkeys");
    reader.TryRead(maxRequired, "Max_Individual_Required_Monkeys");
    reader.TryRead(maxTotalRequired, "Max_Total_Required_Monkeys");
    reader.TryRead(refreshHours, "Preferred_Monkey_Refresh_Hours");
    reader.TryRead(rewardMultiplier, "Reward_Multiplier");
  }
  CAUGHT(1045, "JSON Error : PreferredMonkeyEvent : %s")
}

CBTD5SpecialEvents::TheCrucibleEvent::TheCrucibleEvent(const json_spirit::mObject &json)
    : SpecialEvent(json), map("the_crucible") {
  std::string standard = "monkeyMoney_100";
  rewardPool.clear();
  refreshHours = 4;
  rewardAmount = 1;
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    reader.TryRead(refreshHours, "The_Crucible_Refresh_Hours");
    reader.TryRead(rewardAmount, "The_Crucible_Reward_Amount");
    if (rewardAmount > 3) rewardAmount = 3;
    json_spirit::mArray pool;
    if (reader.TryRead(pool, "The_Crucible_Rewards_Pool")) {
      for (size_t i = 0; i < pool.size(); i++) {
        reader.SetArray(pool);
        std::string reward;
        reader.ReadElement(reward, i);
        if (reward != "") rewardPool.push_back(reward);
      }
      reader.SetObject(metadata);
    }
    if (rewardPool.size() == 0) {
      rewardPool.push_back(standard);
      rewardAmount = 1;
      LOG(1096, "No rewards specified for the crucible event!");
    }
  }
  catch (const std::exception &e) {
    LOG(1102, "JSON Error : TheCrucibleEvent : %s", e.what());
    rewardPool.push_back(standard);
  }
}

CBTD5SpecialEvents::MixNMatchEvent::MixNMatchEvent(const json_spirit::mObject &json)
    : SpecialEvent(json) {
  std::string standard = "monkeyMoney_100";
  halloween = false;
  christmas = true;
  refreshHours = 4;
  rewardAmount = 1;
  rankUnlock = 22;
  rewardPool.clear();
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    reader.TryRead(refreshHours, "Mix_N_Match_Refresh_Hours");
    reader.TryRead(mapPool, "Mix_N_Match_Map_Pool");
    std::string blacklist;
    if (reader.TryRead(blacklist, "Mix_N_Match_Map_Blacklist")) Split(blacklist, ",", mapBlacklist);
    reader.TryRead(rankUnlock, "Mix_N_Match_Unlock_Rank");
    json_spirit::mObject settings;
    if (reader.TryRead(settings, "Mix_N_Match_Optional_Settings")) {
      reader.SetObject(settings);
      bool on;
      if (reader.TryRead(on, "HalloweenMode")) halloween = on;
      if (!on) {
        bool snow;
        if (reader.TryRead(snow, "ChristmasMode")) christmas = snow;
      }
      reader.SetObject(metadata);
    }
    reader.TryRead(rewardAmount, "Mix_N_Match_Reward_Amount");
    if (rewardAmount > 3) rewardAmount = 3;
    json_spirit::mArray pool;
    if (reader.TryRead(pool, "Mix_N_Match_Rewards_Pool")) {
      reader.SetArray(pool);
      for (size_t i = 0; i < pool.size(); i++) {
        std::string reward;
        reader.ReadElement(reward, i);
        if (reward != "") rewardPool.push_back(reward);
      }
      reader.SetObject(metadata);
    }
    if (rewardPool.size() == 0) {
      rewardPool.push_back(standard);
      rewardAmount = 1;
      LOG(1202, "No rewards specified for the mix n match event!");
    }
  }
  catch (const std::exception &e) {
    LOG(1208, "JSON Error : MixNMatchEvent : %s", e.what());
    rewardPool.push_back(standard);
  }
}

template <class T> int IndexOf(const std::vector<T> &list, T name) {
  typename std::vector<T>::const_iterator i = std::find(list.begin(), list.end(), name);
  if (i != list.end()) return std::distance(list.begin(), i);
  return -1;
}

CBTD5SpecialEvents::MonkeyTeamEvent::MonkeyTeamEvent(const json_spirit::mObject &json)
    : SpecialEvent(json) {
  rankUnlock = 25;
  mapRefreshHours = 24;
  discount = 20;
  upgradeDiscount = 20;
  rewardMultiplier = 4;
  try {
    JSON_PropertyReader reader;
    reader.SetObject(metadata);
    reader.TryRead(rankUnlock, "rank_unlock");
    reader.TryRead(mapSelectors, "map_selectors");
    std::string blacklist;
    if (reader.TryRead(blacklist, "map_blacklist")) Split(blacklist, ",", mapBlacklist);
    CFlagStringConvertor names;
    names.RegisterCategory(0, kTowerTypes, kTowerTypeCount, CFlagStringConvertor::kFlags);
    json_spirit::mArray list;
    if (reader.TryRead(list, "monkey_team")) {
      reader.SetArray(list);
      for (unsigned i = 0; i < list.size(); i++) {
        std::string name;
        if (reader.TryReadElement(name, i) && !name.empty() && IndexOf(team, name) == -1) team.push_back(name);
      }
      reader.SetObject(metadata);
    }
    for (unsigned i = 0; i < team.size();) {
      if (!names.Find(0, team[i])) {
        LOG(1286, "Invalid tower type: '%s', removing from team.", team[i].c_str());
        team.erase(team.begin() + i);
      } else {
        i++;
      }
    }
    if (team.size() == 0) {
      for (uint64_t i = kFirstTower; i < kEndTower; i <<= 1)
        if (i != kNotATower && i != kNotATowerEither) {
          std::string name = names.Name(0, i);
          team.push_back(name);
        }
    }
    float percent = 0;
    if (reader.TryRead(percent, "monkey_discount_percent")) discount = percent * 0.01f;
    float upgradePercent = 0;
    if (reader.TryRead(upgradePercent, "monkey_upgrades_discount_percent")) upgradeDiscount = upgradePercent * 0.01f;
    reader.TryRead(mapRefreshHours, "map_refresh_hours");
    reader.TryRead(rewardMultiplier, "reward_multiplier");
  }
  CAUGHT(1343, "JSON Error : MonkeyTeamEvent : %s")
}
