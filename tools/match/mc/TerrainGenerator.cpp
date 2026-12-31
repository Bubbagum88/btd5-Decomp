// The city map generator. One file in the original: the steps only match when they can see
// that IsOrNextTo keeps no pointer to its arguments. Class names are in the binary.
// MATCH 0x862130 _ZN17CTerrainGenerator8GenerateER11TerrainGridRK4RectRKjj
// MATCH 0x86cd74 _ZN11TerrainGridC2ERKjS1_
// MATCH 0x86cf54 _ZNSt6__ndk16vectorI11TerrainTileNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x865b08 _ZNK11TerrainGrid10IsOrNextToERKjS1_RKi
// MATCH 0x869cb8 _ZN21CTerrainGenStep_RiverD2Ev
// MATCH 0x869d3c _ZN21CTerrainGenStep_RiverD0Ev
// MATCH 0x869dc8 _ZN22CTerrainGenStep_ForestD2Ev
// MATCH 0x869e4c _ZN22CTerrainGenStep_ForestD0Ev
// MATCH 0x869ed8 _ZN21CTerrainGenStep_HillsD2Ev
// MATCH 0x869f5c _ZN21CTerrainGenStep_HillsD0Ev
// MATCH 0x869fe8 _ZN22CTerrainGenStep_JungleD2Ev
// MATCH 0x86a06c _ZN22CTerrainGenStep_JungleD0Ev
// MATCH 0x86a0f8 _ZN21CTerrainGenStep_LakesD2Ev
// MATCH 0x86a1dc _ZN21CTerrainGenStep_LakesD0Ev
// MATCH 0x86a2c4 _ZN22CTerrainGenStep_DesertD2Ev
// MATCH 0x86a3a8 _ZN22CTerrainGenStep_DesertD0Ev
// MATCH 0x86a490 _ZN20CTerrainGenStep_SnowD2Ev
// MATCH 0x86a514 _ZN20CTerrainGenStep_SnowD0Ev
// MATCH 0x86a5a0 _ZN21CTerrainGenStep_EdgesD0Ev
// MATCH 0x86a5a4 _ZN27CTerrainGenStep_CorrectionsD2Ev
// MATCH 0x86a628 _ZN27CTerrainGenStep_CorrectionsD0Ev
// MATCH 0x86a6b4 _ZN27CTerrainGenStep_GroundTypesD0Ev
// MATCH 0x86a6b8 _ZN26CTerrainGenStep_DifficultyD2Ev
// MATCH 0x86a73c _ZN26CTerrainGenStep_DifficultyD0Ev
// MATCH 0x86a7c8 _ZN28CTerrainGenStep_VariantHintsD2Ev
// MATCH 0x86a84c _ZN28CTerrainGenStep_VariantHintsD0Ev
// MATCH 0x86a8d8 _ZN24CTerrainGenStep_SpecialsD2Ev
// MATCH 0x86a95c _ZN24CTerrainGenStep_SpecialsD0Ev
// MATCH 0x86a9e8 _ZN24CTerrainGenStep_TreasureD2Ev
// MATCH 0x86aa6c _ZN24CTerrainGenStep_TreasureD0Ev
// MATCH 0x86aaf8 _ZN24CTerrainGenStep_BeautifyD2Ev
// MATCH 0x86ab7c _ZN24CTerrainGenStep_BeautifyD0Ev
// MATCH 0x86ac0c _ZN21CTerrainGenStep_GrassD0Ev
// MATCH 0x864138 _ZN5boost11make_sharedI21CTerrainGenStep_GrassJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x864228 _ZN5boost11make_sharedI21CTerrainGenStep_RiverJiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x864394 _ZN5boost11make_sharedI22CTerrainGenStep_ForestJiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x864528 _ZN5boost11make_sharedI21CTerrainGenStep_HillsJRNS_10shared_ptrI6PerlinEEEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8646c4 _ZN5boost11make_sharedI22CTerrainGenStep_JungleJiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x864858 _ZN5boost11make_sharedI21CTerrainGenStep_LakesJRNS_10shared_ptrI6PerlinEEiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x864aa8 _ZN5boost11make_sharedI22CTerrainGenStep_DesertJRNS_10shared_ptrI6PerlinEEiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x864d8c _ZN5boost11make_sharedI20CTerrainGenStep_SnowJiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x864ef4 _ZN5boost11make_sharedI27CTerrainGenStep_CorrectionsJiRP25CTerrainDefinitionManagerEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x865068 _ZN5boost11make_sharedI27CTerrainGenStep_GroundTypesJRP25CTerrainDefinitionManagerEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x865168 _ZN5boost11make_sharedI21CTerrainGenStep_EdgesJRP25CTerrainDefinitionManagerEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x865268 _ZN5boost11make_sharedI26CTerrainGenStep_DifficultyJiRP25CTerrainDefinitionManagerEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8653dc _ZN5boost11make_sharedI28CTerrainGenStep_VariantHintsJiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x865544 _ZN5boost11make_sharedI24CTerrainGenStep_SpecialsJiRP25CTerrainDefinitionManagerEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8656b8 _ZN5boost11make_sharedI24CTerrainGenStep_TreasureJiRP19CSpecialItemManagerEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x86582c _ZN5boost11make_sharedI24CTerrainGenStep_BeautifyJiRP25CTerrainDefinitionManagerEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8659a0 _ZN5boost11make_sharedI6PerlinJiidEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x86ac10 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_GrassNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86ac58 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_GrassNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86aca0 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_GrassNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86acd8 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_GrassNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86acf4 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_GrassNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86aeec _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_RiverNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86af34 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_RiverNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86af7c _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_RiverNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86afb4 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_RiverNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86afd0 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_RiverNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86afd8 _ZN5boost11make_sharedI5CRndmJRKiEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x86b0d0 _ZN5boost6detail18sp_counted_impl_pdIP5CRndmNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b0f0 _ZN5boost6detail18sp_counted_impl_pdIP5CRndmNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b104 _ZN5boost6detail18sp_counted_impl_pdIP5CRndmNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b114 _ZN5boost6detail18sp_counted_impl_pdIP5CRndmNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b130 _ZN5boost6detail18sp_counted_impl_pdIP5CRndmNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b138 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_ForestNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b180 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_ForestNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b1c8 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_ForestNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b200 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_ForestNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b21c _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_ForestNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b224 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_HillsNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b26c _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_HillsNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b2b4 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_HillsNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b2ec _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_HillsNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b308 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_HillsNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b310 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_JungleNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b358 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_JungleNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b3a0 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_JungleNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b3d8 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_JungleNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b3f4 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_JungleNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b3fc _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_LakesNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b444 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_LakesNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b48c _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_LakesNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b4c4 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_LakesNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b4e0 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_LakesNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b4e8 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_DesertNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b530 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_DesertNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b578 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_DesertNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b5b0 _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_DesertNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b5cc _ZN5boost6detail18sp_counted_impl_pdIP22CTerrainGenStep_DesertNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b5d4 _ZN5boost6detail18sp_counted_impl_pdIP20CTerrainGenStep_SnowNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b61c _ZN5boost6detail18sp_counted_impl_pdIP20CTerrainGenStep_SnowNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b664 _ZN5boost6detail18sp_counted_impl_pdIP20CTerrainGenStep_SnowNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b69c _ZN5boost6detail18sp_counted_impl_pdIP20CTerrainGenStep_SnowNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b6b8 _ZN5boost6detail18sp_counted_impl_pdIP20CTerrainGenStep_SnowNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b6c0 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_CorrectionsNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b708 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_CorrectionsNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b750 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_CorrectionsNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b788 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_CorrectionsNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b7a4 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_CorrectionsNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b7ac _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_GroundTypesNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b7f4 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_GroundTypesNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b83c _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_GroundTypesNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b874 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_GroundTypesNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b890 _ZN5boost6detail18sp_counted_impl_pdIP27CTerrainGenStep_GroundTypesNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b898 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_EdgesNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b8e0 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_EdgesNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86b928 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_EdgesNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86b960 _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_EdgesNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86b97c _ZN5boost6detail18sp_counted_impl_pdIP21CTerrainGenStep_EdgesNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86b984 _ZN5boost6detail18sp_counted_impl_pdIP26CTerrainGenStep_DifficultyNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86b9cc _ZN5boost6detail18sp_counted_impl_pdIP26CTerrainGenStep_DifficultyNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86ba14 _ZN5boost6detail18sp_counted_impl_pdIP26CTerrainGenStep_DifficultyNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86ba4c _ZN5boost6detail18sp_counted_impl_pdIP26CTerrainGenStep_DifficultyNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86ba68 _ZN5boost6detail18sp_counted_impl_pdIP26CTerrainGenStep_DifficultyNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86ba70 _ZN5boost6detail18sp_counted_impl_pdIP28CTerrainGenStep_VariantHintsNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86bab8 _ZN5boost6detail18sp_counted_impl_pdIP28CTerrainGenStep_VariantHintsNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86bb00 _ZN5boost6detail18sp_counted_impl_pdIP28CTerrainGenStep_VariantHintsNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86bb38 _ZN5boost6detail18sp_counted_impl_pdIP28CTerrainGenStep_VariantHintsNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86bb54 _ZN5boost6detail18sp_counted_impl_pdIP28CTerrainGenStep_VariantHintsNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86bb5c _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_SpecialsNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86bba4 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_SpecialsNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86bbec _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_SpecialsNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86bc24 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_SpecialsNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86bc40 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_SpecialsNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86bc48 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_TreasureNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86bc90 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_TreasureNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86bcd8 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_TreasureNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86bd10 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_TreasureNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86bd2c _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_TreasureNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86bd34 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_BeautifyNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86bd7c _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_BeautifyNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86bdc4 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_BeautifyNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86bdfc _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_BeautifyNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86be18 _ZN5boost6detail18sp_counted_impl_pdIP24CTerrainGenStep_BeautifyNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x86be20 _ZN5boost6detail18sp_counted_impl_pdIP6PerlinNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x86be60 _ZN5boost6detail18sp_counted_impl_pdIP6PerlinNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x86bea0 _ZN5boost6detail18sp_counted_impl_pdIP6PerlinNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x86bed0 _ZN5boost6detail18sp_counted_impl_pdIP6PerlinNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x86beec _ZN5boost6detail18sp_counted_impl_pdIP6PerlinNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// SYM 0x15bc790 g_around
// MATCH 0x865bfc _ZN21CTerrainGenStep_Grass3RunER11TerrainGridRK4Rectj
// MATCH 0x865c80 _ZN21CTerrainGenStep_River3RunER11TerrainGridRK4Rectj
// MATCH 0x865dc8 _ZN21CTerrainGenStep_River5CarveER11TerrainGridRK4RectRKi
// MATCH 0x866228 _ZN22CTerrainGenStep_Forest3RunER11TerrainGridRK4Rectj
// MATCH 0x86646c _ZN21CTerrainGenStep_Hills3RunER11TerrainGridRK4Rectj
// MATCH 0x8666d4 _ZN22CTerrainGenStep_Jungle3RunER11TerrainGridRK4Rectj
// MATCH 0x867188 _ZN22CTerrainGenStep_Desert3RunER11TerrainGridRK4Rectj
// MATCH 0x8674c0 _ZN20CTerrainGenStep_Snow3RunER11TerrainGridRK4Rectj
// MATCH 0x86690c _ZN21CTerrainGenStep_Lakes3RunER11TerrainGridRK4Rectj
// MATCH 0x866e68 _ZN21CTerrainGenStep_Lakes5ShapeERKjS1_S1_
// MATCH 0x86c114 _ZNSt6__ndk16vectorI5PointNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x86bef4 _ZNSt6__ndk16vectorINS0_I5PointNS_9allocatorIS1_EEEENS2_IS4_EEE21__push_back_slow_pathIS4_EEvOT_
// MATCH 0x867a84 _ZN21CTerrainGenStep_Edges3RunER11TerrainGridRK4Rectj
// MATCH 0x867c74 _ZN26CTerrainGenStep_Difficulty3RunER11TerrainGridRK4Rectj
// MATCH 0x868070 _ZN28CTerrainGenStep_VariantHints3RunER11TerrainGridRK4Rectj
// MATCH 0x86818c _ZN27CTerrainGenStep_Corrections3RunER11TerrainGridRK4Rectj
// MATCH 0x86837c _ZN27CTerrainGenStep_GroundTypes3RunER11TerrainGridRK4Rectj
// MATCH 0x869248 _ZN24CTerrainGenStep_Treasure3RunER11TerrainGridRK4Rectj
// MATCH 0x869a00 _ZN24CTerrainGenStep_Beautify3RunER11TerrainGridRK4Rectj
// MATCH 0x86ce00 _ZNK11TerrainGrid14TilesByTerrainEv
// MATCH 0x868440 _ZN24CTerrainGenStep_Specials3RunER11TerrainGridRK4Rectj
// NEAR  0x868d34 _ZN24CTerrainGenStep_Specials5PlaceER11TerrainGridRK4RectRKiRNSt6__ndk16vectorI5PointNS7_9allocatorIS9_EEEERKjSF_SF_RK5CVec2
// MATCH 0x65d900 _ZN5boost6detail15sp_counted_base7destroyEv
// MATCH 0x86acfc _ZNSt6__ndk16vectorIN5boost10shared_ptrI15ITerrainGenStepEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// MATCH 0x86c278 _ZNSt6__ndk16vectorI14SpecialRequestNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x86c3dc _ZNSt6__ndk16vectorIP14SpecialRequestNS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x86d10c _ZNSt6__ndk16vectorINS0_I5PointNS_9allocatorIS1_EEEENS2_IS4_EEE8__appendEm
// MATCH 0x2f6af0 _GLOBAL__sub_I_TerrainGenerator.cpp
// MATCH 0x86ac08 _ZN15ITerrainGenStepD2Ev
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/terrain_names.h"
#include "constants/territory_colours.h"
#include "constants/empty_string.h"
#include "constants/building_kinds.h"
#include "constants/game_constants.h"
#include "constants/pixel_formats.h"
#include "constants/easing_names.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include <math.h>
#include <boost/scoped_ptr.hpp>
#include "terrain_seeds.h"
#include "terrain_steps.h"

extern const Point g_around[8];  // 0x15bc790, filled by a static constructor

TerrainGrid::TerrainGrid(const unsigned &w, const unsigned &h) : width(w), height(h) { tiles.resize(width * height); }

bool TerrainGrid::IsOrNextTo(const unsigned &x, const unsigned &y, const int &terrain) const {
  if (tiles.at(y * width + x).Terrain() == terrain) return true;
  const int w = width, h = height;
  for (size_t i = 0; i < 8; ++i) {
    int nx = x + g_around[i].x;
    if (nx < 0) continue;
    int ny = y + g_around[i].y;
    if (ny < 0) continue;
    if (nx < w && ny < h && Get(nx, ny).Terrain() == terrain) return true;
  }
  return false;
}

bool CTerrainGenStep_Grass::Run(TerrainGrid &grid, const Rect &, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) grid.tiles.at(y * grid.width + x).terrain = 0;
  return true;
}

bool CTerrainGenStep_River::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  bool right = random->Next() & 1;
  int off = random->Next() & 3;
  column = right ? off + village.x + village.w + 1 : village.x - 2 - off;
  Carve(grid, village, 1);
  Carve(grid, village, 0);
  return true;
}

void CTerrainGenStep_River::Carve(TerrainGrid &grid, const Rect &village, const int &down) {
  int y = village.y - (down == 0);
  unsigned x = column;
  int last = 0;
  while (y > 0 && y < (int)grid.height - 1) {
    int step = last;
    switch (last) {
      case -1: step = (int)(random->Next() & 1) - 1; break;
      case 0: step = (int)(random->Next() % 3u) - 1; break;
      case 1: step = random->Next() & 1; break;
    }
    // Both directions look at row y + 1.
    if (step == 0 && InVillage(village, x, y + 1)) step = last ? last : -1;
    if (step != 0 && InVillage(village, x + step, y)) step = 0;

    unsigned nx = x + step;
    int ny = y;
    int shape = 0;
    if (nx == 0) {
      nx = 1;
      goto straight;
    }
    if (nx > grid.width - 2) {
      nx = grid.width - 2;
      goto straight;
    }
    switch (step) {
      case 0:
      straight:
        step = 0;
        ny = y + (down == 1 ? 1 : -1);
        switch (last) {
          case 1: shape = down == 0 ? 3 : 5; break;
          case -1: shape = down == 0 ? 6 : 2; break;
        }
        break;
      case -1:
        switch (last) {
          case -1: shape = down == 0 ? 4 : 1; break;
          case 0: shape = down == 0 ? 5 : 3; break;
        }
        break;
      case 1:
        switch (last) {
          case 0: shape = down == 0 ? 2 : 6; break;
          case 1: shape = down == 0 ? 1 : 4; break;
        }
        break;
    }
    TerrainTile &tile = grid.tiles.at(y * grid.width + x);
    tile.picture = shape;
    tile.terrain = kRiver;
    x = nx;
    y = ny;
    last = step;
  }
}

// Takes the pointer by value.
static inline int Sample(PerlinPtr noise, unsigned x, unsigned y) { return noise->Sample(x, y); }

bool CTerrainGenStep_Forest::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.At(x, y).terrain == kRiver) continue;
      int n = Sample(noise, x, y);
      TerrainTile &tile = grid.At(x, y);
      if (n > 160) tile.terrain = kHeavyForest;
      else if (n > 125) tile.terrain = kForest;
    }
  return true;
}

bool CTerrainGenStep_Hills::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.At(x, y).terrain == kRiver) continue;
      int n = Sample(noise, x, y);
      TerrainTile &tile = grid.At(x, y);
      if (n > 172) tile.terrain = kVolcano;
      else if (n > 154) tile.terrain = kMountain;
      else if (n > 147) tile.terrain = kHills;
    }
  return true;
}

bool CTerrainGenStep_Jungle::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.At(x, y).terrain == kRiver) continue;
      if (Sample(noise, x, y) > 158) grid.At(x, y).terrain = kJungle;
    }
  return true;
}

bool CTerrainGenStep_Desert::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      int terrain = grid.At(x, y).Terrain();
      if (terrain == kRiver || terrain == kLake) continue;
      int main = Sample(mainNoise, x, y);
      if (main < 115) {
        int desert = Sample(desertNoise, x, y);
        if (desert > 149) grid.At(x, y).terrain = kDesert;
      }
    }
  return true;
}

template <class T> T Sqrt(const T &v);  // 0xc4c34c float
extern template float Sqrt<float>(const float &);

bool CTerrainGenStep_Lakes::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  std::vector<std::vector<Point> > lakes;
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.IsOrNextTo(x, y, kRiver)) continue;
      int n = Sample(noise, x, y);
      if ((n > 149 && n < 152) || (n > 68 && n < 71)) lakes.push_back(Shape(x, y, 5 + random->Next() % 3u));
    }
  for (std::vector<std::vector<Point> >::iterator lake = lakes.begin(); lake != lakes.end(); ++lake)
    for (std::vector<Point>::iterator p = lake->begin(); p != lake->end(); ++p) {
      if (p->x < 0 || p->x >= (int)grid.width || p->y < 0 || p->y >= (int)grid.height) continue;
      if (village.Contains(p->x, p->y)) continue;
      if (grid.IsOrNextTo(p->x, p->y, kRiver)) continue;
      grid.tiles.at(p->x + p->y * grid.width).terrain = kLake;
    }
  return true;
}

// A random walk that turns clockwise away from tiles it has visited.
std::vector<Point> CTerrainGenStep_Lakes::Shape(const unsigned &x, const unsigned &y, const unsigned &steps) {
  std::vector<Point> tiles;
  bool visited[100][100];
  memset(visited, 0, sizeof visited);
  int px = 50, py = 50;
  visited[px][py] = true;
  tiles.push_back(Point(x, y));
  for (unsigned i = 0; i < steps; ++i) {
    unsigned d = random->Next();
    int nx, ny;
    for (int k = 0; k < 8; ++k, ++d) {
      nx = px + g_around[d & 7].x;
      ny = py + g_around[d & 7].y;
      if (!visited[nx][ny]) break;
    }
    px = nx;
    py = ny;
    visited[px][py] = true;
    tiles.push_back(Point(px + x - 50, py + y - 50));
  }
  return tiles;
}

static inline float Distance(const Point &p, int x, int y) {
  int dx = p.x - x, dy = p.y - y;
  return Sqrt((float)(dx * dx + dy * dy));
}

bool CTerrainGenStep_Snow::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  Point centres[4];
  centres[0].x = (10 + random->Below(grid.width / 2 - 10)) * random->Side();
  centres[0].y = (10 + random->Below(grid.height / 2 - 10)) * random->Side();
  centres[0].x += village.x;
  centres[0].y += village.y;
  for (int i = 1; i < 4; ++i) {
    centres[i].x = centres[0].x + (random->Next() % 3u + 1) * random->Side();
    centres[i].y = centres[0].y + (random->Next() % 3u + 1) * random->Side();
  }
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      if (village.Contains(x, y)) continue;
      if (grid.IsOrNextTo(x, y, kRiver)) continue;
      for (int i = 0; i < 4; ++i) {
        if (Distance(centres[i], x, y) <= 3.f) {
          grid.At(x, y).terrain = kSnow;
          break;
        }
      }
    }
  return true;
}

bool CTerrainGenStep_Edges::Run(TerrainGrid &grid, const Rect &, unsigned) {
  for (unsigned x = 0; x < grid.width; ++x) {
    TerrainTile &edge = grid.At(x, 0u);
    TerrainTile &next = grid.At(x, 1u);
    edge.terrain = kEdge;
    edge.SetGround(next.Ground());
    edge.fixed = true;
    if (next.terrain == kRiver && (next.picture == 0 || next.picture == 3 || next.picture == 6)) edge.picture = 2;
    else if (next.Terrain() == kMountain || next.Terrain() == kVolcano) edge.picture = 1;
    else edge.picture = 0;
  }
  for (unsigned x = 0; x < grid.width; ++x) {
    TerrainTile &edge = grid.At(x, grid.height - 1);
    TerrainTile &next = grid.At(x, grid.height - 2);
    edge.terrain = kEdge;
    edge.SetGround(next.Ground());
    edge.fixed = true;
    if (next.terrain == kRiver && (next.picture == 0 || next.picture == 2 || next.picture == 5)) edge.picture = 4;
    else edge.picture = 3;
  }
  return true;
}

inline int VillageDistance(const Rect &v, const unsigned &x, const unsigned &y) {
  if (v.Contains(x, y)) return 0;
  int dx = abs((int)(x - v.x)) - ((int)x >= v.x ? v.w - 1 : 0);
  int dy = abs((int)(y - v.y)) - ((int)y >= v.y ? v.h - 1 : 0);
  return dx > dy ? dx : dy;
}
bool CTerrainGenStep_Difficulty::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      TerrainTile &tile = grid.At(x, y);
      // Unused, but the original looks it up too.
      const CTerrainDefinition *definition = definitions->Get(tile.Terrain());
      int distance = VillageDistance(village, x, y);
      unsigned difficulty = 0;
      if (distance != 0) {
        size_t n = definitions->difficulty.size();
        size_t i = unsigned(distance - 1);
        difficulty = definitions->difficulty[i < n ? i : n - 1];
      }
      float scale = std::max(difficulty * 0.1f, 1.f);
      TileRolls rolls;
      rolls.offset = roundf(roundf(scale * ((float)random->Unit() * 2.f - 1.f)) * 1000.f) / 1000.f;
      if (distance == 1) rolls.offset = 0;
      rolls.order = (float)random->Unit() * (difficulty > 4 ? 1.f : 0.5f);
      tile.difficulty = difficulty;
      tile.rolls = rolls;
    }
  // The starting tile, right of the village's top row.
  TerrainTile &start = grid.At(village.x + village.w, (unsigned)village.y);
  start.terrain = kGrass;
  start.rolls.offset = 0;
  start.rolls.order = -1.f;
  const CTerrainDefinition *grass = definitions->Get(kGrass);
  if (grass) {
    start.SetGround(grass->ground);
    for (unsigned i = 0; i < grass->tracks.size(); ++i)
      if (grass->tracks[i].name == "Grass1Def") {
        start.rolls.order = (float)i / grass->tracks.size();
        break;
      }
  }
  return true;
}

bool CTerrainGenStep_VariantHints::Run(TerrainGrid &grid, const Rect &, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      TerrainTile &tile = grid.At(x, y);
      tile.hint = random->Next() & 0xff;
    }
  return true;
}

// Rolls the ring of tiles around the village again where the terrain is too hard to start next to.
bool CTerrainGenStep_Corrections::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  static const int kEasy[5] = {kGrass, kForest, kHeavyForest, kMountain, kGrass};
  Point pos(village.x - 1, village.y - 1);
  unsigned sides[2] = {unsigned(village.w + 2), unsigned(village.h + 2)};
  Point steps[4] = {Point(1, 0), Point(0, 1), Point(-1, 0), Point(0, -1)};
  size_t i = 0;
  unsigned side = 0;
  for (; i < 4; ++i) {
    for (unsigned j = 0; j < sides[side]; ++j) {
      TerrainTile &tile = grid.At(pos.x, (unsigned)pos.y);
      const CTerrainDefinition *definition = definitions->Get(tile.Terrain());
      if (definition && (definition->levelModifier != 0 || tile.Terrain() == kHills || tile.Terrain() == kRiver ||
                         tile.Terrain() == kLake))
        tile.terrain = kEasy[random->Next() % 5u];
      if (j < sides[side] - 1) {
        pos.x += steps[i].x;
        pos.y += steps[i].y;
      }
    }
    side = (side + 1) % 2;
  }
  return true;
}

bool CTerrainGenStep_GroundTypes::Run(TerrainGrid &grid, const Rect &, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      TerrainTile &tile = grid.At(x, y);
      const CTerrainDefinition *definition = definitions->Get(tile.Terrain());
      if (definition) tile.SetGround(definition->ground);
    }
  return true;
}

inline bool IsFree(const TerrainTile &tile, const Rect &village, const unsigned &x, const unsigned &y) {
  switch (tile.Terrain()) {
    case kRiver:
    case kLake:
    case kEdge:
      return false;
  }
  if (tile.Special() != -1 || tile.chest != 0) return false;
  return !village.Contains(x, y);
}

std::vector<std::vector<Point> > TerrainGrid::TilesByTerrain() const {
  std::vector<std::vector<Point> > lists;
  lists.resize(kNoTerrain);
  int x = 0, y = 0;
  for (std::vector<TerrainTile>::const_iterator tile = tiles.begin(); tile != tiles.end(); ++tile) {
    if (tile->Terrain() != -1) lists[tile->Terrain()].push_back(Point(x, y));
    if (++x == width) {
      x = 0;
      ++y;
    }
  }
  return lists;
}

template <class T> inline void Shuffle(std::vector<T> &list, const boost::shared_ptr<CRndm> &random) {
  for (unsigned i = 0; i < list.size(); ++i) std::swap(list[random->Below(list.size())], list[i]);
}

static inline bool Fits(TerrainGrid &grid, const Rect &village, const Point &at, const CVec2 &size) {
  bool fits = true;
  if (size.x > 1 || size.y > 1)
    for (int j = 0; j < size.y; ++j) {
      for (int i = 0; i < size.x; ++i) {
        unsigned x = at.x + i, y = at.y + j;
        if ((int)x >= (int)grid.width || (int)y >= (int)grid.height) return false;
        const TerrainTile &tile = grid.At(x, y);
        switch (tile.Terrain()) {
          case kRiver:
          case kLake:
          case kEdge:
            return false;
        }
        if (tile.Special() != -1 || tile.chest != 0) return false;
        fits &= !village.Contains(x, y);
        if (!fits) break;
      }
      if (!fits) return false;
    }
  return fits;
}

// Scans the distances first..last, from start and around, for a tile where the special fits. If
// there is none, takes the nearest tile further away than first.
bool CTerrainGenStep_Specials::Place(TerrainGrid &grid, const Rect &village, const int &special,
                                     std::vector<Point> &tiles, const unsigned &start, const unsigned &first,
                                     const unsigned &last, const CVec2 &size) {
  Shuffle(tiles, random);
  unsigned range = last - first;
  unsigned from = start;
  while (from < first) from += range;
  while (from > last) from -= range;
  unsigned nearest = 0;
  Point nearestAt;
  for (unsigned d = from; d < from + range; ++d) {
    unsigned wanted = d > last ? d - range : d;
    for (std::vector<Point>::iterator p = tiles.begin(); p != tiles.end(); ++p) {
      TerrainTile &tile = grid.At((unsigned)p->x, (unsigned)p->y);
      if (tile.Special() != -1) continue;
      unsigned distance = VillageDistance(village, p->x, p->y);
      if (distance > first && (nearest == 0 || distance < nearest)) {
        nearest = distance;
        nearestAt = *p;
      }
      if (distance == wanted && Fits(grid, village, *p, size)) {
        tile.SetSpecial(special);
        return true;
      }
    }
  }
  if (nearest == 0) return false;
  grid.At((unsigned)nearestAt.x, (unsigned)nearestAt.y).SetSpecial(special);
  return true;
}

bool CTerrainGenStep_Specials::Run(TerrainGrid &grid, const Rect &village, unsigned city) {
  std::vector<std::vector<Point> > lists = grid.TilesByTerrain();
  std::vector<SpecialRequest> requests;
  requests.push_back(SpecialRequest(kWattleTrees, &lists[kForest], 3, 20, 1, 1));
  requests.push_back(SpecialRequest(kTranquilGlade, &lists[kHeavyForest], 3, 20, 1, 1));
  requests.push_back(SpecialRequest(kGlacier, &lists[kSnow], 3, 20, 1, 1));
  requests.push_back(SpecialRequest(kShipwreck, &lists[kLake], 3, 20, 1, 1));
  requests.push_back(SpecialRequest(kPhaseCrystal, &lists[kVolcano], 7, 20, 1, 2));
  requests.push_back(SpecialRequest(kStickySapPlant, &lists[kJungle], 3, 20, 1, 1));
  requests.push_back(SpecialRequest(kConsecratedGround, &lists[kJungle], 6, 20, 3, 3));
  requests.push_back(SpecialRequest(kMoabGraveyard, &lists[kDesert], 5, 20, 1, 1));
  requests.push_back(SpecialRequest(kCaves, &lists[kMountain], 3, 20, 1, 1));
  requests.push_back(SpecialRequest(kHeliCrash, &lists[kHills], 4, 5, 1, 1));
  requests.push_back(SpecialRequest(kBloonchipperBlueprint, &lists[kMountain], 4, 5, 1, 1));
  requests.push_back(SpecialRequest(kSubmarineAlliance, &lists[kLake], 4, 5, 1, 1));
  requests.push_back(SpecialRequest(kEngineerRescue, &lists[kHeavyForest], 4, 5, 1, 1));
  if (city > 1) requests.push_back(SpecialRequest(kEventMission, &lists[kGrass], 3, 4, 1, 1));

  std::vector<SpecialRequest *> order;
  for (std::vector<SpecialRequest>::iterator r = requests.begin(); r != requests.end(); ++r) {
    const CTerrainDefinition *definition = definitions->GetSpecial(r->special);
    if (definition)
      for (int i = 0; i < definition->perMap; ++i) order.push_back(&*r);
  }
  Shuffle(order, random);
  float start = 3;
  for (std::vector<SpecialRequest *>::iterator it = order.begin(); it != order.end(); ++it) {
    SpecialRequest *r = *it;
    start += 0.5f;
    if (!Place(grid, village, r->special, *r->tiles, start, r->distance.x, r->distance.y, r->size)) return false;
  }
  return true;
}

bool CTerrainGenStep_Treasure::Run(TerrainGrid &grid, const Rect &village, unsigned) {
  std::vector<std::pair<int, int> > chests = items->chests;
  const int end = village.y - 1;
  for (int d = chests[chests.size() - 1].first; d < end; ++d) chests.push_back(std::pair<int, int>(d, 2));
  for (size_t i = 0; i < chests.size(); ++i) {
    const std::pair<int, int> &chest = chests[i];
    int d = chest.first;
    long tries = 0;
    for (;;) {
      int row, column;
      if (random->Unit() < 0.5) {
        column = random->Unit() < 0.5 ? village.x - d : village.x + village.w + d - 1;
        row = village.y - d + (int)(random->Unit() * (village.h + 2 * d));
      } else {
        row = random->Unit() < 0.5 ? village.y - d : village.y + village.h + d - 1;
        column = village.x - d + (int)(random->Unit() * (village.w + 2 * d));
      }
      CVec2 pos;
      pos.y = row;
      pos.x = column;
      unsigned x = pos.x, y = pos.y;
      TerrainTile &tile = grid.At(x, y);
      if (IsFree(tile, village, x, y)) {
        tile.chest = chest.second;
        break;
      }
      if ((int)++tries >= 500) return false;
    }
  }
  // The columns left and right of the last ring.
  int last = chests[chests.size() - 1].first;
  int left = village.x - last - 1, right = last + village.x + village.w + 1;
  int count = (int)grid.width - right > left - 1 ? left - 1 : (int)grid.width - right;
  for (int i = 0; i < count; ++i) {
    int column = random->Unit() < 0.5 ? left - i : right + i;
    long tries = 0;
    bool placed = false;
    while (!placed) {
      CVec2 pos(column, (int)random->Below(grid.height - 2));
      unsigned x = pos.x, y = pos.y;
      TerrainTile &tile = grid.At(x, y);
      if (IsFree(tile, village, x, y)) {
        tile.chest = 2;
        placed = true;
      } else if ((int)++tries >= 500) {
        return false;
      }
    }
  }
  return true;
}

inline void PickPicture(TerrainTile &tile, const CTerrainDefinition *definition, CRndm *random) {
  if (!definition) return;
  int n = definition->pictures.size();
  if (n > 0) tile.picture = random->Below(n);
  tile.fixed = true;
}

bool CTerrainGenStep_Beautify::Run(TerrainGrid &grid, const Rect &, unsigned) {
  for (unsigned y = 0; y < grid.height; ++y)
    for (unsigned x = 0; x < grid.width; ++x) {
      TerrainTile &tile = grid.At(x, y);
      int terrain = tile.Terrain(), special = tile.Special();
      if (special != -1) {
        PickPicture(tile, definitions->GetSpecial(special), random.get());
        continue;
      }
      switch (terrain) {
        case kRiver:
        case kEdge:
          continue;
        case kGrass:
        case kSnow:
        case kDesert:
        case kLake:
          if (random->Unit() < 0.7f) break;
          continue;
      }
      PickPicture(tile, definitions->Get(terrain), random.get());
    }
  return true;
}

// Runs the steps in order. False means that a step gave up and the caller has to start
// again with another seed.
bool CTerrainGenerator::Generate(TerrainGrid &grid, const Rect &village, const unsigned &seed, unsigned city) {
  boost::scoped_ptr<TerrainSeeds> seeds(new TerrainSeeds(seed));
  PerlinPtr noise = boost::make_shared<Perlin>(3, seeds->Noise(), 0.5);
  noise->SetScale(7, 7);
  grid.seed = seeds->City();
  std::vector<boost::shared_ptr<ITerrainGenStep> > steps;
  steps.push_back(boost::make_shared<CTerrainGenStep_Grass>());
  steps.push_back(boost::make_shared<CTerrainGenStep_River>(seeds->River()));
  steps.push_back(boost::make_shared<CTerrainGenStep_Forest>(seeds->Forest()));
  steps.push_back(boost::make_shared<CTerrainGenStep_Hills>(noise));
  steps.push_back(boost::make_shared<CTerrainGenStep_Jungle>(seeds->Jungle()));
  steps.push_back(boost::make_shared<CTerrainGenStep_Lakes>(noise, seeds->Lakes()));
  steps.push_back(boost::make_shared<CTerrainGenStep_Desert>(noise, seeds->Desert()));
  steps.push_back(boost::make_shared<CTerrainGenStep_Snow>(seeds->Snow()));
  steps.push_back(boost::make_shared<CTerrainGenStep_Corrections>(seeds->Corrections(), definitions));
  steps.push_back(boost::make_shared<CTerrainGenStep_GroundTypes>(definitions));
  steps.push_back(boost::make_shared<CTerrainGenStep_Edges>(definitions));
  steps.push_back(boost::make_shared<CTerrainGenStep_Difficulty>(seeds->Difficulty(), definitions));
  steps.push_back(boost::make_shared<CTerrainGenStep_VariantHints>(seeds->VariantHints()));
  steps.push_back(boost::make_shared<CTerrainGenStep_Specials>(seeds->Specials(), definitions));
  steps.push_back(boost::make_shared<CTerrainGenStep_Treasure>(seeds->Treasure(), items));
  steps.push_back(boost::make_shared<CTerrainGenStep_Beautify>(seeds->Beautify(), definitions));
  for (std::vector<boost::shared_ptr<ITerrainGenStep> >::iterator it = steps.begin(); it != steps.end(); ++it)
    if (!(*it)->Run(grid, village, city)) return false;
  return true;
}
