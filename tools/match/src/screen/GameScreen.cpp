// CGameScreen's handlers (Game/Screens/Generic/Game/GameScreen.cpp). Clang puts the whole body of
// a small handler in its thunk too, so most of them stand twice in the library.
// MATCH 0x5b7f18 _GLOBAL__sub_I_GameScreen.cpp
// MATCH 0x5be81c _ZN11CGameScreen8ContinueEv
// MATCH 0x5bf6b0 _ZN11CGameScreen10ResetRoundEv
// MATCH 0x5c034c _ZNSt6__ndk114priority_queueIP11CPopupEventNS_6vectorIS2_NS_9allocatorIS2_EEEEN11CGameScreen10LaterPopupEE4pushEOS2_
// MATCH 0x5c04cc _ZN11CGameScreen7CanSaveEv
// MATCH 0x5c0510 _ZN11CGameScreen7LoadMapENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibbb
// MATCH 0x5c0978 _ZN11CGameScreen14SetupGameRulesERK17SGameScreenPacket
// MATCH 0x5c13d8 _ZN11CGameScreen16SetupCoopProfileERK17SGameScreenPacket
// MATCH 0x5c1a54 _ZN11CGameScreen14SetupGameSetupERK17SGameScreenPacketb
// MATCH 0x5c2870 _ZN11CGameScreen10AddScreensERK17SGameScreenPacket
// MATCH 0x5c2988 _ZN11CGameScreen10StartMusicEv
// MATCH 0x5c2a20 _ZN11CGameScreen9StartSnowEv
// MATCH 0x5c39a4 _ZN11CGameScreen10ResetMusicEv
// MATCH 0x5c3a2c _ZN11CGameScreen12SendPopCountEv
// MATCH 0x5c3c08 _ZN11CGameScreen3vf5Ev
// MATCH 0x5c3ce4 _ZN11CGameScreen5PauseEb
// MATCH 0x5c4968 _ZN11CGameScreen11GetPlayAreaERKi
// MATCH 0x5c499c _ZN11CGameScreen6ResumeEv
// MATCH 0x5c49b8 _ZN11CGameScreen17ToggleFastForwardEv
// MATCH 0x5c4abc _ZN11CGameScreen4SaveEv
// MATCH 0x5c4b00 _ZN11CGameScreen3vf7Ev
// MATCH 0x5c4b4c _ZN11CGameScreen14LostConnectionEv
// MATCH 0x5c4c6c _ZN12CBaseFactoryI14SGameRulesInfo10CGameRulesE19InstantiateFromJSONENSt6__ndk13mapINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEN11json_spirit10Value_implINSB_10Config_mapISA_EEEENS3_4lessISA_EENS8_INS3_4pairIKSA_SF_EEEEEESA_i
// MATCH 0x5c4d40 _ZN11CGameScreen14ReloadProfilesEv
// MATCH 0x5c4e30 _Z11PartnerNameRKNSt6__ndk13mapIiP7CFriendNS_4lessIiEENS_9allocatorINS_4pairIKiS2_EEEEEE
// MATCH 0x5c5098 _ZN12CBaseFactoryI10SGameSetupS0_E19InstantiateFromJSONENSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEES9_i
// MATCH 0x5c54c8 _ZN11IScreenDataD2Ev
// MATCH 0x5ca25c _ZN11CGameScreen10StartRoundEb
// MATCH 0x5ca7d0 _ZN11CGameScreen11SendNetTickEv
// MATCH 0x5ccf2c _ZN6SScoreD2Ev
// MATCH 0x5cd25c _ZN11CGameScreen18CanGiveAchievementERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x5cd4fc _ZN11CGameScreen13TrackProgressEv
// MATCH 0x5cd5e8 _ZN11CGameScreen13BadgeProgressEPNSt6__ndk16vectorI20SAchievementProgressNS0_9allocatorIS2_EEEE
// MATCH 0x5ce0a8 _ZN11CGameScreen15UpdateFixedStepERKf
// MATCH 0x5ced90 _ZN11CGameScreen2OnEP18CBloonDamagedEventPb
// MATCH 0x5cee20 _ZN11CGameScreen16OnSuperMonkeyHitEf
// MATCH 0x5cef24 _ZThn752_N11CGameScreen2OnEP18CBloonDamagedEventPb
// MATCH 0x5d0494 _ZN11CGameScreen2OnEP15CGiveMoneyEventPb
// MATCH 0x5d0624 _ZThn568_N11CGameScreen2OnEP15CGiveMoneyEventPb
// MATCH 0x5d062c _ZN11CGameScreen2OnEP15CGiveLivesEventPb
// MATCH 0x5d06a4 _ZThn584_N11CGameScreen2OnEP15CGiveLivesEventPb
// MATCH 0x5d071c _ZN11CGameScreen2OnEP21CGiveMonkeyMoneyEventPb
// MATCH 0x5d0744 _ZThn600_N11CGameScreen2OnEP21CGiveMonkeyMoneyEventPb
// MATCH 0x5d0b18 _ZN11CGameScreen2OnEP18CTowerSpawnedEventPb
// MATCH 0x5d0b8c _ZThn784_N11CGameScreen2OnEP18CTowerSpawnedEventPb
// MATCH 0x5d1644 _ZN11CGameScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x5d16cc _ZThn632_N11CGameScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x5d175c _ZN11CGameScreen2OnEP20CTowerLeveledUpEventPb
// MATCH 0x5d17b8 _ZThn648_N11CGameScreen2OnEP20CTowerLeveledUpEventPb
// MATCH 0x5d1814 _ZN11CGameScreen2OnEP14CTipPopupEventPb
// MATCH 0x5d1864 _ZThn664_N11CGameScreen2OnEP14CTipPopupEventPb
// MATCH 0x5d3820 _ZN11CGameScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x5d3888 _ZThn712_N11CGameScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x5d3918 _ZN11CGameScreen8IsLoadedEv
// MATCH 0x5d3974 _ZThn744_N11CGameScreen8IsLoadedEv
// MATCH 0x5d39d4 _ZN11CGameScreen7IsReadyEv
// MATCH 0x5d3a48 _ZThn744_N11CGameScreen7IsReadyEv
// MATCH 0x5d3abc _ZN11CGameScreen16OnTransitionDoneEv
// MATCH 0x5d3b1c _ZThn744_N11CGameScreen16OnTransitionDoneEv
// MATCH 0x5d3b88 _ZN11CGameScreen11WhenToStartEv
// MATCH 0x5d3bcc _ZN11CGameScreen8OnButtonEP11CBaseButton
// MATCH 0x5d3d98 _ZN11CGameScreen13ContinueAloneEv
// MATCH 0x5d419c _ZThn392_N11CGameScreen8OnButtonEP11CBaseButton
// MATCH 0x5d41a4 _ZN11CGameScreen2OnEP20CDisconnectGameEventPb
// MATCH 0x5d4228 _ZThn816_N11CGameScreen2OnEP20CDisconnectGameEventPb
// MATCH 0x5d42b0 _ZN11CGameScreen2OnEP18CMoneyUpdatedEventPb
// MATCH 0x5d42c4 _ZThn728_N11CGameScreen2OnEP18CMoneyUpdatedEventPb
// MATCH 0x5d42d8 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType13EEPb
// MATCH 0x5d4348 _ZThn864_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType13EEPb
// MATCH 0x5d43bc _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType15EEPb
// MATCH 0x5d4424 _ZThn832_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType15EEPb
// MATCH 0x5d448c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType16EEPb
// MATCH 0x5d4524 _ZThn848_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType16EEPb
// MATCH 0x5d45c8 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType14EEPb
// MATCH 0x5d47a0 _ZThn880_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType14EEPb
// MATCH 0x5d4ddc _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType35EEPb
// MATCH 0x5d4f08 _ZThn912_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType35EEPb
// MATCH 0x5d4f10 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType19EEPb
// MATCH 0x5d5030 _ZThn928_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType19EEPb
// MATCH 0x5d5038 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType28EEPb
// MATCH 0x5d5148 _ZThn944_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType28EEPb
// MATCH 0x5d5150 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType8EEPb
// MATCH 0x5d5160 _ZThn960_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType8EEPb
// MATCH 0x5d5170 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType31EEPb
// MATCH 0x5d5264 _ZThn976_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType31EEPb
// MATCH 0x5d54ac _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType34EEPb
// MATCH 0x5d558c _ZThn992_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType34EEPb
// MATCH 0x5d5594 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType32EEPb
// MATCH 0x5d5680 _ZThn1008_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType32EEPb
// MATCH 0x5d5688 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType33EEPb
// MATCH 0x5d5774 _ZThn1024_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType33EEPb
// MATCH 0x5d577c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType20EEPb
// MATCH 0x5d57e0 _ZThn1040_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType20EEPb
// MATCH 0x5d5848 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType9EEPb
// MATCH 0x5d5920 _ZThn1056_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType9EEPb
// MATCH 0x5d59ec _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType21EEPb
// MATCH 0x5d5b54 _ZThn1104_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType21EEPb
// MATCH 0x5d5b5c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType27EEPb
// MATCH 0x5d5bdc _ZThn1072_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType27EEPb
// MATCH 0x5d5c64 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType30EEPb
// MATCH 0x5d5d24 _ZThn1088_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType30EEPb
// MATCH 0x5d5d2c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType17EEPb
// MATCH 0x5d5e38 _ZThn1184_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType17EEPb
// MATCH 0x5d5e40 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType29EEPb
// MATCH 0x5d5ee8 _ZThn1120_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType29EEPb
// MATCH 0x5d5f94 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType38EEPb
// MATCH 0x5d5fdc _ZThn1136_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType38EEPb
// MATCH 0x5d6024 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType40EEPb
// MATCH 0x5d605c _ZThn1152_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType40EEPb
// MATCH 0x5d6094 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType39EEPb
// MATCH 0x5d60d0 _ZThn1168_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType39EEPb
// NEAR  0x5d610c _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType42EEPb
// MATCH 0x5d6368 _ZThn1200_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType42EEPb
// MATCH 0x5d6558 _ZN11CGameScreenD2Ev
// MATCH 0x5d6f54 _ZN11CGameScreenD0Ev
// MATCH 0x5d6f6c _ZThn392_N11CGameScreenD1Ev
// MATCH 0x5d6f74 _ZThn392_N11CGameScreenD0Ev
// MATCH 0x5d6f90 _ZThn504_N11CGameScreenD1Ev
// MATCH 0x5d6f98 _ZThn504_N11CGameScreenD0Ev
// MATCH 0x5d6fb4 _ZThn520_N11CGameScreenD1Ev
// MATCH 0x5d6fbc _ZThn520_N11CGameScreenD0Ev
// MATCH 0x5d6fd8 _ZThn536_N11CGameScreenD1Ev
// MATCH 0x5d6fe0 _ZThn536_N11CGameScreenD0Ev
// MATCH 0x5d6ffc _ZThn552_N11CGameScreenD1Ev
// MATCH 0x5d7004 _ZThn552_N11CGameScreenD0Ev
// MATCH 0x5d7020 _ZThn568_N11CGameScreenD1Ev
// MATCH 0x5d7028 _ZThn568_N11CGameScreenD0Ev
// MATCH 0x5d7044 _ZN9CObserverI15CGiveMoneyEventE7ReceiveEP6IEventPb
// MATCH 0x5d7084 _ZN9CObserverI15CGiveMoneyEventE11ManagerGoneEv
// MATCH 0x5d708c _ZN9CObserverI15CGiveMoneyEventE2OnEPS0_
// MATCH 0x5d7090 _ZThn584_N11CGameScreenD1Ev
// MATCH 0x5d7098 _ZThn584_N11CGameScreenD0Ev
// MATCH 0x5d70b4 _ZN9CObserverI15CGiveLivesEventE7ReceiveEP6IEventPb
// MATCH 0x5d70f4 _ZN9CObserverI15CGiveLivesEventE11ManagerGoneEv
// MATCH 0x5d70fc _ZN9CObserverI15CGiveLivesEventE2OnEPS0_
// MATCH 0x5d7100 _ZThn600_N11CGameScreenD1Ev
// MATCH 0x5d7108 _ZThn600_N11CGameScreenD0Ev
// MATCH 0x5d7124 _ZN9CObserverI21CGiveMonkeyMoneyEventE7ReceiveEP6IEventPb
// MATCH 0x5d7164 _ZN9CObserverI21CGiveMonkeyMoneyEventE11ManagerGoneEv
// MATCH 0x5d716c _ZN9CObserverI21CGiveMonkeyMoneyEventE2OnEPS0_
// MATCH 0x5d7170 _ZThn616_N11CGameScreenD1Ev
// MATCH 0x5d7178 _ZThn616_N11CGameScreenD0Ev
// MATCH 0x5d7194 _ZN9CObserverI15CGiveAgentEventE7ReceiveEP6IEventPb
// MATCH 0x5d71d4 _ZN9CObserverI15CGiveAgentEventE11ManagerGoneEv
// MATCH 0x5d71dc _ZN9CObserverI15CGiveAgentEventE2OnEPS0_
// MATCH 0x5d71e0 _ZThn632_N11CGameScreenD1Ev
// MATCH 0x5d71e8 _ZThn632_N11CGameScreenD0Ev
// MATCH 0x5d7204 _ZN9CObserverI19CTowerUnlockedEventE7ReceiveEP6IEventPb
// MATCH 0x5d7244 _ZN9CObserverI19CTowerUnlockedEventE11ManagerGoneEv
// MATCH 0x5d724c _ZN9CObserverI19CTowerUnlockedEventE2OnEPS0_
// MATCH 0x5d7250 _ZThn648_N11CGameScreenD1Ev
// MATCH 0x5d7258 _ZThn648_N11CGameScreenD0Ev
// MATCH 0x5d7274 _ZN9CObserverI20CTowerLeveledUpEventE7ReceiveEP6IEventPb
// MATCH 0x5d72b4 _ZN9CObserverI20CTowerLeveledUpEventE11ManagerGoneEv
// MATCH 0x5d72bc _ZN9CObserverI20CTowerLeveledUpEventE2OnEPS0_
// MATCH 0x5d72c0 _ZThn664_N11CGameScreenD1Ev
// MATCH 0x5d72c8 _ZThn664_N11CGameScreenD0Ev
// MATCH 0x5d72e4 _ZN9CObserverI14CTipPopupEventE7ReceiveEP6IEventPb
// MATCH 0x5d7324 _ZN9CObserverI14CTipPopupEventE11ManagerGoneEv
// MATCH 0x5d732c _ZN9CObserverI14CTipPopupEventE2OnEPS0_
// MATCH 0x5d7330 _ZThn680_N11CGameScreenD1Ev
// MATCH 0x5d7338 _ZThn680_N11CGameScreenD0Ev
// MATCH 0x5d7354 _ZThn696_N11CGameScreenD1Ev
// MATCH 0x5d735c _ZThn696_N11CGameScreenD0Ev
// MATCH 0x5d7378 _ZN9CObserverI13CWonGameEventE7ReceiveEP6IEventPb
// MATCH 0x5d73b8 _ZN9CObserverI13CWonGameEventE11ManagerGoneEv
// MATCH 0x5d73c0 _ZN9CObserverI13CWonGameEventE2OnEPS0_
// MATCH 0x5d73c4 _ZThn712_N11CGameScreenD1Ev
// MATCH 0x5d73cc _ZThn712_N11CGameScreenD0Ev
// MATCH 0x5d73e8 _ZThn728_N11CGameScreenD1Ev
// MATCH 0x5d73f0 _ZThn728_N11CGameScreenD0Ev
// MATCH 0x5d740c _ZN9CObserverI18CMoneyUpdatedEventE7ReceiveEP6IEventPb
// MATCH 0x5d744c _ZN9CObserverI18CMoneyUpdatedEventE11ManagerGoneEv
// MATCH 0x5d7454 _ZN9CObserverI18CMoneyUpdatedEventE2OnEPS0_
// MATCH 0x5d7458 _ZThn744_N11CGameScreenD1Ev
// MATCH 0x5d7460 _ZThn744_N11CGameScreenD0Ev
// MATCH 0x5d747c _ZThn752_N11CGameScreenD1Ev
// MATCH 0x5d7484 _ZThn752_N11CGameScreenD0Ev
// MATCH 0x5d74a0 _ZThn768_N11CGameScreenD1Ev
// MATCH 0x5d74a8 _ZThn768_N11CGameScreenD0Ev
// MATCH 0x5d74c4 _ZN9CObserverI25CBloonStunProjectileEventE7ReceiveEP6IEventPb
// MATCH 0x5d7504 _ZN9CObserverI25CBloonStunProjectileEventE11ManagerGoneEv
// MATCH 0x5d750c _ZN9CObserverI25CBloonStunProjectileEventE2OnEPS0_
// MATCH 0x5d7510 _ZThn784_N11CGameScreenD1Ev
// MATCH 0x5d7518 _ZThn784_N11CGameScreenD0Ev
// MATCH 0x5d7534 _ZThn800_N11CGameScreenD1Ev
// MATCH 0x5d753c _ZThn800_N11CGameScreenD0Ev
// MATCH 0x5d7558 _ZThn816_N11CGameScreenD1Ev
// MATCH 0x5d7560 _ZThn816_N11CGameScreenD0Ev
// MATCH 0x5d757c _ZThn832_N11CGameScreenD1Ev
// MATCH 0x5d7584 _ZThn832_N11CGameScreenD0Ev
// MATCH 0x5d75a0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType15EEE7ReceiveEP6IEventPb
// MATCH 0x5d75e0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType15EEE11ManagerGoneEv
// MATCH 0x5d75e8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType15EEE2OnEPS2_
// MATCH 0x5d75ec _ZThn848_N11CGameScreenD1Ev
// MATCH 0x5d75f4 _ZThn848_N11CGameScreenD0Ev
// MATCH 0x5d7610 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType16EEE7ReceiveEP6IEventPb
// MATCH 0x5d7650 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType16EEE11ManagerGoneEv
// MATCH 0x5d7658 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType16EEE2OnEPS2_
// MATCH 0x5d765c _ZThn864_N11CGameScreenD1Ev
// MATCH 0x5d7664 _ZThn864_N11CGameScreenD0Ev
// MATCH 0x5d7680 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType13EEE7ReceiveEP6IEventPb
// MATCH 0x5d76c0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType13EEE11ManagerGoneEv
// MATCH 0x5d76c8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType13EEE2OnEPS2_
// MATCH 0x5d76cc _ZThn880_N11CGameScreenD1Ev
// MATCH 0x5d76d4 _ZThn880_N11CGameScreenD0Ev
// MATCH 0x5d76f0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType14EEE7ReceiveEP6IEventPb
// MATCH 0x5d7730 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType14EEE11ManagerGoneEv
// MATCH 0x5d7738 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType14EEE2OnEPS2_
// MATCH 0x5d773c _ZThn896_N11CGameScreenD1Ev
// MATCH 0x5d7744 _ZThn896_N11CGameScreenD0Ev
// MATCH 0x5d7760 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType18EEE7ReceiveEP6IEventPb
// MATCH 0x5d77a0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType18EEE11ManagerGoneEv
// MATCH 0x5d77a8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType18EEE2OnEPS2_
// MATCH 0x5d77ac _ZThn912_N11CGameScreenD1Ev
// MATCH 0x5d77b4 _ZThn912_N11CGameScreenD0Ev
// MATCH 0x5d77d0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType35EEE7ReceiveEP6IEventPb
// MATCH 0x5d7810 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType35EEE11ManagerGoneEv
// MATCH 0x5d7818 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType35EEE2OnEPS2_
// MATCH 0x5d781c _ZThn928_N11CGameScreenD1Ev
// MATCH 0x5d7824 _ZThn928_N11CGameScreenD0Ev
// MATCH 0x5d7840 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType19EEE7ReceiveEP6IEventPb
// MATCH 0x5d7880 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType19EEE11ManagerGoneEv
// MATCH 0x5d7888 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType19EEE2OnEPS2_
// MATCH 0x5d788c _ZThn944_N11CGameScreenD1Ev
// MATCH 0x5d7894 _ZThn944_N11CGameScreenD0Ev
// MATCH 0x5d78b0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType28EEE7ReceiveEP6IEventPb
// MATCH 0x5d78f0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType28EEE11ManagerGoneEv
// MATCH 0x5d78f8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType28EEE2OnEPS2_
// MATCH 0x5d78fc _ZThn960_N11CGameScreenD1Ev
// MATCH 0x5d7904 _ZThn960_N11CGameScreenD0Ev
// MATCH 0x5d7920 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType8EEE7ReceiveEP6IEventPb
// MATCH 0x5d7960 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType8EEE11ManagerGoneEv
// MATCH 0x5d7968 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType8EEE2OnEPS2_
// MATCH 0x5d796c _ZThn976_N11CGameScreenD1Ev
// MATCH 0x5d7974 _ZThn976_N11CGameScreenD0Ev
// MATCH 0x5d7990 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType31EEE7ReceiveEP6IEventPb
// MATCH 0x5d79d0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType31EEE11ManagerGoneEv
// MATCH 0x5d79d8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType31EEE2OnEPS2_
// MATCH 0x5d79dc _ZThn992_N11CGameScreenD1Ev
// MATCH 0x5d79e4 _ZThn992_N11CGameScreenD0Ev
// MATCH 0x5d7a00 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType34EEE7ReceiveEP6IEventPb
// MATCH 0x5d7a40 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType34EEE11ManagerGoneEv
// MATCH 0x5d7a48 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType34EEE2OnEPS2_
// MATCH 0x5d7a4c _ZThn1008_N11CGameScreenD1Ev
// MATCH 0x5d7a54 _ZThn1008_N11CGameScreenD0Ev
// MATCH 0x5d7a70 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType32EEE7ReceiveEP6IEventPb
// MATCH 0x5d7ab0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType32EEE11ManagerGoneEv
// MATCH 0x5d7ab8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType32EEE2OnEPS2_
// MATCH 0x5d7abc _ZThn1024_N11CGameScreenD1Ev
// MATCH 0x5d7ac4 _ZThn1024_N11CGameScreenD0Ev
// MATCH 0x5d7ae0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType33EEE7ReceiveEP6IEventPb
// MATCH 0x5d7b20 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType33EEE11ManagerGoneEv
// MATCH 0x5d7b28 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType33EEE2OnEPS2_
// MATCH 0x5d7b2c _ZThn1040_N11CGameScreenD1Ev
// MATCH 0x5d7b34 _ZThn1040_N11CGameScreenD0Ev
// MATCH 0x5d7b50 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType20EEE7ReceiveEP6IEventPb
// MATCH 0x5d7b90 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType20EEE11ManagerGoneEv
// MATCH 0x5d7b98 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType20EEE2OnEPS2_
// MATCH 0x5d7b9c _ZThn1056_N11CGameScreenD1Ev
// MATCH 0x5d7ba4 _ZThn1056_N11CGameScreenD0Ev
// MATCH 0x5d7bc0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType9EEE7ReceiveEP6IEventPb
// MATCH 0x5d7c00 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType9EEE11ManagerGoneEv
// MATCH 0x5d7c08 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType9EEE2OnEPS2_
// MATCH 0x5d7c0c _ZThn1072_N11CGameScreenD1Ev
// MATCH 0x5d7c14 _ZThn1072_N11CGameScreenD0Ev
// MATCH 0x5d7c30 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType27EEE7ReceiveEP6IEventPb
// MATCH 0x5d7c70 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType27EEE11ManagerGoneEv
// MATCH 0x5d7c78 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType27EEE2OnEPS2_
// MATCH 0x5d7c7c _ZThn1088_N11CGameScreenD1Ev
// MATCH 0x5d7c84 _ZThn1088_N11CGameScreenD0Ev
// MATCH 0x5d7ca0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType30EEE7ReceiveEP6IEventPb
// MATCH 0x5d7ce0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType30EEE11ManagerGoneEv
// MATCH 0x5d7ce8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType30EEE2OnEPS2_
// MATCH 0x5d7cec _ZThn1104_N11CGameScreenD1Ev
// MATCH 0x5d7cf4 _ZThn1104_N11CGameScreenD0Ev
// MATCH 0x5d7d10 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType21EEE7ReceiveEP6IEventPb
// MATCH 0x5d7d50 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType21EEE11ManagerGoneEv
// MATCH 0x5d7d58 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType21EEE2OnEPS2_
// MATCH 0x5d7d5c _ZThn1120_N11CGameScreenD1Ev
// MATCH 0x5d7d64 _ZThn1120_N11CGameScreenD0Ev
// MATCH 0x5d7d80 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType29EEE7ReceiveEP6IEventPb
// MATCH 0x5d7dc0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType29EEE11ManagerGoneEv
// MATCH 0x5d7dc8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType29EEE2OnEPS2_
// MATCH 0x5d7dcc _ZThn1136_N11CGameScreenD1Ev
// MATCH 0x5d7dd4 _ZThn1136_N11CGameScreenD0Ev
// MATCH 0x5d7df0 _ZThn1152_N11CGameScreenD1Ev
// MATCH 0x5d7df8 _ZThn1152_N11CGameScreenD0Ev
// MATCH 0x5d7e14 _ZThn1168_N11CGameScreenD1Ev
// MATCH 0x5d7e1c _ZThn1168_N11CGameScreenD0Ev
// MATCH 0x5d7e38 _ZThn1184_N11CGameScreenD1Ev
// MATCH 0x5d7e40 _ZThn1184_N11CGameScreenD0Ev
// MATCH 0x5d7e5c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType17EEE7ReceiveEP6IEventPb
// MATCH 0x5d7e9c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType17EEE11ManagerGoneEv
// MATCH 0x5d7ea4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType17EEE2OnEPS2_
// MATCH 0x5d7ea8 _ZThn1200_N11CGameScreenD1Ev
// MATCH 0x5d7eb0 _ZThn1200_N11CGameScreenD0Ev
// MATCH 0x5d7ecc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType42EEE7ReceiveEP6IEventPb
// MATCH 0x5d7f0c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType42EEE11ManagerGoneEv
// MATCH 0x5d7f14 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType42EEE2OnEPS2_
// MATCH 0x5d7f18 _ZN11CPopupEventD0Ev
// MATCH 0x5d7f1c _ZN14CRoundSetEventD0Ev
// MATCH 0x5d7f20 _ZN19CFastForwardUpdatedD0Ev
// MATCH 0x5d7f24 _ZN12SGameHudDataD0Ev
// MATCH 0x5d7f28 _ZN18SInGameBordersDataD0Ev
// MATCH 0x5d7f2c _ZN14CLostGameEventD0Ev
// MATCH 0x5d7f30 _ZN5boost6detail18sp_counted_impl_pdIPNS_2io18basic_altstringbufIcNSt6__ndk111char_traitsIcEENS4_9allocatorIcEEEENS2_22basic_oaltstringstreamIcS6_S8_E5No_OpEED0Ev
// MATCH 0x5d7f34 _ZN17CGameNetworkEventIL17eNetworkEventType39EED0Ev
// MATCH 0x5d7ffc _ZN5boost2io12too_few_argsD0Ev
// MATCH 0x5d8068 _ZN24CTowerPurchaseAgentEventD0Ev
// MATCH 0x5d806c _ZN19CTowerUnlockedEventD0Ev
// MATCH 0x5d8070 _ZN20CTowerLeveledUpEventD0Ev
// MATCH 0x5d8074 _ZN19SCollectedCashEventD0Ev
// MATCH 0x5d8078 _ZN14CTipPopupEventD0Ev
// MATCH 0x5d807c _ZN20CDisconnectGameEventD2Ev
// MATCH 0x5d809c _ZN20CDisconnectGameEventD0Ev
// MATCH 0x5d80cc _ZN9CObserverI15CGiveMoneyEventED2Ev
// MATCH 0x5d8108 _ZN9CObserverI15CGiveMoneyEventED0Ev
// MATCH 0x5d8144 _ZN9CObserverI15CGiveMoneyEventE2OnEPS0_Pb
// MATCH 0x5d8150 _ZN9CObserverI15CGiveLivesEventED2Ev
// MATCH 0x5d818c _ZN9CObserverI15CGiveLivesEventED0Ev
// MATCH 0x5d81c8 _ZN9CObserverI15CGiveLivesEventE2OnEPS0_Pb
// MATCH 0x5d81d4 _ZN9CObserverI21CGiveMonkeyMoneyEventED2Ev
// MATCH 0x5d8210 _ZN9CObserverI21CGiveMonkeyMoneyEventED0Ev
// MATCH 0x5d824c _ZN9CObserverI21CGiveMonkeyMoneyEventE2OnEPS0_Pb
// MATCH 0x5d8258 _ZN9CObserverI15CGiveAgentEventED2Ev
// MATCH 0x5d8294 _ZN9CObserverI15CGiveAgentEventED0Ev
// MATCH 0x5d82d0 _ZN9CObserverI15CGiveAgentEventE2OnEPS0_Pb
// MATCH 0x5d82dc _ZN9CObserverI19CTowerUnlockedEventED2Ev
// MATCH 0x5d8318 _ZN9CObserverI19CTowerUnlockedEventED0Ev
// MATCH 0x5d8354 _ZN9CObserverI19CTowerUnlockedEventE2OnEPS0_Pb
// MATCH 0x5d8360 _ZN9CObserverI20CTowerLeveledUpEventED2Ev
// MATCH 0x5d839c _ZN9CObserverI20CTowerLeveledUpEventED0Ev
// MATCH 0x5d83d8 _ZN9CObserverI20CTowerLeveledUpEventE2OnEPS0_Pb
// MATCH 0x5d83e4 _ZN9CObserverI14CTipPopupEventED2Ev
// MATCH 0x5d8420 _ZN9CObserverI14CTipPopupEventED0Ev
// MATCH 0x5d845c _ZN9CObserverI14CTipPopupEventE2OnEPS0_Pb
// MATCH 0x5d8468 _ZN9CObserverI13CWonGameEventED2Ev
// MATCH 0x5d84a4 _ZN9CObserverI13CWonGameEventED0Ev
// MATCH 0x5d84e0 _ZN9CObserverI13CWonGameEventE2OnEPS0_Pb
// MATCH 0x5d84ec _ZN9CObserverI18CMoneyUpdatedEventED2Ev
// MATCH 0x5d8528 _ZN9CObserverI18CMoneyUpdatedEventED0Ev
// MATCH 0x5d8564 _ZN9CObserverI18CMoneyUpdatedEventE2OnEPS0_Pb
// MATCH 0x5d8570 _ZN9CObserverI25CBloonStunProjectileEventED2Ev
// MATCH 0x5d85ac _ZN9CObserverI25CBloonStunProjectileEventED0Ev
// MATCH 0x5d85e8 _ZN9CObserverI25CBloonStunProjectileEventE2OnEPS0_Pb
// MATCH 0x5d85f4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType15EEED2Ev
// MATCH 0x5d8630 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType15EEED0Ev
// MATCH 0x5d866c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType15EEE2OnEPS2_Pb
// MATCH 0x5d8678 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType16EEED2Ev
// MATCH 0x5d86b4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType16EEED0Ev
// MATCH 0x5d86f0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType16EEE2OnEPS2_Pb
// MATCH 0x5d86fc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType13EEED2Ev
// MATCH 0x5d8738 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType13EEED0Ev
// MATCH 0x5d8774 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType13EEE2OnEPS2_Pb
// MATCH 0x5d8780 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType14EEED2Ev
// MATCH 0x5d87bc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType14EEED0Ev
// MATCH 0x5d87f8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType14EEE2OnEPS2_Pb
// MATCH 0x5d8804 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType18EEED2Ev
// MATCH 0x5d8840 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType18EEED0Ev
// MATCH 0x5d887c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType18EEE2OnEPS2_Pb
// MATCH 0x5d8888 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType35EEED2Ev
// MATCH 0x5d88c4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType35EEED0Ev
// MATCH 0x5d8900 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType35EEE2OnEPS2_Pb
// MATCH 0x5d890c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType19EEED2Ev
// MATCH 0x5d8948 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType19EEED0Ev
// MATCH 0x5d8984 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType19EEE2OnEPS2_Pb
// MATCH 0x5d8990 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType28EEED2Ev
// MATCH 0x5d89cc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType28EEED0Ev
// MATCH 0x5d8a08 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType28EEE2OnEPS2_Pb
// MATCH 0x5d8a14 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType8EEED2Ev
// MATCH 0x5d8a50 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType8EEED0Ev
// MATCH 0x5d8a8c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType8EEE2OnEPS2_Pb
// MATCH 0x5d8a98 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType31EEED2Ev
// MATCH 0x5d8ad4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType31EEED0Ev
// MATCH 0x5d8b10 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType31EEE2OnEPS2_Pb
// MATCH 0x5d8b1c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType34EEED2Ev
// MATCH 0x5d8b58 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType34EEED0Ev
// MATCH 0x5d8b94 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType34EEE2OnEPS2_Pb
// MATCH 0x5d8ba0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType32EEED2Ev
// MATCH 0x5d8bdc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType32EEED0Ev
// MATCH 0x5d8c18 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType32EEE2OnEPS2_Pb
// MATCH 0x5d8c24 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType33EEED2Ev
// MATCH 0x5d8c60 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType33EEED0Ev
// MATCH 0x5d8c9c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType33EEE2OnEPS2_Pb
// MATCH 0x5d8ca8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType20EEED2Ev
// MATCH 0x5d8ce4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType20EEED0Ev
// MATCH 0x5d8d20 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType20EEE2OnEPS2_Pb
// MATCH 0x5d8d2c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType9EEED2Ev
// MATCH 0x5d8d68 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType9EEED0Ev
// MATCH 0x5d8da4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType9EEE2OnEPS2_Pb
// MATCH 0x5d8db0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType27EEED2Ev
// MATCH 0x5d8dec _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType27EEED0Ev
// MATCH 0x5d8e28 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType27EEE2OnEPS2_Pb
// MATCH 0x5d8e34 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType30EEED2Ev
// MATCH 0x5d8e70 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType30EEED0Ev
// MATCH 0x5d8eac _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType30EEE2OnEPS2_Pb
// MATCH 0x5d8eb8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType21EEED2Ev
// MATCH 0x5d8ef4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType21EEED0Ev
// MATCH 0x5d8f30 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType21EEE2OnEPS2_Pb
// MATCH 0x5d8f3c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType29EEED2Ev
// MATCH 0x5d8f78 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType29EEED0Ev
// MATCH 0x5d8fb4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType29EEE2OnEPS2_Pb
// MATCH 0x5d8fc0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType17EEED2Ev
// MATCH 0x5d8ffc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType17EEED0Ev
// MATCH 0x5d9038 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType17EEE2OnEPS2_Pb
// MATCH 0x5d9044 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType42EEED2Ev
// MATCH 0x5d9080 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType42EEED0Ev
// MATCH 0x5d90bc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType42EEE2OnEPS2_Pb
// MATCH 0x5d922c _ZNSt6__ndk16vectorI20SAchievementProgressNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x5d93c8 _ZNSt6__ndk114__split_bufferI20SAchievementProgressRNS_9allocatorIS1_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/effect_names.h"
#include "../constants/sound_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "game_screen.h"
#include <algorithm>
#include <ctime>
//@LIST
//@END

#define ON(n) void CGameScreen::On(CGameNetworkEvent<(eNetworkEventType)n> *event, bool *stop)
template <class T, class E> inline T *As(E *event) { return dynamic_cast<T *>(event->data); }
#define AS(T) As<T>(event)

CGameScreen::CGameScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("GameScreen", s), unknown4c0(false), lostIsQuit(false), unknown4c5(true), unknown4c8(0), unknown4d0(false),
      unknown4d1(false), unknown4d4(20), unknown4d8(3), unknown4dc(10), hitBloon(0), unknown4e8(0), flyingAgent(0),
      flightAt(-1), flightScale(-1), flight{Vec2(0, 0), Vec2(0, 0), Vec2(0, 0), Vec2(0, 0)}, countHits(false),
      unknown529(false), unknown52a(false), unknown52c(20), hitDamage(0), hitLimit(10), mapOffset(0, 0),
      step(1.0f / 60), left(0), speed(1), paused(false), fast(false), unknown7df(false), loseLivesWait(0),
      unknown800(false), unknown808(0), border(0), map(0), rules(0), gameSetup(0), data(0),  unknown840(0), unknown848(0), unknown850(0), unknown858(0), unknown860(0), unknown868(false), unknown869(false), unknown86a(false), unknown86b(false), unknown86c(1), hero(0),
      profile(s->profile), profiles(), unknown8d8(0), unknown8e0(0), snowFall(0), partnerReady(false),
      partnerRound(0), unknown900(0.1f), moneyChanged(true), unknown908(-1), unknown90c(0), unknown910(-1) {}

CGameScreen::~CGameScreen() {}

// The highest level of a lab upgrade that this many points reach.
void CGameScreen::LoadMap(std::string track, int, bool unknown3, bool unknown4, bool unknown5) {
  unknown4c1[0] = unknown4;
  unknown4c1[1] = unknown5;
  if (map) {
    delete map;
    map = 0;
  }
  map = new CMap(systems);
  int width = CScreen::Instance()->width;
  float space = width;
  if (CScreen::HasSideBar()) {
    SSpriteInfo *info = textures->GetSpriteInfoPtr("in_game_hud", "side_hud_bg");
    space -= (int)(info->width - CMap::GetBorder());
    if (space > 480) {
      border = new CBasePositionableObject();
      border->SetPosition(Vec2(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight()) * 0.5f);
      CSprite *sprite = new CSprite(Vec2(0, 0), info, false);
      sprite->SetPosition(-240, -sprite->halfHeight);
      sprite->SetAnchor(1, 3);
      sprite->SetParent(border);
      sprite->SetDepth(-1);
    }
  } else if (width > 480) {
    std::string folder = "Assets/JSON/UILayout/";
    border = new CCompoundSprite(Vec2(CScreen::Instance()->GetWidth(), CScreen::Instance()->GetHeight()) * 0.5f,
                                 textures->GetCompoundSprite(folder, "android_wooden_border.json", true), 0);
  }
  int kind = unknown3;
  Vec2 at((space - 480) * 0.5f, 0.f);
  if (CScreen::HasSideBar() && border) {
    if (at.x > 0) at.x *= 2;
    border->SetX(at.x + 240);
  }
  mapOffset.x = at.x;
  mapOffset.y = at.y;
  if (map->Load(track, kind, &at, unknown4, setup.mode == 0)) systems->SetMap(map);
}

// The name of the first friend who is still there.
std::string PartnerName(const std::map<int, CFriend *> &friends) {
  for (int i = 0; i < 6; i++) {
    std::map<int, CFriend *>::const_iterator f = friends.find(i);
    if (f == friends.end()) continue;
    CFriend *other = f->second;
    if (other && other->IsConnected()) return other->GetName();
  }
  return "PLAYER";
}

// The numbers of the game: from the saved game, or new ones with the seasonal events that count for it.
void CGameScreen::SetupCoopProfile(const SGameScreenPacket &packet) {
  if (data) {
    delete data;
    data = 0;
  }
  data = new CGameData(systems, setup.side);
  std::string file = CGameData::GetFileName(setup.mode);
  if (files->Exists(file, files->policy) && CanSave()) {
    systems->SetData(data);
    data->Load(setup.mode, true);
    systems->towers->Sort();
  } else if (!packet.preferredMonkey.name.empty() && packet.preferredMonkey.value >= 0) {
    SPreferredMonkeyInfo info = systems->preferredMonkeys->GetInfo(packet.preferredMonkey.value, packet.preferredMonkey.name);
    if (info.IsActive()) data->SetPreferredMonkey(info);
  } else if (!packet.monkeyTeam.name.empty() && packet.monkeyTeam.value >= 0) {
    SMonkeyTeamInfo info = systems->monkeyTeams->GetInfo(packet.monkeyTeam.value, packet.monkeyTeam.name);
    if (info.IsActive()) data->SetMonkeyTeam(info);
  }
  {
    const SPreferredMonkeyInfo *preferred = data->GetPreferredMonkey();
    if (preferred && preferred->IsActive()) {
      unsigned long types = 0;
      for (std::map<std::string, int>::const_iterator i = preferred->towers.begin(); i != preferred->towers.end(); ++i)
        types |= systems->towerFactory->names.Find(0, i->first);
      rules->discountTowers = types;
      rules->SetTowerDiscount(preferred->towerDiscount);
      rules->SetUpgradeDiscount(preferred->upgradeDiscount);
    }
  }
  {
    const SMonkeyTeamInfo *team = data->GetMonkeyTeam();
    if (team && team->IsActive()) {
      unsigned long types = 0;
      for (std::vector<std::string>::const_iterator i = team->towers.begin(); i != team->towers.end(); ++i)
        types |= systems->towerFactory->names.Find(0, *i);
      rules->discountTowers2 = types;
      rules->SetTowerDiscount2(team->towerDiscount);
      rules->SetUpgradeDiscount2(team->upgradeDiscount);
    }
  }
  ReloadProfiles();
  std::string name = PartnerName(*friends);
  data->partnerName = name;
  data->partner = setup.partner;
  data->SetSide(setup.side);
  systems->SetData(data);
}

static unsigned LabLevel(const std::vector<unsigned> &gateway, unsigned points) {
  for (unsigned level = 0; level < gateway.size(); level++)
    if (gateway[level] > points) return level;
  return gateway.size();
}

// The rules of the mode, changed by what the labs of the players do.
void CGameScreen::SetupGameRules(const SGameScreenPacket &packet) {
  CGameRuleFactory factory;
  factory.SetSystems(systems);
  for (size_t i = 0; packet.modes.size() > i; i++) factory.base = factory.GetInfo(packet.modes[i]);
  CGameRules *plain = factory.Make(packet.modes.back(), 0);
  unsigned partnerSabotage = 0;
  if (systems->coop->coop) {
    std::vector<std::string> names = setup.partner.labs;
    std::vector<unsigned> values = setup.partner.labValues;
    for (size_t i = 0; names.size() > i; i++)
      if (names[i] == "BigBloonSabotage")
        partnerSabotage = LabLevel(systems->labs->GetInfo("BigBloonSabotage.json")->levelGateway, values[i]);
  }
  factory.copiesBase = false;
  for (unsigned i = 0; i < profile->labs.size(); i++) {
    std::string name = profile->labs[i];
    if (!plain->IsLabAllowed(name)) continue;
    SLabInfo *lab = systems->labs->GetInfo(name + ".json");
    unsigned level = LabLevel(lab->levelGateway, profile->GetLabValue(name));
    if (name == "BigBloonSabotage") {
      level = partnerSabotage > level ? partnerSabotage : level;
      partnerSabotage = 0;
    }
    if (level > 0 && level < lab->levels.size() + 1) factory.ApplyAdjustment(lab->levels[level - 1].factoryData);
  }
  if (partnerSabotage > 0) {
    SLabInfo *lab = systems->labs->GetInfo("BigBloonSabotage.json");
    factory.ApplyAdjustment(lab->levels[partnerSabotage - 1].factoryData);
  }
  factory.copiesBase = true;
  delete plain;
  if (rules) {
    delete rules;
    rules = 0;
  }
  if (!packet.extraRules.empty()) rules = factory.InstantiateFromJSON(packet.extraRules, "AdditionalRules", 0);
  else rules = factory.Make(packet.modes.back(), 0);
  if (packet.allowedTowers) rules->lockedTowers = ~*packet.allowedTowers;
  if (setup.mode == 5) rules->lockedTowers |= 0x300000000;
  systems->SetRules(rules);
  int seconds = systems->rules->loseLivesGracePeriod + systems->rules->loseLivesTimer;
  if (seconds > 0) {
    unknown7df = true;
    loseLivesWait = seconds;
  }
}

// What the game starts with: the mode's own setup, then labs, then the towers that stand there from the start.
void CGameScreen::SetupGameSetup(const SGameScreenPacket &packet, bool resumed) {
  if (gameSetup) {
    delete gameSetup;
    gameSetup = 0;
  }
  CGameSetupFactory factory;
  factory.SetSystems(systems);
  for (size_t i = 0; packet.modes.size() > i; i++) factory.base = factory.GetInfo(packet.modes[i]);
  if (!packet.extraRules.empty()) {
    SGameSetup *extra = factory.GetInfo(packet.extraRules, "AdditionalRules");
    factory.base = extra;
  }
  unsigned partnerSabotage = 0;
  unsigned partnerLives = 0;
  if (systems->coop->coop) {
    std::vector<std::string> names = systems->data->partner.labs;
    std::vector<unsigned> values = systems->data->partner.labValues;
    for (int i = 0; i < names.size(); i++) {
      if (names[i] == "BigBloonSabotage")
        partnerSabotage = LabLevel(systems->labs->GetInfo("BigBloonSabotage.json")->levelGateway, values[i]);
      else if (names[i] == "StartingLives")
        partnerLives = LabLevel(systems->labs->GetInfo("StartingLives.json")->levelGateway, values[i]);
    }
  }
  factory.copiesBase = false;
  for (unsigned i = 0; i < profile->labs.size(); i++) {
    std::string name = profile->labs[i];
    if (!rules->IsLabAllowed(name)) continue;
    SLabInfo *lab = systems->labs->GetInfo(name + ".json");
    unsigned level = LabLevel(lab->levelGateway, profile->GetLabValue(name));
    if (name == "BigBloonSabotage") {
      level = partnerSabotage > level ? partnerSabotage : level;
      partnerSabotage = 0;
    } else if (name == "StartingLives") {
      if (packet.unknown8 == 3) continue;
      level = partnerLives > level ? partnerLives : level;
      partnerLives = 0;
    }
    if (level > 0 && level - 1 < lab->levels.size()) factory.ApplyAdjustment(lab->levels[level - 1].factoryData);
  }
  if (partnerSabotage > 0) {
    SLabInfo *lab = systems->labs->GetInfo("BigBloonSabotage.json");
    factory.ApplyAdjustment(lab->levels[partnerSabotage - 1].factoryData);
  }
  if (partnerLives > 0 && packet.unknown8 != 3) {
    SLabInfo *lab = systems->labs->GetInfo("StartingLives.json");
    factory.ApplyAdjustment(lab->levels[partnerLives - 1].factoryData);
  }
  factory.copiesBase = true;
  json_spirit::mObject empty;
  gameSetup = factory.InstantiateFromJSON(empty, "EmptyRules", 0);
  for (size_t i = 0; gameSetup->roundFiles.size() > i; i++) systems->rounds->AddRoundFile(gameSetup->roundFiles[i]);
  if (!resumed) {
    for (size_t i = 0; gameSetup->towers.size() > i; i++) {
      const PlacedTower &placed = gameSetup->towers[i];
      CBaseTower *tower = systems->towerFactory->CreateByName(placed.type + ".tower", data ? data->nextTowerId : 0);
      tower->SetPosition(Vec2(placed.position[0], placed.position[1]) + mapOffset);
      tower->unknown135 = false;
      for (unsigned j = 0; j < placed.upgrades[0]; j++) systems->towers->UpgradeTower(tower, 0, false);
      for (unsigned j = 0; j < placed.upgrades[1]; j++) systems->towers->UpgradeTower(tower, 1, false);
      tower->SetRangeColour(CColour(0, 0, 0, 0x40));
      systems->towers->Add(tower);
    }
  }
  if (setup.mode == 4) {
    gameSetup->health = systems->hunt->health;
    setup.unknown28 = systems->hunt->track;
  }
}

template <class T> inline void DeleteAll(std::vector<T *> &all) {
  for (size_t i = 0; i < all.size(); i++) {
    if (all[i]) {
      delete all[i];
      all.at(i) = 0;
    }
  }
  all.clear();
}

// Starts the game from the beginning.
void CGameScreen::Continue() {
  if (!unknown4c0) return;
  if (countHits && unknown52a) {
    countHits = false;
    setup.unknowne4 = 1;
    setup.unknowne8 = -1;
  }
  unknown4c8 = 0;
  unknown4dc = 10;
  unknown86b = false;
  unknown869 = false;
  unknown86a = false;
  unknown529 = false;
  unknown52a = false;
  unknown4d4 = 20;
  unknown4d8 = 3;
  hitBloon = 0;
  unknown52c = 20;
  partnerRound = -1;
  unknown910 = -1;
  unknown4d0 = setup.mode == 5;
  if (setup.unknowne4 != 1 && setup.unknowne8 != -1) {
    std::string popup = "BloonHuntInfoScreen_Golden";
    if (!profile->HasSeen(popup)) popups.push(new CPopupEvent(9));
  }
  CBaseScreen *hud = screens->Find("GameHudScreen");
  if (hud) hud->Remove(hud);
  speed = 1;
  systems->events->Dispatch(new CFastForwardUpdated(false));
  std::string file = CGameData::GetFileName(setup.mode);
  if (files->Exists(file, files->policy) && setup.mode != 4 && CanSave()) files->FileDelete(file, files->policy);
  systems->rounds->unknown34 = false;
  systems->Clear();
  LoadMap(setup.track, 0, false, setup.unknowna2, setup.unknowna3);
  SetupGameRules(setup);
  SetupCoopProfile(setup);
  SetupGameSetup(setup, false);
  data->Setup(map->GetName(), setup.unknown28, setup.unknown58, setup.mode, setup.unknown8, setup.kind, gameSetup, profile->GetSpecialtyList(),
              setup.unknowna2, setup.unknowna3, setup.unknowna4, setup.unknowna8, setup.unknown188, setup.unknown1a0, setup.unknown1a4,
              setup.unknownc8, setup.unknowne4, setup.unknowne8, setup.unknowne0, setup.unknownec, setup.unknownf0, setup.unknownf4,
              setup.unknownf8, setup.unknown100, setup.extraRules, setup.allowedTowers ? *setup.allowedTowers : 0);
  hero = systems->towerFactory->CreateByName("GameDummy.tower", data->side);
  hero->SetPosition(-200, 0);
  hero->unknown135 = false;
  hero->unknown148 = false;
  setup.hero = hero;
  int mode = setup.mode;
  if (mode == 7) {
    if (setup.crucible.value != -1 && setup.crucible.name != "") {
      SCrucibleInfo info = systems->crucible->GetInfo(setup.crucible.value, setup.crucible.name);
      if (info.IsActive()) {
        systems->data->SetCrucible(info);
        systems->map->props->SetFrameRate(17);
        systems->map->props->AddProp("the_crucible_left_plinth_glow.json");
        systems->map->props->AddProp("the_crucible_plinth_glow_right.json");
      }
    }
  } else if (mode == 8) {
    if (setup.mixNMatch.value != -1 && setup.mixNMatch.name != "") {
      SMixNMatchInfo info = systems->mixNMatch->GetInfo(setup.mixNMatch.value, setup.mixNMatch.name);
      if (info.IsActive()) systems->data->SetMixNMatch(info);
    }
  }
  if (HasBit(profile->unknown298 | (setup.coop ? setup.partner.unknowna0 : 0), 0)) {
    for (size_t i = 0; i < hero->weapons.size(); i++) {
      if (hero->weapons[i] && hero->weapons[i]->GetWeapon() && hero->weapons[i]->GetWeapon()->kind == 194) {
        if (!systems->rules->waterTowerCrucible) hero->weapons[i]->active = true;
        break;
      }
    }
  }
  if (systems->rules->waterTowerCrucible) {
    int kind = systems->data->unknown78 == 7 ? 196 : 197;
    for (size_t i = 0; i < hero->weapons.size(); i++) {
      if (hero->weapons[i] && hero->weapons[i]->GetWeapon() && hero->weapons[i]->GetWeapon()->kind == kind) {
        hero->weapons[i]->active = true;
        break;
      }
    }
  }
  AddScreens(setup);
  if (profile->HasPremium("btd5doublecashmode") || profile->HasPremium("btd5doublecash_sub")) data->AddCash(data->cash);
  systems->rounds->ResetBonuses(1);
  systems->rounds->SetRound(data->round > 0 ? data->round - 1 : 0);
  if (setup.unknowna1)
    for (int i = 1; i < systems->rounds->round; i++) systems->rounds->GiveRoundBonuses(i);
  StartMusic();
  paused = false;
  over = false;
  data->unknownf0 = false;
  for (unsigned i = 0; i < unknown8a8.size(); i++) delete unknown8a8[i];
  unknown8a8.clear();
  while (!snow.empty()) {
    if (snow.back()) {
      delete snow.back();
      snow.back() = 0;
    }
    snow.pop_back();
  }
  sequencer->Set(unknown908, 1, 0, 0, 0, 1, Lerp(1.f, 2.f, rand() / (float)RAND_MAX), true);
  sequencer->Restart(unknown908);
  sequencer->Start(unknown908);
  unknown90c &= ~1;
  systems->abilities->Clear();
  DeleteAll(unknown870);
  if (unknown860) {
    delete unknown860;
    unknown860 = 0;
  }
  if (unknown4e8) {
    delete unknown4e8;
    unknown4e8 = 0;
  }
  if (systems->map->flags & 2) StartSnow();
}

// Starts the round again from the saved game.
void CGameScreen::ResetRound() {
  CBaseScreen *hud = screens->Find("GameHudScreen");
  if (hud) hud->Remove(hud);
  systems->Clear();
  LoadMap(setup.track, 0, true, setup.unknowna2, setup.unknowna3);
  SetupGameRules(setup);
  SetupCoopProfile(setup);
  SetupGameSetup(setup, true);
  data->Setup(map->GetName(), setup.unknown28, setup.unknown58, setup.mode, setup.unknown8, setup.kind, gameSetup, profile->GetSpecialtyList(),
              setup.unknowna2, setup.unknowna3, setup.unknowna4, setup.unknowna8, setup.unknown188, setup.unknown1a0, setup.unknown1a4,
              setup.unknownc8, setup.unknowne4, setup.unknowne8, setup.unknowne0, setup.unknownec, setup.unknownf0, setup.unknownf4,
              setup.unknownf8, setup.unknown100, setup.extraRules, setup.allowedTowers ? *setup.allowedTowers : 0);
  hero = systems->towerFactory->CreateByName("GameDummy.tower", data ? data->nextTowerId : 0);
  hero->SetPosition(-200, 0);
  hero->unknown135 = false;
  hero->unknown148 = false;
  setup.hero = hero;
  if (HasBit(profile->unknown298 | (setup.coop ? setup.partner.unknowna0 : 0), 0) && !data->unknown178) {
    for (size_t i = 0; i < hero->weapons.size(); i++) {
      if (hero->weapons[i] && hero->weapons[i]->GetWeapon() && hero->weapons[i]->GetWeapon()->kind == 194) {
        if (!systems->rules->waterTowerCrucible) hero->weapons[i]->active = true;
        break;
      }
    }
  }
  if (systems->rules->waterTowerCrucible) {
    int kind = systems->data->unknown78 == 7 ? 196 : 197;
    for (size_t i = 0; i < hero->weapons.size(); i++) {
      if (hero->weapons[i] && hero->weapons[i]->GetWeapon() && hero->weapons[i]->GetWeapon()->kind == kind) {
        hero->weapons[i]->active = true;
        break;
      }
    }
  }
  AddScreens(setup);
  systems->rounds->ResetBonuses(0);
  systems->rounds->SetRound(data->round);
  StartMusic();
  paused = false;
  over = false;
  data->unknownf0 = false;
  if (systems->map->flags & 2) StartSnow();
}

// Snow over the map, as if it had been falling for a minute.
void CGameScreen::StartSnow() {
  for (unsigned i = 0; i < snow.size();) {
    if (snow[i]->Has(snowFall)) {
      delete snow[i];
      snow.erase(snow.begin() + i);
    } else i++;
  }
  PlayArea area = systems->map->area;
  const float &high = area.top, &low = area.bottom;
  Vec2 top(Lerp(area.left, area.right, 0.5f), Lerp(high, low, -0.05f));
  SSpriteInfo *flake = textures->GetSpriteInfoPtr(setup.track, "snowflake");
  CParticleEmitter *emitter = new CParticleEmitter(top, flake, 0);
  emitter->SetCount(1);
  emitter->SetAngle(90, 30);
  emitter->SetLife(-1, 0);
  emitter->SetUnknown78(0, 0);
  emitter->SetSpin(0, 360);
  emitter->SetSpeed(CScreen::Instance()->width / 1.25f, 0);
  emitter->SetInterval(0.1f, false);
  emitter->SetSize(1, 0.5f);
  PARTICLES::CParticleModifier *fall = snowFall;
  emitter->modifiers.push_back(fall);
  emitter->unknownd8 = true;
  for (int i = 0; i < 3600; i++) emitter->Update(1.0 / 60.0);
  snow.push_back(emitter);
}

bool CGameScreen::CanSave() {
  if (setup.kind == 3 || setup.mode == 5 || setup.coop || setup.mode == 7 || setup.mode == 8) return false;
  return true;
}

void CGameScreen::AddScreens(const SGameScreenPacket &packet) {
  SGameHudData hud(this, &packet);
  Add(CreateScreen("GameHudScreen", CScreen::Instance()->device, systems), &hud, -1, 1);
  SInGameBordersData borders(this);
  Add(new CInGameBorders(systems), &borders, -1, 0);
}

void CGameScreen::StartMusic() {
  CMusic::Get()->Play(map->music);
  CSound::Get()->SetGroup(2, true);
  systems->bloons->LoadSounds();
  systems->towers->LoadSounds();
}

void CGameScreen::ResetMusic() {
  CMusic::Get()->speed = 1;
  CMusic::Get()->Play("main.mp3");
  CSound::Get()->SetGroup(1, true);
}

void CGameScreen::SendPopCount() {
  CPlayerProfile *p = profile;
  CSocial *social = systems->social;
  SScore s;
  s.board = "BTD5_Popped";
  s.score = p->popped;
  social->SendScore(s);
}

void CGameScreen::vf5() {
  CBaseScreen::vf5();
  unknown838 = textures->GetGroup("InGame");
  CMusic::Get()->speed = 1;
}

void CGameScreen::ContinueAfterLoss() {
  ResetRound();
  if (setup.mode != 4 && setup.unknown8 != 3) data->lives += 100;
  data->AddCash(5000);
}

void CGameScreen::Pause(bool menu) {
  if (paused) return;
  paused = true;
  CMusic::Get()->speed = 0.25f;
  if (!menu) return;
  CGameHudScreen_Phone *hud = dynamic_cast<CGameHudScreen_Phone *>(screens->Find("GameHudScreen"));
  if (hud) hud->ShowPause();
}

// In co-op each player builds on their own half.
PlayArea CGameScreen::GetPlayArea(const int &side) {
  PlayArea a = map->area;
  if (setup.coop) {
    float middle = (a.left + a.right) * 0.5f;
    if (side == 0) a.right = middle;
    else a.left = middle;
  }
  return a;
}

void CGameScreen::Resume() {
  paused = false;
  CMusic::Get()->speed = 1;
}

void CGameScreen::ToggleFastForward() {
  if (setup.coop && setup.side) {
    SendNetworkEvent(SRequestFastForward(speed < 2), connection);
  } else {
    speed = speed > 1 ? 1 : 3;
    fast = speed > 2;
    systems->events->Dispatch(new CFastForwardUpdated(speed > 2));
    SendNetworkEvent(SFastForward(speed > 2, true), connection);
  }
}

void CGameScreen::Save() {
  if (CanSave() && !lostIsQuit) data->Save();
}

void CGameScreen::vf7() {
  CBaseScreen::vf7();
  if (!TryResume()) Pause(true);
  if (setup.coop) {
    connection->Close(true);
    LostConnection();
  }
}

inline CFriend *FindFriend(const std::map<int, CFriend *> &friends, int id) {
  std::map<int, CFriend *>::const_iterator i = friends.find(id);
  return i != friends.end() ? i->second : 0;
}

void CGameScreen::LostConnection() {
  systems->events->Dispatch(new CDisconnectGameEvent(loc->GetText(260, 0)));
  CFriend *partner = FindFriend(*friends, setup.unknown1b0);
  if (partner) partner->Left();
}

void CGameScreen::ReloadProfiles() {
  if (systems->weaponFactory) systems->weaponFactory->Clear();
  if (systems->upgradeFactory) systems->upgradeFactory->Clear();
  if (systems->towerFactory) systems->towerFactory->Clear();
  if (profiles[0]) {
    delete profiles[0];
    profiles[0] = 0;
    profiles[0] = GetSkinData(0);
    systems->weaponFactory->ApplyProfile(profiles[0]);
    systems->towerFactory->ApplyProfile(profiles[0], 0);
  }
  if (profiles[1]) {
    delete profiles[1];
    profiles[1] = 0;
    profiles[1] = GetSkinData(1);
    systems->upgradeFactory->ApplyProfile(profiles[1]);
    systems->towerFactory->ApplyProfile(profiles[1], 1);
  }
}

void CGameScreen::StartRound(bool wait) {
  if (!setup.coop || !setup.side) {
    if (!wait) systems->rounds->StartNextRound();
    if (setup.coop) {
      SHostStartingARound m;
      m.roundSeed = systems->roundFactory->seed;
      m.towerSeed = time(0);
      m.time = data->time;
      SendNetworkEvent(m, connection);
      for (unsigned i = 0; i < systems->towers->towers.size(); i++) {
        CBaseTower *tower = systems->towers->towers[i];
        if (tower) tower->SeedAll(m.towerSeed);
      }
    }
  } else {
    SRequestStartRound m(systems->rounds->round);
    SendNetworkEvent(m, connection);
    CGameHudScreen_Phone *hud = dynamic_cast<CGameHudScreen_Phone *>(screens->Find("GameHudScreen"));
    if (hud) hud->ShowWaiting(true);
  }
  if (unknown529) hitBloon = 0;
}

void CGameScreen::SendNetTick() {
  SGameNetTick tick;
  tick.money = data->cash;
  systems->towers->AddTargetPoints(&tick);
  systems->aircraft->AddTargetPoints(&tick);
  if (moneyChanged || !tick.towers.empty() || !tick.aircraft.empty()) SendNetworkEvent(tick, connection);
  moneyChanged = false;
}

// Some achievements need a rank too. False: given here, or already there.
bool CGameScreen::CanGiveAchievement(const std::string &id) {
  if (profile->HasAchievement(id)) return false;
  size_t rank;
  if (id == "CgkIg-LfnpgSEAIQXA" || id == "CgkIg-LfnpgSEAIQXQ" || id == "CgkIg-LfnpgSEAIQXw" || id == "CgkIg-LfnpgSEAIQXg" ||
      id == "CgkIg-LfnpgSEAIQYA") {
    rank = 15;
  } else if (id == "CgkIg-LfnpgSEAIQYw") {
    rank = 21;
  } else if (id == "CgkIg-LfnpgSEAIQYQ" || id == "CgkIg-LfnpgSEAIQYg") {
    rank = 30;
  } else if (id == "CgkIg-LfnpgSEAIQZA") {
    rank = 51;
  } else {
    return true;
  }
  if (profile->rank > rank) {
    profile->GiveAchievement(id, true);
    return false;
  }
  return true;
}

float CGameScreen::TrackProgress() {
  float n = 0;
  const NamePair *track = TrackNames();
  for (long i = 0; i < TrackCount() && i < 22; i++, track++) {
    CPlayerProfile::Medals *m = profile->GetTrack(track->name);
    if (m && (m->unknown1b || m->unknown1a || m->unknown19)) n += 1;
  }
  return n / 22;
}

void CGameScreen::BadgeProgress(std::vector<SAchievementProgress> *out) {
  SAchievementProgress a;
  float n = 0;
  const NamePair *badge = Badges();
  for (long i = 0; i < BadgeCount(); i++, badge++) {
    if (!profile->HasBadge(badge->name)) continue;
    a.percent = 100;
    a.unknown1c = -1;
    a.id = badge->value;
    out->push_back(a);
    n += 1;
  }
  if (n > 0) {
    a.percent = n / 10 * 100;
    a.id = "CgkIg-LfnpgSEAIQGQ";
    out->push_back(a);
  }
}

void CGameScreen::UpdateFixedStep(const float &dt) {
  systems->profile->Update(files);
  left = std::min(dt * speed + left, step * 6);
  while (left >= step) {
    if (!setup.coop && paused) break;
    ProcessGame();
    left -= step;
  }
  if (setup.coop && !connection->IsAlive()) LostConnection();
  if (left < 0.001f) left = 0;
  if (sequencer->State(flightAt) != 1) {
    if (sequencer->State(flightAt) == 2) {
      systems->events->Dispatch(new CTowerPurchaseAgentEvent(flyingAgentType));
      flyingAgent->visible = false;
      if (flyingAgent) {
        delete flyingAgent;
        flyingAgent = 0;
      }
    } else if (flyingAgent) {
      float t = sequencer->Value(flightAt);
      Vec2 a = Lerp(flight[0], flight[1], t);
      Vec2 b = Lerp(flight[1], flight[2], t);
      Vec2 c = Lerp(flight[2], flight[3], t);
      Vec2 d = Lerp(a, b, t);
      Vec2 e = Lerp(b, c, t);
      Vec2 at = Lerp(d, e, t);
      flyingAgent->SetPosition(at);
      float scale = sequencer->Value(flightScale);
      flyingAgent->SetScale(scale, scale);
    }
  }
  ProcessPopUps();
}

void CGameScreen::On(CGiveMoneyEvent *event, bool *stop) {
  if (over || !rules->canEarnMoney) return;
  float money = event->money;
  if (profile->HasPremium("btd5doublecashmode") || profile->HasPremium("btd5doublecash_sub")) money *= 2;
  data->AddCash(money);
  systems->events->Dispatch(new SCollectedCashEvent(money, event->tower, event->unknown18));
}

void CGameScreen::On(CGiveLivesEvent *event, bool *stop) {
  if (over || setup.kind == 3 || setup.unknown8 == 3) return;
  data->lives += event->lives;
  Send(SOpponentSyncRetrieved(data->lives));
}

void CGameScreen::On(CGiveMonkeyMoneyEvent *event, bool *stop) {
  if (over || setup.kind == 3) return;
  profile->GiveMonkeyMoney(event->money, true);
}

void CGameScreen::On(CTowerSpawnedEvent *event, bool *stop) {
  if (!systems->rules->waterTowerCrucible || !systems->crucible) return;
  void *which = 0;
  CBaseTower *tower = event->tower;
  if (systems->map->OnPlinth(tower, &which) && !tower->unknown2ee) systems->crucible->ApplyPlinthBoost(tower, hero);
}

void CGameScreen::On(CTowerUnlockedEvent *event, bool *stop) {
  CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(event->type);
  if (info && info->hidden && event->path == 0 && event->level == 0) return;
  AddPopup(new CTowerUnlockedEvent(event->type, event->path, event->level));
}

void CGameScreen::On(CTowerLeveledUpEvent *event, bool *stop) { AddPopup(new CTowerLeveledUpEvent(event->type, event->from, event->to)); }

void CGameScreen::On(CTipPopupEvent *event, bool *stop) { AddPopup(new CTipPopupEvent(event->tip)); }

void CGameScreen::On(CTowerPurchaseAgentEvent *event, bool *stop) {
  if ((data->HasAgents() || profile->HasAgents()) && !paused) systems->events->Dispatch(new CTipPopupEvent(128));
}

void CGameScreen::On(CBloonDamagedEvent *event, bool *stop) {
  if (event->bloon->paysWhenHit) data->AddCash((double)systems->rules->bossDamageCash * ((setup.coop ? 0.5 : 1.0) * systems->rules->cashPerPopModifier));
  if (countHits && event->bloon == hitBloon) OnSuperMonkeyHit(event->damage);
}

void CGameScreen::OnSuperMonkeyHit(float damage) {
  hitDamage += damage;
  systems->bloons->hits->Show(hitBloon->GetPosition());
  while (hitDamage >= hitLimit) {
    for (size_t i = 0; i < hero->weapons.size(); i++) {
      if (!hero->weapons[i]) continue;
      CWeapon *weapon = hero->weapons[i]->GetWeapon();
      if (!weapon || weapon->kind != 198) continue;
      hero->SetTargetPoint(hitBloon->GetPosition());
      weapon->Fire();
    }
    hitDamage -= hitLimit;
  }
}

bool CGameScreen::IsLoaded() {
  CTowerFactory *f = systems->towerFactory;
  bool loaded = f->loaded;
  if (!loaded && f->ready) {
    f->Finish();
    f->ready = false;
  }
  return !loaded;
}

bool CGameScreen::IsReady() {
  bool ready = true;
  if (setup.coop) {
    Send(SNetworkEventData(8));
    ready = partnerReady;
  }
  data->unknown20 = ready;
  return ready;
}

void CGameScreen::OnTransitionDone() {
  Continue();
  NET(8)::Observe(systems->events);
}

double CGameScreen::WhenToStart() { return data->time + Now() * 0.5 * speed + 0.2f; }

void CGameScreen::OnButton(CBaseButton *button) {
  if (!button) return;
  if (button->name == "GenericConfirmNo") {
    if (lostIsQuit) systems->events->Dispatch(new CLostGameEvent(3));
    else systems->events->Dispatch(new CLostGameEvent(2));
  } else if (button->name == "GenericConfirmYes") {
    ContinueAlone();
  } else if (button->name == "BloonHuntPoppedQuit") {
    QuitBloonHunt();
  } else if (button->name == "BloonHuntPoppedContinue") {
    paused = false;
    CMusic::Get()->speed = 1;
  }
}

void CGameScreen::ContinueAlone() {
  setup.coop = false;
  int me = data->side;
  setup.side = 0;
  data->side = 0;
  for (unsigned i = 0; i < systems->towers->towers.size(); i++) {
    systems->towers->towers[i]->owner = setup.side;
    systems->towers->towers[i]->ResetWeapons();
    systems->towers->towers[i]->RefreshWeapons();
  }
  for (unsigned i = 0; i < systems->aircraft->towers.size(); i++) {
    systems->aircraft->towers[i]->owner = setup.side;
    systems->aircraft->towers[i]->ResetWeapons();
    systems->aircraft->towers[i]->RefreshWeapons();
  }
  data->AddCash(data->partner.cash);
  data->partner.cash = 0;
  systems->weaponFactory->Clear();
  systems->upgradeFactory->Clear();
  systems->towerFactory->Clear();
  systems->weaponFactory->ApplyProfile(profiles[me]);
  systems->towerFactory->ApplyProfile(profiles[me], 0);
  systems->upgradeFactory->ApplyProfile(profiles[me]);
  systems->towerFactory->ApplyProfile(profiles[me], 1);
}

void CGameScreen::On(CDisconnectGameEvent *event, bool *stop) {
  AddPopup(new CDisconnectGameEvent(*event));
  setup.coop = false;
  data->partner.freeplayDecision = 2;
}

void CGameScreen::On(CMoneyUpdatedEvent *event, bool *stop) {
  if (setup.coop) moneyChanged = true;
}

ON(13) {
  if (setup.side) return;
  AS(SRequestStartRound);
  StartRound(PartnerIsBehind());
}

ON(15) {
  if (setup.side) return;
  SRequestFastForward *m = AS(SRequestFastForward);
  if ((m->fast && speed < 2) || (!m->fast && speed > 2)) ToggleFastForward();
}

ON(16) {
  SFastForward *m = AS(SFastForward);
  speed = m->fast ? 4 : 1;
  if (m->keep) fast = speed > 2;
  systems->events->Dispatch(new CFastForwardUpdated(speed > 2));
}

static inline double HalfPing() { return Now() * 0.5; }

ON(14) {
  if (PartnerIsBehind()) return;
  SHostStartingARound *m = AS(SHostStartingARound);
  if (!systems->rounds->AllWavesSpawned() || !systems->bloons->bloons.empty() || setup.kind == 3) return;
  data->SetTime(m->time + HalfPing());
  if (systems->rounds->round == 0 && setup.side != 0) systems->roundFactory->SeedAll(m->roundSeed);
  systems->rounds->StartNextRound();
  for (unsigned i = 0; i < systems->towers->towers.size(); i++) {
    CBaseTower *tower = systems->towers->towers[i];
    if (tower) tower->SeedAll(m->towerSeed);
  }
}

ON(35) {
  SOpponentCollectedCollectable *m = AS(SOpponentCollectedCollectable);
  CBaseTower *tower;
  if (m->aircraft) tower = systems->aircraft->Find(m->tower);
  else tower = systems->towers->Find(m->tower);
  if (!tower) return;
  Vec2 at = tower->GetPosition() + m->at;
  std::vector<CCollectableTask *> found;
  systems->tasks->FindTasksInRange(13, at, 50, &found);
  for (unsigned i = 0; i < found.size(); i++) {
    CCollectableTask *task = found[i];
    if (task->IsClaimable() && !task->IsCollected()) task->Collect();
  }
}

ON(19) {
  SOpponentConfirmBuiltATower *m = AS(SOpponentConfirmBuiltATower);
  for (unsigned i = 0; i < systems->towers->waiting.size(); i++) {
    CBaseTower *tower = systems->towers->waiting[i].tower;
    if (tower->id != m->tower) continue;
    if (m->valid) {
      systems->towers->waiting[i].wait = m->time;
    } else {
      if (tower->wasFree) systems->profile->GiveFreeTower(tower->type);
      else if (tower->unknown19c) data->AddCash((unsigned)tower->unknown19c);
      else data->GiveFreeTower(tower->type);
      tower->sold = true;
      systems->towers->waiting[i].wait = -1;
    }
    return;
  }
}

ON(28) {
  SOpponentFlightPathChanged *m = AS(SOpponentFlightPathChanged);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) return;
  if (a->flightMode == 1) {
    a->SetFlightPath(m->path, false);
  } else {
    Vec2 from = a->GetPosition();
    Vec2 to = a->GetPosition();
    a->SetPatrol(from, to);
    a->SetFlightMode(m->path);
  }
}

ON(8) {
  partnerRound = 0;
  partnerReady = true;
}

ON(31) {
  SOpponentMovementPositionChanged *m = AS(SOpponentMovementPositionChanged);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) a = dynamic_cast<CAircraft *>(systems->aircraft->FindWaiting(m->tower));
  if (!a) return;
  Vec2 to = a->padTower->GetPosition() + m->to;
  a->SetFollowPoint(to);
}

ON(34) {
  SOpponentOverclock *m = AS(SOpponentOverclock);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) return;
  for (unsigned i = 0; i < tower->weapons.size(); i++) {
    if (!tower->weapons[i]) continue;
    CWeapon *weapon = tower->weapons[i]->GetWeapon();
    if (!weapon || weapon->kind != 181) continue;
    Overclock(systems, tower, weapon, m->to);
    return;
  }
}

ON(32) {
  SOpponentPatrolPositionChanged *m = AS(SOpponentPatrolPositionChanged);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) return;
  Vec2 from = a->padTower->GetPosition() + m->from;
  Vec2 to = a->padTower->GetPosition() + m->to;
  a->patrolFrom = from;
  a->patrolTo = to;
  a->patrolLeg = 0;
}

ON(33) {
  SOpponentRedeploy *m = AS(SOpponentRedeploy);
  CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->tower));
  if (!a) return;
  a->lastFlightMode = a->flightMode;
  int carried = m->carried;
  Vec2 to = a->padTower->GetPosition() + m->to;
  a->carried = carried;
  a->redeployTo = to;
  a->unknown34c = a->unknown34d = false;
  a->unknown350 = 0;
  a->unknown358 = 0;
  a->redeploying = true;
  a->SetFlightMode(16);
}

ON(20) {
  SOpponentSoldATower *m = AS(SOpponentSoldATower);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) return;
  SellTower(tower);
  tower->sold = true;
}

ON(9) {
  SOpponentSyncRetrieved *m = AS(SOpponentSyncRetrieved);
  if (setup.kind == 3) return;
  data->SetLives(m->lives);
  if (data->lives > 0) return;
  data->lives = 0;
  if (over) return;
  int round = systems->rounds->round;
  SaveResult(round > 0 ? round - 1 : round, false);
  systems->events->Dispatch(new CLostGameEvent(0));
}

void CGameScreen::SendTowerUpgraded(CGameSystemPointers *systems, CBaseTower *tower) {
  unsigned seed = time(0);
  tower->SeedAll(seed);
  SendNetworkEvent(SOpponentUpgradedATower(tower->id, tower->level[0], tower->level[1], seed), systems->connection);
}

ON(21) {
  SOpponentUpgradedATower *m = AS(SOpponentUpgradedATower);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) tower = systems->towers->FindWaiting(m->tower);
  if (!tower) return;
  while (tower->level[0] < m->left) systems->towers->UpgradeTower(tower, 0, true);
  while (tower->level[1] < m->right) systems->towers->UpgradeTower(tower, 1, true);
  tower->SeedAll(m->seed);
}

ON(27) {
  SOpponentTowerTargetModeChanged *m = AS(SOpponentTowerTargetModeChanged);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (tower) tower->SetTargetMode(m->mode, true);
}

ON(30) {
  SOpponentTargetPositionChanged *m = AS(SOpponentTargetPositionChanged);
  CBaseTower *tower = systems->towers->Find(m->tower);
  if (!tower) tower = systems->towers->FindWaiting(m->tower);
  if (!tower) return;
  Vec2 to = tower->GetPosition() + m->to;
  tower->SetTargetPoint(to);
}

ON(17) {
  SOpponentRoundComplete *m = AS(SOpponentRoundComplete);
  if (m->round > partnerRound) partnerRound = m->round;
  CGameHudScreen_Phone *hud = dynamic_cast<CGameHudScreen_Phone *>(screens->Find("GameHudScreen"));
  if (hud) hud->ShowWaiting(PartnerIsBehind());
}

ON(29) {
  SOpponentUsedAbility *m = AS(SOpponentUsedAbility);
  CBaseTower *tower;
  if (m->aircraft) tower = systems->aircraft->Find(m->tower);
  else tower = systems->towers->Find(m->tower);
  if (!tower || m->slot >= tower->weapons.size() || !tower->weapons[m->slot]) return;
  CWeapon *weapon = tower->weapons[m->slot]->GetWeapon();
  if (weapon && weapon->kind != 172 && weapon->kind != 181) weapon->Activate(0);
}

ON(38) {
  if (over) return;
  SAllyGaveMoney *m = AS(SAllyGaveMoney);
  data->AddCash(m->money);
}

ON(40) { data->partner.freeplayDecision = AS(SAllyFreeplayDecision)->decision; }

ON(39) { data->partner.cash = AS(SAllySentMoneyUpdate)->money; }

ON(42) {
  SGameNetTick *m = AS(SGameNetTick);
  data->partner.cash = m->money;
  SAllySentMoneyUpdate money(m->money);
  systems->events->Dispatch(new CGameNetworkEvent<(eNetworkEventType)39>(&money));
  for (unsigned i = 0; i < m->towers.size(); i++) {
    CBaseTower *tower = systems->towers->Find(m->towers[i].tower);
    if (!tower) tower = systems->towers->FindWaiting(m->towers[i].tower);
    if (!tower) continue;
    Vec2 to = tower->GetPosition() + m->towers[i].to;
    tower->SetTargetPoint(to);
  }
  for (unsigned i = 0; i < m->aircraft.size(); i++) {
    CAircraft *a = dynamic_cast<CAircraft *>(systems->aircraft->Find(m->aircraft[i].tower));
    if (!a) a = dynamic_cast<CAircraft *>(systems->aircraft->FindWaiting(m->aircraft[i].tower));
    if (!a) continue;
    Vec2 to = a->padTower->GetPosition() + m->aircraft[i].to;
    a->SetFollowPoint(to);
  }
}
