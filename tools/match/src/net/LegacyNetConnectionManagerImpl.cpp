// The sockets of the old co-op code: connecting on a thread, accepting, packing and unpacking messages.
// MATCH 0x7bf188 _GLOBAL__sub_I_LegacyNetConnectionManagerImpl.cpp
// MATCH 0x7bf360 _ZN11CNetMgrImplC2Ev
// MATCH 0x7bf430 _ZNSt6__ndk16vectorIPN11CNetMgrImpl9CListenerENS_9allocatorIS3_EEED2Ev
// MATCH 0x7bf448 _ZNSt6__ndk13mapItPN5boost4asio21basic_socket_acceptorINS2_2ip3tcpENS2_23socket_acceptor_serviceIS5_EEEENS_4lessItEENS_9allocatorINS_4pairIKtS9_EEEEED2Ev
// MATCH 0x7bf450 _ZNSt6__ndk13mapImPN11CNetMgrImpl11CConnectionENS_4lessImEENS_9allocatorINS_4pairIKmS3_EEEEED2Ev
// MATCH 0x7bf458 _ZN11CNetMgrImplD2Ev
// MATCH 0x7bf584 _ZN11CNetMgrImpl16CloseConnectionsEv
// MATCH 0x7bf63c _ZN11CNetMgrImpl14CloseAcceptorsEv
// MATCH 0x7bf750 _ZN5boost4asio10io_serviceD2Ev
// MATCH 0x7bf7e0 _ZN11CNetMgrImpl7ConnectE17eRealtimeProtocol12SNetworkHostPN27CLegacyNetConnectionManager19IConnectionDelegateE
// MATCH 0x7c01e4 _ZN11CNetMgrImpl9IsAddressERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7c0258 _ZN11CNetMgrImpl13AddConnectionE17eRealtimeProtocol12SNetworkHostN27CLegacyNetConnectionManager15eConnectionTypeEPNS2_19IConnectionDelegateEPN5boost4asio19basic_stream_socketINS7_2ip3tcpENS7_21stream_socket_serviceISA_EEEE
// MATCH 0x7c0520 _ZN11CNetMgrImpl11CConnection9SetStatusEN27CLegacyNetConnectionManager17eConnectionStatusENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x7c05ac _ZN11CNetMgrImpl11CConnection9GetStatusEv
// MATCH 0x7c0610 _ZN11CNetMgrImpl11CConnection5StartEj
// MATCH 0x7c06cc _ZN11CNetMgrImpl10DisconnectEm
// MATCH 0x7c07a8 _ZN5boost4asio21basic_socket_acceptorINS0_2ip3tcpENS0_23socket_acceptor_serviceIS3_EEE4openERKS3_
// MATCH 0x7c0870 _ZN5boost4asio21basic_socket_acceptorINS0_2ip3tcpENS0_23socket_acceptor_serviceIS3_EEE10set_optionINS0_6detail13socket_option7booleanILi1ELi2EEEEEvRKT_
// MATCH 0x7c0958 _ZN5boost4asio21basic_socket_acceptorINS0_2ip3tcpENS0_23socket_acceptor_serviceIS3_EEE12non_blockingEb
// MATCH 0x7c0a58 _ZN5boost4asio21basic_socket_acceptorINS0_2ip3tcpENS0_23socket_acceptor_serviceIS3_EEE4bindERKNS2_14basic_endpointIS3_EE
// MATCH 0x7c0b54 _ZN5boost4asio21basic_socket_acceptorINS0_2ip3tcpENS0_23socket_acceptor_serviceIS3_EEE6listenEi
// MATCH 0x7c0d48 _ZN11CNetMgrImpl21SetConnectionDelegateEmPN27CLegacyNetConnectionManager19IConnectionDelegateE
// MATCH 0x7c0e58 _ZN11CNetMgrImpl7GetHostEm
// MATCH 0x7c0f04 _ZN11CNetMgrImpl14GetCloseReasonERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEm
// NEAR  0x7c0c34 _ZN11CNetMgrImpl4SendEPN27CLegacyNetConnectionManager19IConnectionDelegateEmRK15CNetworkMessage
// MATCH 0x7c0f80 _ZN11CNetMgrImpl6UpdateERKf
// MATCH 0x7c13a4 _ZN11CNetMgrImpl9CListener5CloseEv
// MATCH 0x7c1430 _ZN11CNetMgrImpl9CListener6AcceptEv
// MATCH 0x7c1a00 _ZN11CNetMgrImpl11CConnection5CloseEv
// MATCH 0x7c1cf8 _ZN11CNetMgrImpl11CConnectionD2Ev
// NEAR  0x7c1e88 _ZN11CNetMgrImpl11CConnection7ReceiveEv
// MATCH 0x7c27a4 _ZN11CNetMgrImpl11CConnection11SendWaitingERKf
// MATCH 0x7c29ac _ZN11CNetMgrImpl14RemoveDelegateEPN27CLegacyNetConnectionManager19IConnectionDelegateE
// MATCH 0x7c2b5c _ZN5boost4asio12basic_socketINS0_2ip3tcpENS0_21stream_socket_serviceIS3_EEE5closeEv
// MATCH 0x7c2c40 _ZN11CNetMgrImpl11CConnectionC2E17eRealtimeProtocol
// MATCH 0x7c2e0c _ZN5boost4asio21basic_socket_acceptorINS0_2ip3tcpENS0_23socket_acceptor_serviceIS3_EEE5closeEv
// MATCH 0x7c2ef0 _ZN11CNetMgrImpl11CConnection3RunEmj
// MATCH 0x7c3c50 _ZN5boost6threadC2INS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS2_5list3INS2_5valueIPS7_EENSA_ImEENSA_IjEEEEEEEEOT_
// MATCH 0x7c3d7c _ZL9LogPacketmPKhm
// MATCH 0x7c41c0 _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEC2EPKcm
// MATCH 0x7c4254 _ZNSt6__ndk16vectorIhNS_9allocatorIhEEE6resizeEm
// MATCH 0x7c4370 _ZNSt6__ndk14listINS_6vectorIhNS_9allocatorIhEEEENS2_IS4_EEE9push_backERKS4_
// MATCH 0x7c4430 _ZN11CNetMgrImpl11CConnection8SendDataERNSt6__ndk16vectorIhNS1_9allocatorIhEEEE
// MATCH 0x7c4644 _ZN5boost4asio5writeINS0_19basic_stream_socketINS0_2ip3tcpENS0_21stream_socket_serviceIS4_EEEENS0_17mutable_buffers_1ENS0_6detail14transfer_all_tEEEmRT_RKT0_T1_RNS_6system10error_codeE
// MATCH 0x7c483c _ZN5boost4asio2ip14basic_resolverINS1_3tcpENS1_16resolver_serviceIS3_EEE7resolveERKNS1_20basic_resolver_queryIS3_EE
// MATCH 0x7c4910 _ZN5boost4asio2ip23basic_resolver_iteratorINS1_3tcpEED2Ev
// MATCH 0x7c4950 _ZN5boost4asio12basic_socketINS0_2ip3tcpENS0_21stream_socket_serviceIS3_EEE4openERKS3_
// MATCH 0x7c4a18 _ZN5boost4asio12basic_socketINS0_2ip3tcpENS0_21stream_socket_serviceIS3_EEE12non_blockingEb
// MATCH 0x7c4b18 _ZN5boost4asio12basic_socketINS0_2ip3tcpENS0_21stream_socket_serviceIS3_EEE10set_optionINS0_6detail13socket_option7booleanILi6ELi1EEEEEvRKT_
// MATCH 0x7c4c00 _ZN5boost4asio12basic_socketINS0_2ip3tcpENS0_21stream_socket_serviceIS3_EEE10set_optionINS0_6detail13socket_option7booleanILi1ELi9EEEEEvRKT_
// MATCH 0x7c4ce8 _ZN11CNetMgrImpl11CConnection7ConnectEmRKN5boost4asio2ip14basic_endpointINS3_3tcpEEERNS1_6system10error_codeE
// MATCH 0x7c5200 _ZN5boost4asio15basic_io_objectINS0_2ip16resolver_serviceINS2_3tcpEEELb0EED2Ev
// MATCH 0x7c5290 _ZN5boost4asio2ip20basic_resolver_queryINS1_3tcpEED2Ev
// MATCH 0x7c52c4 _ZNK5boost4asio21basic_socket_acceptorINS0_2ip3tcpENS0_23socket_acceptor_serviceIS3_EEE14local_endpointEv
// MATCH 0x7c5378 _ZN5boost4asio6detail11noncopyableD2Ev
// MATCH 0x7c537c __cxx_global_var_init.77
// MATCH 0x7c5398 __cxx_global_var_init.76
// MATCH 0x7c53b4 __cxx_global_var_init.78
// MATCH 0x7c53d0 _ZN5boost4asio5error6detail14netdb_categoryD0Ev
// MATCH 0x7c53d4 _ZNK5boost4asio5error6detail14netdb_category4nameEv
// MATCH 0x7c53e0 _ZNK5boost4asio5error6detail14netdb_category7messageEi
// MATCH 0x7c5550 _ZNK5boost6system14error_category23default_error_conditionEi
// MATCH 0x7c5560 _ZNK5boost6system14error_category10equivalentEiRKNS0_15error_conditionE
// MATCH 0x7c5598 _ZNK5boost6system14error_category10equivalentERKNS0_10error_codeEi
// MATCH 0x7c55b8 _ZN5boost6system14error_categoryD2Ev
// MATCH 0x7c55bc _ZN5boost4asio5error6detail17addrinfo_categoryD0Ev
// MATCH 0x7c55c0 _ZNK5boost4asio5error6detail17addrinfo_category4nameEv
// MATCH 0x7c55cc _ZNK5boost4asio5error6detail17addrinfo_category7messageEi
// MATCH 0x7c5678 _ZN5boost4asio5error6detail13misc_categoryD0Ev
// MATCH 0x7c567c _ZNK5boost4asio5error6detail13misc_category4nameEv
// MATCH 0x7c5688 _ZNK5boost4asio5error6detail13misc_category7messageEi
// MATCH 0x7c57ac _ZN5boost4asio6detail16service_registryC2INS1_15task_io_serviceEmEERNS0_10io_serviceEPT_T0_
// MATCH 0x7c58bc _ZN5boost4asio6detail15task_io_serviceC2ERNS0_10io_serviceEm
// MATCH 0x7c5a3c _ZN5boost4asio6detail11posix_mutexD2Ev
// MATCH 0x7c5a50 _ZN5boost4asio6detail15task_io_serviceD2Ev
// MATCH 0x7c5ae4 _ZN5boost4asio6detail15task_io_serviceD0Ev
// MATCH 0x7c5b80 _ZN5boost4asio6detail15task_io_service16shutdown_serviceEv
// MATCH 0x7c5c84 _ZN5boost4asio10io_service7service12fork_serviceENS1_10fork_eventE
// MATCH 0x7c5c88 _ZN5boost4asio6detail8op_queueINS1_25task_io_service_operationEED2Ev
// MATCH 0x7c5cf4 _ZN5boost4asio6detail11scoped_lockINS1_11posix_mutexEED2Ev
// MATCH 0x7c5d14 _ZN5boost4asio6detail13epoll_reactor21deregister_descriptorEiRPNS2_16descriptor_stateEb
// MATCH 0x7c5ffc _ZN5boost4asio6detail10socket_ops5closeEiRhbRNS_6system10error_codeE
// MATCH 0x7c6148 _ZN5boost4asio6detail15task_io_service25post_deferred_completionsERNS1_8op_queueINS1_25task_io_service_operationEEE
// MATCH 0x7c62a8 _ZNK5boost4asio2ip10address_v69to_stringEv
// MATCH 0x7c6428 _ZNK5boost4asio2ip10address_v49to_stringEv
// MATCH 0x7c65bc _ZN5boost4asio6detail10socket_ops9inet_ntopEiPKvPcmmRNS_6system10error_codeE
// MATCH 0x7c670c _ZN5nkstd18thread_interruptedD0Ev
// MATCH 0x7c6724 _ZNK5nkstd18thread_interrupted4whatEv
// MATCH 0x7c6730 _ZNSt6__ndk16__treeINS_12__value_typeImPN11CNetMgrImpl11CConnectionEEENS_19__map_value_compareImS5_NS_4lessImEELb1EEENS_9allocatorIS5_EEE7destroyEPNS_11__tree_nodeIS5_PvEE
// MATCH 0x7c676c _ZNSt6__ndk16__treeINS_12__value_typeItPN5boost4asio21basic_socket_acceptorINS3_2ip3tcpENS3_23socket_acceptor_serviceIS6_EEEEEENS_19__map_value_compareItSB_NS_4lessItEELb1EEENS_9allocatorISB_EEE7destroyEPNS_11__tree_nodeISB_PvEE
// MATCH 0x7c67a8 _ZN5boost4asio6detail16service_registry6createINS0_23socket_acceptor_serviceINS0_2ip3tcpEEEEEPNS0_10io_service7serviceERS8_
// MATCH 0x7c6830 _ZN5boost4asio6detail16service_registry14do_use_serviceERKNS0_10io_service7service3keyEPFPS4_RS3_E
// MATCH 0x7c6a2c _ZN5boost4asio23socket_acceptor_serviceINS0_2ip3tcpEED0Ev
// MATCH 0x7c6a30 _ZN5boost4asio21stream_socket_serviceINS0_2ip3tcpEE16shutdown_serviceEv
// MATCH 0x7c6a34 _ZN5boost4asio6detail16service_registry6createINS1_13epoll_reactorEEEPNS0_10io_service7serviceERS5_
// MATCH 0x7c6a78 _ZN5boost4asio6detail13epoll_reactorC2ERNS0_10io_serviceE
// MATCH 0x7c6c9c _ZN5boost4asio6detail13epoll_reactor15do_epoll_createEv
// MATCH 0x7c6da8 _ZN5boost4asio6detail11object_poolINS1_13epoll_reactor16descriptor_stateEED2Ev
// MATCH 0x7c6e08 _ZN5boost4asio6detail26eventfd_select_interrupterD2Ev
// MATCH 0x7c6e44 _ZN5boost4asio6detail13epoll_reactorD2Ev
// MATCH 0x7c6f48 _ZN5boost4asio6detail13epoll_reactorD0Ev
// MATCH 0x7c6f60 _ZN5boost4asio6detail13epoll_reactor16shutdown_serviceEv
// MATCH 0x7c7178 _ZN5boost4asio6detail13epoll_reactor12fork_serviceENS0_10io_service10fork_eventE
// MATCH 0x7c737c _ZN5boost4asio6detail26eventfd_select_interrupter16open_descriptorsEv
// MATCH 0x7c74dc _ZN5boost4asio6detail13epoll_reactor16descriptor_stateD2Ev
// MATCH 0x7c75e8 _ZN5boost4asio6detail15task_io_service9init_taskEv
// MATCH 0x7c7738 _ZN5boost4asio6detail28reactive_socket_service_base7do_openERNS2_24base_implementation_typeEiiiRNS_6system10error_codeE
// MATCH 0x7c78dc _ZN5boost4asio6detail13epoll_reactor19register_descriptorEiRPNS2_16descriptor_stateE
// MATCH 0x7c79f0 _ZN5boost4asio6detail13socket_holderD2Ev
// MATCH 0x7c7a40 _ZN5boost4asio6detail18object_pool_access6createINS1_13epoll_reactor16descriptor_stateEEEPT_v
// MATCH 0x7c7b1c _ZN5boost4asio6detail13epoll_reactor16descriptor_state11do_completeEPNS1_15task_io_serviceEPNS1_25task_io_service_operationERKNS_6system10error_codeEm
// MATCH 0x7c7b6c _ZN5boost4asio6detail13epoll_reactor16descriptor_state10perform_ioEj
// MATCH 0x7c7da8 _ZN5boost4asio6detail13epoll_reactor32perform_io_cleanup_on_block_exitD2Ev
// MATCH 0x7c7e64 _ZN5boost4asio6detail16service_registry6createINS0_21stream_socket_serviceINS0_2ip3tcpEEEEEPNS0_10io_service7serviceERS8_
// MATCH 0x7c7eec _ZN5boost4asio21stream_socket_serviceINS0_2ip3tcpEED0Ev
// MATCH 0x7c7ef0 _ZN5boost4asio21stream_socket_serviceINS0_2ip3tcpEE16shutdown_serviceEv
// MATCH 0x7c7ef4 _ZN5boost6detail11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS2_5list3INS2_5valueIPS7_EENSA_ImEENSA_IjEEEEEEED0Ev
// MATCH 0x7c7f0c _ZN5boost6detail11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS2_5list3INS2_5valueIPS7_EENSA_ImEENSA_IjEEEEEEE3runEv
// MATCH 0x7c7f30 _ZN5boost6detail20sp_pointer_constructINS0_16thread_data_baseENS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS4_5list3INS4_5valueIPS9_EENSC_ImEENSC_IjEEEEEEEEEEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x7c8020 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS3_5list3INS3_5valueIPS8_EENSB_ImEENSB_IjEEEEEEEEED0Ev
// MATCH 0x7c8024 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS3_5list3INS3_5valueIPS8_EENSB_ImEENSB_IjEEEEEEEEE7disposeEv
// MATCH 0x7c803c _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS3_5list3INS3_5valueIPS8_EENSB_ImEENSB_IjEEEEEEEEE11get_deleterERKSt9type_info
// MATCH 0x7c8044 _ZN5boost6detail17sp_counted_impl_pINS0_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS3_5list3INS3_5valueIPS8_EENSB_ImEENSB_IjEEEEEEEEE19get_untyped_deleterEv
// MATCH 0x7c804c _ZNK5boost23enable_shared_from_thisINS_6detail16thread_data_baseEE22_internal_accept_ownerIS2_NS1_11thread_dataINS_3_bi6bind_tIvNS_4_mfi3mf2IvN11CNetMgrImpl11CConnectionEmjEENS6_5list3INS6_5valueIPSB_EENSE_ImEENSE_IjEEEEEEEEEEvPKNS_10shared_ptrIT_EEPT0_
// MATCH 0x7c814c _ZN5boost4asio6detail10socket_ops9sync_recvEihP5iovecmibRNS_6system10error_codeE
// MATCH 0x7c8328 _ZN5boost4asio6detail10socket_ops9sync_sendEihPK5iovecmibRNS_6system10error_codeE
// MATCH 0x7c84e4 _ZN5boost4asio2ip16resolver_serviceINS1_3tcpEE9constructERNSt6__ndk110shared_ptrIvEE
// MATCH 0x7c856c _ZN5boost4asio6detail16service_registry6createINS0_2ip16resolver_serviceINS4_3tcpEEEEEPNS0_10io_service7serviceERS8_
// MATCH 0x7c85cc _ZN5boost4asio2ip16resolver_serviceINS1_3tcpEED2Ev
// MATCH 0x7c85e0 _ZN5boost4asio2ip16resolver_serviceINS1_3tcpEED0Ev
// MATCH 0x7c8608 _ZN5boost4asio2ip16resolver_serviceINS1_3tcpEE16shutdown_serviceEv
// MATCH 0x7c8610 _ZN5boost4asio2ip16resolver_serviceINS1_3tcpEE12fork_serviceENS0_10io_service10fork_eventE
// MATCH 0x7c8618 _ZN5boost4asio6detail21resolver_service_baseC2ERNS0_10io_serviceE
// MATCH 0x7c8764 _ZN5boost4asio6detail10scoped_ptrINS0_10io_service4workEED2Ev
// MATCH 0x7c8790 _ZN5boost4asio6detail10scoped_ptrINS0_10io_serviceEED2Ev
// MATCH 0x7c8830 _ZN5boost4asio6detail15task_io_service13work_finishedEv
// MATCH 0x7c88e8 _ZN5boost4asio6detail21resolver_service_baseD2Ev
// MATCH 0x7c8984 _ZN5boost4asio6detail21resolver_service_base16shutdown_serviceEv
// MATCH 0x7c8a2c _ZN5boost4asio6detail10scoped_ptrINS1_12posix_threadEED2Ev
// MATCH 0x7c8a60 _ZN5boost4asio10io_service4stopEv
// MATCH 0x7c8b04 _ZN5boost4asio6detail10scoped_ptrINS0_10io_serviceEE5resetEPS3_
// MATCH 0x7c8bb0 _ZN5boost4asio6detail21resolver_service_base12fork_serviceENS0_10io_service10fork_eventE
// MATCH 0x7c8c7c _ZN5boost4asio6detail12posix_threadC2INS1_21resolver_service_base22work_io_service_runnerEEET_j
// MATCH 0x7c8d58 boost_asio_detail_posix_thread_function
// MATCH 0x7c8dac _ZN5boost4asio6detail12posix_thread9func_baseD2Ev
// MATCH 0x7c8db0 _ZN5boost4asio6detail12posix_thread4funcINS1_21resolver_service_base22work_io_service_runnerEED0Ev
// MATCH 0x7c8db4 _ZN5boost4asio6detail12posix_thread4funcINS1_21resolver_service_base22work_io_service_runnerEE3runEv
// MATCH 0x7c8dbc _ZN5boost4asio6detail21resolver_service_base22work_io_service_runnerclEv
// MATCH 0x7c8e5c _ZN5boost4asio6detail15task_io_service3runERNS_6system10error_codeE
// MATCH 0x7c907c _ZN5boost4asio6detail15task_io_service10do_run_oneERNS1_11scoped_lockINS1_11posix_mutexEEERNS1_27task_io_service_thread_infoERKNS_6system10error_codeE
// MATCH 0x7c93f0 _ZN5boost4asio6detail10call_stackINS1_15task_io_serviceENS1_27task_io_service_thread_infoEE7contextD2Ev
// MATCH 0x7c9414 _ZN5boost4asio6detail27task_io_service_thread_infoD2Ev
// MATCH 0x7c948c _ZN5boost4asio6detail13epoll_reactor3runEbRNS1_8op_queueINS1_25task_io_service_operationEEE
// MATCH 0x7c9620 _ZN5boost4asio6detail15task_io_service12task_cleanupD2Ev
// MATCH 0x7c96f4 _ZN5boost4asio6detail15task_io_service12work_cleanupD2Ev
// MATCH 0x7c97a8 _ZNSt6__ndk120__shared_ptr_pointerIPvN5boost4asio6detail10socket_ops12noop_deleterENS_9allocatorIvEEED0Ev
// MATCH 0x7c97c0 _ZNSt6__ndk120__shared_ptr_pointerIPvN5boost4asio6detail10socket_ops12noop_deleterENS_9allocatorIvEEE16__on_zero_sharedEv
// MATCH 0x7c97c4 _ZNKSt6__ndk120__shared_ptr_pointerIPvN5boost4asio6detail10socket_ops12noop_deleterENS_9allocatorIvEEE13__get_deleterERKSt9type_info
// MATCH 0x7c97e0 _ZNSt6__ndk120__shared_ptr_pointerIPvN5boost4asio6detail10socket_ops12noop_deleterENS_9allocatorIvEEE21__on_zero_shared_weakEv
// MATCH 0x7c97e4 _ZN5boost4asio6detail16resolver_serviceINS0_2ip3tcpEE7resolveERNSt6__ndk110shared_ptrIvEERKNS3_20basic_resolver_queryIS4_EERNS_6system10error_codeE
// MATCH 0x7c99fc _ZN5boost4asio2ip23basic_resolver_iteratorINS1_3tcpEE6createEP8addrinfoRKNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEESF_
// MATCH 0x7c9c94 _ZN5boost4asio6detail21resolver_service_base13auto_addrinfoD2Ev
// MATCH 0x7c9cb0 _ZN5boost4asio6detail10socket_ops24translate_addrinfo_errorEi
// MATCH 0x7c9f20 _ZNSt6__ndk110shared_ptrINS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3tcpEEENS_9allocatorIS7_EEEEE5resetISA_EENS_9enable_ifIXsr14is_convertibleIPT_PSA_EE5valueEvE4typeESF_
// MATCH 0x7ca020 _ZN5boost4asio2ip20basic_resolver_entryINS1_3tcpEED2Ev
// MATCH 0x7ca054 _ZNSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3tcpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEED0Ev
// MATCH 0x7ca06c _ZNSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3tcpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEE16__on_zero_sharedEv
// MATCH 0x7ca110 _ZNKSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3tcpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEE13__get_deleterERKSt9type_info
// MATCH 0x7ca12c _ZNSt6__ndk120__shared_ptr_pointerIPNS_6vectorIN5boost4asio2ip20basic_resolver_entryINS4_3tcpEEENS_9allocatorIS7_EEEENS_14default_deleteISA_EENS8_ISA_EEE21__on_zero_shared_weakEv
// MATCH 0x7ca130 _ZNSt6__ndk16vectorIN5boost4asio2ip20basic_resolver_entryINS3_3tcpEEENS_9allocatorIS6_EEE21__push_back_slow_pathIS6_EEvOT_
// MATCH 0x7ca37c _ZNSt6__ndk114__split_bufferIN5boost4asio2ip20basic_resolver_entryINS3_3tcpEEERNS_9allocatorIS6_EEED2Ev
// MATCH 0x7ca3e8 _ZN5boost4asio6detail10socket_ops12sync_connectEiPK8sockaddrmRNS_6system10error_codeE
// MATCH 0x7ca598 _ZN5boost4asio6detail23reactive_socket_serviceINS0_2ip3tcpEE6acceptINS0_12basic_socketIS4_NS0_21stream_socket_serviceIS4_EEEEEENS_6system10error_codeERNS5_19implementation_typeERT_PNS3_14basic_endpointIS4_EERSC_
// MATCH 0x7ca80c _ZN5boost4asio6detail10socket_ops11sync_acceptEihP8sockaddrPmRNS_6system10error_codeE
// MATCH 0x7ca9fc _ZNK5boost4asio6detail23reactive_socket_serviceINS0_2ip3tcpEE14local_endpointERKNS5_19implementation_typeERNS_6system10error_codeE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "net_manager_impl.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include <exception>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include "../ability/json_reader.h"
#include "../ability/logger.h"
#include "../ability/string_helper.h"
#include "../boss/systems.h"
#include "packets.h"

#define SOURCE "Networking/Legacy/Multiplayer/LegacyNetConnectionManagerImpl.cpp"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
bool _NKAssert(bool condition, const char *message, const char *file, const char *function, int line);  // 0x752920
#define CHECK(condition, message, line) ((condition) || _NKAssert(0, message, SOURCE, __PRETTY_FUNCTION__, line))
#define SAFE_DELETE(object) if (object) { delete object; object = NULL; }
using boost::asio::ip::tcp;

void StringHelper_Split(const std::string &text, const std::string &separator, std::vector<std::string> &parts);  // 0x83d480
double GetTime();                                   // 0x77c5a0
void SetThreadName(const char *name);               // 0x77d370
enum THREAD_ID { kNetworkThread = 3 };
class CCore {
public:
  static void SetThreadID(THREAD_ID id);            // 0x76ec9c
};
namespace nkstd {
class thread_interrupted : public std::exception {
public:
  virtual const char *what() const noexcept { return "Thread Interrupted"; }
};
}

static const char *const kPacketStart = "KIWI";
static const char *const kPacketEnd = "FN";
static tConnectionHandle sLastHandle;

CNetMgrImpl::CNetMgrImpl() : unknown58(0), elapsed(0), lastUpdate(0), accepted(0), sent(0), received(0), attempts(0) {}
CNetMgrImpl::~CNetMgrImpl() {
  CloseConnections();
  for (auto &listener : listeners) {
    listener->Close();
    SAFE_DELETE(listener);
  }
  listeners.clear();
  CloseAcceptors();
}
void CNetMgrImpl::CloseConnections() {
  for (auto &connection : connections) {
    connection.second->Close();
    SAFE_DELETE(connection.second);
  }
  connections.clear();
}
void CNetMgrImpl::CloseAcceptors() {
  for (auto &acceptor : acceptors) {
    acceptor.second->close();
    SAFE_DELETE(acceptor.second);
  }
  acceptors.clear();
}
tConnectionHandle CNetMgrImpl::Connect(const eRealtimeProtocol protocol, SNetworkHost host, tNetMgr::IConnectionDelegate *delegate) {
  if (IsAddress(host.host)) {
    // An iPhone on an IPv6 network can't open an IPv4 address. A name for it goes through the network's translation.
    const std::string standard = "ip-{}-{}-{}-{}.souparea.com";
    std::string pattern = standard;
    {
      json_spirit::mValue settings = NKSKUSettings::Get()->GetValue("settings", false);
      try {
        JSON_PropertyReader reader;
        reader.SetObject(settings.get_obj());
        json_spirit::mObject network;
        if (reader.TryRead(network, "network")) {
          reader.SetObject(network);
          reader.TryRead(pattern, "ipv4_rewrite_pattern");
        }
      } catch (const std::exception &) {
      }
    }
    std::vector<std::string> parts;
    StringHelper_Split(host.host, ".", parts);
    if (CHECK(parts.size() == 4, "Invalid IPv4 address", 0x73)) {
      std::string domain = pattern;
      const std::string token = "{}";
      size_t at = 0;
      int i = 0;
      for (; i < 4; ++i) {
        const std::string &part = parts.at(i);
        at = domain.find(token, at);
        if (at == std::string::npos) break;
        domain.replace(at, token.length(), part);
        at += token.length();
      }
      if (i == 4)
        host.host = domain;
      else
        std::string problem = StringHelper::Format("Failed to convert IP address %s using domain pattern %s", host.host.c_str(), pattern.c_str());
    }
  }
  CConnection *connection = AddConnection(protocol, host, tNetMgr::kOutgoing, delegate, NULL);
  tConnectionHandle handle = connection->handle;
  connection->SetStatus(tNetMgr::kConnecting, "");
  if (delegate) delegate->ConnectionStateChanged_(handle, connection->GetStatus());
  connection->Start(attempts++);
  tNetMgr::Log(handle, "Attempting connection");
  return handle;
}
bool CNetMgrImpl::IsAddress(const std::string &host) {
  boost::system::error_code error;
  boost::asio::ip::address_v4::from_string(host, error);
  return !error;
}
CNetMgrImpl::CConnection *CNetMgrImpl::AddConnection(const eRealtimeProtocol protocol, SNetworkHost host, tNetMgr::eConnectionType type,
                                                     tNetMgr::IConnectionDelegate *delegate, boost::asio::ip::tcp::socket *socket) {
  if (type == tNetMgr::kInvalidType) {
    LOG(0x1f5, "ERROR: Can't add connection for %s (invalid type)", host.host.c_str());
    return NULL;
  }
  CConnection *connection = new CConnection(protocol);
  connection->handle = ++sLastHandle;
  if (!socket) socket = new tcp::socket(service);
  connection->socket = socket;
  boost::system::error_code error;
  connection->socket->set_option(boost::asio::socket_base::reuse_address(true), error);
  connection->host = host;
  connection->delegate = delegate;
  connection->type = type;
  connection->SetStatus(tNetMgr::kNotConnected, "");
  connections.insert(std::make_pair(connection->handle, connection));
  return connection;
}
void CNetMgrImpl::CConnection::SetStatus(tNetMgr::eConnectionStatus s, std::string why) {
  boost::mutex::scoped_lock lock(statusMutex);
  status.value = s;
  reason = why;
}
tNetMgr::eConnectionStatus CNetMgrImpl::CConnection::GetStatus() {
  boost::mutex::scoped_lock lock(statusMutex);
  return status.value;
}
void CNetMgrImpl::CConnection::Start(unsigned attempt) {
  thread = boost::thread(boost::bind(&CConnection::Run, this, handle, attempt));
}
void CNetMgrImpl::Disconnect(tConnectionHandle handle) {
  std::map<tConnectionHandle, CConnection *>::iterator it = connections.find(handle);
  if (it != connections.end()) it->second->SetStatus(tNetMgr::kDisconnected, "");
}
// Nothing in the game waits for connections, so the linker dropped this one. Only the templates that it used are left: written from those.
bool CNetMgrImpl::Listen(const eRealtimeProtocol protocol, unsigned short port, tNetMgr::IConnectionDelegate *delegate) {
  tcp::endpoint endpoint(tcp::v4(), port);
  tcp::acceptor *acceptor = new tcp::acceptor(service);
  acceptor->open(endpoint.protocol());
  acceptor->set_option(boost::asio::socket_base::reuse_address(true));
  acceptor->non_blocking(true);
  acceptor->bind(endpoint);
  acceptor->listen();
  acceptors[port] = acceptor;
  return true;
}
inline bool CNetMgrImpl::CConnection::Queue(const CNetworkMessage &message) {
  std::vector<unsigned char> packet;
  switch (protocol) {
    case kLegacyProtocol: KIWI::Encode(packet, message); break;
    case kMultiProtocol: NKMulti::V1::Encode(packet, message); break;
    case kNoProtocol: return false;
  }
  waiting.push_back(packet);
  return true;
}
bool CNetMgrImpl::Send(tNetMgr::IConnectionDelegate *delegate, tConnectionHandle handle, const CNetworkMessage &message) {
  CConnection *connection = Find(handle);
  if (connection) {
    if ((unsigned)message.data.size() != 0) return connection->Queue(message);
    tNetMgr::Log(handle, "ERROR: Tried to send a zero-length message");
  } else {
    tNetMgr::Log(handle, "ERROR: Couldn't send message - connection doesn't exist (host may have disconnected)");
  }
  return true;
}
void CNetMgrImpl::SetConnectionDelegate(tConnectionHandle handle, tNetMgr::IConnectionDelegate *delegate) {
  CConnection *connection = Find(handle);
  if (connection) {
    if (connection->delegate) connection->delegate->ConnectionStateChanged_(handle, tNetMgr::kNotConnected);
    connection->delegate = delegate;
    if (delegate) delegate->ConnectionStateChanged_(handle, connection->GetStatus());
  } else {
    LOG(0x135, "ERROR: SetConnectionDelegate called with invalid connection handle (%lu)", handle);
  }
}
SNetworkHost CNetMgrImpl::GetHost(tConnectionHandle handle) {
  std::map<tConnectionHandle, CConnection *>::iterator it = connections.find(handle);
  if (it != connections.end()) return it->second->host;
  return SNetworkHost();
}
void CNetMgrImpl::GetCloseReason(std::string &reason, tConnectionHandle handle) {
  CConnection *connection = Find(handle);
  if (connection)
    reason = connection->reason;
  else
    reason = "";
}
void CNetMgrImpl::Update(const float &dt) {
  unsigned long now = GetTime() * 1000.0;
  elapsed = now - lastUpdate;
  lastUpdate = now;
  for (std::vector<CListener *>::iterator it = listeners.begin(); it != listeners.end();) {
    if ((*it)->closed) {
      (*it)->Close();
      SAFE_DELETE(*it);
      it = listeners.erase(it);
    } else {
      bool more = true;
      for (unsigned i = 0; i < 32 && more; ++i) {
        more = (*it)->Accept();
        if (more) ++accepted;
      }
      ++it;
    }
  }
  for (std::map<tConnectionHandle, CConnection *>::iterator it = connections.begin(); it != connections.end();) {
    CConnection *connection = it->second;
    if (connection->GetStatus() == tNetMgr::kDisconnected || connection->GetStatus() == tNetMgr::kConnectionFailed) {
      SNetworkHost host = connection->host;
      if (connection->GetStatus() == tNetMgr::kDisconnected) {
        if (tNetMgr::IConnectionDelegate *delegate = connection->delegate) delegate->ConnectionStateChanged_(it->first, tNetMgr::kDisconnected);
        tConnectionHandle handle = it->first;
        tNetMgr::Log(handle, "Disconnected");
      }
      it->second->Close();
      SAFE_DELETE(it->second);
      connections.erase(it++);
    } else {
      if (connection->GetStatus() == tNetMgr::kConnected) received += connection->Receive();
      sent += connection->SendWaiting(dt);
      ++it;
    }
  }
}
void CNetMgrImpl::CListener::Close() {
  socket->close();
  SAFE_DELETE(socket);
}
bool CNetMgrImpl::CListener::Accept() {
  bool accepted = false;
  try {
    boost::system::error_code error;
    tcp::endpoint peer;
    CLegacyNetConnectionManager *manager = gLegacyConnections;
    acceptor->accept(*socket, peer, error);
    if (boost::asio::error::would_block == error) return accepted;
    if (error) throw boost::system::system_error(error);
    SNetworkHost host;
    host.host = peer.address().to_string();
    host.port = peer.port();
    CConnection *connection = manager->GetImpl()->AddConnection(protocol, host, tNetMgr::kIncoming, delegate, socket);
    tConnectionHandle handle = connection->handle;
    tNetMgr::Log(handle, "Connection succeeded");
    socket->non_blocking(true);
    socket->set_option(tcp::no_delay(true));
    socket->set_option(boost::asio::socket_base::keep_alive(true));
    socket = new tcp::socket(manager->GetImpl()->service);
    connection->SetStatus(tNetMgr::kConnected, "");
    delegate->ConnectionAccepted(handle, connection->GetStatus(), port);
    accepted = true;
  } catch (const std::exception &e) {
    LOG(0x618, "ERROR: Listener error on port %d: %s", acceptor->local_endpoint().port(), e.what());
  }
  return accepted;
}
void CNetMgrImpl::CConnection::Close() {
  {
    boost::mutex::scoped_lock lock(interruptMutex);
    interrupted = true;
  }
  thread.join();
  tNetMgr::eConnectionStatus before = GetStatus();
  tNetMgr::Log(handle, "Cleaning up connection");
  if (before == tNetMgr::kConnected) {
    boost::system::error_code error;
    socket->shutdown(tcp::socket::shutdown_both, error);
    if (error) {
      boost::system::system_error problem(error);
      tNetMgr::Log(handle, "ERROR: when shutting down socket: %s", problem.what());
    }
  }
  if (socket->is_open()) socket->close();
  SAFE_DELETE(socket);
  SetStatus(tNetMgr::kNotConnected, "");
}
CNetMgrImpl::CConnection::~CConnection() {}
static void LogPacket(tConnectionHandle handle, const unsigned char *data, size_t size);
uint32_t CNetMgrImpl::CConnection::Receive() {
  char data[0x1000];
  boost::system::error_code error;
  size_t count;
  try {
    count = socket->read_some(boost::asio::buffer(data, sizeof(data)), error);
  } catch (...) {
    SetStatus(tNetMgr::kDisconnected, "read_some() threw exception");
    return 0;
  }
  uint32_t messages = 0;
  if (error == boost::asio::error::eof) {
    SetStatus(tNetMgr::kDisconnected, "client closed connection");
  } else if (boost::asio::error::connection_reset == error) {
    SetStatus(tNetMgr::kDisconnected, "connection reset");
  } else if (boost::asio::error::not_connected == error) {
    SetStatus(tNetMgr::kDisconnected, "not connected");
  } else if (boost::asio::error::would_block == error) {
  } else if (error) {
    LOG(0x310, "Unhandled boost error when reading from socket %s:", error.message().c_str());
    SetStatus(tNetMgr::kDisconnected, "unhandled error");
  } else if (count) {
    if (buffered + count < sizeof(buffer)) {
      memcpy(buffer + buffered, data, count);
      buffered += count;
      switch (protocol) {
        case kMultiProtocol: {
          CNetworkMessage message;
          while (NKMulti::V1::DecodeNextMessage(buffer, sizeof(buffer), buffered, message)) {
            message.time = GetTime() * 1000.0;
            message.id = CNetworkMessage::NextId();
            if (delegate) {
              delegate->OnMessage(handle, message);
              ++messages;
            } else {
              tNetMgr::Log(handle, "ERROR: No delegate set, received message has been dropped");
            }
          }
          break;
        }
        case kNoProtocol: break;
        default: CHECK(false, "Unsupported protocol", 0x36a);
        case kLegacyProtocol:
          if (buffered > 6) {
            std::string text((char *)buffer, buffered);
            size_t at = 0;
            for (;;) {
              if (buffered - at < 6) {
                memcpy(buffer, text.c_str() + at, buffered - at);
                buffered -= at;
                break;
              }
              size_t start = text.find(kPacketStart, at);
              size_t end = text.find(kPacketEnd, at);
              if (start == std::string::npos && end == std::string::npos) {
                tNetMgr::Log(handle,
                             "ERROR: Invalid packet buffer data (no start or finish code found, likely garbage) - dropping buffered data (bytes read: %u, pbidx: %u, bufpos: %u)",
                             count, buffered, at);
                LogPacket(handle, buffer, buffered);
                buffered = 0;
                return messages;
              } else if (start == std::string::npos) {
                tNetMgr::Log(handle,
                             "ERROR: Invalid packet buffer data (packet has no start code) - dropping buffered data up to and including finish code (bytes read: %u, pbidx: %u, bufpos: %u)",
                             count, buffered, at);
                LogPacket(handle, buffer, buffered);
                at = end + 2;
              } else if (end == std::string::npos) {
                memcpy(buffer, text.c_str() + start, buffered - start);
                buffered -= start;
                break;
              } else if (end < start) {
                tNetMgr::Log(handle,
                             "ERROR: Invalid packet buffer data (finish code appeared before start code) - dropping all data before the next start code (bytes read: %u, pbidx: %u, bufpos: %u)",
                             count, buffered, at);
                at = start;
              } else {
                size_t length = end - start - 4;
                CNetworkMessage message;
                message.data.resize(length);
                memcpy(&message.data[0], &buffer[start + 4], length);
                message.time = GetTime() * 1000.0;
                if (delegate) {
                  delegate->OnMessage(handle, message);
                  ++messages;
                } else {
                  tNetMgr::Log(handle, "ERROR: No delegate set, received message has been dropped");
                }
                at = end + 2;
              }
            }

          }
      }
    } else {
      tNetMgr::Log(handle, "ERROR: Packet buffer full - dropping buffered data");
      buffered = 0;
    }
  }
  return messages;
}
unsigned CNetMgrImpl::CConnection::SendWaiting(const float &dt) {
  if (waiting.empty()) return 0;
  timer += dt;
  unsigned count = 0;
  if (timer >= retryTime) {
    timer = 0.0;
    if (++failures > maxFailures) {
      SetStatus(tNetMgr::kDisconnected, "client will not ack");
      tNetMgr::Log(handle, "Unreliable connection dropped");
      return 0;
    }
    retryTime *= retryFactor;
    bool ok = true;
    while (!waiting.empty() && ok) {
      ok = SendData(waiting.front());
      if (ok) {
        waiting.pop_front();
        ++count;
      }
    }
    if (waiting.empty()) {
      failures = 0;
      retryTime = firstRetryTime;
    }
  }
  return count;
}
void CNetMgrImpl::RemoveDelegate(tNetMgr::IConnectionDelegate *delegate) {
  for (auto &it : connections) {
    CConnection *connection = it.second;
    if (connection->delegate == delegate) {
      connection->SetStatus(tNetMgr::kDisconnected, "Delegate destroyed");
      boost::mutex::scoped_lock lock(connection->delegateMutex);
      connection->delegate = NULL;
    }
  }
}
CNetMgrImpl::CConnection::CConnection(eRealtimeProtocol p)
    : socket(NULL), handle(0), delegate(NULL), type(tNetMgr::kInvalidType), buffered(0), interrupted(false),
      status(), protocol(p), failures(0), maxFailures(9), timer(0.0), retryTime(0.01f),
      firstRetryTime(0.01f), retryFactor(2.0f) {
  memset(buffer, 0, sizeof(buffer));
}
#define CHECK_INTERRUPTED()                            \
  {                                                    \
    boost::mutex::scoped_lock lock(interruptMutex);    \
    if (interrupted) {                                 \
      interrupted = false;                             \
      throw nkstd::thread_interrupted();               \
    }                                                  \
  }
void CNetMgrImpl::CConnection::Run(tConnectionHandle id, unsigned attempt) {
  SetThreadName("Net Connection");
  CCore::SetThreadID(kNetworkThread);
  SNetworkHost to = gLegacyConnections->GetHost(id);
  try {
    boost::system::error_code error;
    if (!socket) throw std::runtime_error("Fatal Error - Connection socket was NULL");
    boost::asio::io_service names;
    tcp::resolver::query query(to.host.c_str(), "");
    tcp::resolver resolver(names);
    tcp::resolver::iterator it = resolver.resolve(query);
    std::vector<tcp::endpoint> endpoints;
    while (it != tcp::resolver::iterator()) {
      tcp::endpoint found = *it++;
      found.port(to.port);
      std::string text = found.address().to_string();
      if (found.address().is_v4()) {
        tNetMgr::Log(handle, "DNS result was an IPv4 address: %s", text.c_str());
      } else {
        tNetMgr::Log(handle, "DNS result was an IPv6 address: %s", text.c_str());
      }
      endpoints.push_back(found);
    }
    const tcp::endpoint &endpoint = endpoints[attempt % endpoints.size()];
    std::string text = endpoint.address().to_string();
    tNetMgr::Log(handle, "Proceeding with %s", text.c_str());
    CHECK_INTERRUPTED();
    socket->open(endpoint.protocol());
    socket->non_blocking(true);
    socket->set_option(tcp::no_delay(true));
    socket->set_option(boost::asio::socket_base::keep_alive(true));
    Connect(id, endpoint, error);
    CHECK_INTERRUPTED();
    if (error) throw boost::system::system_error(error);
    SetStatus(tNetMgr::kConnected, "");
    boost::mutex::scoped_lock lock(delegateMutex);
    if (delegate) delegate->ConnectionStateChanged_(id, GetStatus());
  } catch (const nkstd::thread_interrupted &) {
    tNetMgr::Log(id, "Connect() thread interrupted");
  } catch (const std::exception &e) {
    tNetMgr::Log(id, "ERROR: Can't connect (%s)", e.what());
    SetStatus(tNetMgr::kConnectionFailed, "");
    boost::mutex::scoped_lock lock(delegateMutex);
    if (delegate) delegate->ConnectionStateChanged_(id, GetStatus());
  } catch (...) {
    tNetMgr::Log(id, "ERROR: Can't connect (unknown error)");
  }
}
static void LogPacket(tConnectionHandle handle, const unsigned char *data, size_t size) {
  std::stringstream hex, text;
  tNetMgr::Log(handle, "PACKET: Packet buffer size: %u", size);
  for (size_t i = 0; i < size; ++i) {
    hex << std::hex << std::setfill('0') << std::setw(2);
    hex << (int)data[i];
    hex << std::dec;
    if (data[i] >= 0x20 && data[i] < 0x7f)
      text << data[i];
    else
      text << '.';
    if (i < size - 1) {
      hex << " ";
      text << "  ";
    }
  }
  tNetMgr::Log(handle, "PACKET: Packet buffer contents (hex): %s", hex.str().c_str());
  tNetMgr::Log(handle, "PACKET: Packet buffer contents (chr): %s", text.str().c_str());
}
bool CNetMgrImpl::CConnection::SendData(std::vector<unsigned char> &data) {
  boost::system::error_code error;
  boost::asio::write(*socket, boost::asio::buffer(data), boost::asio::transfer_all(), error);
  if (boost::asio::error::would_block == error) return false;
  if (boost::asio::error::broken_pipe == error) {
    tNetMgr::Log(handle, "Broken pipe");
    SetStatus(tNetMgr::kDisconnected, "broken pipe");
  } else if (error) {
    tNetMgr::Log(handle, "ERROR: Couldn't send data - %s", boost::system::system_error(error).what());
    return false;
  }
  return true;
}
void CNetMgrImpl::CConnection::Connect(tConnectionHandle, const boost::asio::ip::tcp::endpoint &endpoint, boost::system::error_code &error) {
  bool custom = true;
  float timeout = 5.0f;
  {
    json_spirit::mValue settings = NKSKUSettings::Get()->GetValue("settings", false);
    try {
      JSON_PropertyReader reader;
      reader.SetObject(settings.get_obj());
      json_spirit::mObject network;
      if (reader.TryRead(network, "network")) {
        reader.SetObject(network);
        reader.TryRead(custom, "use_custom_connect");
        reader.TryRead(timeout, "custom_connect_timeout");
      }
    } catch (const std::exception &) {
    }
  }
  if (!custom) {
    socket->connect(endpoint, error);
    return;
  }
  // The same, but with our own limit on the wait.
  if (!socket->is_open()) throw std::runtime_error("Fatal Error - Connection socket is not open");
  int file = socket->native_handle();
  if (boost::asio::detail::socket_ops::connect(file, endpoint.data(), endpoint.size(), error) == 0) {}
  if (error != boost::asio::error::in_progress && error != boost::asio::error::would_block) return;
  int result;
  {
    pollfd wait;
    wait.fd = file;
    wait.events = POLLOUT;
    wait.revents = 0;
    errno = 0;
    result = poll(&wait, 1, (int)(timeout * 1000.0f));
    error = boost::system::error_code(errno, boost::asio::error::get_system_category());
  }
  if (result < 0) return;
  error = boost::system::error_code();
  size_t size = sizeof(int);
  int problem = 0;
  if (boost::asio::detail::socket_ops::getsockopt(file, 0, SOL_SOCKET, SO_ERROR, &problem, &size, error) == -1) return;
  error = boost::system::error_code(problem, boost::asio::error::get_system_category());
}
