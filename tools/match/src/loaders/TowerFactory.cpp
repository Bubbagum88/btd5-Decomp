// CTowerFactory: makes towers from their JSON files, and upgrades them.
// MATCH 0x3d1fdc _GLOBAL__sub_I_TowerFactory.cpp
// MATCH 0x3d2e30 _ZN13CTowerFactoryC2ENSt6__ndk110shared_ptrI12SFactoryDataI10STowerInfoEEE
// MATCH 0x3d4490 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerEC2ENSt6__ndk110shared_ptrI12SFactoryDataIS0_EEE
// MATCH 0x3d459c _ZNSt6__ndk15arrayINS_3mapIP7CSprite10SpriteNameNS_4lessIS3_EENS_9allocatorINS_4pairIKS3_S4_EEEEEELm2EED2Ev
// MATCH 0x3d45c0 _ZN5boost5mutexD2Ev
// MATCH 0x3d45e4 _ZN5boost6threadD2Ev
// MATCH 0x3d4668 _ZN13CTowerFactoryD2Ev
// MATCH 0x3d4898 _ZThn128_N13CTowerFactoryD1Ev
// MATCH 0x3d48a0 _ZN13CTowerFactoryD0Ev
// MATCH 0x3d48b8 _ZThn128_N13CTowerFactoryD0Ev
// MATCH 0x3d48d4 _ZN13CTowerFactory7GetInfoENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3d4934 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerE7GetInfoENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x3d4a9c _ZN13CTowerFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x3d7c7c _ZN19JSON_PropertyReader12TryReadValueINSt6__ndk16vectorIbNS1_9allocatorIbEEEEEEbRT_RKNS1_12basic_stringIcNS1_11char_traitsIcEENS3_IcEEEE
// MATCH 0x3d7ddc _ZN19JSON_PropertyReader11ReadElementIdEEvRNSt6__ndk16vectorIT_NS1_9allocatorIS3_EEEEi
// MATCH 0x3d813c _ZN19JSON_PropertyReader11ReadElementINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEvRNS1_6vectorIT_NS5_IS9_EEEEi
// MATCH 0x3d8398 _ZN19JSON_PropertyReader11ReadElementIiEEvRNSt6__ndk16vectorIT_NS1_9allocatorIS3_EEEEi
// MATCH 0x3d8648 _ZN13CTowerFactory11FindSpritesERNSt6__ndk16vectorIP11SSpriteInfoNS0_9allocatorIS3_EEEERKNS1_INS0_12basic_stringIcNS0_11char_traitsIcEENS4_IcEEEENS4_ISC_EEEEPKc
// NEAR  0x3d8880 _ZN13CTowerFactory11LoadSpritesERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEP10STowerInfo
// MATCH 0x3d99a8 _ZN13CTowerFactory14ApplySpecialtyEP10CBaseTowerRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEjb
// MATCH 0x3d9b40 _ZN13CTowerFactory11InstantiateEP10STowerInfoi
// MATCH 0x3da9dc _ZN13CTowerFactory19ApplyPremiumUpgradeEP10CBaseTowerRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE
// MATCH 0x3daa98 _ZN13CTowerFactory8ApplyLabEP10CBaseTowerRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEj
// NEAR  0x3db138 _ZN13CTowerFactory12MakeAircraftEP10CBaseTowerNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEES8_
// MATCH 0x3db2d8 _ZN13CTowerFactory19UpdateSpriteGraphicEP10CBaseTowerP10STowerInfo
// MATCH 0x3db898 _ZN13CTowerFactory23ApplySpecialtyToWeaponsEP10CBaseTowerRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEj
// MATCH 0x3dba90 _ZN7LoadoutD2Ev
// MATCH 0x3dbbd0 _ZN14CSpecialtyInfo14GetActiveTiersEj
// MATCH 0x3dbe94 _ZN13CTowerFactory12ReadModifierERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEER18CTowerStatModifierP21CTowerTargetingFilter
// MATCH 0x3dd668 _ZN19JSON_PropertyReader12TryReadValueINSt6__ndk16vectorIdNS1_9allocatorIdEEEEEEbRT_RKNS1_12basic_stringIcNS1_11char_traitsIcEENS3_IcEEEE
// MATCH 0x3dd7c8 _ZN13CTowerFactory12StartCachingEv
// MATCH 0x3dd9a4 _ZN13CTowerFactory8CacheAllEv
// NEAR  0x3ddd68 _ZN13CTowerFactory12CacheWeaponsEm
// MATCH 0x3ddb48 _ZN5boost6threadC2INS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS2_5list1INS2_5valueIPS6_EEEEEEEEOT_
// MATCH 0x3ddc74 _ZN5boost6threadaSEOS0_
// MATCH 0x3de0a0 _ZN13CTowerFactory10KeepSharedEv
// MATCH 0x3de0ac _ZN13CTowerFactory12ForgetSharedEv
// MATCH 0x3de0b4 _ZN13CTowerFactory11StopCachingEv
// MATCH 0x3de144 _ZN13CTowerFactory12ApplyUpgradeEP10STowerInfoP10CBaseTowerRK13UpgradeChoiceRKj
// MATCH 0x3de6a4 _ZN13CTowerFactory7GetNameEm
// MATCH 0x3de878 _ZN13CTowerFactory10GetNameKeyEm
// MATCH 0x3dea3c _ZN13CTowerFactory11GetNameCapsEm
// MATCH 0x3dec08 _ZN13CTowerFactory14GetDescriptionEm
// MATCH 0x3dee10 _ZNK13CTowerFactory5IsProEm
// MATCH 0x3def70 _ZNK13CTowerFactory6HasProEm
// MATCH 0x3df134 _ZN13CTowerFactory13GetProVersionEm
// MATCH 0x3df518 _ZN13CTowerFactory16GetNonProVersionEm
// MATCH 0x3df8fc _ZN13CTowerFactory21GetUpgradeDescriptionEmRK13UpgradeChoice
// MATCH 0x3dfb4c _ZN12StringHelper6FormatIPKccjEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_T_T0_T1_
// MATCH 0x3dfda0 _ZN13CTowerFactory24GetUpgradeDescriptionKeyEmRK13UpgradeChoice
// MATCH 0x3dffe4 _ZN13CTowerFactory15GetUpgradeTitleEmRK13UpgradeChoice
// MATCH 0x3e0230 _ZN12StringHelper6FormatIcjPKcEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_T_T0_T1_
// MATCH 0x3e0480 _ZN13CTowerFactory18GetUpgradeTitleKeyEmRK13UpgradeChoice
// MATCH 0x3e06c0 _ZN13CTowerFactory14GetUpgradeIconEmRK13UpgradeChoice
// MATCH 0x3e074c _ZN13CTowerFactory16GetUpgradeAvatarEmRK13UpgradeChoice
// MATCH 0x3e07d8 _ZN13CTowerFactory18GetUpgradeProgressEP10CBaseTowerP10STowerInfoj
// NEAR  0x3e08c0 _ZN13CTowerFactory12UpgradeTowerEP10CBaseTowerP10STowerInfoRKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEER12SUpgradeInfo
// MATCH 0x3e2234 _ZN13CTowerFactory14UpgradeWeaponsEP10CBaseTowerRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEERKji
// MATCH 0x3e2618 _ZN10CBaseTower13AddTargetModeEj
// MATCH 0x3e2730 _ZN13CTowerFactory4MakeENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi
// MATCH 0x3e2820 _ZN13CTowerFactory15AnnounceUnlocksEm
// MATCH 0x3e2d8c _ZN13CTowerFactory12HasNewTowersEv
// MATCH 0x3e2e34 _ZN13CTowerFactory14CountNewTowersEv
// MATCH 0x3e2edc _ZN13CTowerFactory14IsLastAgentNewEv
// MATCH 0x3e2f00 _ZN13CTowerFactory15IsLastAgentNew2Ev
// MATCH 0x3e2f24 _ZN13CTowerFactory7SetSkinEP14STowerSkinInfoj
// MATCH 0x3e37d0 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerE8GetInfosERNSt6__ndk16vectorINS3_4pairINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEPS0_EENS9_ISD_EEEE
// MATCH 0x3e38c0 _ZN13CTowerFactory11RemoveSkinsEv
// MATCH 0x3e3b34 _ZN13CTowerFactory13GetPopUnlocksEv
// MATCH 0x3e3ca8 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerE7GetInfoENSt6__ndk13mapINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEN11json_spirit10Value_implINSB_10Config_mapISA_EEEENS3_4lessISA_EENS8_INS3_4pairIKSA_SF_EEEEEESA_
// MATCH 0x3e3da4 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerE7ReadAllEv
// MATCH 0x3e4088 _ZNSt6__ndk16__treeINS_12__value_typeIP7CSprite10SpriteNameEENS_19__map_value_compareIS3_S5_NS_4lessIS3_EELb1EEENS_9allocatorIS5_EEE7destroyEPNS_11__tree_nodeIS5_PvEE
// MATCH 0x3e4114 _ZN5boost10shared_ptrINS_6detail16thread_data_baseEED2Ev
// MATCH 0x3e4174 _ZNSt6__ndk16vectorINS_3mapIj18CTowerStatModifierNS_4lessIjEENS_9allocatorINS_4pairIKjS2_EEEEEENS5_ISA_EEE6assignIPSA_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleISA_NS_15iterator_traitsISG_E9referenceEEE5valueEvE4typeESG_SG_
// MATCH 0x3e43b0 _ZNSt6__ndk16__treeINS_12__value_typeIj18CTowerStatModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE14__assign_multiINS_21__tree_const_iteratorIS3_PNS_11__tree_nodeIS3_PvEElEEEEvT_SI_
// MATCH 0x3e46e8 _ZNSt6__ndk16__treeINS_12__value_typeIj18CTowerStatModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE18_DetachedTreeCacheD2Ev
// MATCH 0x3e4730 _ZN18CTowerStatModifieraSERKS_
// MATCH 0x3e48f4 _ZNSt6__ndk16vectorINS_4pairIibEENS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x3e4a44 _ZNSt6__ndk16__treeINS_12__value_typeIj18CTowerStatModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE7destroyEPNS_11__tree_nodeIS3_PvEE
// MATCH 0x3e4a88 _ZNSt6__ndk16__treeINS_12__value_typeIj18CTowerStatModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE15__emplace_multiIJRKNS_4pairIKjS2_EEEEENS_15__tree_iteratorIS3_PNS_11__tree_nodeIS3_PvEElEEDpOT_
// MATCH 0x3e4ba8 _ZNSt6__ndk110unique_ptrINS_11__tree_nodeINS_12__value_typeIj18CTowerStatModifierEEPvEENS_22__tree_node_destructorINS_9allocatorIS6_EEEEED2Ev
// MATCH 0x3e4bdc _ZNSt6__ndk116allocator_traitsINS_9allocatorINS_3mapIj18CTowerStatModifierNS_4lessIjEENS1_INS_4pairIKjS3_EEEEEEEEE25__construct_range_forwardIPSA_SE_EEvRSB_T_SG_RT0_
// MATCH 0x3e5004 _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE6assignIPS6_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS6_NS_15iterator_traitsISC_E9referenceEEE5valueEvE4typeESC_SC_
// MATCH 0x3e5224 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SUpgradeInfoEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x3e5334 _ZN19CTowerUnlockedEventD0Ev
// MATCH 0x3e5338 _ZN14CTipPopupEventD0Ev
// MATCH 0x3e533c _ZN20CTowerLeveledUpEventD0Ev
// MATCH 0x3e5340 _ZNSt6__ndk16vectorINS0_IiNS_9allocatorIiEEEENS1_IS3_EEE6assignIPS3_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS3_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x3e5660 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerED2Ev
// MATCH 0x3e56d8 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerED0Ev
// MATCH 0x3e56dc _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI10STowerInfoENS_9allocatorIS3_EEED2Ev
// MATCH 0x3e5700 _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI10STowerInfoENS_9allocatorIS3_EEED0Ev
// MATCH 0x3e572c _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI10STowerInfoENS_9allocatorIS3_EEE16__on_zero_sharedEv
// MATCH 0x3e5734 _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI10STowerInfoENS_9allocatorIS3_EEE21__on_zero_shared_weakEv
// MATCH 0x3e5738 _ZN12SFactoryDataI10STowerInfoED2Ev
// MATCH 0x3e5828 _ZN10STowerInfoD2Ev
// MATCH 0x3e5d68 _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STowerInfoEENS_22__unordered_map_hasherIS7_SA_NS_4hashIS7_EELb1EEENS_21__unordered_map_equalIS7_SA_NS_8equal_toIS7_EELb1EEENS5_ISA_EEE4findIS7_EENS_15__hash_iteratorIPNS_11__hash_nodeISA_PvEEEERKT_
// MATCH 0x3e5f98 _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STowerInfoEENS_22__unordered_map_hasherIS7_SA_NS_4hashIS7_EELb1EEENS_21__unordered_map_equalIS7_SA_NS_8equal_toIS7_EELb1EEENS5_ISA_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSP_IJEEEEEENS_4pairINS_15__hash_iteratorIPNS_11__hash_nodeISA_PvEEEEbEERKT_DpOT0_
// MATCH 0x3e63dc _ZNSt6__ndk110unique_ptrINS_11__hash_nodeINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STowerInfoEEPvEENS_22__hash_node_destructorINS6_ISD_EEEEED2Ev
// MATCH 0x3e6418 _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STowerInfoEENS_22__unordered_map_hasherIS7_SA_NS_4hashIS7_EELb1EEENS_21__unordered_map_equalIS7_SA_NS_8equal_toIS7_EELb1EEENS5_ISA_EEE8__rehashEm
// MATCH 0x3e6748 _ZN19JSON_PropertyReader4ReadIbEEvRNSt6__ndk16vectorIT_NS1_9allocatorIS3_EEEENS1_12basic_stringIcNS1_11char_traitsIcEENS4_IcEEEE
// MATCH 0x3e69cc _ZNSt6__ndk16vectorINS0_IiNS_9allocatorIiEEEENS1_IS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
// MATCH 0x3e6c34 _ZNSt6__ndk114__split_bufferINS_6vectorIiNS_9allocatorIiEEEERNS2_IS4_EEED2Ev
// MATCH 0x3e6ca0 _ZNSt6__ndk16vectorIiNS_9allocatorIiEEE6assignIPiEENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIiNS_15iterator_traitsIS7_E9referenceEEE5valueEvE4typeES7_S7_
// MATCH 0x3e6e10 _ZN19JSON_PropertyReader16ReadElementValueIbEEvRT_i
// MATCH 0x3e6f44 _Z17GetValueFromArrayIbEbPKNSt6__ndk16vectorIN11json_spirit10Value_implINS2_10Config_mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEEEENS8_ISC_EEEERT_i
// MATCH 0x3e7050 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE10SpriteNameEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x3e7160 _ZN5boost6detail16thread_data_baseC2Ev
// MATCH 0x3e72c4 _ZN5boost6detail11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS2_5list1INS2_5valueIPS6_EEEEEEED0Ev
// MATCH 0x3e72dc _ZN5boost6detail11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS2_5list1INS2_5valueIPS6_EEEEEEE3runEv
// MATCH 0x3e72f8 _ZN5boost6detail16thread_data_base25notify_all_at_thread_exitEPNS_18condition_variableEPNS_5mutexE
// MATCH 0x3e7400 _ZN5boost18condition_variableC2Ev
// MATCH 0x3e7498 _ZN5boost18condition_variableD2Ev
// MATCH 0x3e74d4 _ZN5boost23enable_shared_from_thisINS_6detail16thread_data_baseEED2Ev
// MATCH 0x3e7510 _ZN5boost6detail20sp_pointer_constructINS0_16thread_data_baseENS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS4_5list1INS4_5valueIPS8_EEEEEEEEEEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x3e7600 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS3_5list1INS3_5valueIPS7_EEEEEEEEED0Ev
// MATCH 0x3e7604 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS3_5list1INS3_5valueIPS7_EEEEEEEEE7disposeEv
// MATCH 0x3e761c _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS3_5list1INS3_5valueIPS7_EEEEEEEEE11get_deleterERKSt9type_info
// MATCH 0x3e7624 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS3_5list1INS3_5valueIPS7_EEEEEEEEE19get_untyped_deleterEv
// MATCH 0x3e762c _ZNK5boost23enable_shared_from_thisINS_6detail16thread_data_baseEE22_internal_accept_ownerIS2_NS1_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf0Iv13CTowerFactoryEENS6_5list1INS6_5valueIPSA_EEEEEEEEEEvPKNS_10shared_ptrIT_EEPT0_
// MATCH 0x3e772c _ZN5boost21thread_resource_errorC2Ev
// MATCH 0x3e777c _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEcEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x3e7780 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEcEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x3e77a0 _ZNSt6__ndk16vectorIP11CWeaponSlotNS_9allocatorIS2_EEE8__appendEmRKS2_
// MATCH 0x3e79a8 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP10STowerInfoEENS5_ISA_EEE21__push_back_slow_pathISA_EEvOT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "../tower/status_effect.h"
#include "../tower/sprite.h"
#include "tower_factory.h"
#include <sstream>

// The specialty buildings and the lab, as SpecialtyFactory.cpp and LabFactory.cpp have them.
struct WeaponModifier {
  unsigned slot;
  unsigned period;                              // applies to every n-th shot
  CTowerStatModifier modifier;                  // +0x8
};
struct SpecialtyTier {
  std::string text;
  bool replacesPrevious;                                                                    // +0x18
  std::vector<std::pair<CTowerStatModifier, CTowerTargetingFilter> > towerModifiers;  // +0x20
  std::vector<std::pair<WeaponModifier, CTowerTargetingFilter> > weaponModifiers;     // +0x38
};
class CSpecialtyInfo {
public:
  // In the binary. The first is tier X, then the ones up to the level.
  std::vector<SpecialtyTier *> &GetActiveTiers(unsigned level) {
    active.clear();
    active.reserve(level + 1);
    active.push_back(tiers[tiers.size() - 1]);
    int i = std::min<unsigned>(tiers.size() - 2, level - 1);
    while (i >= 0) {
      SpecialtyTier *tier = tiers[i];
      active.push_back(tier);
      if (tier->replacesPrevious) --i;
      --i;
    }
    std::reverse(active.begin(), active.end());
    return active;
  }
  char pad0[0x98];
  std::vector<SpecialtyTier *> tiers;           // +0x98, I to IV and X
  std::vector<SpecialtyTier *> active;          // +0xb0
};
class CSpecialtyFactory : public CBaseFactory<CSpecialtyInfo, CSpecialtyInfo> {};
struct LabLevel {
  json_spirit::mObject factoryData;
  CTowerStatModifier modifier;                  // +0x18
  bool changesTowers;                           // +0x128
  std::string displayValue;                     // +0x130
};
struct SLabInfo {
  unsigned GetTier(unsigned level) const {
    for (unsigned i = 0; i < levelGateway.size(); ++i)
      if (level < (unsigned)levelGateway[i]) return i;
    return levelGateway.size();
  }
  char pad0[0x60];
  std::vector<int> levelGateway;                // +0x60
  std::vector<LabLevel> levels;                 // +0x78
};
class CLabFactory : public CBaseFactory<SLabInfo, SLabInfo> {};

// What the partner of a co-op battle brings.
struct Loadout {
  Loadout() : name(""), unknown18(0), unknown20(0), unknowna0(0) {}
  std::string name;
  unsigned long unknown18, unknown20;
  std::vector<std::string> specialties;         // +0x28
  std::vector<unsigned> specialtyLevels;             // +0x40
  std::vector<std::string> premiumUpgrades;     // +0x58
  std::vector<std::string> labUpgrades;         // +0x70
  std::vector<unsigned> labLevels;              // +0x88
  unsigned long unknowna0;
};
struct BattleModeWithPartner {
  char pad0[0x1a8];
  int side;                                     // +0x1a8
  char pad1ac[0x1c];
  Loadout partner;                              // +0x1c8
};
class CPlayerProfile {
public:
  const float &GetTowerXP(const unsigned long &type) const;                       // 0x475828
  bool HasSeen(unsigned long type) const;                                         // 0x475a04
  unsigned long GetTowerPops(const unsigned long &type) const;                         // 0x4a6b2c
  bool IsTowerUnlocked(const unsigned long &type) const;                          // 0x48a834
  bool unknown4a5ed8(const unsigned long &type) const;                            // 0x4a5ed8
  bool IsUpgradeUnlocked(const unsigned long &type, int path, int level) const;   // 0x48a8c4
  const std::vector<std::string> &GetSpecialties() const;                         // 0x4a7864
  int GetSpecialtyLevel(const std::string &name) const;                           // 0x4a762c
  const std::vector<std::string> &GetPremiumUpgrades() const;                     // 0x4a7934
  const float &GetLabLevel(const std::string &name) const;                        // 0x4756a4
  char pad0[0x300];
  const std::vector<std::string> &GetLabUpgrades() const { return labUpgrades; }
  std::vector<std::string> labUpgrades;         // +0x300
};
// Name is ours.
class CUnlockEvent : public IEvent {
public:
  CUnlockEvent(int k) : kind(k) {}
  int kind;                                     // +0x8
};
class CTowerUnlockedEvent : public CUnlockEvent {
public:
  CTowerUnlockedEvent(unsigned long t, int p, int l) : CUnlockEvent(1), tower(t), path(p), level(l) {}
  unsigned long tower;                          // +0x10
  int path, level;                              // +0x18
};
class CTowerLeveledUpEvent : public CUnlockEvent {
public:
  CTowerLeveledUpEvent(unsigned long t, int p, int l) : CUnlockEvent(2), tower(t), path(p), level(l) {}
  unsigned long tower;                          // +0x10
  int path, level;                              // +0x18
};
static CSpecialtyFactory *Specialties(CGameSystemPointers *s) { return *(CSpecialtyFactory **)((char *)s + 0x168); }
static CLabFactory *Labs(CGameSystemPointers *s) { return *(CLabFactory **)((char *)s + 0x170); }
static BattleModeWithPartner *Mode(CGameSystemPointers *s) { return *(BattleModeWithPartner **)((char *)s + 0x188); }


const std::string CTowerFactory::kNames[60] = {
    "TestTower", "DartMonkey", "TackTower", "SniperMonkey", "BoomerangThrower", "NinjaMonkey", "BombTower",
    "IceTower", "GlueGunner", "MonkeyBuccaneer", "MonkeyAce", "SuperMonkey", "MonkeyApprentice", "MonkeyVillage",
    "BananaFarm", "MortarTower", "DartlingGun", "SpikeFactory", "HeliPilot", "RoadSpikes", "ExplodingPineapple",
    "MonkeyEngineer", "Bloonchipper", "MonkeySub", "MeerkatSpy", "MeerkatSpyPro", "TribalTurtle", "TribalTurtlePro",
    "PortableLake", "PortableLakePro", "Pontoon", "PontoonPro", "BloonsdayDevice", "BloonsdayDevicePro",
    "AngrySquirrel", "AngrySquirrelPro", "SuperMonkeyStorm", "SuperMonkeyStormPro", "BeeKeeper", "BeeKeeperPro",
    "BloonberryBush", "BloonberryBushPro", "Radadactyl", "RadadactylPro", "BananaFarmer", "BananaFarmerPro",
    "NinjaKiwi", "NinjaKiwiPro", "WizardLord", "AcePlane", "AircraftCarrier", "PhoenixPlane", "SuperPhoenixPlane",
    "SupplyDropPlane", "HeliPilotAircraft", "RadadactylPlane", "RadderdactylPlane", "MonkeyEngineerSentry",
    "MonkeyEngineerSentryTier4", "GameDummy"};

CTowerFactory::CTowerFactory(DataPtr shared)
    : CBaseFactory<STowerInfo, CBaseTower>(shared), none(""), caching(false), stop(false), unknown11a(false), skins() {
  SetFolder("Assets/JSON/TowerDefinitions/");
  const std::string proVersions[] = {
    "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA",
    "NA", "NA", "NA", "NA", "NA", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro",
    "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro",
    "Pro", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA"};
  // The other version of the towers that have two.
  const std::string swapped[] = {
    "TestTower", "DartMonkey", "TackTower", "SniperMonkey", "BoomerangThrower", "NinjaMonkey", "BombTower",
    "IceTower", "GlueGunner", "MonkeyBuccaneer", "MonkeyAce", "SuperMonkey", "MonkeyApprentice", "MonkeyVillage",
    "BananaFarm", "MortarTower", "DartlingGun", "SpikeFactory", "HeliPilot", "RoadSpikes", "ExplodingPineapple",
    "MonkeyEngineer", "Bloonchipper", "MonkeySub", "MeerkatSpyPro", "MeerkatSpy", "TribalTurtlePro", "TribalTurtle",
    "PortableLakePro", "PortableLake", "PontoonPro", "Pontoon", "BloonsdayDevicePro", "BloonsdayDevice",
    "AngrySquirrelPro", "AngrySquirrel", "SuperMonkeyStormPro", "SuperMonkeyStorm", "BeeKeeperPro", "BeeKeeper",
    "BloonberryBushPro", "BloonberryBush", "RadadactylPro", "Radadactyl", "BananaFarmerPro", "BananaFarmer",
    "NinjaKiwiPro", "NinjaKiwi", "WizardLord", "AcePlane", "AircraftCarrier", "PhoenixPlane", "SuperPhoenixPlane",
    "SupplyDropPlane", "HeliPilotAircraft", "RadadactylPlane", "RadderdactylPlane", "MonkeyEngineerSentry",
    "MonkeyEngineerSentryTier4", "GameDummy"};
  const std::string targetModes[] = {"First", "Last", "Close", "Strong", "AnyInRange", "Any", "ManualActive", "ManualPassive",
      "Arc", "None", "Submerge"};
  const std::string keys[] = {"Type"};
  const std::string flightModes[] = {"FollowPath", "Patrol", "FollowPlayer", "LockInPlace", "RedeployTower", "Pursuit"};
  RegisterCategory(0, kNames, 60, kFlags);
  RegisterCategory(1, targetModes, 11, kFlags);
  RegisterCategory(2, keys, 1, kFlags);
  RegisterCategory(3, flightModes, 6, kFlags);
  RegisterCategory(4, proVersions, 60, kFlags);
  RegisterCategory(5, swapped, 60, kFlags);
}

CTowerFactory::~CTowerFactory() {
  if (thread.joinable()) thread.join();
}

STowerInfo *CTowerFactory::GetInfo(std::string file) { return CBaseFactory<STowerInfo, CBaseTower>::GetInfo(file); }

STowerInfo *CTowerFactory::Create(const json_spirit::mObject &object) {
  STowerInfo *info = new STowerInfo;
  CBaseTower *tower = 0;
  try {
    // Six of the ten are not used.
    json_spirit::mArray upgrades, unused1, unused2, prices, gateways, pictures, unused3, unused4, unused5, unused6;
    reader.SetObject(object);

    bool isAircraft = false;
    reader.TryRead(isAircraft, "IsAircraft");
    if (isAircraft) {
      tower = new CAircraft(0);
      CAircraft *a = static_cast<CAircraft *>(tower);
      if (reader.TryRead((unsigned &)a->mode, "InitialFlightMode", *this, 3)) a->unknown300 = true;
      else a->mode = CAircraft::kPath;
      reader.TryRead(a->leaves, "TerminateAtEndOfPath");
      reader.TryRead(a->pathScale, "AircraftRadius");
      reader.TryRead(a->speed, "AircraftSpeed");
      reader.TryRead(a->kind, "DefaultFlightPath");
      std::vector<std::string> modes;
      reader.TryRead(modes, "AvailableFlightModes");
      for (unsigned i = 0; i < modes.size(); ++i) a->allowedModes.push_back(Find(3, modes[i]));
    } else {
      tower = new CBaseTower(0);
    }
    info->tower = tower;
    tower->isAircraft = isAircraft;
    reader.TryRead(info->tower->noUpgrades, "IsAgent");
    std::string name;
    reader.Read(name, "TypeName");
    reader.TryRead(info->isNew, "NewTower");
    reader.TryRead(info->hideWhenLocked, "HideWhenLocked");
    reader.TryRead(info->unlocksInGame, "UnlocksInGame");
    reader.Read(tower->type, "TypeName", *this, 0);
    reader.Read((unsigned &)tower->targetMode, "TargetingMode", *this, 1);
    reader.Read(tower->firesFromTarget, "TargetIsWeaponOrigin");
    reader.TryRead(tower->lifetime, "Duration");
    reader.TryRead(tower->popsToGo, "DestroyAfterPops");
    reader.Read(info->weapons, "DefaultWeapons");
    reader.TryRead(tower->escapeSlots, "SlotsToFireOnBloonEscape");
    reader.TryRead(tower->everyNthSlots, "SlotsToFireEveryNShots");
    reader.TryRead(tower->goneSlots, "SlotsToFireOnDestroyAfterPops");
    reader.TryRead(tower->everyShots, "NumberOfShotsToFire");
    reader.TryRead(tower->animatesParts, "PlayAllAnimationsOnFire");
    reader.TryRead(tower->canSpot, "CanSpotForTowers");
    reader.TryRead(info->activeWeapons, "ActiveWeaponSlots");

    json_spirit::mArray offsets;
    if (reader.TryRead(offsets, "WeaponOffsets")) {
      reader.SetArray(offsets);
      for (unsigned i = 0; i < offsets.size(); ++i) {
        std::vector<double> at;
        reader.ReadElement(at, i);
        info->weaponOffsets.push_back(Vec2((float)at[0], (float)at[1]));
      }
      reader.SetObject(object);
    }

    if (!isAircraft) {
      reader.Read(info->icon, "Icon");
      reader.TryRead(info->avatar, "FE_Avatar");
      if (!tower->noUpgrades) {
        reader.Read(info->cost, "BaseCost");
        reader.Read(info->rankToUnlock, "RankToUnlock");
        reader.TryRead(info->popsToUnlock, "PopsToUnlock");

        reader.Read(upgrades, "Upgrades");
        reader.SetArray(upgrades);
        reader.ReadElement(info->upgrades[0], 0);
        reader.ReadElement(info->upgrades[1], 1);
        reader.SetObject(object);

        reader.Read(prices, "UpgradePrices");
        reader.SetArray(prices);
        reader.ReadElement(info->upgradeCost[0], 0);
        reader.ReadElement(info->upgradeCost[1], 1);
        reader.SetObject(object);

        if (reader.TryRead(pictures, "UpgradeIcons")) {
          reader.SetArray(pictures);
          std::vector<std::string> names;
          reader.ReadElement(names, 0);
          FindSprites(info->icons[0], names, "upgrade_icons");
          names.clear();
          reader.ReadElement(names, 1);
          FindSprites(info->icons[1], names, "upgrade_icons");
          reader.SetObject(object);
        }
        if (reader.TryRead(pictures, "UpgradeAvatars")) {
          reader.SetArray(pictures);
          std::vector<std::string> names;
          reader.ReadElement(names, 0);
          FindSprites(info->avatars[0], names, "in_game_hud");
          names.clear();
          reader.ReadElement(names, 1);
          FindSprites(info->avatars[1], names, "in_game_hud");
          reader.SetObject(object);
        }

        // The same once more.
        reader.Read(prices, "UpgradePrices");
        reader.SetArray(prices);
        reader.ReadElement(info->upgradeCost[0], 0);
        reader.ReadElement(info->upgradeCost[1], 1);
        reader.SetObject(object);
      }

      if (reader.TryRead(gateways, "UpgradeGateway")) {
        json_spirit::mArray levels;
        reader.SetArray(gateways);
        reader.ReadElement(levels, 0);
        for (unsigned i = 0; i < levels.size(); ++i) {
          reader.SetArray(levels);
          json_spirit::mObject level;
          reader.ReadElement(level, i);
          reader.SetObject(level);
          unsigned rank = 0;
          float xp = 0;
          reader.Read(rank, "Rank");
          reader.Read(xp, "XP");
          info->levels[0].push_back(UpgradeLevel(rank, xp));
        }
        reader.SetArray(gateways);
        reader.ReadElement(levels, 1);
        for (unsigned i = 0; i < levels.size(); ++i) {
          reader.SetArray(levels);
          json_spirit::mObject level;
          reader.ReadElement(level, i);
          reader.SetObject(level);
          unsigned rank = 0;
          float xp = 0;
          reader.Read(rank, "Rank");
          reader.Read(xp, "XP");
          info->levels[1].push_back(UpgradeLevel(rank, xp));
        }
        reader.SetObject(object);
      }

      reader.TryRead(info->aircraft, "AircraftList");
      reader.Read(tower->inWater, "CanBePlacedInWater");
      reader.Read((bool &)tower->ground.land, "CanBePlacedOnLand");
      reader.Read((bool &)tower->ground.track, "CanBePlacedOnPath");
      reader.TryRead(tower->ignoredByOthers, "CanBeOverlapped");
      reader.TryRead(tower->canStack, "CanBePlacedMultipleTimes");
      reader.TryRead(tower->isRound, "UseRadiusPlacement");
      if (tower->isRound) {
        reader.Read(tower->radius, "PlacementRadius");
      } else {
        reader.Read(tower->width, "PlacementW");
        reader.Read(tower->height, "PlacementH");
      }
    }

    reader.Read(tower->canTargetCamo, "CanTargetCamo");
    reader.Read(tower->turns, "RotatesToTarget");
    reader.TryRead(tower->firesAndGoes, "FireWeaponAndDestroy");
    reader.TryRead(tower->firesInSequence, "FiresWeaponsInSequence");
    json_spirit::mArray groups;
    if (reader.TryRead(groups, "FiringSequence")) {
      reader.SetArray(groups);
      for (unsigned i = 0; i < groups.size(); ++i) {
        std::vector<int> group;
        reader.ReadElement(group, i);
        tower->groups.push_back(group);
        tower->turn.push_back(0);
      }
      reader.SetObject(object);
    }
    reader.TryRead(tower->heldWeapons, "PlacementFiringSequence");
    reader.TryRead(tower->skipsFirstFrame, "SkipFirstFrameWhenFiring");
    reader.TryRead((bool &)tower->shownRange.used, "UseDefaultRangeCircle");
    reader.TryRead(tower->shownRange.value, "DefaultRangeSize");
    reader.TryRead(tower->keepsFrame, "DontResetAnimation");
    reader.TryRead(tower->animationSlot, "AnimationWeaponSlotIndex");
    reader.TryRead(tower->weaponsOnTop, "DrawWeaponsOnTop");
    reader.TryRead(tower->confirmsUpgrade, "ConfirmLevel4FirstUpgrade");
    reader.TryRead(info->confirmsUpgrade, "ConfirmLevel4FirstUpgrade");
    float angle = 0;
    reader.TryRead(angle, "InitialAngle");
    tower->SetAngle(angle);

    std::string sprites;
    if (reader.TryRead(sprites, "SpriteUpgradeDefinition")) {
      CJSONWrapper json(systems->files);
      json_spirit::mObject all = json.ReadObject("Assets/JSON/TowerSpriteUpgradeDefinitions/" + sprites, false);
      LoadSprites(all, info);
    } else {
      std::string sprite;
      if (!reader.TryRead(sprite, "DefaultSprite") && name == "Power") {
      }
      info->sprite[0] = sprite;
      info->sprite[1] = sprite;
    }
  } catch (JSON_PropertyException &) {
  }
  // The price in the shop needs the first tier of each specialty.
  const std::vector<std::string> &names = Battle()->profile->GetSpecialties();
  unsigned n = names.size();
  for (unsigned i = 0; i < n; ++i) ApplySpecialty(tower, names[i], 1, false);
  return info;
}

void CTowerFactory::FindSprites(std::vector<SSpriteInfo *> &out, const std::vector<std::string> &names, const char *sheet) {
  for (size_t i = 0; names.size() > i; ++i) {
    SSpriteInfo *sprite = systems->textures->GetSpriteInfoPtr(sheet, names[i]);
    out.push_back(sprite);
  }
}

void CTowerFactory::LoadSprites(const json_spirit::mObject &object, STowerInfo *info) {
  json_spirit::mObject sprites, levels;
  reader.SetObject(object);
  reader.Read(sprites, "Sprites");
  reader.SetObject(sprites);
  std::string files[30];
  for (unsigned i = 0; i < 30; ++i) {
    std::stringstream key;
    key << i;
    std::string file;
    if (reader.TryRead(file, key.str())) files[i] = file;
  }

  reader.SetObject(object);
  reader.Read(levels, "UpgradeLevels");
  reader.SetObject(levels);
  static const std::string kFolder("Assets/JSON/TowerSprites/");
  for (unsigned left = 0; left < 5; ++left) {
    for (unsigned right = 0; right < 5; ++right) {
      if (info->tower->noUpgrades && (left != 0 || right != 0)) return;
      if (left < 3 || right < 3) {
        std::stringstream key;
        key << left << right;
        unsigned n;
        reader.Read(n, key.str());
        for (unsigned player = 0; player < 2; ++player) {
          if (info->sprites[player][left][right]) {
            delete info->sprites[player][left][right];
            info->sprites[player][left][right] = 0;
          }
          SCompoundSpriteDef *d = textures->GetCompoundSprite(kFolder, files[n] + ".json", true);
          info->sprites[player][left][right] = new CCompoundSprite(Vec2(0, 0), d, 0);
        }
      }
    }
  }
}

CBaseTower *CTowerFactory::Instantiate(STowerInfo *info, int player) {
  if (!info) return 0;
  CBaseTower *from = info->tower;
  CBaseTower *t;
  if (from->isAircraft) {
    CAircraft *f = static_cast<CAircraft *>(from);
    CAircraft *a = new CAircraft(player);
    a->mode = f->mode;
    a->leaves = f->leaves;
    a->pathScale = f->pathScale;
    a->speed = f->speed;
    a->kind = f->kind;
    a->allowedModes = f->allowedModes;
    t = a;
  } else {
    t = new CBaseTower(player);
  }
  t->SetSystems(Battle());
  t->firesAndGoes = from->firesAndGoes;
  t->isAircraft = from->isAircraft;
  t->type = from->type;
  t->canTargetCamo = from->canTargetCamo;
  t->turns = from->turns;
  t->lifetime = from->lifetime;
  t->popsToGo = from->popsToGo;
  t->inWater = from->inWater;
  t->ground.land = from->ground.land;
  t->ground.track = from->ground.track;
  t->ignoredByOthers = from->ignoredByOthers;
  t->canStack = from->canStack;
  t->isRound = from->isRound;
  t->radius = from->radius;
  t->width = from->width;
  t->height = from->height;
  t->firesFromTarget = from->firesFromTarget;
  t->firesInSequence = from->firesInSequence;
  t->groups = from->groups;
  t->heldWeapons = from->heldWeapons;
  t->turn = from->turn;
  t->goneSlots = from->goneSlots;
  t->shownRange.used = from->shownRange.used;
  t->shownRange.value = from->shownRange.value;
  t->skipsFirstFrame = from->skipsFirstFrame;
  t->keepsFrame = from->keepsFrame;
  t->animationSlot = from->animationSlot;
  t->weaponsOnTop = from->weaponsOnTop;
  t->confirmsUpgrade = from->confirmsUpgrade;
  t->escapeSlots = from->escapeSlots;
  t->everyNthSlots = from->everyNthSlots;
  t->everyShots = from->everyShots;
  t->animatesParts = from->animatesParts;
  t->modifiers = from->modifiers;
  t->noUpgrades = from->noUpgrades;
  t->targetMode = from->targetMode;
  t->canSpot = from->canSpot;

  BattleModeWithPartner *battle = Mode(systems);
  bool mine = !battle || battle->side == player;
  Loadout partner;
  if (!mine) partner = battle->partner;

  CPlayerProfile *profile = Battle()->profile;
  {
    const std::vector<std::string> &names = mine ? profile->GetSpecialties() : partner.specialties;
    unsigned n = names.size();
    for (unsigned i = 0; i < n; ++i) {
      unsigned level = mine ? profile->GetSpecialtyLevel(names[i]) : partner.specialtyLevels[i];
      ApplySpecialty(t, names[i], level, true);
    }
  }
  {
    const std::vector<std::string> &names = mine ? profile->GetPremiumUpgrades() : partner.premiumUpgrades;
    unsigned n = names.size();
    for (unsigned i = 0; i < n; ++i) ApplyPremiumUpgrade(t, names[i]);
  }
  {
    const std::vector<std::string> &names = mine ? profile->GetLabUpgrades() : partner.labUpgrades;
    for (unsigned i = 0; i < names.size(); ++i) {
      unsigned level = mine ? Battle()->profile->GetLabLevel(names[i]) : partner.labLevels[i];
      ApplyLab(t, names[i], level);
    }
  }

  IStatModifier &modifiers = t->modifiers;
  int mode = modifiers.GetTargetMode(t->targetMode);
  info->targetModes.clear();
  if (t->targetMode != mode) {
    info->targetModes.push_back(t->targetMode);
    t->SetTargetMode(mode, true);
  }
  switch (t->targetMode) {
  case 1:
  case 2:
  case 4:
  case 8:
    info->targetModes.push_back(1);
    info->targetModes.push_back(2);
    info->targetModes.push_back(4);
    info->targetModes.push_back(8);
    break;
  default:
    info->targetModes.push_back(t->targetMode);
  }

  for (unsigned i = 0; i < info->weapons.size(); ++i) {
    const std::string &name = info->weapons[i];
    if (!name.empty()) {
      bool on = i < info->activeWeapons.size() ? info->activeWeapons[i] : true;
      AddWeapon(info, t, Name(0, from->type), name, i, on);
    }
  }
  for (unsigned i = 0; i < info->aircraft.size(); ++i) MakeAircraft(t, "", info->aircraft.at(i));
  UpdateSpriteGraphic(t, info);
  t->SetAngle(from->angle);

  {
    CPlayerProfile *profile = Battle()->profile;
    const std::vector<std::string> &names = mine ? profile->GetSpecialties() : partner.specialties;
    unsigned n = names.size();
    for (unsigned i = 0; i < n; ++i) {
      unsigned level = mine ? profile->GetSpecialtyLevel(names[i]) : partner.specialtyLevels[i];
      ApplySpecialtyToWeapons(t, names[i], level);
    }
  }
  return t;
}

void CTowerFactory::ApplySpecialty(CBaseTower *t, const std::string &name, unsigned level, bool skipEnds) {
  CSpecialtyInfo *info = Specialties(systems)->GetInfo(name);
  std::vector<SpecialtyTier *> &tiers = info->GetActiveTiers(level);
  unsigned first = skipEnds;
  unsigned n = tiers.size() - first;  // the last tier is the price penalty of the rival tower
  for (unsigned i = first; i < n; ++i) {
    unsigned m = tiers[i]->towerModifiers.size();
    for (unsigned j = 0; j < m; ++j) {
      const std::pair<CTowerStatModifier, CTowerTargetingFilter> &change = tiers[i]->towerModifiers[j];
      if (change.second.Accepts(t)) t->modifiers.Add(change.first, 1);
    }
  }
}

inline STowerInfo::~STowerInfo() {
  if (tower) {
    delete tower;
    tower = 0;
  }
  for (unsigned player = 0; player < 2; ++player)
    for (unsigned left = 0; left < 5; ++left)
      for (unsigned right = 0; right < 5; ++right)
        if (sprites[player][left][right]) {
          delete sprites[player][left][right];
          sprites[player][left][right] = 0;
        }
}

// Only one premium upgrade changes towers here: the Monkey Village (0x2000) reaches 104 further.
void CTowerFactory::ApplyPremiumUpgrade(CBaseTower *t, const std::string &name) {
  if (name == "btd5biggerbeacons") {
    if (t->type == 0x2000) {
      CTowerStatModifier m;
      m.targetRange = StatChange(1, 104);
      t->modifiers.Add(m, 1);
    }
  }
}

void CTowerFactory::ApplyLab(CBaseTower *t, const std::string &name, unsigned level) {
  SLabInfo *lab = Labs(systems)->GetInfo(name + ".json");
  if (!lab) return;
  unsigned n = lab->GetTier(level);
  if (n && n <= lab->levels.size() && lab->levels[n - 1].changesTowers) t->modifiers.Add(lab->levels[n - 1].modifier, 1);
}

CWeapon *CTowerFactory::AddWeapon(STowerInfo *info, CBaseTower *t, std::string type, std::string name,
                                  unsigned slot, bool on) {
  if (!t || !systems) return 0;
  CWeapon *w = Battle()->weapons[t->player]->Make(type + "/" + name, t->player);
  if (!w) return 0;
  w->systems = t->systems;
  w->SetTower(t, !caching);
  if (t->weapons.size() > slot) {
    CWeaponSlot *s = t->weapons[slot];
    s->SetEnabled(on);
    s->Set(w);
  } else {
    t->weapons.reserve(slot + 1);
    t->weapons.resize(slot, 0);
    for (unsigned i = 0; i < slot; ++i)
      if (!t->weapons[i]) t->weapons[i] = new CWeaponSlot(0);
    int n = t->weapons.size();
    t->weapons.push_back(new CWeaponSlot(w, n));
    t->weapons.back()->SetEnabled(on);
  }
  if (slot < info->weaponOffsets.size()) w->spriteOffset = info->weaponOffsets[slot];
  return w;
}

static inline size_t FindLast(const std::string &text, char c) {
  const char *p = text.data();
  for (const char *q = p + text.size(); q != p;)
    if (*--q == c) return q - p;
  return std::string::npos;
}

void CTowerFactory::UpdateSpriteGraphic(CBaseTower *const t, STowerInfo *const d) {
  if (!t) Logger::Get().Log("Game/Factories/TowerFactory.cpp", __PRETTY_FUNCTION__, 0x466, "pTower is NULL");
  STowerInfo *info = d ? d : GetInfo(t->type);
  int player = t ? t->player : 0;
  if (!info->sprite[player].empty()) {
    std::string folder("Assets/JSON/TowerSprites/");
    std::string file(info->sprite[player]);
    if (skins[player]) {
      SkinSprites::iterator i = skins[player]->sprites.find(file);
      if (i != skins[player]->sprites.end()) file = i->second.folder + i->second.name;
    }
    size_t slash = FindLast(file, '/');
    if (slash != std::string::npos) {
      folder = std::string(file.begin(), file.begin() + (slash + 1));
      file = std::string(file.begin() + (slash + 1), file.end());
    }
    t->SetSprite(new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, file, true), 0));
  } else {
    unsigned left = t->upgrades[0], right = t->upgrades[1];
    if (left > 4 || right > 4) return;
    CCompoundSprite *from = info->sprites[player][left][right];
    if (!from) {
      t->SetSprite(0);
      return;
    }
    SCompoundSpriteDef *def = from->def;
    CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), 0, 0);
    s->SetSprite(def, false, true);
    s->SetTopLeft(from->GetTopLeft());
    s->SetBottomRight(from->GetBottomRight());
    t->SetSprite(s);
  }
}

void CTowerFactory::ApplySpecialtyToWeapons(CBaseTower *t, const std::string &name, unsigned level) {
  CSpecialtyInfo *info = Specialties(systems)->GetInfo(name);
  std::vector<SpecialtyTier *> &tiers = info->GetActiveTiers(level);
  unsigned n = tiers.size();
  for (unsigned i = 0; i < n; ++i) {
    SpecialtyTier *tier = tiers[i];
    unsigned m = tier->weaponModifiers.size();
    for (unsigned j = 0; j < m; ++j)
      if (tier->weaponModifiers[j].second.Accepts(t)) {
        std::vector<CWeaponSlot *> slots(t->weapons);
        const WeaponModifier &change = tier->weaponModifiers[j].first;
        CWeapon *w = slots[change.slot]->GetWeapon();
        if (w) w->AddModifier(change.period, change.modifier);
      }
  }
}

void CTowerFactory::ReadModifier(const json_spirit::mObject &object, CTowerStatModifier &modifier, CTowerTargetingFilter *filter) {
  reader.SetObject(object);
  json_spirit::mObject m;
  if (reader.TryRead(m, "Modifier")) {
    reader.SetObject(m);
    json_spirit::mArray rect;
    std::vector<double> numbers;
    std::vector<bool> flags;
    std::string file;
    unsigned mode;
    if (reader.TryRead(numbers, "Cost")) modifier.cost = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "TargetRange")) modifier.targetRange = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "FireDelay")) modifier.fireDelay = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "Cooldown")) modifier.cooldown = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "ProjectileLifetime")) modifier.projectileLifetime = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "ProjectileCutOff")) modifier.projectileCutOff = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "StatusDuration")) modifier.statusDuration = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "StatusSpeedScale")) modifier.statusSpeedScale = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "WeaponTargetingArc")) modifier.weaponTargetingArc = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CashPerPop")) modifier.cashPerPop = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "Damage")) modifier.damage = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "MotionCurveLoops")) modifier.motionCurveLoops = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "FireCount")) modifier.fireCount = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "AbilityCooldown")) modifier.abilityCooldown = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "PoppingPower")) modifier.poppingPower = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "DoublePierceChance")) modifier.doublePierceChance = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "AircraftSpeed")) modifier.aircraftSpeed = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "ProjectileSpeed")) modifier.projectileSpeed = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(mode, "TargetMode", *this, 1)) modifier.targetMode = mode;
    if (reader.TryRead(flags, "CanTargetCamo")) modifier.canTargetCamo = OptionalBool(flags[0], flags[1]);
    if (reader.TryRead(flags, "CanPopAllBloons")) modifier.canPopAllBloons = OptionalBool(flags[0], flags[1]);
    if (reader.TryRead(rect, "PlacementRect")) {
      reader.SetArray(rect);
      StatChange width, height;
      reader.ReadElement(numbers, 0);
      width = StatChange(numbers[0], numbers[1]);
      reader.ReadElement(numbers, 1);
      height = StatChange(numbers[0], numbers[1]);
      reader.SetObject(object);  // not `m`
      modifier.placement.width = width;
      modifier.placement.height = height;
    }
    json_spirit::mArray subtasks;
    if (reader.TryRead(subtasks, "EnabledSubtasks")) {
      for (unsigned i = 0; i < subtasks.size(); ++i) {
        json_spirit::mArray subtask;  // [slot, [place in each level], on]
        reader.SetArray(subtasks);
        reader.ReadElement(subtask, i);
        reader.SetArray(subtask);
        unsigned slot;
        std::vector<int> path;
        bool on;
        reader.ReadElement(slot, 0);
        reader.ReadElement(path, 1);
        reader.ReadElement(on, 2);
        SubtaskPath at;
        unsigned n = path.size();
        for (unsigned j = 0; j < n; ++j) at.indices.push_back(path[j]);
        modifier.SetSubtask(SubtaskChange(slot, at), on);
      }
    }
    reader.SetObject(m);
    if (reader.TryRead(file, "Display")) {
      SCompoundSpriteDef *def = systems->textures->GetCompoundSprite("Assets/JSON/TowerSprites/", file, true);
      if (def) modifier.display = new CCompoundSprite(Vec2(0, 0), def, 0);
    }
    if (reader.TryRead(file, "BaseDisplay")) {
      SCompoundSpriteDef *def = systems->textures->GetCompoundSprite("Assets/JSON/TowerSprites/", file, true);
      if (def) modifier.baseDisplay = new CCompoundSprite(Vec2(0, 0), def, 0);
    }
    json_spirit::mArray active;
    if (reader.TryRead(active, "ActiveWeapon")) {
      std::vector<SlotChange> changes;
      for (unsigned i = 0; i < active.size(); ++i) {
        reader.SetArray(active);
        json_spirit::mArray weapon;  // [slot, on]
        reader.ReadElement(weapon, i);
        reader.SetArray(weapon);
        int slot = 0;
        bool on = false;
        reader.ReadElement(slot, 0);
        reader.ReadElement(on, 1);
        changes.push_back(std::make_pair(slot, on));
      }
      reader.SetObject(object);
      modifier.activeWeapons = changes;
    }
  }
  reader.SetObject(object);
  if (filter) {
    json_spirit::mObject which;
    if (reader.TryRead(which, "TargetingFilter")) {
      reader.SetObject(which);
      json_spirit::mObject include, exclude;
      CWeaponFactory *weapons = Battle()->weapons[0];
      if (reader.TryRead(include, "Include")) {
        weapons->ReadTargetingFilter(include, *filter, 0);
        reader.SetObject(which);
      }
      if (reader.TryRead(exclude, "Exclude")) {
        weapons->ReadTargetingFilter(exclude, *filter, 1);
        reader.SetObject(which);
      }
    }
  }
  reader.SetObject(object);
}

void SetThreadName(const char *name);  // 0x77d370

// Makes each tower with each pair of upgrades once, so that the changed tasks of its weapons are there when they are needed.
void CTowerFactory::StartCaching() {
  cacheMutex.lock();
  bool busy = caching;
  cacheMutex.unlock();
  if (busy) return;
  if (thread.joinable()) thread.join();
  thread = boost::thread(boost::bind(&CTowerFactory::CacheAll, this));
}

void CTowerFactory::CacheAll() {
  boost::mutex::scoped_lock lock(cacheMutex);
  SetThreadName("Weapon Caching");
  KeepShared();
  while (!stop) {
    bool done = false;
    for (unsigned long type = 2; type <= 0x200000000000; type <<= 1) {
      boost::mutex::scoped_lock guard(stopMutex);
      if (!stop) CacheWeapons(type);
      if (type == 0x200000000000 || stop) {
        done = true;
        break;
      }
    }
    if (done) break;
  }
  ForgetShared();
}

void CTowerFactory::KeepShared() { caching = true; }

void CTowerFactory::ForgetShared() { caching = false; }

void CTowerFactory::StopCaching() {
  {
    boost::mutex::scoped_lock lock(stopMutex);
    stop = true;
  }
  boost::mutex::scoped_lock lock(cacheMutex);
}

void CTowerFactory::CacheWeapons(unsigned long type) {
  CWeaponFactory *weapons = Battle()->weapons[0];
  STowerInfo *info = GetInfo(type);
  for (unsigned left = 0; left < 5; ++left) {
    for (unsigned right = 0; right < 5; ++right) {
      if (left < 3 || right < 3) {
        CBaseTower *t = Instantiate(info, 0);
        for (unsigned i = 0; i < left; ++i)
          if (ApplyUpgrade(info, t, UpgradeChoice(0, i), 0)) t->CountUpgrade(0);
        for (unsigned i = 0; i < right; ++i)
          if (ApplyUpgrade(info, t, UpgradeChoice(1, i), 1)) t->CountUpgrade(1);
        unsigned n = t->weapons.size();
        for (unsigned i = 0; i < n; ++i) {
          CWeaponSlot *s = t->weapons[i];
          if (s) {
            CWeapon *w = s->GetWeapon();
            if (w) weapons->Prepare(w);
          }
        }
        std::vector<CBaseTower *> made(t->made);
        for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) static_cast<CAircraft *>(*i)->SetBase(0);
        delete t;
        for (std::vector<CBaseTower *>::iterator i = made.begin(); i != made.end(); ++i) {
          if (*i) {
            delete *i;
            *i = 0;
          }
        }
      }
    }
  }
}

struct SLanguage;
class CLoc {
public:
  std::string GetText(const std::string &key, const SLanguage *language = 0);     // 0x7d56e8, in the binary
};
static inline CLoc *Loc(CGameSystemPointers *s) { return *(CLoc **)((char *)s + 0xb8); }

std::string CTowerFactory::GetName(unsigned long type) {
  if (!GetInfo(type)) return none;
  std::string key = StringHelper::Format("LOC_%s_TOWER", Name(0, type).c_str());
  return Loc(systems)->GetText(key);
}

std::string CTowerFactory::GetNameKey(unsigned long type) {
  if (!GetInfo(type)) return none;
  return StringHelper::Format("LOC_%s_TOWER", Name(0, type).c_str());
}

std::string CTowerFactory::GetNameCaps(unsigned long type) {
  if (!GetInfo(type)) return none;
  std::string key = StringHelper::Format("LOC_%s_TOWER_CAPS", Name(0, type).c_str());
  return Loc(systems)->GetText(key);
}

std::string CTowerFactory::GetDescription(unsigned long type) {
  if (!GetInfo(type)) return none;
  std::string key =
      StringHelper::Format(Battle()->touch->HasMouse() ? "LOC_TOWER_DESC_OSX_%s" : "LOC_TOWER_DESC_%s", Name(0, type).c_str());
  return Loc(systems)->GetText(key);
}

bool CTowerFactory::IsPro(unsigned long type) const { return Name(4, type) == "Pro"; }

bool CTowerFactory::HasPro(unsigned long type) const {
  std::string kind = Name(4, type);
  return kind == "NonPro" || kind == "Pro";
}

unsigned long CTowerFactory::GetProVersion(unsigned long type) {
  std::string kind = Name(4, type);
  if (kind == "NonPro") return Find(0, Name(5, type));
  if (kind == "Pro") return type;
  Logger::Get().Log("Game/Factories/TowerFactory.cpp", "uint64 CTowerFactory::GetProVersion(uint64)", 0x648,
                    "Attempting to get pro version of unsupported tower: %s.", Name(0, type).c_str());
  return 0;
}

unsigned long CTowerFactory::GetNonProVersion(unsigned long type) {
  std::string kind = Name(4, type);
  if (kind == "NonPro") return type;
  if (kind == "Pro") return Find(0, Name(5, type));
  Logger::Get().Log("Game/Factories/TowerFactory.cpp", "uint64 CTowerFactory::GetNonProVersion(uint64)", 0x65e,
                    "Attempting to get pro version of unsupported tower: %s.", Name(0, type).c_str());
  return 0;
}

std::string CTowerFactory::GetUpgradeDescription(unsigned long type, const UpgradeChoice &u) {
  STowerInfo *info = GetInfo(type);
  if (!info || !info->Has(u)) return none;
  std::string key =
      StringHelper::Format("LOC_%s_UPGRADE_DESC_%c%d", Name(0, type).c_str(), u.path == 0 ? 'A' : 'B', u.level + 1);
  return Loc(systems)->GetText(key);
}

std::string CTowerFactory::GetUpgradeDescriptionKey(unsigned long type, const UpgradeChoice &u) {
  STowerInfo *info = GetInfo(type);
  if (!info || !info->Has(u)) return none;
  return StringHelper::Format("LOC_%s_UPGRADE_DESC_%c%d", Name(0, type).c_str(), u.path == 0 ? 'A' : 'B', u.level + 1);
}

std::string CTowerFactory::GetUpgradeTitle(unsigned long type, const UpgradeChoice &u) {
  STowerInfo *info = GetInfo(type);
  if (!info || !info->Has(u)) return none;
  std::string key = StringHelper::Format("LOC_UPGRADE_%c%d_%s", u.path == 0 ? 'A' : 'B', u.level + 1, Name(0, type).c_str());
  return Loc(systems)->GetText(key);
}

std::string CTowerFactory::GetUpgradeTitleKey(unsigned long type, const UpgradeChoice &u) {
  STowerInfo *info = GetInfo(type);
  if (!info || !info->Has(u)) return none;
  return StringHelper::Format("LOC_UPGRADE_%c%d_%s", u.path == 0 ? 'A' : 'B', u.level + 1, Name(0, type).c_str());
}

SSpriteInfo *CTowerFactory::GetUpgradeIcon(unsigned long type, const UpgradeChoice &u) {
  STowerInfo *info = GetInfo(type);
  if (info->Has(u) && u.level < info->icons[u.path].size()) return info->icons[u.path][u.level];
  return 0;
}

SSpriteInfo *CTowerFactory::GetUpgradeAvatar(unsigned long type, const UpgradeChoice &u) {
  STowerInfo *info = GetInfo(type);
  if (info->Has(u) && u.level < info->avatars[u.path].size()) return info->avatars[u.path][u.level];
  return 0;
}

struct Progress {
  Progress();                                                                     // 0x4730f0
  float GetFraction();                                                            // 0x4730fc, 0 to 1
  double value, from, to;
};

// The XP levels go left 1, right 1, left 2, ... so the step to the next one starts at the other path's level.
float CTowerFactory::GetUpgradeProgress(CBaseTower *t, STowerInfo *info, unsigned path) {
  if (!info || path > 1) return 0;
  unsigned level = t->upgrades[path];
  Progress p;
  if (level == 0 && path == 0)
    p.from = 0;
  else
    p.from = info->levels[path == 0][level - (path == 0)].xp;
  p.to = info->levels[path][t->upgrades[path]].xp;
  unsigned long type = t->type;
  p.value = Battle()->profile->GetTowerXP(type);
  return p.GetFraction();
}

bool CTowerFactory::ApplyUpgrade(STowerInfo *d, CBaseTower *t, const UpgradeChoice &u, const unsigned &path) {
  if (!d->Has(u)) return false;
  std::string name = Name(0, t->type);
  const std::string &key = GetUpgradeName(t->type, u);
  SUpgradeInfo &upgrade = Battle()->upgrades->Get(name + ".upgrades", key);
  try {
    if (upgrade.isAircraftUpgrade) {
      if (!t->made.empty()) {
        for (size_t i = 0; i < t->made.size(); ++i) {
          CBaseTower *a = t->made[i];
          if (upgrade.hasTower) UpgradeTower(a, d, name, upgrade);
          if (upgrade.hasWeapon) UpgradeWeapons(a, upgrade.weapon, path, -1);
          if (upgrade.hasWeapons) {
            unsigned n = upgrade.weapons.size();
            for (unsigned j = 0; j < n; ++j) UpgradeWeapons(a, upgrade.weapons[j], path, -1);
          }
        }
      }
    } else {
      if (upgrade.hasTower) UpgradeTower(t, d, name, upgrade);
      if (upgrade.hasWeapon) UpgradeWeapons(t, upgrade.weapon, path, -1);
      if (upgrade.hasWeapons) {
        unsigned n = upgrade.weapons.size();
        for (unsigned j = 0; j < n; ++j) UpgradeWeapons(t, upgrade.weapons[j], path, -1);
      }
    }
    return true;
  } catch (JSON_PropertyException &) {
  }
  return false;
}

void CTowerFactory::UpgradeTower(CBaseTower *t, STowerInfo *info, const std::string &name, SUpgradeInfo &u) {
  reader.SetObject(u.tower);
  json_spirit::mObject weapons;
  std::vector<std::string> aircraft;
  bool camo = false, inSequence = false;
  int slot = -1;
  if (reader.TryRead(weapons, "Weapons")) {
    for (size_t i = 0; i < 35; ++i) {
      reader.SetObject(weapons);
      std::stringstream key;
      std::string weapon("");
      key << (unsigned)i;
      if (reader.TryRead(weapon, key.str())) {
        if (weapon.empty()) {
          if (t->weapons.size() > i) t->weapons[i]->Remove();
        } else {
          bool on = info->activeWeapons.size() > i ? info->activeWeapons[i] : true;
          AddWeapon(info, t, Name(0, t->type), weapon, i, on);
          // The new weapon gets the upgrades that the tower has.
          unsigned done[2] = {(unsigned)t->upgrades[0], (unsigned)t->upgrades[1]};
          for (unsigned path = 0; path < 2; ++path) {
            for (unsigned j = 0; j < done[path]; ++j) {
              const std::string &key = info->upgrades[path][j];
              SUpgradeInfo &v = Battle()->upgrades->Get(name + ".upgrades", key);
              ApplyWeaponChanges(t, v, path, i);
            }
          }
        }
      }
    }
  }
  bool found = reader.TryRead(slot, "EnableSlot");
  found = found && slot != -1;
  if (found) {
    std::vector<CWeaponSlot *> all(t->weapons);
    CWeaponSlot *s = all[slot];
    if (s) s->SetEnabled(true);
  }
  std::vector<int> slots;
  if (reader.TryRead(slots, "EnableSlots")) {
    for (unsigned i = 0; i < slots.size(); ++i) {
      unsigned n = slots[i];
      if (n < t->weapons.size()) {
        CWeaponSlot *s = t->weapons[n];
        if (s) s->SetEnabled(true);
      }
    }
  }

  reader.SetObject(u.tower);
  json_spirit::mObject replace, adjust;
  bool replaces = reader.TryRead(replace, "Replace");
  bool adjusts = reader.TryRead(adjust, "Adjust");
  if (replaces || adjusts) {
    reader.Reset();
    if (replaces) reader.SetObject(replace);
    if (adjusts) reader.adjustments = &adjust;
    if (reader.TryRead(aircraft, "Aircraft")) {
      if (replaces) t->RemoveMade();
      for (std::vector<std::string>::iterator i = aircraft.begin(); i != aircraft.end(); ++i) {
        MakeAircraft(t, "", *i);
        t->PlaceMade();
      }
    }
    unsigned mode = 0;
    if (reader.TryRead(mode, "TargetingMode", *this, 1)) {
      switch (mode) {
      case 1:
      case 2:
      case 4:
      case 8:
        t->AddTargetMode(1);
        t->AddTargetMode(2);
        t->AddTargetMode(4);
        t->AddTargetMode(8);
        break;
      default:
        t->AddTargetMode(mode);
      }
      t->SetTargetMode(mode, !caching);
    }
    std::vector<std::string> modes;
    if (reader.TryRead(modes, "AvailableTargetModes"))
      for (unsigned i = 0; i < modes.size(); ++i) t->AddTargetMode(Find(1, modes[i]));
    reader.TryRead(t->skipsFirstFrame, "SkipFirstFrameWhenFiring");
    reader.TryRead((bool &)t->shownRange.used, "UseDefaultRangeCircle");
    reader.TryRead(t->weaponsOnTop, "DrawWeaponsOnTop");
    float angle = 0;
    if (reader.TryRead(angle, "InitialAngle")) t->SetAngle(angle);
    found = reader.TryRead(camo, "CanTargetCamo");
    if (replaces && found) t->canTargetCamo = camo;
    bool turns = true;
    found = reader.TryRead(turns, "RotatesToTarget");
    if (replaces && found) t->turns = turns;
    found = reader.TryRead(inSequence, "FiresWeaponsInSequence");
    if (replaces && found) t->firesInSequence = inSequence;
    bool keepsFrame = false;
    found = reader.TryRead(keepsFrame, "DontResetAnimation");
    if (replaces && found) t->keepsFrame = keepsFrame;
    reader.TryRead(t->heldWeapons, "PlacementFiringSequence");
    json_spirit::mArray sequence;
    if (reader.TryRead(sequence, "FiringSequence")) {
      if (replaces) reader.SetArray(sequence);
      std::vector<std::vector<int> > groups;
      std::vector<unsigned> turn;
      for (unsigned i = 0; i < sequence.size(); ++i) {
        std::vector<int> group;
        reader.ReadElement(group, i);
        groups.push_back(group);
        turn.push_back(0);
      }
      t->groups = groups;
      t->turn = turn;
    }
    if (CAircraft *a = dynamic_cast<CAircraft *>(t)) {
      reader.TryRead(a->speed, "AircraftSpeed");
      std::vector<std::string> flightModes;
      reader.TryRead(flightModes, "AvailableFlightModes");
      for (unsigned i = 0; i < flightModes.size(); ++i) a->allowedModes.push_back(Find(3, flightModes[i]));
    }
  }
}

void CTowerFactory::UpgradeWeapons(CBaseTower *t, const json_spirit::mObject &changes, const unsigned &path, int only) {
  CWeaponFactory *weapons = Battle()->weapons[t->player];
  reader.SetObject(changes);
  std::vector<int> slots;
  unsigned slot;
  if (reader.TryRead(slot, "SlotIndex")) slots.push_back(slot);
  else if (!reader.TryRead(slots, "SlotIndices")) slots.push_back(0);
  for (unsigned i = 0; i < slots.size(); ++i) {
    slot = slots[i];
    if ((only < 0 || slot == only) && slot < t->weapons.size())
      weapons->ApplyUpgrade(t->weapons[slot]->GetWeapon(), changes, path);
  }
}

// Tells the player about towers and upgrades that this rank, the pops and the XP of the towers unlock.
CBaseTower *CTowerFactory::Make(std::string file, int player) {
  return CBaseFactory<STowerInfo, CBaseTower>::Make(file, player);
}

CBaseTower *CTowerFactory::MakeAircraft(CBaseTower *t, std::string type, std::string name) {
  if (!t || !systems) return 0;
  CBaseTower *a = Make(type + name, t->player);
  if (a) {
    a->SetSystems(t->systems);
    static_cast<CAircraft *>(a)->SetBase(t);
    t->made.push_back(a);
    t->systems->aircraft->AddPassive(a);
  }
  return a;
}

void CTowerFactory::AnnounceUnlocks(unsigned long rank) {
  for (unsigned long type = 2; type < 0x1000000; type <<= 1) {
    STowerInfo *info = GetInfo(type);
    float xp = Battle()->profile->GetTowerXP(type);
    unsigned pops = Battle()->profile->GetTowerPops(type);
    if (!Battle()->profile->IsTowerUnlocked(type) && info->rankToUnlock <= rank && info->popsToUnlock <= pops) {
      if (info->unlocksInGame) Battle()->events->Send(new CTowerUnlockedEvent(type, 0, 0));
      else if (type == 0x800000) Battle()->events->Send(new CTipPopupEvent(11, 0x10000));
    }
    if (type != 0x80000 && type != 0x100000 && (!info->hideWhenLocked || Battle()->profile->IsTowerUnlocked(type))) {
      int last = info->levels[0][3].rank;
      if (last <= rank && !Battle()->profile->unknown4a5ed8(type)) Battle()->events->Send(new CTowerUnlockedEvent(type, 0, 3));
      for (unsigned path = 0; path < 2; ++path) {
        if (!info->levels[path].empty()) {
          for (unsigned i = 0; i < 4; ++i)
            if (xp >= info->levels[path][i].xp && info->levels[path][i].rank <= rank &&
                !Battle()->profile->IsUpgradeUnlocked(type, path, i))
              Battle()->events->Send(new CTowerLeveledUpEvent(type, path, i));
        }
      }
    }
  }
}

bool CTowerFactory::HasNewTowers() {
  bool any = false;
  for (unsigned long type = 2; type < 0x1000000; type <<= 1) {
    STowerInfo *info = GetInfo(type);
    if (!info->hideWhenLocked || Battle()->profile->IsTowerUnlocked(type)) {
      float xp = Battle()->profile->GetTowerXP(type);
      any = (info->isNew && xp < 20) || any;
    }
  }
  return any;
}

int CTowerFactory::CountNewTowers() {
  int n = 0;
  for (unsigned long type = 2; type < 0x1000000; type <<= 1) {
    STowerInfo *info = GetInfo(type);
    if (!info->hideWhenLocked || Battle()->profile->IsTowerUnlocked(type)) {
      float xp = Battle()->profile->GetTowerXP(type);
      n += info->isNew && xp < 20;
    }
  }
  return n;
}

bool CTowerFactory::IsLastAgentNew() { return !Battle()->profile->HasSeen(0x400000000000); }
bool CTowerFactory::IsLastAgentNew2() { return !Battle()->profile->HasSeen(0x400000000000); }

void CTowerFactory::SetSkin(STowerSkinInfo *s, unsigned player) {
  std::vector<std::pair<std::string, STowerInfo *> > infos;
  GetInfos(infos);
  for (std::vector<std::pair<std::string, STowerInfo *> >::iterator i = infos.begin(); i != infos.end(); ++i) {
    for (int a = 0; a < 5; ++a) {
      for (int b = 0; b < 5; ++b) {
        CCompoundSprite *sprite = i->second->sprites[player][a][b];
        if (sprite && sprite->def) {
          std::string path = sprite->def->path.substr(0, sprite->def->path.find("Assets/"));
          SkinSprites::iterator j = s->sprites.find(path);
          if (j != s->sprites.end()) {
            std::string name = j->second.folder + j->second.name;
            SpriteName from;
            from.name = path;
            from.sheet = sprite->def->sheet;
            replaced[player][sprite] = from;
            sprite->SetSprite(systems->textures->GetCompoundSprite(j->second.sheet, name, true), true, true);
          }
        }
      }
    }
  }
  skins[player] = s;
}

void CTowerFactory::RemoveSkins() {
  for (unsigned player = 0; player < 2; ++player) {
    for (ReplacedSprites::iterator i = replaced[player].begin(); i != replaced[player].end(); ++i) {
      CSprite *sprite = i->first;
      if (sprite->kind == 1)
        sprite->SetSprite(systems->textures->GetSpriteInfoPtr(i->second.sheet, i->second.name), true);
      else
        dynamic_cast<CCompoundSprite *>(sprite)->SetSprite(
            systems->textures->GetCompoundSprite(i->second.sheet, i->second.name, true), true, true);
    }
    replaced[player].clear();
  }
  skins[0] = 0;
  skins[1] = 0;
}

// The towers that need a number of pops to unlock.
std::vector<unsigned long> CTowerFactory::GetPopUnlocks() {
  std::vector<unsigned long> all;
  for (unsigned long type = 2; type < 0x1000000; type <<= 1) {
    STowerInfo *info = GetInfo(type);
    if (info && info->tower && info->popsToUnlock) all.push_back((unsigned long)info->tower->type);
  }
  return all;
}
