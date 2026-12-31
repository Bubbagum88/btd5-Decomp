// The UDP side of the transport. A connection that we open has a socket of its own, the ones that come in share the one of their
// listener and are told apart by their address. One that stays silent for two checks (30 s each) is dropped.
// MATCH 0x86eff4 _ZN9Transport6Method13UDP_BoostAsio20_Connect_ReceiveFromEPNS1_15SConnectionDataERKN5boost6system10error_codeEm
// MATCH 0x86f2dc _ZN12_GLOBAL__N_17CleanupEPN9Transport6Method13UDP_BoostAsio15SConnectionDataE
// MATCH 0x86f588 _ZN12_GLOBAL__N_118BufferReceivedDataEPN9Transport6Method13UDP_BoostAsio15SConnectionDataEPhm
// MATCH 0x86f6ac _ZN9Transport6Method13UDP_BoostAsio16_Connect_ResolveEPNS1_12SResolveDataEN5boost8functionIFvRKNS_5ErrorERKNS_10ConnectionEEEEmRKNS4_6system10error_codeENS4_4asio2ip23basic_resolver_iteratorINSJ_3udpEEE
// MATCH 0x86fc24 _ZN9Transport6Method13UDP_BoostAsio12SResolveData7ReleaseEv
// MATCH 0x86fd38 _ZN9Transport6Method13UDP_BoostAsio19_Listen_ReceiveFromEPNS1_13SListenerDataERKN5boost6system10error_codeEm
// MATCH 0x8705b4 _ZN12_GLOBAL__N_17CleanupEPN9Transport6Method13UDP_BoostAsio13SListenerDataE
// MATCH 0x8706bc _ZN9Transport6Method13UDP_BoostAsio15_Listen_ResolveEPNS1_12SResolveDataEN5boost8functionIFvRKNS_5ErrorERKNS_8ListenerEEEENS5_IFvS8_SB_RKNS_10ConnectionERK12SNetworkHostEEEmRKNS4_6system10error_codeENS4_4asio2ip23basic_resolver_iteratorINSR_3udpEEE
// MATCH 0x870a44 _ZN9Transport6Method13UDP_BoostAsio13_Write_SendToERKNS_10ConnectionEPNS1_10SWriteDataERKN5boost6system10error_codeEm
// MATCH 0x870c6c _ZN9Transport6Method13UDP_BoostAsio6_TimerEPNS1_10STimerDataE
// MATCH 0x870dc8 _ZN9Transport6Method13UDP_BoostAsioC2EPPNS_6SharedE
// MATCH 0x870f64 _ZN9Transport6Method13UDP_BoostAsio17_CheckConnectionsERKN5boost6system10error_codeEi
// MATCH 0x8711e4 _ZNSt6__ndk16vectorIPN9Transport6Method13UDP_BoostAsio15SConnectionDataENS_9allocatorIS5_EEED2Ev
// MATCH 0x8711fc _ZN9Transport6Method13UDP_BoostAsioD2Ev
// MATCH 0x871310 _ZN9Transport6Method13UDP_BoostAsioD0Ev
// MATCH 0x871328 _ZN9Transport6Method13UDP_BoostAsio3RunEv
// MATCH 0x8713d4 _ZN9Transport6Method13UDP_BoostAsio4StopEv
// MATCH 0x871414 _ZN9Transport6Method13UDP_BoostAsio12CreateHandleEv
// MATCH 0x8714f8 _ZN9Transport6Method13UDP_BoostAsio20CreateListenerHandleEv
// MATCH 0x8715dc _ZN9Transport6Method13UDP_BoostAsio17CreateTimerHandleEv
// MATCH 0x8716c0 _ZN9Transport6Method13UDP_BoostAsio7ConnectEmRK12SNetworkHostN5boost8functionIFvRKNS_5ErrorERKNS_10ConnectionEEEE
// MATCH 0x871b90 _ZN5boost4asio2ip14basic_resolverINS1_3udpENS1_16resolver_serviceIS3_EEE13async_resolveINS_3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNSE_12SResolveDataENS_8functionIFvRKNSC_5ErrorERKNSC_10ConnectionEEEEmRKNS_6system10error_codeENS1_23basic_resolver_iteratorIS3_EEEENS8_5list6INS8_5valueIPSE_EENSY_ISG_EENSY_ISP_EENSY_ImEENS_3argILi1EEENS14_ILi2EEEEEEEEENS0_12async_resultINS0_12handler_typeIT_FvSR_SV_EE4typeEE4typeERKNS1_20basic_resolver_queryIS3_EEOS1B_
// MATCH 0x871c68 _ZN5boost4bindIvN9Transport6Method13UDP_BoostAsioEPNS3_12SResolveDataENS_8functionIFvRKNS1_5ErrorERKNS1_10ConnectionEEEEmRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINSK_3udpEEEPS3_S5_SE_mNS_3argILi1EEENSP_ILi2EEEEENS_3_bi6bind_tIT_NS_4_mfi3mf5ISU_T0_T1_T2_T3_T4_T5_EENSS_9list_av_6IT6_T7_T8_T9_T10_T11_E4typeEEEMSX_FSU_SY_SZ_S10_S11_S12_ES15_S16_S17_S18_S19_S1A_
// MATCH 0x871eb4 _ZN5boost3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNS6_12SResolveDataENS_8functionIFvRKNS4_5ErrorERKNS4_10ConnectionEEEEmRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINSN_3udpEEEEENS0_5list6INS0_5valueIPS6_EENST_IS8_EENST_ISH_EENST_ImEENS_3argILi1EEENSZ_ILi2EEEEEED2Ev
// MATCH 0x871ef4 _ZN9Transport6Method13UDP_BoostAsio16DeleteConnectionERKNS_10ConnectionE
// MATCH 0x872020 _ZN5boost4asio12basic_socketINS0_2ip3udpENS0_23datagram_socket_serviceIS3_EEE5closeEv
// MATCH 0x872104 _ZN9Transport6Method13UDP_BoostAsio6ListenERK12SNetworkHostN5boost8functionIFvRKNS_5ErrorERKNS_8ListenerEEEENS6_IFvS9_SC_RKNS_10ConnectionES4_EEE
// MATCH 0x872648 _ZN5boost4bindIvN9Transport6Method13UDP_BoostAsioEPNS3_12SResolveDataENS_8functionIFvRKNS1_5ErrorERKNS1_8ListenerEEEENS6_IFvS9_SC_RKNS1_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINSS_3udpEEEPS3_S5_SE_SM_mNS_3argILi1EEENSX_ILi2EEEEENS_3_bi6bind_tIT_NS_4_mfi3mf6IS12_T0_T1_T2_T3_T4_T5_T6_EENS10_9list_av_7IT7_T8_T9_T10_T11_T12_T13_E4typeEEEMS15_FS12_S16_S17_S18_S19_S1A_S1B_ES1E_S1F_S1G_S1H_S1I_S1J_S1K_
// MATCH 0x872858 _ZN5boost3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNS6_12SResolveDataENS_8functionIFvRKNS4_5ErrorERKNS4_8ListenerEEEENS9_IFvSC_SF_RKNS4_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINSV_3udpEEEEENS0_5list7INS0_5valueIPS6_EENS11_IS8_EENS11_ISH_EENS11_ISP_EENS11_ImEENS_3argILi1EEENS18_ILi2EEEEEED2Ev
// MATCH 0x8728c8 _ZN9Transport6Method13UDP_BoostAsio14DeleteListenerERKNS_8ListenerE
// MATCH 0x8729a4 _ZN9Transport6Method13UDP_BoostAsio4ReadERKNS_10ConnectionER11CRingBufferIhLm65535EEN5boost8functionIFvRKNS_5ErrorES4_EEE
// MATCH 0x872aa0 _ZN9Transport6Method13UDP_BoostAsio5WriteERKNS_10ConnectionER11CRingBufferINSt6__ndk16vectorIhNS6_9allocatorIhEEEELm1024EEN5boost8functionIFvRKNS_5ErrorES4_jEEE
// MATCH 0x872e5c _ZN9Transport6Method13UDP_BoostAsio10StartTimerEdRKN5boost8functionIFvvEEE
// MATCH 0x872ffc _ZN9Transport6Method13UDP_BoostAsio9StopTimerERNS_5TimerE
// MATCH 0x8730bc _ZN9Transport6Method13UDP_BoostAsio9IsRunningERKNS_5TimerE
// MATCH 0x8730dc _ZN9Transport6Method13UDP_BoostAsio8GetStatsERKNS_10ConnectionE
// MATCH 0x873230 _ZN9Transport6Method13UDP_BoostAsio8GetStatsERKNS_8ListenerE
// MATCH 0x873424 __cxx_global_var_init.25
// MATCH 0x873440 __cxx_global_var_init.27
// MATCH 0x87345c _ZN5boost4asio15basic_io_objectINS0_23datagram_socket_serviceINS0_2ip3udpEEELb1EED2Ev
// MATCH 0x8734d0 _ZNSt6__ndk16__treeINS_12__value_typeIN5boost4asio2ip14basic_endpointINS4_3udpEEEPN9Transport6Method13UDP_BoostAsio15SConnectionDataEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS_9allocatorISD_EEE7destroyEPNS_11__tree_nodeISD_PvEE
// MATCH 0x87350c _ZN5boost3_bi8storage3INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_10ConnectionEEEEEEED2Ev
// MATCH 0x87354c _ZN5boost3_bi8storage4INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEENS2_INSB_IFvSE_SH_RKNS3_10ConnectionERK12SNetworkHostEEEEEED2Ev
// MATCH 0x8735bc _ZN5boost3_bi8storage3INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEEED2Ev
// MATCH 0x8735fc _ZN5boost4asio2ip6detailltERKNS2_8endpointES5_
// MATCH 0x873810 _ZN5boost4asio6detail23reactive_socket_serviceINS0_2ip3udpEE18async_receive_fromINS0_17mutable_buffers_1ENS_3_bi6bind_tIvNS_4_mfi3mf3IvN9Transport6Method13UDP_BoostAsioEPNSE_15SConnectionDataERKNS_6system10error_codeEmEENS8_5list4INS8_5valueIPSE_EENSN_ISG_EENS_3argILi1EEENSR_ILi2EEEEEEEEEvRNS5_19implementation_typeERKT_RNS3_14basic_endpointIS4_EEiRT0_
// MATCH 0x873934 _ZN5boost4asio6detail27reactive_socket_recvfrom_opINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEENS_3_bi6bind_tIvNS_4_mfi3mf3IvN9Transport6Method13UDP_BoostAsioEPNSE_15SConnectionDataERKNS_6system10error_codeEmEENS8_5list4INS8_5valueIPSE_EENSN_ISG_EENS_3argILi1EEENSR_ILi2EEEEEEEE3ptrD2Ev
// MATCH 0x8739a4 _ZN5boost4asio6detail27reactive_socket_recvfrom_opINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEENS_3_bi6bind_tIvNS_4_mfi3mf3IvN9Transport6Method13UDP_BoostAsioEPNSE_15SConnectionDataERKNS_6system10error_codeEmEENS8_5list4INS8_5valueIPSE_EENSN_ISG_EENS_3argILi1EEENSR_ILi2EEEEEEEE11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationESK_m
// MATCH 0x873af4 _ZN5boost4asio6detail32reactive_socket_recvfrom_op_baseINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEEE10do_performEPNS1_10reactor_opE
// MATCH 0x873bd0 _ZN5boost4asio6detail10socket_ops21non_blocking_recvfromEiP5iovecmiP8sockaddrPmRNS_6system10error_codeERm
// MATCH 0x873d1c _ZN5boost4asio12basic_socketINS0_2ip3udpENS0_23datagram_socket_serviceIS3_EEEC2ERNS0_10io_serviceERKNS2_14basic_endpointIS3_EE
// MATCH 0x873f18 _ZN5boost4asio6detail16service_registry6createINS0_23datagram_socket_serviceINS0_2ip3udpEEEEEPNS0_10io_service7serviceERS8_
// MATCH 0x873fa0 _ZN5boost4asio23datagram_socket_serviceINS0_2ip3udpEED0Ev
// MATCH 0x873fa4 _ZN5boost4asio23datagram_socket_serviceINS0_2ip3udpEE16shutdown_serviceEv
// MATCH 0x873fa8 _ZN5boost4asio2ip20basic_resolver_queryINS1_3udpEED2Ev
// MATCH 0x873fdc _ZNSt6__ndk16__treeINS_12__value_typeIN5boost4asio2ip14basic_endpointINS4_3udpEEEPN9Transport6Method13UDP_BoostAsio15SConnectionDataEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS_9allocatorISD_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSP_IJEEEEEENS_4pairINS_15__tree_iteratorISD_PNS_11__tree_nodeISD_PvEElEEbEERKT_DpOT0_
// MATCH 0x874104 _ZN5boost4asio6detail23reactive_socket_serviceINS0_2ip3udpEE18async_receive_fromINS0_17mutable_buffers_1ENS_3_bi6bind_tIvNS_4_mfi3mf3IvN9Transport6Method13UDP_BoostAsioEPNSE_13SListenerDataERKNS_6system10error_codeEmEENS8_5list4INS8_5valueIPSE_EENSN_ISG_EENS_3argILi1EEENSR_ILi2EEEEEEEEEvRNS5_19implementation_typeERKT_RNS3_14basic_endpointIS4_EEiRT0_
// MATCH 0x874228 _ZN5boost4asio6detail27reactive_socket_recvfrom_opINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEENS_3_bi6bind_tIvNS_4_mfi3mf3IvN9Transport6Method13UDP_BoostAsioEPNSE_13SListenerDataERKNS_6system10error_codeEmEENS8_5list4INS8_5valueIPSE_EENSN_ISG_EENS_3argILi1EEENSR_ILi2EEEEEEEE3ptrD2Ev
// MATCH 0x874298 _ZN5boost4asio6detail27reactive_socket_recvfrom_opINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEENS_3_bi6bind_tIvNS_4_mfi3mf3IvN9Transport6Method13UDP_BoostAsioEPNSE_13SListenerDataERKNS_6system10error_codeEmEENS8_5list4INS8_5valueIPSE_EENSN_ISG_EENS_3argILi1EEENSR_ILi2EEEEEEEE11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationESK_m
// MATCH 0x8743e8 _ZN5boost4asio6detail22deadline_timer_serviceINS0_11time_traitsINS_10posix_time5ptimeEEEE10async_waitINS_3_bi6bind_tIvNS_4_mfi3mf1IvN9Transport6Method13UDP_BoostAsioEPNSF_10STimerDataEEENS9_5list2INS9_5valueIPSF_EENSK_ISH_EEEEEEEEvRNS7_19implementation_typeERT_
// MATCH 0x8744d0 _ZN5boost4asio6detail12wait_handlerINS_3_bi6bind_tIvNS_4_mfi3mf1IvN9Transport6Method13UDP_BoostAsioEPNS9_10STimerDataEEENS3_5list2INS3_5valueIPS9_EENSE_ISB_EEEEEEE3ptrD2Ev
// MATCH 0x874540 _ZN5boost4asio6detail12wait_handlerINS_3_bi6bind_tIvNS_4_mfi3mf1IvN9Transport6Method13UDP_BoostAsioEPNS9_10STimerDataEEENS3_5list2INS3_5valueIPS9_EENSE_ISB_EEEEEEE11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationERKNS_6system10error_codeEm
// MATCH 0x874678 _ZN5boost4asio6detail22deadline_timer_serviceINS0_11time_traitsINS_10posix_time5ptimeEEEE10async_waitINS_3_bi6bind_tIvNS_4_mfi3mf2IvN9Transport6Method13UDP_BoostAsioERKNS_6system10error_codeEiEENS9_5list3INS9_5valueIPSF_EENS_3argILi1EEENSM_IiEEEEEEEEvRNS7_19implementation_typeERT_
// MATCH 0x874760 _ZN5boost4asio6detail12wait_handlerINS_3_bi6bind_tIvNS_4_mfi3mf2IvN9Transport6Method13UDP_BoostAsioERKNS_6system10error_codeEiEENS3_5list3INS3_5valueIPS9_EENS_3argILi1EEENSG_IiEEEEEEE3ptrD2Ev
// MATCH 0x8747d0 _ZN5boost4asio6detail12wait_handlerINS_3_bi6bind_tIvNS_4_mfi3mf2IvN9Transport6Method13UDP_BoostAsioERKNS_6system10error_codeEiEENS3_5list3INS3_5valueIPS9_EENS_3argILi1EEENSG_IiEEEEEEE11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationESD_m
// MATCH 0x87491c _ZN5boost4asio2ip16resolver_serviceINS1_3udpEE9constructERNSt6__ndk110shared_ptrIvEE
// MATCH 0x8749a4 _ZN5boost4asio6detail16service_registry6createINS0_2ip16resolver_serviceINS4_3udpEEEEEPNS0_10io_service7serviceERS8_
// MATCH 0x874a04 _ZN5boost4asio2ip16resolver_serviceINS1_3udpEED2Ev
// MATCH 0x874a18 _ZN5boost4asio2ip16resolver_serviceINS1_3udpEED0Ev
// MATCH 0x874a40 _ZN5boost4asio2ip16resolver_serviceINS1_3udpEE16shutdown_serviceEv
// MATCH 0x874a48 _ZN5boost4asio2ip16resolver_serviceINS1_3udpEE12fork_serviceENS0_10io_service10fork_eventE
// MATCH 0x874a50 _ZN5boost3_bi8storage6INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_10ConnectionEEEEEENS2_ImEENS_3argILi1EEENSM_ILi2EEEEC2ES7_SA_SK_SL_SN_SO_
// MATCH 0x874bbc _ZN5boost3_bi8storage4INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_10ConnectionEEEEEENS2_ImEEEC2ES7_SA_SK_SL_
// MATCH 0x874cfc _ZN5boost4asio6detail16resolver_serviceINS0_2ip3udpEE13async_resolveINS_3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNSD_12SResolveDataENS_8functionIFvRKNSB_5ErrorERKNSB_10ConnectionEEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS7_5list6INS7_5valueIPSD_EENSX_ISF_EENSX_ISO_EENSX_ImEENS_3argILi1EEENS13_ILi2EEEEEEEEEvRNSt6__ndk110shared_ptrIvEERKNS3_20basic_resolver_queryIS4_EERT_
// MATCH 0x874e1c _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_10ConnectionEEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list6INS5_5valueIPSB_EENSV_ISD_EENSV_ISM_EENSV_ImEENS_3argILi1EEENS11_ILi2EEEEEEEEC2ENSt6__ndk18weak_ptrIvEERKNS3_20basic_resolver_queryIS4_EERNS1_15task_io_serviceERS15_
// MATCH 0x874f44 _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_10ConnectionEEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list6INS5_5valueIPSB_EENSV_ISD_EENSV_ISM_EENSV_ImEENS_3argILi1EEENS11_ILi2EEEEEEEE3ptrD2Ev
// MATCH 0x874fb8 _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_10ConnectionEEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list6INS5_5valueIPSB_EENSV_ISD_EENSV_ISM_EENSV_ImEENS_3argILi1EEENS11_ILi2EEEEEEEE11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationESQ_m
// MATCH 0x875490 _ZN5boost4asio2ip23basic_resolver_iteratorINS1_3udpEED2Ev
// MATCH 0x8754d0 _ZN5boost4asio2ip23basic_resolver_iteratorINS1_3udpEE6createEP8addrinfoRKNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEESF_
// MATCH 0x875768 _ZN5boost4asio6detail7binder2INS_3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNS9_12SResolveDataENS_8functionIFvRKNS7_5ErrorERKNS7_10ConnectionEEEEmRKNS_6system10error_codeENS0_2ip23basic_resolver_iteratorINSP_3udpEEEEENS3_5list6INS3_5valueIPS9_EENSV_ISB_EENSV_ISK_EENSV_ImEENS_3argILi1EEENS11_ILi2EEEEEEESM_SS_ED2Ev
// MATCH 0x8757ec _ZNSt6__ndk110shared_ptrINS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3udpEEENS_9allocatorIS7_EEEEE5resetISA_EENS_9enable_ifIXsr14is_convertibleIPT_PSA_EE5valueEvE4typeESF_
// MATCH 0x8758ec _ZN5boost4asio2ip20basic_resolver_entryINS1_3udpEED2Ev
// MATCH 0x875920 _ZNSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3udpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEED0Ev
// MATCH 0x875938 _ZNSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3udpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEE16__on_zero_sharedEv
// MATCH 0x8759dc _ZNKSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3udpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEE13__get_deleterERKSt9type_info
// MATCH 0x8759f8 _ZNSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3udpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEE21__on_zero_shared_weakEv
// MATCH 0x8759fc _ZNSt6__ndk16vectorIN5boost4asio2ip20basic_resolver_entryINS3_3udpEEENS_9allocatorIS6_EEE21__push_back_slow_pathIS6_EEvOT_
// MATCH 0x875c48 _ZNSt6__ndk114__split_bufferIN5boost4asio2ip20basic_resolver_entryINS3_3udpEEERNS_9allocatorIS6_EEED2Ev
// MATCH 0x875cb4 _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_10ConnectionEEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list6INS5_5valueIPSB_EENSV_ISD_EENSV_ISM_EENSV_ImEENS_3argILi1EEENS11_ILi2EEEEEEEED2Ev
// MATCH 0x875d70 _ZN5boost3_bi5list6INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_10ConnectionEEEEEENS2_ImEENS_3argILi1EEENSM_ILi2EEEEclINS_4_mfi3mf5IvS5_S9_SJ_mRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINSY_3udpEEEEENS0_7rrlist2ISW_RKS11_EEEEvNS0_4typeIvEERT_RT0_i
// MATCH 0x875ed4 _ZNK5boost4_mfi3mf5IvN9Transport6Method13UDP_BoostAsioEPNS4_12SResolveDataENS_8functionIFvRKNS2_5ErrorERKNS2_10ConnectionEEEEmRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINSL_3udpEEEEclEPS4_S6_SF_mSJ_SO_
// MATCH 0x87603c _ZN5boost3_bi5list7INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEENS2_INSB_IFvSE_SH_RKNS3_10ConnectionERK12SNetworkHostEEEEENS2_ImEENS_3argILi1EEENSV_ILi2EEEEC2ES7_SA_SK_ST_SU_SW_SX_
// MATCH 0x8761b0 _ZN5boost3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNS6_12SResolveDataENS_8functionIFvRKNS4_5ErrorERKNS4_8ListenerEEEENS9_IFvSC_SF_RKNS4_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINSV_3udpEEEEENS0_5list7INS0_5valueIPS6_EENS11_IS8_EENS11_ISH_EENS11_ISP_EENS11_ImEENS_3argILi1EEENS18_ILi2EEEEEEC2ESZ_RKS1B_
// MATCH 0x8762b4 _ZN5boost3_bi8storage7INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEENS2_INSB_IFvSE_SH_RKNS3_10ConnectionERK12SNetworkHostEEEEENS2_ImEENS_3argILi1EEENSV_ILi2EEEEC2ES7_SA_SK_ST_SU_SW_SX_
// MATCH 0x876428 _ZN5boost3_bi8storage6INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEENS2_INSB_IFvSE_SH_RKNS3_10ConnectionERK12SNetworkHostEEEEENS2_ImEENS_3argILi1EEEEC2ES7_SA_SK_ST_SU_SW_
// MATCH 0x87659c _ZN5boost3_bi8storage5INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEENS2_INSB_IFvSE_SH_RKNS3_10ConnectionERK12SNetworkHostEEEEENS2_ImEEEC2ES7_SA_SK_ST_SU_
// MATCH 0x876710 _ZN5boost3_bi8storage4INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEENS2_INSB_IFvSE_SH_RKNS3_10ConnectionERK12SNetworkHostEEEEEEC2ES7_SA_SK_ST_
// MATCH 0x8768ac _ZN5boost4asio2ip16resolver_serviceINS1_3udpEE13async_resolveINS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNSC_12SResolveDataENS_8functionIFvRKNSA_5ErrorERKNSA_8ListenerEEEENSF_IFvSI_SL_RKNSA_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS1_23basic_resolver_iteratorIS3_EEEENS6_5list7INS6_5valueIPSC_EENS14_ISE_EENS14_ISN_EENS14_ISV_EENS14_ImEENS_3argILi1EEENS1B_ILi2EEEEEEEEENS0_12async_resultINS0_12handler_typeIT_FvSX_S11_EE4typeEE4typeERNSt6__ndk110shared_ptrIvEERKNS1_20basic_resolver_queryIS3_EEOS1I_
// MATCH 0x8769e0 _ZN5boost4asio6detail16resolver_serviceINS0_2ip3udpEE13async_resolveINS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNSD_12SResolveDataENS_8functionIFvRKNSB_5ErrorERKNSB_8ListenerEEEENSG_IFvSJ_SM_RKNSB_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS7_5list7INS7_5valueIPSD_EENS15_ISF_EENS15_ISO_EENS15_ISW_EENS15_ImEENS_3argILi1EEENS1C_ILi2EEEEEEEEEvRNSt6__ndk110shared_ptrIvEERKNS3_20basic_resolver_queryIS4_EERT_
// MATCH 0x876aec _ZN5boost4asio6detail17async_result_initINS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNS9_12SResolveDataENS_8functionIFvRKNS7_5ErrorERKNS7_8ListenerEEEENSC_IFvSF_SI_RKNS7_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS0_2ip23basic_resolver_iteratorINSX_3udpEEEEENS3_5list7INS3_5valueIPS9_EENS13_ISB_EENS13_ISK_EENS13_ISS_EENS13_ImEENS_3argILi1EEENS1A_ILi2EEEEEEEFvSU_S10_EED2Ev
// MATCH 0x876b5c _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_8ListenerEEEENSE_IFvSH_SK_RKNS9_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list7INS5_5valueIPSB_EENS13_ISD_EENS13_ISM_EENS13_ISU_EENS13_ImEENS_3argILi1EEENS1A_ILi2EEEEEEEEC2ENSt6__ndk18weak_ptrIvEERKNS3_20basic_resolver_queryIS4_EERNS1_15task_io_serviceERS1E_
// MATCH 0x876cc8 _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_8ListenerEEEENSE_IFvSH_SK_RKNS9_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list7INS5_5valueIPSB_EENS13_ISD_EENS13_ISM_EENS13_ISU_EENS13_ImEENS_3argILi1EEENS1A_ILi2EEEEEEEE3ptrD2Ev
// MATCH 0x876d18 _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_8ListenerEEEENSE_IFvSH_SK_RKNS9_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list7INS5_5valueIPSB_EENS13_ISD_EENS13_ISM_EENS13_ISU_EENS13_ImEENS_3argILi1EEENS1A_ILi2EEEEEEEE11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationESY_m
// MATCH 0x877208 _ZN5boost4asio6detail7binder2INS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNS9_12SResolveDataENS_8functionIFvRKNS7_5ErrorERKNS7_8ListenerEEEENSC_IFvSF_SI_RKNS7_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS0_2ip23basic_resolver_iteratorINSX_3udpEEEEENS3_5list7INS3_5valueIPS9_EENS13_ISB_EENS13_ISK_EENS13_ISS_EENS13_ImEENS_3argILi1EEENS1A_ILi2EEEEEEESU_S10_ED2Ev
// MATCH 0x8772bc _ZN5boost4asio6detail10resolve_opINS0_2ip3udpENS_3_bi6bind_tIvNS_4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNSB_12SResolveDataENS_8functionIFvRKNS9_5ErrorERKNS9_8ListenerEEEENSE_IFvSH_SK_RKNS9_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS3_23basic_resolver_iteratorIS4_EEEENS5_5list7INS5_5valueIPSB_EENS13_ISD_EENS13_ISM_EENS13_ISU_EENS13_ImEENS_3argILi1EEENS1A_ILi2EEEEEEEED2Ev
// MATCH 0x8773a8 _ZN5boost3_bi5list7INS0_5valueIPN9Transport6Method13UDP_BoostAsioEEENS2_IPNS5_12SResolveDataEEENS2_INS_8functionIFvRKNS3_5ErrorERKNS3_8ListenerEEEEEENS2_INSB_IFvSE_SH_RKNS3_10ConnectionERK12SNetworkHostEEEEENS2_ImEENS_3argILi1EEENSV_ILi2EEEEclINS_4_mfi3mf6IvS5_S9_SJ_SS_mRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINS17_3udpEEEEENS0_7rrlist2IS15_RKS1A_EEEEvNS0_4typeIvEERT_RT0_i
// MATCH 0x8775a4 _ZNK5boost4_mfi3mf6IvN9Transport6Method13UDP_BoostAsioEPNS4_12SResolveDataENS_8functionIFvRKNS2_5ErrorERKNS2_8ListenerEEEENS7_IFvSA_SD_RKNS2_10ConnectionERK12SNetworkHostEEEmRKNS_6system10error_codeENS_4asio2ip23basic_resolver_iteratorINST_3udpEEEEclEPS4_S6_SF_SN_mSR_SW_
// MATCH 0x8777a8 _ZN5boost4asio6detail23reactive_socket_serviceINS0_2ip3udpEE13async_send_toINS0_17mutable_buffers_1ENS_3_bi6bind_tIvNS_4_mfi3mf4IvN9Transport6Method13UDP_BoostAsioERKNSC_10ConnectionEPNSE_10SWriteDataERKNS_6system10error_codeEmEENS8_5list5INS8_5valueIPSE_EENSQ_ISF_EENSQ_ISJ_EENS_3argILi1EEENSV_ILi2EEEEEEEEEvRNS5_19implementation_typeERKT_RKNS3_14basic_endpointIS4_EEiRT0_
// MATCH 0x8778e0 _ZN5boost4asio6detail25reactive_socket_sendto_opINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEENS_3_bi6bind_tIvNS_4_mfi3mf4IvN9Transport6Method13UDP_BoostAsioERKNSC_10ConnectionEPNSE_10SWriteDataERKNS_6system10error_codeEmEENS8_5list5INS8_5valueIPSE_EENSQ_ISF_EENSQ_ISJ_EENS_3argILi1EEENSV_ILi2EEEEEEEE3ptrD2Ev
// MATCH 0x877950 _ZN5boost4asio6detail25reactive_socket_sendto_opINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEENS_3_bi6bind_tIvNS_4_mfi3mf4IvN9Transport6Method13UDP_BoostAsioERKNSC_10ConnectionEPNSE_10SWriteDataERKNS_6system10error_codeEmEENS8_5list5INS8_5valueIPSE_EENSQ_ISF_EENSQ_ISJ_EENS_3argILi1EEENSV_ILi2EEEEEEEE11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationESN_m
// MATCH 0x877aac _ZN5boost4asio6detail30reactive_socket_sendto_op_baseINS0_17mutable_buffers_1ENS0_2ip14basic_endpointINS4_3udpEEEE10do_performEPNS1_10reactor_opE
// MATCH 0x877b00 _ZN5boost4asio6detail10socket_ops19non_blocking_sendtoEiPK5iovecmiPK8sockaddrmRNS_6system10error_codeERm
#include "transport_udp.h"

#include <sstream>
#include "assert_reporter.h"

#define SOURCE "Networking/Core/Transport/Methods/UDP_BoostAsio.cpp"

namespace {

typedef Transport::Method::UDP_BoostAsio tMethod;

void Cleanup(tMethod::SConnectionData *data) {
  if (--data->references == 0) {
    if (data->connections) {
      for (std::vector<tMethod::SConnectionData *>::iterator it = data->connections->begin(); it != data->connections->end();) {
        if (*it == data) {
          it = data->connections->erase(it);
        } else {
          ++it;
        }
      }
      data->connections = NULL;
    }
    if (data->isOutgoing) {
      tMethod::SOutgoing *outgoing = data->outgoing;
      if (outgoing->socket->is_open()) REPORT(0xa1, "## UDP Transport - ERROR! Socket still open when cleaning up outgoing connection %lu", data->handle);
      if (outgoing->socket) {
        delete outgoing->socket;
        outgoing->socket = NULL;
      }
      delete outgoing;
    } else {
      tMethod::SIncoming *incoming = data->incoming;
      if (incoming->listener) {
        std::map<Transport::Method::udp::endpoint, tMethod::SConnectionData *> &connections = incoming->listener->connections;
        std::map<Transport::Method::udp::endpoint, tMethod::SConnectionData *>::iterator it = connections.find(data->endpoint);
        if (it != connections.end()) connections.erase(it);
      }
      ::operator delete(incoming);                  // `delete incoming` compares it with NULL, the game doesn't
    }
    data->magic = 0;
    delete data;
  }
}
void Cleanup(tMethod::SListenerData *data) {
  if (!Transport::IsValid(data)) return;
  data->socket->close();
  if (--data->references == 0) {
    data->magic = 0;
    delete data->socket;
    data->socket = NULL;
    delete data;
  }
}
void BufferReceivedData(tMethod::SConnectionData *data, uint8_t *bytes, size_t size) {
  if (size > 0) {
    if (data->buffer) {
      data->buffer->Write(bytes, size);
      if (!data->read.empty()) {
        Transport::Connection connection = {data->handle, data};
        data->read(Transport::Error(), connection);
      }
      data->checks = 2;
    }
  } else {
    REPORT(0x151, "## UDP Transport - ERROR! Unexpected code path");
  }
}

}

namespace Transport {
namespace Method {

void UDP_BoostAsio::_Connect_ReceiveFrom(SConnectionData *data, const boost::system::error_code &error, size_t size) {
  if (!IsValid(data) || !data->isOutgoing) return;
  if (error) {
    std::string message = error.message();
    if (error != boost::asio::error::operation_aborted) {
      REPORT(0x1c3, "## UDP Transport - An error occurred receiving data on UDP socket for connection %lu (%s)", data->handle, message.c_str());
    }
    if (!data->read.empty()) {
      Connection connection = {data->handle, data};
      data->read(Error(true, message), connection);
    }
    Cleanup(data);
  } else {
    SOutgoing *outgoing = data->outgoing;
    if (data->endpoint == outgoing->sender) {
      BufferReceivedData(data, outgoing->received, size);
      outgoing->socket->async_receive_from(boost::asio::buffer(outgoing->received), outgoing->sender,
                                           boost::bind(&UDP_BoostAsio::_Connect_ReceiveFrom, this, data, _1, _2));
    }
  }
}
void UDP_BoostAsio::_Connect_Resolve(SResolveData *resolve, tConnectCallback callback, tConnectionHandle handle,
                                     const boost::system::error_code &error, udp::resolver::iterator it) {
  if (error) {
    Connection connection = {handle, NULL};
    callback(Error(true, error.message()), connection);
    return;
  }
  Shared *all = Shared::Get(shared);
  SConnectionData *data = new SConnectionData();
  data->handle = handle;
  data->isOutgoing = true;
  data->endpoint = *it;
  data->connections = &connections;
  connections.push_back(data);
  SOutgoing *outgoing = new SOutgoing();
  data->outgoing = outgoing;
  outgoing->connected = callback;
  boost::asio::io_service &service = all->service;
  outgoing->socket = new udp::socket(service, udp::endpoint(it->endpoint().protocol(), 0));
  if (outgoing->socket->is_open()) {
    data->AddReference();
    outgoing->socket->async_receive_from(boost::asio::buffer(outgoing->received), outgoing->sender,
                                         boost::bind(&UDP_BoostAsio::_Connect_ReceiveFrom, this, data, _1, _2));
    data->AddReference();
    Connection connection = {data->handle, data};
    outgoing->connected(Error(), connection);
  } else {
    Connection connection = {data->handle, data};
    data->AddReference();
    outgoing->connected(Error(true, error.message()), connection);
  }
  resolve->Release();
}
void UDP_BoostAsio::_Listen_ReceiveFrom(SListenerData *data, const boost::system::error_code &error, size_t size) {
  if (!IsValid(data)) {
    REPORT(0x264, "## UDP Transport - Invalid listener data in _Listen_ReceiveFrom callback (%s)", error.message().c_str());
    return;
  }
  SConnectionData *connection = NULL;
  std::map<udp::endpoint, SConnectionData *>::iterator it = data->connections.find(data->sender);
  if (it != data->connections.end()) connection = it->second;
  if (error) {
    Listener listener = {data->handle, data};
    Connection from;
    from.data = NULL;
    if (connection) {
      from.handle = connection->handle;
      from.data = connection;
    } else {
      from.handle = 0;
    }
    std::string message = error.message();
    if (connection) {
      if (!connection->read.empty()) connection->read(Error(true, message), from);
    } else if (!data->accepted.empty()) {
      SNetworkHost host(data->sender.address().to_string(), data->sender.port());
      data->accepted(Error(true, message), listener, from, host);
    }
    bool failed = error.value() < ENFILE || error.value() > EMFILE;
    if (failed) {
      Cleanup(data);
    } else {
      REPORT(0x2c5, "## UDP Transport - Cannot accept connection as too many files are open in system");
    }
    if (failed) return;
  } else {
    if (!connection) {
      connection = new SConnectionData();
      connection->endpoint = data->sender;
      connection->buffer = NULL;
      connection->handle = CreateHandle();
      connection->isOutgoing = false;
      connection->connections = &connections;
      connections.push_back(connection);
      connection->incoming = new SIncoming();
      connection->incoming->listener = data;
      data->AddReference();
      data->connections[connection->endpoint] = connection;
      Listener listener = {data->handle, data};
      connection->AddReference();
      Connection accepted = {connection->handle, connection};
      connection->AddReference();
      SNetworkHost host(data->sender.address().to_string(), data->sender.port());
      data->accepted(Error(), listener, accepted, host);
    }
    BufferReceivedData(connection, data->received, size);
  }
  data->socket->async_receive_from(boost::asio::buffer(data->received), data->sender,
                                   boost::bind(&UDP_BoostAsio::_Listen_ReceiveFrom, this, data, _1, _2));
}
void UDP_BoostAsio::_Listen_Resolve(SResolveData *resolve, tListenCallback listened, tAcceptCallback accepted,
                                    tConnectionHandle handle, const boost::system::error_code &error, udp::resolver::iterator it) {
  if (error) {
    Listener listener = {handle, NULL};
    listened(Error(true, error.message()), listener);
    return;
  }
  SListenerData *data = new SListenerData();
  data->AddReference();
  resolve->Release();
  data->accepted = accepted;
  data->handle = handle;
  Shared *all = Shared::Get(shared);
  data->socket = new udp::socket(all->service, *it);
  Listener listener = {handle, data};
  listened(Error(), listener);
  data->AddReference();
  data->socket->async_receive_from(boost::asio::buffer(data->received), data->sender,
                                   boost::bind(&UDP_BoostAsio::_Listen_ReceiveFrom, this, data, _1, _2));
}
void UDP_BoostAsio::_Write_SendTo(const Connection &connection, SWriteData *data, const boost::system::error_code &error, size_t size) {
  SConnectionData *target = (SConnectionData *)connection.data;
  if (IsValid(target)) {
    if (error) {
      data->written(Error(true, error.message()), connection, size);
    } else {
      data->written(Error(), connection, size);
    }
    Cleanup(target);
  }
  data->Release();
}
void UDP_BoostAsio::_Timer(STimerData *data) {
  if (!IsValid(data)) return;
  if (data->running) {
    data->callback();
    data->timer->expires_from_now(boost::posix_time::milliseconds((int)(data->seconds * 1000.0)));
    data->timer->async_wait(boost::bind(&UDP_BoostAsio::_Timer, this, data));
  } else {
    data->Release();
  }
}
UDP_BoostAsio::UDP_BoostAsio(Shared **shared) : shared(shared), timer(NULL) {
  Shared *all = Shared::Get(this->shared);
  if (!all) {
    all = new Shared();
    all->connections = 0;
    all->listeners = 0;
    all->timers = 0;
  }
  ++all->references;
  *this->shared = all;
  boost::asio::io_service &service = all->service;
  timer = new boost::asio::deadline_timer(service, boost::posix_time::milliseconds(0));
  timer->async_wait(boost::bind(&UDP_BoostAsio::_CheckConnections, this, _1, 30000));
}
void UDP_BoostAsio::_CheckConnections(const boost::system::error_code &error, int milliseconds) {
  if (error == boost::asio::error::operation_aborted) return;
  for (std::vector<SConnectionData *>::iterator it = connections.begin(); it != connections.end();) {
    SConnectionData *data = *it;
    if (--data->checks == 0) {
      data->connections = NULL;
      if (!data->read.empty()) {
        Connection connection = {data->handle, data};
        data->read(Error(true, std::string("UDP connection timed out")), connection);
      }
      it = connections.erase(it);
    } else {
      ++it;
    }
  }
  timer->expires_at(timer->expires_at() + boost::posix_time::milliseconds(milliseconds));
  timer->async_wait(boost::bind(&UDP_BoostAsio::_CheckConnections, this, _1, milliseconds));
}
UDP_BoostAsio::~UDP_BoostAsio() {
  Shared *all = Shared::Get(shared);
  if (all && --all->references == 0) {
    delete all;
    *shared = NULL;
  }
}
void UDP_BoostAsio::Run() {
  Shared::Get(shared)->service.run();
}
void UDP_BoostAsio::Stop() {
  if (timer) timer->cancel();
}
tConnectionHandle UDP_BoostAsio::CreateHandle() {
  mutex.lock();
  Shared *all = Shared::Get(shared);
  tConnectionHandle handle = all ? ++all->connections : 0;
  mutex.unlock();
  return handle;
}
tConnectionHandle UDP_BoostAsio::CreateListenerHandle() {
  mutex.lock();
  Shared *all = Shared::Get(shared);
  tConnectionHandle handle = all ? ++all->listeners : 0;
  mutex.unlock();
  return handle;
}
tConnectionHandle UDP_BoostAsio::CreateTimerHandle() {
  mutex.lock();
  Shared *all = Shared::Get(shared);
  tConnectionHandle handle = all ? ++all->timers : 0;
  mutex.unlock();
  return handle;
}
void UDP_BoostAsio::Connect(tConnectionHandle handle, const SNetworkHost &host, tConnectCallback callback) {
  SNetworkHost target = host;
  if (!target.host.empty() && target.service.empty()) target.service = target.host;
  SResolveData *data = new SResolveData();
  data->AddReference();
  data->host = target;
  std::stringstream port;
  port << target.port;
  data->query = new udp::resolver::query(target.service, port.str());
  boost::asio::io_service &service = Shared::Get(shared)->service;
  data->resolver = new udp::resolver(service);
  data->resolver->async_resolve(*data->query, boost::bind(&UDP_BoostAsio::_Connect_Resolve, this, data, callback, handle, _1, _2));
}
void UDP_BoostAsio::DeleteConnection(const Transport::Connection &connection) {
  SConnectionData *data = (SConnectionData *)connection.data;
  if (IsValid(data)) {
    if (data->isOutgoing) {
      data->outgoing->socket->close();
    } else {
      Cleanup(data);
    }
    data->buffer = NULL;
    data->read = tReadCallback();
    Cleanup(data);
  } else {
    REPORT(0x477, "## UDP Transport - ERROR! Connection data invalid");
  }
}
tConnectionHandle UDP_BoostAsio::Listen(const SNetworkHost &host, tListenCallback listened, tAcceptCallback accepted) {
  tConnectionHandle handle = CreateListenerHandle();
  SResolveData *data = new SResolveData();
  data->AddReference();
  data->host = host;
  if (!host.host.empty() && host.service.empty()) data->host.service = host.host;
  std::stringstream port;
  port << data->host.port;
  data->query = new udp::resolver::query(data->host.service, port.str());
  boost::asio::io_service &service = Shared::Get(shared)->service;
  data->resolver = new udp::resolver(service);
  data->resolver->async_resolve(*data->query, boost::bind(&UDP_BoostAsio::_Listen_Resolve, this, data, listened, accepted, handle, _1, _2));
  return handle;
}
void UDP_BoostAsio::DeleteListener(const Listener &listener) {
  SListenerData *data = (SListenerData *)listener.data;
  if (!IsValid(data)) return;
  data->accepted = tAcceptCallback();
  Cleanup(data);
}
void UDP_BoostAsio::Read(const Connection &connection, tPacketReceiveBuffer &buffer, tReadCallback callback) {
  SConnectionData *data = (SConnectionData *)connection.data;
  if (!IsValid(data)) return;
  data->read = callback;
  data->buffer = &buffer;
}
void UDP_BoostAsio::Write(const Connection &connection, tSendBuffer &packets, tWriteCallback callback) {
  SConnectionData *target = (SConnectionData *)connection.data;
  if (!IsValid(target)) return;
  SWriteData *data = new SWriteData();
  data->AddReference();
  data->written = callback;
  data->packet = std::vector<unsigned char>();
  udp::socket *socket = target->isOutgoing ? target->outgoing->socket : target->incoming->listener->socket;
  size_t position = packets.GetPosition();
  bool read = packets.Read(data->packet);
  packets.Seek(position);
  if (!read) {
    callback(Error(true, "Unable to read packet from provided send buffer"), connection, 0);
    data->Release();
    return;
  }
  target->AddReference();
  socket->async_send_to(boost::asio::buffer(data->packet), target->endpoint, boost::bind(&UDP_BoostAsio::_Write_SendTo, this, connection, data, _1, _2));
}
Timer UDP_BoostAsio::StartTimer(double seconds, const tTimerCallback &callback) {
  STimerData *data = new STimerData();
  data->AddReference();
  data->handle = CreateTimerHandle();
  data->callback = callback;
  data->seconds = seconds;
  data->running = true;
  boost::asio::io_service &service = Shared::Get(shared)->service;
  int milliseconds = (int)(data->seconds * 1000.0);
  data->timer = new boost::asio::deadline_timer(service, boost::posix_time::milliseconds(milliseconds));
  data->AddReference();
  data->timer->async_wait(boost::bind(&UDP_BoostAsio::_Timer, this, data));
  return Timer(data->handle, data);
}
void UDP_BoostAsio::StopTimer(Timer &timer) {
  STimerData *data = (STimerData *)timer.data;
  if (!data) return;
  timer.data = NULL;
  data->running = false;
  data->timer->cancel();
  data->Release();
}
bool UDP_BoostAsio::IsRunning(const Timer &timer) {
  STimerData *data = (STimerData *)timer.data;
  return data ? data->running : false;
}
std::string UDP_BoostAsio::GetStats(const Connection &connection) {
  std::stringstream stream;
  return stream.str();
}
std::string UDP_BoostAsio::GetStats(const Listener &listener) {
  std::stringstream stream;
  SListenerData *data = (SListenerData *)listener.data;
  if (data) {
    stream << "Listener " << data->handle;
    stream << " has " << data->connections.size();
    stream << " transport connections";
  } else {
    stream << "ERROR! Invalid listener data ";
    stream << "passed to GetStats() - handle was " << listener.handle;
  }
  return stream.str();
}

}
}
