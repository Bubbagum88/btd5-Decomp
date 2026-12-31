// CGameScreen's handlers (Game/Screens/Generic/Game/GameScreen.cpp). Clang puts the whole body of
// a small handler in its thunk too, so most of them stand twice in the library.
// MATCH 0x5b7f18 _GLOBAL__sub_I_GameScreen.cpp
// MATCH 0x5b8e30 _Z12ShortAddressRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x5b9848 _ZN11CGameScreen4InitEP11IScreenData
// MATCH 0x5be81c _ZN11CGameScreen8ContinueEv
// MATCH 0x5bf6b0 _ZN11CGameScreen10ResetRoundEv
// MATCH 0x5bfc9c _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA4_KcRS6_Lb0EEEOT_OT0_
// MATCH 0x5bfd60 _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA10_KcRKPS9_Lb0EEEOT_OT0_
// MATCH 0x5bfe9c _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA11_KcRKPS9_Lb0EEEOT_OT0_
// MATCH 0x5bffd8 _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA17_KcRS6_Lb0EEEOT_OT0_
// MATCH 0x5c009c _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA20_KcRS6_Lb0EEEOT_OT0_
// MATCH 0x5c0160 _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA19_KcRS6_Lb0EEEOT_OT0_
// MATCH 0x5c0224 _ZNSt6__ndk14pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES6_EC2IRA13_KcRS6_Lb0EEEOT_OT0_
// MATCH 0x5c02e8 _ZNK15SMonkeyTeamInfo8IsActiveEv
// MATCH 0x5c034c _ZNSt6__ndk114priority_queueIP11CPopupEventNS_6vectorIS2_NS_9allocatorIS2_EEEEN11CGameScreen10LaterPopupEE4pushEOS2_
// MATCH 0x5c04cc _ZN11CGameScreen7CanSaveEv
// MATCH 0x5c0510 _ZN11CGameScreen7LoadMapENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibbb
// MATCH 0x5c0978 _ZN11CGameScreen14SetupGameRulesERK17SGameScreenPacket
// MATCH 0x5c13d8 _ZN11CGameScreen16SetupCoopProfileERK17SGameScreenPacket
// MATCH 0x5c1a54 _ZN11CGameScreen14SetupGameSetupERK17SGameScreenPacketb
// MATCH 0x5c2870 _ZN11CGameScreen10AddScreensERK17SGameScreenPacket
// MATCH 0x5c2988 _ZN11CGameScreen10StartMusicEv
// MATCH 0x5c2a20 _ZN11CGameScreen9StartSnowEv
// MATCH 0x5c2e44 _ZN11CGameScreen6UninitEv
// MATCH 0x5c39a4 _ZN11CGameScreen10ResetMusicEv
// MATCH 0x5c3a2c _ZN11CGameScreen12SendPopCountEv
// MATCH 0x5c3c08 _ZN11CGameScreen3vf5Ev
// MATCH 0x5c3ce4 _ZN11CGameScreen5PauseEb
// MATCH 0x5c3dd0 _ZN11CGameScreen4vf10Ev
// MATCH 0x5c4058 _ZN11CGameScreen11IsPopupOpenEv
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
// MATCH 0x5c516c _ZN11CGameScreen4vf19Ev
// MATCH 0x5c54c8 _ZN11CGameScreen4vf18ERK9STimeStep
// MATCH 0x5c54cc _ZN11CGameScreen11ProcessGameEv
// MATCH 0x5c6488 _ZN11CGameScreen9BringBossEv
// MATCH 0x5c6a5c _ZN11CGameScreen16BringHuntedBloonEv
// MATCH 0x5c6f38 _ZN11CGameScreen14LaunchFireworkEv
// NEAR  0x5c75a4 _ZN11CGameScreen8WinTrackEv
// MATCH 0x5ca25c _ZN11CGameScreen10StartRoundEb
// MATCH 0x5ca468 _ZN11CGameScreen10OnBossGoneEv
// MATCH 0x5ca7d0 _ZN11CGameScreen11SendNetTickEv
// MATCH 0x5cbff4 _ZN21SAchievementPopupDataD2Ev
// MATCH 0x5cc014 _ZN23STowerLevelUpBundleDataD2Ev
// MATCH 0x5cc0dc _ZN30SGenericConfirmationScreenDataD2Ev
// MATCH 0x5ccccc _ZN11CGameScreen10SaveResultEib
// MATCH 0x5ccf2c _ZN6SScoreD2Ev
// MATCH 0x5ccf80 _ZN11CGameScreen9SendScoreEv
// MATCH 0x5cd25c _ZN11CGameScreen18CanGiveAchievementE20SAchievementProgress
// MATCH 0x5cd49c _ZNSt6__ndk16vectorI20SAchievementProgressNS_9allocatorIS1_EEE9push_backERKS1_
// MATCH 0x5cd4fc _ZN11CGameScreen13TrackProgressEv
// MATCH 0x5cd5e8 _ZN11CGameScreen13BadgeProgressEPNSt6__ndk16vectorI20SAchievementProgressNS0_9allocatorIS2_EEEE
// MATCH 0x5cd770 _ZN11CGameScreen13MedalProgressEPNSt6__ndk16vectorI20SAchievementProgressNS0_9allocatorIS2_EEEE
// MATCH 0x5cdbc8 _ZN11CGameScreen9SellTowerEP10CBaseTower
// MATCH 0x5cde28 _ZN11CGameScreen10ShowPlacedEP10CBaseTower
// MATCH 0x5ce0a8 _ZN11CGameScreen15UpdateFixedStepERKf
// NEAR  0x5ce354 _ZN11CGameScreen2OnEP16CRoundEndedEventPb
// MATCH 0x5ced90 _ZN11CGameScreen2OnEP18CBloonDamagedEventPb
// MATCH 0x5cee20 _ZN11CGameScreen16OnSuperMonkeyHitEf
// MATCH 0x5cef24 _ZThn752_N11CGameScreen2OnEP18CBloonDamagedEventPb
// MATCH 0x5cf404 _ZThn536_N11CGameScreen2OnEP18CRoundStartedEventPb
// MATCH 0x5cf40c _ZN11CGameScreen2OnEP17CBloonPoppedEventPb
// MATCH 0x5d048c _ZThn504_N11CGameScreen2OnEP17CBloonPoppedEventPb
// MATCH 0x5d0494 _ZN11CGameScreen2OnEP15CGiveMoneyEventPb
// MATCH 0x5d0624 _ZThn568_N11CGameScreen2OnEP15CGiveMoneyEventPb
// MATCH 0x5d062c _ZN11CGameScreen2OnEP15CGiveLivesEventPb
// MATCH 0x5d06a4 _ZThn584_N11CGameScreen2OnEP15CGiveLivesEventPb
// MATCH 0x5d071c _ZN11CGameScreen2OnEP21CGiveMonkeyMoneyEventPb
// MATCH 0x5d0744 _ZThn600_N11CGameScreen2OnEP21CGiveMonkeyMoneyEventPb
// MATCH 0x5d076c _ZN11CGameScreen2OnEP15CGiveAgentEventPb
// MATCH 0x5d09c0 _ZThn616_N11CGameScreen2OnEP15CGiveAgentEventPb
// MATCH 0x5d09c8 _ZN11CGameScreen2OnEP25CBloonStunProjectileEventPb
// MATCH 0x5d0b10 _ZThn768_N11CGameScreen2OnEP25CBloonStunProjectileEventPb
// MATCH 0x5d0b18 _ZN11CGameScreen2OnEP18CTowerSpawnedEventPb
// MATCH 0x5d0b8c _ZThn784_N11CGameScreen2OnEP18CTowerSpawnedEventPb
// MATCH 0x5d0cf0 _ZN11CGameScreen2OnEP18CBloonEscapedEventPb
// MATCH 0x5d12ec _ZN11CGameScreen10OnBossLostEv
// MATCH 0x5d163c _ZThn520_N11CGameScreen2OnEP18CBloonEscapedEventPb
// MATCH 0x5d1644 _ZN11CGameScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x5d16cc _ZThn632_N11CGameScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x5d175c _ZN11CGameScreen2OnEP20CTowerLeveledUpEventPb
// MATCH 0x5d17b8 _ZThn648_N11CGameScreen2OnEP20CTowerLeveledUpEventPb
// MATCH 0x5d1814 _ZN11CGameScreen2OnEP14CTipPopupEventPb
// MATCH 0x5d1864 _ZThn664_N11CGameScreen2OnEP14CTipPopupEventPb
// MATCH 0x5d18b4 _ZN11CGameScreen2OnEP14CLostGameEventPb
// MATCH 0x5d2804 _ZThn680_N11CGameScreen2OnEP14CLostGameEventPb
// MATCH 0x5d280c _ZN11CGameScreen2OnEP13CWonGameEventPb
// MATCH 0x5d3818 _ZThn696_N11CGameScreen2OnEP13CWonGameEventPb
// MATCH 0x5d3820 _ZN11CGameScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x5d3888 _ZThn712_N11CGameScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x5d38f0 _ZN11CGameScreen13IsPartnerDoneEv
// MATCH 0x5d3918 _ZN11CGameScreen8IsLoadedEv
// MATCH 0x5d3974 _ZThn744_N11CGameScreen8IsLoadedEv
// MATCH 0x5d39d4 _ZN11CGameScreen7IsReadyEv
// MATCH 0x5d3a48 _ZThn744_N11CGameScreen7IsReadyEv
// MATCH 0x5d3abc _ZN11CGameScreen16OnTransitionDoneEv
// MATCH 0x5d3b1c _ZThn744_N11CGameScreen16OnTransitionDoneEv
// MATCH 0x5d3b88 _ZN11CGameScreen11WhenToStartEv
// MATCH 0x5d3bcc _ZN11CGameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5d3d98 _ZN11CGameScreen13ContinueAloneEv
// MATCH 0x5d3f24 _ZN11CGameScreen13QuitBloonHuntEv
// MATCH 0x5d419c _ZThn392_N11CGameScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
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
// MATCH 0x5d47a8 _ZN11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType18EEPb
// MATCH 0x5d4dd4 _ZThn896_N11CGameScreen2OnEP17CGameNetworkEventIL17eNetworkEventType18EEPb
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
// MATCH 0x5d526c _ZN11CGameScreen9OverclockEP19CGameSystemPointersP10CBaseTowerP7CWeaponRK4Vec2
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
// MATCH 0x5d6370 _ZN14CTrackingEvent3AddIjEERS_RKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEET_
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
// MATCH 0x5d7f30 _ZN16CRoundEndedEventD0Ev
// MATCH 0x5d7f34 _ZN24SBloonHuntInfoScreenDataD0Ev
// MATCH 0x5d7f38 _ZN17SCoopWelcomePopupD0Ev
// MATCH 0x5d7f3c _ZN21SAchievementPopupDataD0Ev
// MATCH 0x5d7f6c _ZN22STowerUnlockScreenDataD0Ev
// MATCH 0x5d7f70 _ZN23STowerLevelUpBundleDataD0Ev
// MATCH 0x5d7fec _ZN17STowerLevelUpDataD0Ev
// MATCH 0x5d7ff0 _ZN25SCoopGameOverScreenPacketD0Ev
// MATCH 0x5d7ff4 _ZN21SGameOverScreenPacketD0Ev
// MATCH 0x5d7ff8 _ZN9STipsInfoD0Ev
// MATCH 0x5d7ffc _ZN30SGenericConfirmationScreenDataD0Ev
// MATCH 0x5d8014 _ZN20CTrackCompletedEventD0Ev
// MATCH 0x5d8018 _ZN25CAchievementUnlockedEventD2Ev
// MATCH 0x5d8068 _ZN24CTowerPurchaseAgentEventD0Ev
// MATCH 0x5d806c _ZN10CHintEventD0Ev
// MATCH 0x5d8070 _ZN12CRankUpEventD0Ev
// MATCH 0x5d8074 _ZN19SCollectedCashEventD0Ev
// MATCH 0x5d8078 _ZN13CWonGameEventD0Ev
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
// MATCH 0x5d90c8 _ZNSt6__ndk16vectorI17STowerLevelUpDataNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x5d922c _ZNSt6__ndk16vectorI20SAchievementProgressNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x5d93c8 _ZNSt6__ndk114__split_bufferI20SAchievementProgressRNS_9allocatorIS1_EEED2Ev
// MATCH 0x5d8038 _ZN25CAchievementUnlockedEventD0Ev
// MATCH 0x5cdb4c _ZNSt6__ndk16vectorI20SAchievementProgressNS_9allocatorIS1_EEED2Ev
// MATCH 0x5cc0a8 _ZN8SAddressD2Ev
// NEAR  0x5c7e88 _ZN11CGameScreen14ReportProgressEv
// NEAR  0x5ca8bc _ZN11CGameScreen13ProcessPopUpsEv
// MATCH 0x4d8c3c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType39EEE7ReceiveEP6IEventPb
// MATCH 0x4d8c7c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType39EEE11ManagerGoneEv
// MATCH 0x4d8c84 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType39EEE2OnEPS2_
// MATCH 0x4d8cd4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType38EEE7ReceiveEP6IEventPb
// MATCH 0x4d8d14 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType38EEE11ManagerGoneEv
// MATCH 0x4d8d1c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType38EEE2OnEPS2_
// MATCH 0x4d8d6c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType39EEED2Ev
// MATCH 0x4d8da8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType39EEED0Ev
// MATCH 0x4d8de4 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType39EEE2OnEPS2_Pb
// MATCH 0x4d8e74 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType38EEED2Ev
// MATCH 0x4d8eb0 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType38EEED0Ev
// MATCH 0x4d8eec _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType38EEE2OnEPS2_Pb
// MATCH 0x4e26bc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType40EEE7ReceiveEP6IEventPb
// MATCH 0x4e26fc _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType40EEE11ManagerGoneEv
// MATCH 0x4e2704 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType40EEE2OnEPS2_
// MATCH 0x4e279c _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType40EEED2Ev
// MATCH 0x4e27d8 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType40EEED0Ev
// MATCH 0x4e2814 _ZN9CObserverI17CGameNetworkEventIL17eNetworkEventType40EEE2OnEPS2_Pb
// MATCH 0x5ced88 _ZThn552_N11CGameScreen2OnEP16CRoundEndedEventPb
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
#include "analytics.h"
#include "logger.h"
#include <algorithm>
#include <climits>
#include <ctime>
//@LIST
//@END

#define ON(n) void CGameScreen::On(CGameNetworkEvent<(eNetworkEventType)n> *event, bool *stop)
template <class T, class E> inline T *As(E *event) { return dynamic_cast<T *>(event->data); }
#define AS(T) As<T>(event)

CGameScreen::CGameScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("GameScreen", s), unknown4c0(false), lostIsQuit(false), unknown4c5(true), boss(0), unknown4d0(false),
      unknown4d1(false), unknown4d4(20), unknown4d8(3), unknown4dc(10), hitBloon(0), huntTrail(0), flyingAgent(0),
      flightAt(-1), flightScale(-1), flight{Vec2(0, 0), Vec2(0, 0), Vec2(0, 0), Vec2(0, 0)}, countHits(false),
      unknown529(false), unknown52a(false), unknown52c(20), hitDamage(0), hitLimit(10), mapOffset(0, 0),
      step(1.0f / 60), left(0), speed(1), paused(false), fast(false), unknown7df(false), loseLivesWait(0),
      unknown800(false), unknown808(0), border(0), map(0), rules(0), gameSetup(0), data(0),  unknown840(0), unknown848(0), unknown850(0), unknown858(0), bossEffect(0), unknown868(false), unknown869(false), unknown86a(false), unknown86b(false), bossType(1), hero(0),
      profile(s->profile), skins(), unknown8d8(0), unknown8e0(0), snowFall(0), partnerReady(false),
      partnerRound(0), unknown900(0.1f), moneyChanged(true), unknown908(-1), unknown90c(0), unknown910(-1) {}

CGameScreen::~CGameScreen() {}

// The names of the game modes and difficulties, as the statistics have them.
const char *const kModeNames[] = {"Standard", "Random", "Special", "Challenge", "Odyssey", "Boss", "Bloonvasion", "TheCrucible", "MixNMatch"};
const char *const kDifficultyNames[] = {"Easy", "Medium", "Hard", "Impoppable"};
const char *const kKindNames[] = {"Standard", "Apopolypse", "Deflation", "Sandbox"};

void SetScreenCanTimeout(bool can);  // 0x77d2e4
void SetCoopRunning(bool coop);      // 0x3b2e3c, name is a guess

void CGameScreen::Init(IScreenData *packet) {
  CBloonsBaseScreen::Init(packet);
  systems->coop = reinterpret_cast<SCoopState *>(this);
  boost::shared_ptr<CFont> font = fonts->Get("oetztype_30_black_stroke");
  systems->unknown1b8->Clear();
  systems->unknown1b8->unknown20 = false;
  setup = *static_cast<SGameScreenPacket *>(packet);
  delete static_cast<SGameScreenPacket *>(packet);
  SetScreenCanTimeout(!setup.coop);
  SetCoopRunning(setup.coop);
  systems->unknown128->SetKind(setup.kind);
  if (setup.kind == 3 || setup.coop) unknown4c5 = false;
  unknown4c0 = setup.unknowna0;
  if (unknown4c0 && setup.kind == 0 && !setup.unknown188.empty()) profile->SetCollectEventEnd();
  systems->unknown110->Start();
  StartUsingAsset(CAssetBag::TEXTURE, setup.track);
  StartUsingAsset(CAssetBag::TEXTURE, "InGame");
  StartUsingAsset(CAssetBag::TEXTURE, "in_game_hud");
  StartUsingAsset(CAssetBag::TEXTURE, "upgrade_icons");
  StartUsingAsset(CAssetBag::TEXTURE, "upgrades_popup");
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  if (setup.mode == 5) {
    bossType = setup.unknownac;
    switch (bossType) {
      case 0x10000:
        StartUsingAsset(CAssetBag::TEXTURE, "bloonarius_sheet");
        break;
      case 0x40000:
        StartUsingAsset(CAssetBag::TEXTURE, "vortex_sheet");
        break;
      case 0x20000:
        StartUsingAsset(CAssetBag::TEXTURE, "blastapopoulos_sheet");
        StartUsingAsset(CAssetBag::TEXTURE, "blastapopoulos_fireball_sheet");
        break;
      case 0x80000:
        StartUsingAsset(CAssetBag::TEXTURE, "dreadbloon_sheet");
        break;
    }
    StartUsingAsset(CAssetBag::TEXTURE, "boss_death");
    StartUsingAsset(CAssetBag::TEXTURE, "boss_defeat");
  }
  if (setup.coop) {
    CModifierFactory *partnerFactory = systems->weaponFactory->Clone(systems, true);
    systems->upgradeFactory = partnerFactory;
  }
  int players = setup.coop ? 2 : 1;
  for (int i = 0; i < players; i++) {
    skins[i] = GetSkinData(i);
    (i == 0 ? systems->weaponFactory : systems->upgradeFactory)->ApplySkins(skins[i]);
    systems->towerFactory->ApplySkins(skins[i], i);
  }
  if (setup.unknowne4 != 1) {
    StartUsingAsset(CAssetBag::TEXTURE, "bloonhunt_sheet");
    flightAt = sequencer->Create(0, true);
    sequencer->AddStep(flightAt, 0, 0, 0, 0);
    sequencer->AddStep(flightAt, 0, 0, 1, 0);
    sequencer->AddStep(flightAt, 0, 1, 1, 3);
    sequencer->Pause(flightAt);
    flightScale = sequencer->Create(0, true);
    sequencer->AddStep(flightScale, 1, 1, 0, 0);
    sequencer->AddStep(flightScale, 1, 1, 0.7f, 0);
    sequencer->AddStep(flightScale, 1, 1.6f, 0.3f, 3);
    sequencer->AddStep(flightScale, 1.6f, 1, 0.6f, 3);
    sequencer->AddStep(flightScale, 1, 0.7f, 0.3f, 3);
    sequencer->AddStep(flightScale, 0.7f, 0.5f, 0.1f, 3);
    sequencer->Pause(flightScale);
    countHits = true;
  }
  unknown908 = sequencer->Create(0, 1, 1, Lerp(1.f, 2.f, rand() / (float)RAND_MAX), 0, 0, true);
  sequencer->Pause(unknown908);
  spark = textures->GetSpriteInfoPtr("shared_sheet", "sparkle_shared");
  unknown8d8 = new PARTICLES::CFadeWithGrav();
  static_cast<PARTICLES::CFadeWithGrav *>(unknown8d8)->SetGravity(Vec2(0, CScreen::Instance()->GetHeight()));
  unknown8e0 = new PARTICLES::CFadeWithGrav();
  snowFall = new PARTICLES::CSnowModifier();
  if (unknown4c0) {
    Continue();
  } else {
    ResetRound();
    unknown4c0 = true;
  }
  if (setup.mode == 4 || setup.mode == 6) unknown4c0 = false;
  PlayArea area = map->area;
  float height = area.bottom - area.top;
  waiting = new CColouredQuad(Vec2(0, 0), Vec2((area.right - area.left) * 0.5f, height));
  waiting->SetColour(CColour::kRed, 4);
  waiting->SetAlpha(0, 4);
  if (setup.side) {
    Vec2 at(area.left + waiting->half.x, height * 0.5f);
    waiting->SetPosition(at);
  } else {
    Vec2 at(area.right - waiting->half.x, height * 0.5f);
    waiting->SetPosition(at);
  }
  waitingText = new CTextObject(Vec2(0, 0), font, loc->GetText(269, 0));
  waitingText->SetParent(waiting);
  waitingText->SetColour(CColour::kRed, 0);
  waitingText->SetAlpha(0);

  CEventManager *events = systems->events;
  CObserver<CBloonPoppedEvent>::Observe(events);
  CObserver<CBloonEscapedEvent>::Observe(events);
  CObserver<CRoundStartedEvent>::Observe(events);
  CObserver<CRoundEndedEvent>::Observe(events);
  CObserver<CGiveMoneyEvent>::Observe(events);
  CObserver<CGiveLivesEvent>::Observe(events);
  CObserver<CGiveMonkeyMoneyEvent>::Observe(events);
  CObserver<CGiveAgentEvent>::Observe(events);
  CObserver<CTowerUnlockedEvent>::Observe(events);
  CObserver<CTowerLeveledUpEvent>::Observe(events);
  CObserver<CTipPopupEvent>::Observe(events);
  CObserver<CLostGameEvent>::Observe(events);
  CObserver<CWonGameEvent>::Observe(events);
  CObserver<CTowerPurchaseAgentEvent>::Observe(events);
  CObserver<CMoneyUpdatedEvent>::Observe(events);
  CObserver<CBloonDamagedEvent>::Observe(events);
  CObserver<CBloonStunProjectileEvent>::Observe(events);
  CObserver<CTowerSpawnedEvent>::Observe(events);
  CObserver<CTowerMovedEvent>::Observe(events);
  CObserver<CDisconnectGameEvent>::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)13> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)15> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)16> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)14> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)18> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)35> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)19> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)21> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)31> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)34> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)32> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)33> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)20> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)9> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)27> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)30> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)28> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)29> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)17> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)38> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)40> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)39> >::Observe(events);
  CObserver<CGameNetworkEvent<(eNetworkEventType)42> >::Observe(events);
  events->Dispatch(new CTipPopupEvent(0x1000));
  if ((data->HasAgents() || profile->HasAgents()) && systems->data->unknown80 != 3) events->Dispatch(new CTipPopupEvent(0x80));

  std::string fastTrack = "No";
  if (setup.fastTrack) fastTrack = "Yes";
  std::string reverseTrack = "No";
  if (setup.reverse) reverseTrack = "Yes";
  std::string classicMode = "No";
  if (setup.classic) classicMode = "Yes";
  std::string coop = "No";
  if (setup.coop) {
    coop = "Yes";
    lostIsQuit = true;
  }
  std::map<std::string, std::string> info;
  info.insert(std::pair<std::string, std::string>("Rank", StringHelper::Format("%d", systems->profile->rank)));
  info.insert(std::pair<std::string, std::string>("Map", setup.track));
  info.insert(std::pair<std::string, std::string>("Game Type", kModeNames[(unsigned)systems->data->unknown78]));
  info.insert(std::pair<std::string, std::string>("Difficulty", kDifficultyNames[(unsigned)systems->data->difficulty]));
  info.insert(std::pair<std::string, std::string>("FastTrackEnabled", fastTrack));
  info.insert(std::pair<std::string, std::string>("ReverseTrackEnabled", reverseTrack));
  info.insert(std::pair<std::string, std::string>("ClassicModeEnabled", classicMode));
  info.insert(std::pair<std::string, std::string>("Playing Coop", coop));
  info.insert(std::pair<std::string, std::string>("MasteryEnabled", StringHelper::Format("%s", setup.mastery ? "Yes" : "No")));
  info.insert(std::pair<std::string, std::string>("MasteryLevel", StringHelper::Format("%d", setup.masteryLevel)));
  CTracking::Get()->Begin("Play", info);
  CTracking::Get()->Send(CTrackingEvent("starttrack")
                             .Add("Rank", StringHelper::Format("%d", systems->profile->rank))
                             .Add("Map", setup.track)
                             .Add("Game Type", std::string(kModeNames[(unsigned)systems->data->unknown78]))
                             .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty]))
                             .Add("FastTrackEnabled", fastTrack)
                             .Add("ReverseTrackEnabled", reverseTrack)
                             .Add("ClassicModeEnabled", classicMode)
                             .Add("Playing Coop", coop)
                             .Add("MasteryEnabled", StringHelper::Format("%s", setup.mastery ? "Yes" : "No"))
                             .Add("MasteryLevel", StringHelper::Format("%d", setup.masteryLevel)),
                         true, false, 2);
  SPreferredMonkeyInfo preferred = systems->preferredMonkeys->GetInfo(setup.preferredMonkey.value, setup.preferredMonkey.name);
  if (preferred.IsActive()) {
    CTracking::Get()->Send(CTrackingEvent("PrefMonkeyStart")
                               .Add("EventID", preferred.id)
                               .Add("EventCycle", preferred.index)
                               .Add("Coop", (int)setup.coop)
                               .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty])),
                           true, false, 2);
  }
  SMonkeyTeamInfo team = systems->monkeyTeams->GetInfo(setup.monkeyTeam.value, setup.monkeyTeam.name);
  if (team.IsActive()) {
    CTracking::Get()->Send(CTrackingEvent("ChallengeMonkeyStart")
                               .Add("EventID", team.id)
                               .Add("EventCycle", team.index)
                               .Add("Coop", (int)setup.coop)
                               .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty])),
                           true, false, 2);
  }
  if (systems->unknown98->IsOn()) {
    std::string mapName = systems->data->GetTrackName();
    if (mapName == "Invalid") mapName = loc->GetText(setup.unknown58, loc->GetLanguage("en", true));
    else mapName = loc->GetText(mapName, loc->GetLanguage("en", true));
    std::string difficulty = kDifficultyNames[(unsigned)systems->data->difficulty];
    std::string gameMode = kKindNames[(unsigned)systems->data->unknown80];
    std::string missionName = "";
    if (setup.unknown58 != "") missionName = loc->GetText(setup.unknown58, loc->GetLanguage("en", true));
    systems->unknown98->SetState(2);
    systems->unknown98->SetValue("map", mapName);
    if (gameMode == "Standard") systems->unknown98->SetValue("difficulty", difficulty);
    systems->unknown98->SetValue("gameMode", gameMode);
    if (!missionName.empty()) systems->unknown98->SetValue("missionName", missionName);
  }
  if (setup.coop) CBaseTower::nextId = setup.side ? INT_MAX : 0;
  data->unknown20 = false;
  data->AddCash(0);
  if (setup.coop) {
    CTracking::Get()->Log("Playing Coop", "YES");
    popups.push(new CPopupEvent(0));
  } else CTracking::Get()->Log("Playing Coop", "NO");
  static int entered = 0;
  entered++;
  CTracking::Get()->Log("Entered GameScreen", StringHelper::Format("%d", entered));
  std::string mapName = systems->data->GetTrackName();
  if (mapName == "Invalid") mapName = loc->GetText(setup.unknown58, loc->GetLanguage("en", true));
  else mapName = loc->GetText(mapName, loc->GetLanguage("en", true));
  CTracking::Get()->Log("Map", StringHelper::Format("%s", mapName.c_str()));
  std::string gameType = kModeNames[(unsigned)systems->data->unknown78];
  CTracking::Get()->Log("Game Type", StringHelper::Format("%s", gameType.c_str()));
  systems->towerFactory->SetRank(systems->profile->rank);
  if (setup.mode == 5) {
    Vec2 at = systems->bloons->bossPath->GetStartPosition();
    switch (bossType) {
      case 0x10000:
        unknown850 = new CCompoundSprite(at, textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "bloonarius_04.json", true), 0);
        break;
      case 0x40000:
        unknown840 = new CCompoundSprite(at, textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "vortex_intro_cover.json", true), 0);
        unknown848 = new CCompoundSprite(at, textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "vortex_intro.json", true), 0);
        unknown850 = new CCompoundSprite(at, textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "vortex_03.json", true), 0);
        unknown858 = new CCompoundSprite(at, textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "vortex_pop_in.json", true), 0);
        break;
      case 0x20000:
        unknown850 = new CCompoundSprite(at, textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "blastapopoulos_03.json", true), 0);
        break;
      case 0x80000:
        at = at + Vec2(-30, -67);
        unknown850 = new CCompoundSprite(at, textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_03.json", true), 0);
        break;
    }
    if (unknown840 && bossType != 0x80000) {
      unknown840->timeline->state = 0;
      unknown840->visible = false;
    }
    if (unknown850) unknown850->visible = false;
    if (unknown848) {
      unknown848->timeline->state = 0;
      unknown848->visible = false;
    }
    if (unknown858) {
      unknown858->timeline->state = 0;
      unknown858->visible = false;
    }
  }
  CPlayerProfile *player = profile;
  player->SaveTo(files, true, true);
}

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
      sprite->SetPosition(-240, -sprite->half.y);
      sprite->SetAnchor(1, 3);
      sprite->SetParent(border);
      sprite->SetScaleX(-1);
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
  boss = 0;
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
  if (hud) hud->Close(hud);
  speed = 1;
  systems->events->Dispatch(new CFastForwardUpdated(false));
  std::string file = CGameData::GetFileName(setup.mode);
  if (files->Exists(file, files->policy) && setup.mode != 4 && CanSave()) files->FileDelete(file, files->policy);
  systems->rounds->unknown34 = false;
  systems->Clear();
  LoadMap(setup.track, 0, false, setup.reverse, setup.classic);
  SetupGameRules(setup);
  SetupCoopProfile(setup);
  SetupGameSetup(setup, false);
  data->Setup(map->GetName(), setup.unknown28, setup.unknown58, setup.mode, setup.unknown8, setup.kind, gameSetup, profile->GetSpecialtyList(),
              setup.reverse, setup.classic, setup.mastery, setup.masteryLevel, setup.unknown188, setup.unknown1a0, setup.unknown1a4,
              setup.unknownc8, setup.unknowne4, setup.unknowne8, setup.unknowne0, setup.unknownec, setup.drop.first, setup.drop.second,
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
  if (setup.fastTrack)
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
  sequencer->Pause(unknown908);
  unknown90c &= ~1;
  systems->abilities->Clear();
  DeleteAll(unknown870);
  if (bossEffect) {
    delete bossEffect;
    bossEffect = 0;
  }
  if (huntTrail) {
    delete huntTrail;
    huntTrail = 0;
  }
  if (systems->map->flags & 2) StartSnow();
}

// Starts the round again from the saved game.
void CGameScreen::ResetRound() {
  CBaseScreen *hud = screens->Find("GameHudScreen");
  if (hud) hud->Close(hud);
  systems->Clear();
  LoadMap(setup.track, 0, true, setup.reverse, setup.classic);
  SetupGameRules(setup);
  SetupCoopProfile(setup);
  SetupGameSetup(setup, true);
  data->Setup(map->GetName(), setup.unknown28, setup.unknown58, setup.mode, setup.unknown8, setup.kind, gameSetup, profile->GetSpecialtyList(),
              setup.reverse, setup.classic, setup.mastery, setup.masteryLevel, setup.unknown188, setup.unknown1a0, setup.unknown1a4,
              setup.unknownc8, setup.unknowne4, setup.unknowne8, setup.unknowne0, setup.unknownec, setup.drop.first, setup.drop.second,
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
  Add(GetScreenForParadigm("GameHudScreen", CScreen::Instance()->device, systems), &hud, -1, 1);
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

inline CFriend *FindFriend(const std::map<int, CFriend *> &friends, int id) {
  std::map<int, CFriend *>::const_iterator i = friends.find(id);
  return i != friends.end() ? i->second : 0;
}

const char *const kProductNames[] = {
    "MonkeyMoney", "StashOMonkeyMoney", "BundleOMonkeyMoney", "StackOMonkeyMoney", "PileOMonkeyMoney", "MountainOMonkeyMoney",
    "StackOMonkeyMoneySale", "PileOMonkeyMoneySale", "TowerMaxRank", "PlayerNextRank", "HandfulOTokens", "StashOTokens",
    "BundleOTokens", "PocketfulOTokens", "SackfulOTokens", "MonkeyMoneySaver", "DoubleCash", "HealthyBananas", "BiggerBeacons",
    "SuperComboPack", "MedievalDartMonkey", "MedievalDartMonkeySale", "HalloweenDartMonkey", "HalloweenDartMonkeySale",
    "SamuraiNinjaMonkey", "SamuraiNinjaMonkeySale", "SorcererMonkeyApprentice", "SorcererMonkeyApprenticeSale",
    "MilitaryBombTower", "MilitaryBombTowerSale", "HunterSniperMonkey", "HunterSniperMonkeySale", "TribalBoomerangThrower",
    "TribalBoomerangThrowerSale", "CandyBananaFarm", "CandyBananaFarmSale", "TopgunMonkeyAce", "TopgunMonkeyAceSale",
    "FireworksMortarTower", "FireworksMortarTowerSale", "NavyMonkeyBuccaneer", "NavyMonkeyBuccaneerSale", "SteampunkMonkeySub",
    "SteampunkMonkeySubSale", "UFOHeliPilot", "UFOHeliPilotSale", "ClassicDartMonkey", "ClassicDartMonkeySale",
    "ClassicTackTower", "ClassicTackTowerSale", "ClassicBombTower", "ClassicBombTowerSale", "ClassicIceTower",
    "ClassicIceTowerSale", "ClassicSuperMonkey", "ClassicSuperMonkeySale", "DoubleCashSub", "MonkeyMoneyBoosterSub",
};

// The skins a player owns, then those of the towers of today's Preferred Monkey, joined into one.
SProjectileSkinInfo *CGameScreen::GetSkinData(int side) {
  std::vector<std::string> owned;
  std::vector<std::string> products = side == setup.side ? systems->profile->GetPremiumUpgrades() : setup.partner.premiumUpgrades;
  for (std::vector<std::string>::iterator i = products.begin(); i != products.end(); ++i) {
    const SProduct *product = SProduct::Find(*i);
    if (!product) {
      Logger::Get().Log("Game/Screens/Generic/Game/GameScreen.cpp", __PRETTY_FUNCTION__, 0xf02, "Invalid product: '%s'.", i->c_str());
      continue;
    }
    std::string name = kProductNames[product->type];
    if (systems->skins->Load(name)) owned.push_back(name);
  }
  if (data) {
    const SPreferredMonkeyInfo *info = data->GetPreferredMonkey();
    if (info->IsActive() && info->unknown6c) {
      for (std::map<std::string, int>::const_iterator i = info->towers.begin(); i != info->towers.end(); ++i) {
        std::string tower = i->first;
        SProjectileSkinInfo *skin = systems->skins->GetSkinForTower(tower);
        if (skin) {
          const SProduct *product = SProduct::Find(skin->product);
          if (product) {
            std::string name = kProductNames[product->type];
            if (systems->skins->Load(name)) owned.push_back(name);
          }
        }
      }
    }
  }
  return systems->skins->BuildCombinedSkinData(0, owned);
}

void SetScreenCanTimeout(bool can);  // 0x77d2e4

void CGameScreen::Uninit() {
  if (systems->weaponFactory) systems->weaponFactory->Clear();
  if (systems->upgradeFactory) systems->upgradeFactory->Clear();
  systems->towerFactory->Clear();
  if (skins[0]) {
    delete skins[0];
    skins[0] = 0;
  }
  if (skins[1]) {
    delete skins[1];
    skins[1] = 0;
  }
  delete systems->upgradeFactory;
  systems->upgradeFactory = 0;
  CMusic::Get()->Pop();
  systems->unknown98->Flush();
  std::map<std::string, std::string> info;
  info.insert(std::pair<std::string, std::string>("Rank", StringHelper::Format("%d", systems->profile->rank)));
  info.insert(std::pair<std::string, std::string>("Map", setup.track));
  info.insert(std::pair<std::string, std::string>("Game Type", kModeNames[(unsigned)systems->data->unknown78]));
  CTracking::Get()->Log("Play", info);
  CTracking::Get()->Send(CTrackingEvent("endtrack")
                             .Add("Rank", StringHelper::Format("%d", systems->profile->rank))
                             .Add("Map", setup.track)
                             .Add("Game Type", std::string(kModeNames[(unsigned)systems->data->unknown78]))
                             .Add("Round", systems->rounds->round),
                         true, false, 2);
  CBloonsBaseScreen::Uninit();
  systems->Clear();
  systems->unknown128->Clear();
  sequencer->DeleteTransition(unknown908);
  profile->Reload(systems->files, true);
  if (border) {
    delete border;
    border = 0;
  }
  if (map) {
    delete map;
    map = 0;
  }
  if (rules) {
    delete rules;
    rules = 0;
  }
  if (gameSetup) {
    delete gameSetup;
    gameSetup = 0;
  }
  if (data) {
    delete data;
    data = 0;
  }
  systems->SetData(0);
  for (unsigned i = 0; i < snow.size(); i++) {
    if (snow[i]) {
      delete snow[i];
      snow[i] = 0;
    }
  }
  snow.clear();
  if (unknown8d8) {
    delete unknown8d8;
    unknown8d8 = 0;
  }
  if (unknown8e0) {
    delete unknown8e0;
    unknown8e0 = 0;
  }
  if (snowFall) {
    delete snowFall;
    snowFall = 0;
  }
  if (waiting) {
    delete waiting;
    waiting = 0;
  }
  if (unknown840) {
    delete unknown840;
    unknown840 = 0;
  }
  if (unknown848) {
    delete unknown848;
    unknown848 = 0;
  }
  if (unknown850) {
    delete unknown850;
    unknown850 = 0;
  }
  if (bossEffect) {
    delete bossEffect;
    bossEffect = 0;
  }
  if (huntTrail) {
    delete huntTrail;
    huntTrail = 0;
  }
  ResetMusic();
  for (size_t i = 0; i < unknown870.size(); i++) {
    if (unknown870[i]) {
      delete unknown870[i];
      unknown870.at(i) = 0;
    }
  }
  unknown870.clear();
  if (flightAt != -1) sequencer->DeleteTransition(flightAt);
  if (flightScale != -1) sequencer->DeleteTransition(flightScale);
  ResetMusic();
  SendPopCount();
  connection->Close(true);
  CFriend *partner = FindFriend(*friends, setup.unknown1b0);
  if (partner) partner->Left();
  SetScreenCanTimeout(true);
  systems->coop = 0;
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

void CGameScreen::vf10() {
  bool nothing = true;
  if (CScreen::Instance()->device == 0 && !CScreen::HasSideBar()) nothing = !Find("TowerSelectionScreen") && !Find("AbilitiesSelectionScreen");
  if (!IsPopupOpen() && !Find("TowerUpgradeScreen") && !screens->FindBelow("TowerPlacementScreen") && nothing) Pause(true);
  else CBloonsBaseScreen::vf10();
}

bool CGameScreen::IsPopupOpen() {
  CBaseScreen *hud = screens->Find("GameHudScreen");
  return hud->FindBelow("AchievementPopupScreen") ||
         hud->FindBelow("TowerUnlockScreen") ||
         hud->FindBelow("TowerLevelUpScreen") ||
         hud->FindBelow("WinScreen") ||
         hud->FindBelow("CoopWinScreen") ||
         hud->FindBelow("CoopFreeplayChoice") ||
         hud->FindBelow("GameOverScreen") ||
         hud->FindBelow("CoopGameOverScreen") ||
         hud->FindBelow("CoopWelcomePopup") ||
         hud->FindBelow("GenericConfirmationScreen") ||
         hud->FindBelow("TipsPopup") ||
         hud->FindBelow("HintsPopup") ||
         hud->FindBelow("InfoBoxPopUp") ||
         hud->FindBelow("BloonHuntInfoScreen") ||
         hud->FindBelow("PauseScreen") ||
         screens->FindBelow("TowerPlacementScreen") || screens->FindBelow("SpecialAgentPopup");
}

void CGameScreen::vf7() {
  CBaseScreen::vf7();
  if (!IsPopupOpen()) Pause(true);
  if (setup.coop) {
    connection->Close(true);
    LostConnection();
  }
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
  if (skins[0]) {
    delete skins[0];
    skins[0] = 0;
    skins[0] = GetSkinData(0);
    systems->weaponFactory->ApplySkins(skins[0]);
    systems->towerFactory->ApplySkins(skins[0], 0);
  }
  if (skins[1]) {
    delete skins[1];
    skins[1] = 0;
    skins[1] = GetSkinData(1);
    systems->upgradeFactory->ApplySkins(skins[1]);
    systems->towerFactory->ApplySkins(skins[1], 1);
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

// One tick.
// Two clocks and a table of factors by kind; names are guesses.
struct CServerClock {
  char pad0[0x28];
  unsigned long time;  // +0x28, milliseconds
};
extern CServerClock serverClock;
class CServerTime {
public:
  CServerTime();             // 0x7f6700
  static CServerTime *Get() {
    if (!instance) instance = new CServerTime;
    return instance;
  }
  unsigned long Now();       // 0x7f6cf0
  static CServerTime *instance;
  char pad0[0x90];
};
class CSpecialEvents {
public:
  static CSpecialEvents *Get();                    // 0x833428
  std::string RunningId(const std::string &type, unsigned long time) const;     // 0x8350a4
};
class CMultipliers {
public:
  static CMultipliers *Get();  // 0x435530
  float Find(int kind);        // 0x43594c
};
#define kCollectible "btd5_collectible"

void CGameScreen::vf18(const STimeStep &step) {}

void CGameScreen::ProcessGame() {
  STimeStep t;
  t.seconds = step;
  systems->Update(t.seconds);
  map->Update(t.seconds);
  data->Update(t.seconds);
  hero->Update(t.seconds);
  CRoundManager *rounds = systems->rounds;
  if (rounds->unknown34) {
    unknown4d4 -= t.seconds;
    if (unknown4d0) {
      for (std::vector<CTimedEffect *>::iterator i = unknown870.begin(); i != unknown870.end();) {
        if ((*i)->IsOver()) {
          if (*i) {
            delete *i;
            *i = 0;
          }
          i = unknown870.erase(i);
        } else {
          (*i)->Update(t.seconds);
          ++i;
        }
      }
      switch (bossType) {
        case 0x10000:
          if (!unknown869 && unknown4d4 <= 0.3) {
            unknown869 = true;
            CSound::Play(22);
          }
          break;
        case 0x40000:
          if (unknown4d4 <= 3 && !unknown869 && !unknown4d1 && !unknown858->timeline->IsPlaying() &&
              !(unknown858->timeline->time >= unknown858->timeline->length)) {
            unknown858->visible = true;
            unknown858->timeline->Play(true);
          }
          if (unknown4d4 <= 2.85 && !unknown869) {
            unknown869 = true;
            unknown840->timeline->Loop(true);
            unknown840->visible = true;
            unknown848->timeline->Loop(true);
            unknown848->visible = true;
            CSound::Play(23);
          }
          if (unknown4d4 <= -3 && !unknown858->timeline->IsPlaying() && unknown840->visible && !unknown4d1) {
            unknown858->timeline->Rewind();
            unknown858->timeline->Play(true);
          }
          if (unknown4d4 <= -3.15 && !unknown4d1 && unknown840->visible) {
            unknown840->timeline->state = 0;
            unknown840->visible = false;
            unknown848->timeline->state = 0;
            unknown840->timeline->state = 0;
          }
        case 0x20000:
          if (!unknown869 && unknown4d4 <= 0.3) {
            unknown869 = true;
            CSound::Play(24);
            CSound::Play(30);
          }
          if (unknown4d4 <= -6) bossEffect->on = false;
          break;
        case 0x80000:
          if (!unknown869 && unknown4d4 <= 0.3) {
            unknown869 = true;
            if (unknown840) {
              unknown840->timeline->Play(true);
              unknown840->visible = true;
            }
            CSound::Play(24);
          }
          break;
      }
      if (unknown4d4 <= 0 && !unknown86a) BringBoss();
    }
    if (countHits && !unknown52a && rounds->round >= setup.unknowne8) {
      unknown52c -= t.seconds;
      if (unknown52c <= 0) BringHuntedBloon();
    }
  }
  for (unsigned i = 0; i < unknown8a8.size();) {
    unknown8a8[i]->Update(t.seconds);
    if (unknown8a8[i]->timeline->state == 0) {
      delete unknown8a8[i];
      unknown8a8.erase(unknown8a8.begin() + i);
    } else i++;
  }
  for (unsigned i = 0; i < snow.size(); i++) {
    if (!snow[i]->ends && snow[i]->particles->count == 0) {
      // A delete macro that names its argument three times: this deletes the emitter before the finished one,
      // clears the one before that and goes back three places.
      if (snow[i--]) {
        delete snow[i--];
        snow[i--] = 0;
      }
    } else {
      snow[i]->Update(t.seconds);
    }
  }
  if (sequencer->IsPaused(unknown908)) {
    if (unknown90c & 1) sequencer->Resume(unknown908);
  } else if (sequencer->IsOver(unknown908)) {
    LaunchFirework();
    if (unknown90c & 1) {
      sequencer->Set(unknown908, 1, 0, 0, 0, 1, Lerp(0.125f, 0.345f, rand() / (float)RAND_MAX), true);
      sequencer->Restart(unknown908);
      sequencer->Resume(unknown908);
    } else {
      sequencer->Set(unknown908, 1, 0, 0, 0, 1, Lerp(1.f, 2.f, rand() / (float)RAND_MAX), true);
      sequencer->Restart(unknown908);
      sequencer->Pause(unknown908);
    }
  }
  if (setup.kind == 3) {
    rounds->unknown34 = true;
    return;
  }
  if (unknown7df && systems->bloons->bloons.size() > 0 && !data->unknownf0) {
    loseLivesWait -= t.seconds;
    if (loseLivesWait < 0 && data->lives > 0) {
      data->lives -= systems->rules->loseLivesAmount;
      if (data->lives > 0) {
        loseLivesWait = systems->rules->loseLivesTimer;
      } else {
        paused = true;
        systems->events->Dispatch(new CLostGameEvent(0));
      }
    }
  }
  if (rounds->round >= 0 && rounds->AllWavesSpawned() && rounds->unknown34 && !data->unknownf0 && !unknown4d1) {
    bool wasOver = over;
    bool empty = systems->bloons->bloons.empty();
    bool pause = rules->pauseBetweenRounds;
    if (empty || !pause) {
      CRoundEndedEvent *event = new CRoundEndedEvent(rounds->round, rounds->unknown30);
      systems->events->Dispatch(event);
      bool saveProfile = !wasOver;
      bool won = false;
      if (systems->data->unknown78 == 0 && systems->rounds->round == rules->bonusTokenRound) {
        float tokens = 1;
        if (data->preferredTowersBuilt) {
          const SPreferredMonkeyInfo *info = data->GetPreferredMonkey();
          tokens = info->unknown78;
          if (profile->HasBuilding(info->building)) tokens *= info->unknown7c;
        }
        const SMonkeyTeamInfo *team = data->GetMonkeyTeam();
        if (team->IsActive()) tokens *= team->unknown5c;
        profile->AddTokens(tokens);
        saveProfile = true;
      }
      bool last = systems->data->unknown78 == 1 && systems->rounds->round == rules->targetRound;
      if (!pause && !last) {
        if (!over) rounds->StartNextRound();
      } else if (last || empty) {
        rounds->unknown34 = false;
        if (setup.mode != 5) {
          if (systems->rounds->round == rules->targetRound || systems->debug->GetValue("ForceWinAfterRound")) {
            WinTrack();
            won = true;
            saveProfile = true;
          }
          if (setup.mode == 4 && systems->rounds->round > rules->targetRound) {
            Logger::Get().Log("Game/Screens/Generic/Game/GameScreen.cpp", __PRETTY_FUNCTION__, 0x93a,
                              "ODYSSEY : Somehow got past the target round, awarding the win!");
            WinTrack();
            won = true;
            saveProfile = true;
          }
        }
        if (rounds->round % 5 == 0 || systems->rounds->round == rules->targetRound) ReportProgress();
        if (systems->unknown128->unknown59) {
          saveProfile = true;
          systems->unknown128->unknown59 = false;
        }
      }
      if (!wasOver) Save();
      if (saveProfile) profile->SaveTo(files, true, true);
      if (setup.kind != 1 && !setup.coop && systems->data->unknown80 != 3 && profile->autoStart && !won && !unknown4d0) StartRound(false);
    }
  }
  if (unknown4d0) {
    if (unknown840) {
      unknown840->Update(t.seconds);
      if (unknown840->timeline->IsPlaying()) {
        unknown840->visible = true;
      } else {
        unknown840->visible = false;
        if (bossType == 0x80000 && !unknown86a) unknown840->visible = true;
      }
    }
    if (unknown848) {
      unknown848->Update(t.seconds);
      unknown848->visible = unknown848->timeline->IsPlaying();
    }
    if (bossEffect) bossEffect->Update(t.seconds);
    if (unknown858) unknown858->Update(t.seconds);
    if (unknown4d1) {
      if (unknown840->timeline->time >= 2.16) unknown850->visible = false;
      if (unknown4d8 == 3) systems->bloons->PopAll();
      if (unknown4d8 >= 0) {
        unknown4d8 -= t.seconds;
        if (unknown4d8 <= 0) {
          unknown4d8 = -1;
          OnBossGone();
        }
      }
    }
  }
  if (countHits && huntTrail) huntTrail->Update(t.seconds);
  if (setup.coop) {
    unknown900 -= t.seconds;
    if (unknown900 <= 0) {
      unknown900 = 0.1f;
      SendNetTick();
    }
  }
  if (unknown910 != systems->towers->CountPlaced()) {
    unknown910 = systems->towers->CountPlaced();
    const SPreferredMonkeyInfo *info = data->GetPreferredMonkey();
    if (info->IsActive()) {
      std::map<std::string, int> wanted = info->towers;
      bool enough = true, ok;
      for (std::map<std::string, int>::iterator i = wanted.begin(); i != wanted.end(); ++i) {
        unsigned long type = systems->towerFactory->names.Find(0, i->first);
        ok = (unsigned)systems->towers->CountOf(type) >= (unsigned)i->second;
        enough = ok && enough;
        if (!ok) break;
      }
      if (enough) data->preferredTowersBuilt = true;
    }
    CTowerSelectionScreen_Base *screen = dynamic_cast<CTowerSelectionScreen_Base *>(Find("TowerSelectionScreen"));
    if (screen) screen->Refresh();
  }
}

// The boss of the event comes when the track is empty.
void CGameScreen::BringBoss() {
  CBloonFactory *factory = systems->bloonFactory;
  CBloonManager *bloons = systems->bloons;
  boss = factory->CreateByName(factory->names.Name(0, (unsigned)bossType) + ".bloon", 0);
  if (!boss) return;
  bloons->Add(boss);
  unknown86a = true;
  CGameHudScreen_Phone *hud = dynamic_cast<CGameHudScreen_Phone *>(screens->Find("GameHudScreen"));
  if (hud && !unknown86b) hud->ShowBoss();
  bool front;
  switch (boss->GetTypeFlag()) {
  case 0x40000:
    bossEffect = new CBossTrailEmitter(systems, 0.05f, 0, 25, 3, 50, 1);
    bossEffect->AddSprite(textures->GetSpriteInfoPtr("vortex_sheet", "vortex_smoke"));
    bossEffect->SetX(-70);
    front = false;
    break;
  case 0x20000:
    bossEffect = new CBossIntroEmitter(systems, 0.05f, 20, 20, 3, 80, 2, 3);
    bossEffect->AddSprite(textures->GetSpriteInfoPtr("blastapopoulos_sheet", "blastapopoulos_lava_particle_01"));
    bossEffect->AddSprite(textures->GetSpriteInfoPtr("blastapopoulos_sheet", "blastapopoulos_lava_particle_02"));
    bossEffect->SetPosition(0, 0);
    front = true;
    break;
  case 0x10000:
  case 0x80000:
  default: return;
  }
  bossEffect->SetParent((CBasePositionableObject *)boss);
  unknown868 = front;
}

// The seasonal game where the hero hunts one bloon that comes from the exit.
void CGameScreen::BringHuntedBloon() {
  for (size_t i = 0; i < hero->weapons.size(); i++) {
    if (hero->weapons[i] && hero->weapons[i]->GetWeapon() && hero->weapons[i]->GetWeapon()->kind == 198) {
      ((CHuntWeapon *)hero->weapons[i]->GetWeapon())->SetUnknown158(setup.unknownec);
      ((CHuntWeapon *)hero->weapons[i]->GetWeapon())->SetRange(setup.drop.first, setup.drop.second);
      hero->weapons[i]->active = true;
      break;
    }
  }
  CBloonFactory *factory = systems->bloonFactory;
  CBloonManager *bloons = systems->bloons;
  hitBloon = factory->CreateByName(factory->names.Name(0, (unsigned)setup.unknowne4) + ".bloon", 0);
  if (!hitBloon) return;
  hitLimit = hitBloon->health / 10;
  bloons->SpawnReverse(hitBloon);
  unknown529 = false;
  unknown52a = true;
  huntTrail = new CBossTrailEmitter(systems, 0.1f, 3, 6, 1, 1, 1);
  huntTrail->AddSprite(textures->GetSpriteInfoPtr("bloonhunt_sheet", "golden_bloon_glow"));
  huntTrail->AddSprite(textures->GetSpriteInfoPtr("bloonhunt_sheet", "golden_bloon_sparkle"));
  huntTrail->SetX(-25);
  hitBloon->AddFollower((CBasePositionable *)huntTrail);
  profile->nextHunt = serverClock.time / 1000 + setup.unknown100;
  profile->huntCount++;
  CPlayerProfile *player = profile;
  player->SaveTo(files, true, true);
}

// Fireworks of a won game: one on a random place of the map, not in the middle.
void CGameScreen::LaunchFirework() {
  CColour colours[] = {CColour(255, 0, 0, 255),     CColour(0, 255, 0, 255),     CColour(0, 0, 255, 255),
                       CColour(255, 255, 0, 255),   CColour(255, 0, 255, 255),   CColour(0, 255, 255, 255),
                       CColour(255, 255, 255, 255), CColour(255, 128, 128, 255), CColour(128, 255, 128, 255),
                       CColour(128, 128, 255, 255), CColour(255, 255, 128, 255), CColour(255, 128, 255, 255)};
  float x = rand() / (float)RAND_MAX;
  float y = rand() / (float)RAND_MAX;
  PlayArea area = systems->map->area;
  float &right = area.right, &top = area.top, &bottom = area.bottom;
  if (x <= 0.5f) right = Lerp(area.left, right, 0.4f);
  else area.left = Lerp(area.left, right, 0.6f);
  if (y <= 0.5f) bottom = Lerp(top, bottom, 0.4f);
  else top = Lerp(top, bottom, 0.6f);
  float atX = Lerp(area.left, right, x);
  float atY = Lerp(top, bottom, y);
  Vec2 at(atX, atY);
  CParticleEmitter *burst = new CParticleEmitter(at, spark, 0);
  burst->SetCount(100);
  burst->SetAngle(-90, 180);
  burst->SetLife(0.5f, 0.2f);
  burst->SetUnknown78(200, 50);
  PARTICLES::CParticleModifier *modifier = unknown8e0;
  burst->modifiers.push_back(modifier);
  burst->colour = colours[(unsigned)rand() % 12];
  burst->SetDuration(0);
  burst->Update(0.4f);
  burst->ends = false;
  burst->duration = 0;
  snow.push_back(burst);
  CSound::Play(rand() % 1);
}

const std::string CoopTrackName(const std::string &track);    // 0x6d86a4
const std::string ReverseTrackName(const std::string &track); // 0x6d8778
extern const float kRepeatMoney, kRepeatXP;  // 0.4 and 0.2, for what was won before

void CGameScreen::GiveRewards(int *medal, unsigned long *monkeyMoney, unsigned long *tokens, int *collectibles, unsigned *xp,
                              bool *extraMedal, bool extraWon, bool *extraMedal2, bool extraWon2, float scale) {
  CPlayerProfile *profile = this->profile;
  float moneyMultiplier = rules->monkeyMoneyMultiplier, modeMoneyMultiplier = rules->modeMonkeyMoneyMultiplier;
  float xpBase = rules->xp;
  float xpMultiplier = rules->xpMultiplier, modeXPMultiplier = rules->modeXPMultiplier;
  float moneyBase = rules->monkeyMoney;
  float rewardScale = rules->rewardScale;
  std::string track = data->track;
  if (setup.mastery) track = ReverseTrackName(track);
  else if (setup.coop) track = CoopTrackName(track);
  unsigned money = 0;
  unsigned points = xpMultiplier * modeXPMultiplier * xpBase;
    money = moneyMultiplier * rewardScale * modeMoneyMultiplier * moneyBase;
  if (systems->data->GetMode() == 5) {
      systems->bosses->OnWon();
  } else if (systems->data->GetMode() == 7) {
    money = 0;
    systems->crucible->OnWon().Give(systems->profile, systems);
  } else if (systems->data->GetMode() == 8) {
    money = 0;
    systems->mixNMatch->OnWon().Give(systems->profile, systems);
  } else {
      systems->events->Dispatch(new CTrackCompletedEvent(systems->data->GetMode(), systems->data->difficulty, systems->data->unknown7c));
      if (systems->data->GetMode() == 0) {
        if (systems->data->unknown80 == 0) {
        CPlayerProfile::Medals *had = this->profile->GetTrack(track);
        switch (systems->data->difficulty) {
#define TRACK(n, field, pay, flag)                                 \
        case n:                                                    \
          if (!had || !had->field) {                               \
            *tokens = (unsigned)(rules->pay * rules->modeTokensMultiplier); \
            profile->AddMedal(track, flag);                        \
            *medal = flag;                                         \
          } else {                                                 \
            money *= kRepeatMoney;                                 \
            points *= kRepeatXP;                                   \
          }                                                        \
          break;
        TRACK(0, easy, tokensEasy, 1)
        TRACK(2, hard, tokensHard, 8)
        TRACK(3, impoppable, tokensImpoppable, 32)
        TRACK(1, medium, tokensMedium, 4)
        }
        if (extraWon && (!had || !had->unknown1c)) {
          profile->AddMedal(track, 16);
          *extraMedal = true;
        }
        if (extraWon2 && (!had || !had->unknown1d)) {
          profile->AddMedal(track, 64);
          *extraMedal2 = true;
        }
        }
      } else if (systems->data->GetMode() == 2) {
        if (profile->HasBadge(systems->data->special)) {
          money *= kRepeatMoney;
          points *= kRepeatXP;
          if (systems->data->special == "moab_madness") money = 5;
          if (systems->data->special == "fast_upgrades") money = 30;
        } else {
          *tokens = rules->tokens;
        }
      } else if (systems->data->GetMode() == 3) {
        switch (systems->data->difficulty) {
#define CHALLENGE(n, kind)                             \
        case n:                                        \
          if (!this->profile->won##kind) {     \
            this->profile->challengesWon++;            \
            this->profile->won##kind##ThisWeek++; \
            this->profile->won##kind = true;   \
          } else {                                     \
            money *= kRepeatMoney;                     \
          }                                            \
          break;
        CHALLENGE(0, Normal)
        CHALLENGE(2, Extreme)
        CHALLENGE(3, Weekly)
        CHALLENGE(1, Hard)
        }
      }
      SaveResult(systems->rounds->round, false);
  }
  std::string event = systems->data->collectEvent;
  if (!event.empty() && systems->data->collected > 0) {
    unsigned long now = CServerTime::Get()->Now();
    std::string running = CSpecialEvents::Get()->RunningId(kCollectible, now);
    if ((!running.empty() || running != "") && event == running) *collectibles = systems->data->collected;
    int difficulty = systems->data->difficulty;
    int kind = systems->data->unknown11c;
    profile->OnEventTrackWon(kind, std::string(data->track), difficulty);
  }
  *monkeyMoney = money;
  *xp = points;
  profile->GiveMonkeyMoney((unsigned)(money * scale), true);
  profile->GiveTokens((unsigned)(*tokens * scale));
  profile->AddXP(points * scale);
  profile->AddCollectibles(*collectibles);
  this->profile->SaveTo(files, true, true);
}

void CGameScreen::WinTrack() {
  int medal = 0;
  unsigned long tokens = 0, money = 0;
  unsigned xp = 0;
  int collectibles = 0;
  float scale = 1;
  if (data->preferredTowersBuilt) {
    const SPreferredMonkeyInfo *info = data->GetPreferredMonkey();
    profile->preferredMonkeyDone = info->id;
    profile->SetPreferredMonkeyDone(info->index);
    scale = info->unknown78;
    if (profile->HasBuilding(info->building)) scale *= info->unknown7c + 1;
  }
  const SMonkeyTeamInfo *team = data->GetMonkeyTeam();
  if (team->IsActive()) {
    profile->monkeyTeamDone = team->id;
    profile->SetMonkeyTeamDone(team->index);
    scale *= team->unknown5c;
  }
  bool extraMedal = false, extraMedal2 = false;
  GiveRewards(&medal, &money, &tokens, &collectibles, &xp, &extraMedal, unknown4c1[0], &extraMedal2, unknown4c1[1], scale);
  switch (data->unknown78) {
  case 1: {
    int seed = atoi(data->special.c_str());
    profile->OnRandomWon(seed);
    break;
  }
  case 2: profile->OnSpecialWon(data->special); break;
  case 4:
    if (systems->hunt->IsLastMap()) profile->OnOdysseyWon(data->special);
    break;
  }
  money = (int)(CMultipliers::Get()->Find(101) * money);
  std::map<std::string, std::string> info;
  int challenges = 0;
  if (systems->data->unknown78 == 3) {
    switch (systems->data->difficulty) {
    case 0: challenges = profile->wonNormalThisWeek; break;
    case 1: challenges = profile->wonHardThisWeek; break;
    case 2: challenges = profile->wonExtremeThisWeek; break;
    case 3: challenges = profile->wonWeeklyThisWeek; break;
    }
  }
  CTracking::Get()->Send(CTrackingEvent("Won")
                             .Add("Map", setup.track)
                             .Add("Game Type", std::string(kModeNames[(unsigned)systems->data->unknown78]))
                             .Add("ChallengesCompletedThisWeek", StringHelper::Format("%u", challenges))
                             .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty]))
                             .Add("Collectibles", (unsigned)collectibles)
                             .Add("TimePlayed", (int)systems->data->time)
                             .Add("Round", systems->data->round),
                         true, false, 2);
  systems->events->Dispatch(new CWonGameEvent(medal, tokens, money, xp, collectibles, extraMedal, extraMedal2));
}

// The boss is beaten.
void CGameScreen::OnBossGone() {
  WinTrack();
  profile->SaveTo(files, true, true);
  CTracking::Get()->Send(CTrackingEvent("BossEnd")
                             .Add("Victory", 1)
                             .Add("Event", systems->bosses->GetId())
                             .Add("Index", profile->bossIndex)
                             .Add("Attempt", profile->bossAttempt)
                             .Add("TimePlayed", (int)systems->data->time),
                         true, false, 2);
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
struct CAchievementUnlockedEvent : public CPopupEvent {
  CAchievementUnlockedEvent(const SAchievementProgress &a) : CPopupEvent(3), progress(a) {}
  SAchievementProgress progress;  // +0x10
};
// The number the partner is shown with: the last parts of its address.
std::string ShortAddress(const std::string &host) {
  std::string result = "1";
  size_t dot = host.find('.');
  if (IsIPAddress(host)) {
    result = host;
    result = result.substr(result.find(".", result.find(".") + 1) + 1);
  } else if (dot != std::string::npos) {
    std::string part = host.substr(0, dot);
    size_t dash = part.substr(0, part.rfind("-")).rfind("-");
    if (dash != std::string::npos) {
      part = part.substr(dash);
      if (!part.empty()) result = part;
    }
  }
  return result;
}

// Shows what waits, one kind at a time.
void CGameScreen::ProcessPopUps() {
  if (!unknown800 && !screens->Find("LoadingScreen") && !screens->Find("TipsPopup") && !screens->Find("CoopWelcomePopup")) {
    unknown800 = true;
    if (systems->data->unknown78 == 0 && setup.unknowna0 && !setup.mastery) {
      std::string text;
      switch (systems->data->unknown80) {
        case 0:
          if (systems->data->unknownf3) {
            text = loc->GetText(0x585, 0);
          } else {
            switch (systems->data->difficulty) {
              case 0: text = loc->GetText(0x57e, 0); break;
              case 1: text = loc->GetText(0x57f, 0); break;
              case 2: text = loc->GetText(0x580, 0); break;
              case 3: text = loc->GetText(0x581, 0); break;
            }
          }
          break;
        case 1: text = loc->GetText(0x582, 0); break;
        case 2: text = loc->GetText(0x583, 0); break;
        case 3: text = loc->GetText(0x584, 0); break;
      }
      if (!text.empty()) {
        CHintsScreen *hints = dynamic_cast<CHintsScreen *>(GetScreenForParadigm("HintsPopup", CScreen::Instance()->device, systems));
        hints->SetText(text);
        hints->unknown42c = 12;
        CBaseScreen *hud = screens->Find("GameHudScreen");
        hud->Add(hints, 0, -0.5f, 0);
      }
    }
  }
  if (popups.size() == 0 || IsPopupOpen()) return;  // the game loads begin() first here
  CBaseScreen *hud = screens->Find("GameHudScreen");
  CPopupEvent *popup = popups.top();
  switch (popup->kind) {
    case 0: {
      SCoopWelcomePopup data(&setup);
      hud->Add(GetScreenForParadigm("CoopWelcomePopup", CScreen::Instance()->device, systems), &data, -1, 0);
      break;
    }
    case 2: {
      std::vector<CTowerLeveledUpEvent *> events;
      do {
        CTowerLeveledUpEvent *event = dynamic_cast<CTowerLeveledUpEvent *>(popup);
        events.push_back(event);
        popups.pop();
        popup = popups.empty() ? 0 : popups.top();
      } while (popup && popup->kind == 2);
      STowerLevelUpBundleData data;
      for (size_t i = 0; i < events.size(); i++) {
        STowerLevelUpData tower;
        tower.from = events[i]->from;
        tower.to = events[i]->to;
        tower.type = events[i]->type;
        data.towers.push_back(tower);
      }
      hud->Add(GetScreenForParadigm("TowerLevelUpScreen", CScreen::Instance()->device, systems), &data, -1, 0);
      Pause(false);
      for (size_t i = 0; i < events.size(); i++) {
        if (events[i]) {
          delete events[i];
          events[i] = 0;
        }
      }
      return;
    }
    case 6: {
      CWonGameEvent *event = dynamic_cast<CWonGameEvent *>(popup);
      SWinScreenData data;
      data.rules = rules;
      data.monkeyMoney = event->monkeyMoney;
      data.tokens = event->tokens;
      data.collectibles = event->collectibles;
      data.xp = event->xp;
      data.medal = event->medal;
      data.extraMedal = event->extraMedal;
      data.extraMedal2 = event->extraMedal2;
      data.bossType = (unsigned)bossType;
      data.huntWon = unknown529;
      data.hunted = (unsigned)setup.unknowne4;
      if (this->data->preferredTowersBuilt) {
        const SPreferredMonkeyInfo *info = this->data->GetPreferredMonkey();
        data.preferredScale = info->unknown78;
        if (profile->HasBuilding(info->building)) data.buildingScale = info->unknown7c;
      }
      const SMonkeyTeamInfo *team = this->data->GetMonkeyTeam();
      if (team->IsActive()) data.teamScale = team->unknown5c;
      if (CScreen::Instance()->device == 1) data.unknown2c = false;
      if (setup.coop) hud->Add(GetScreenForParadigm("CoopWinScreen", CScreen::Instance()->device, systems), &data, -1, 0);
      else hud->Add(GetScreenForParadigm("WinScreen", CScreen::Instance()->device, systems), &data, -1, 0);
      break;
    }
    case 1: {
      CTowerUnlockedEvent *event = dynamic_cast<CTowerUnlockedEvent *>(popup);
      STowerUnlockScreenData data;
      data.path = event->path;
      data.level = event->level;
      data.type = event->type;
      unsigned long type = event->type;
      if (type >= 2 && type <= 0xffffff) {
        CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(type);
        if (profile->rank == info->rank || (data.level == 3 && profile->rank == info->upgradeRanks[data.path][6]) ||
            (data.level != 3 && info->unknown390 && data.path == 0 && data.level == 0)) {
          hud->Add(GetScreenForParadigm("TowerUnlockScreen", CScreen::Instance()->device, systems), &data, -1, 0);
          Pause(false);
        } else if (!profile->HasSeenTower(type)) {
          profile->SetTowerSeen(type);
          profile->SaveTo(files, true, true);
        }
      }
      break;
    }
    case 7: {
      CLostGameEvent *event = dynamic_cast<CLostGameEvent *>(popup);
      if (event->why != 3) {
        if (setup.coop) {
          SCoopGameOverScreenPacket *packet = new SCoopGameOverScreenPacket;
          packet->mode = setup.mode;
          packet->why = event->why;
          hud->Add(GetScreenForParadigm("CoopGameOverScreen", CScreen::Instance()->device, systems), packet, -1, 0);
        } else {
          SGameOverScreenPacket *packet = new SGameOverScreenPacket;
          packet->mode = setup.mode;
          packet->why = event->why;
          packet->bossType = (unsigned)bossType;
          hud->Add(GetScreenForParadigm("GameOverScreen", CScreen::Instance()->device, systems), packet, -1, 0);
        }
      } else {
        STransitionScreenData data;
        data.screen = GetScreenForParadigm("MainMenuScreen", CScreen::Instance()->device, systems);
        screens->Add(new CTransitionScreen(systems), &data, 5, 0);
      }
      break;
    }
    case 9: {
      SBloonHuntInfoScreenData data;
      hud->Add(GetScreenForParadigm("BloonHuntInfoScreen", CScreen::Instance()->device, systems), &data, -1, 0);
      break;
    }
    default:
      Logger::Get().Log("Game/Screens/Generic/Game/GameScreen.cpp", __PRETTY_FUNCTION__, 0xb52, "******** unknown pop up type (%d) ********", popup->kind);
      break;
    case 3: {
      CAchievementUnlockedEvent *event = dynamic_cast<CAchievementUnlockedEvent *>(popup);
      SAchievementPopupData data;
      data.progress = event->progress;
      hud->Add(GetScreenForParadigm("AchievementPopupScreen", CScreen::Instance()->device, systems), &data, -1, 0);
      Pause(false);
      break;
    }
    case 4: {
      if (over) return;
      if (screens->Find("LoadingScreen")) return;
      CDisconnectGameEvent *event = dynamic_cast<CDisconnectGameEvent *>(popup);
      SGenericConfirmationScreenData data;
      data.delegate = this;
      data.text = event->reason;
      data.title = loc->GetText(259, 0);
      data.yes = loc->GetText(261, 0);
      data.no = loc->GetText(262, 0);
      data.subtitle = (const std::string &)loc->GetText(271, 0) + ShortAddress(systems->connection->GetAddress().host).c_str();
      hud->Add(GetScreenForParadigm("GenericConfirmationScreen", CScreen::Instance()->device, systems), &data, -1, 0);
      break;
    }
    case 11: {
      CTipPopupEvent *event = dynamic_cast<CTipPopupEvent *>(popup);
      if (event->tip == 0x800 || event->tip == 0x10000 || event->tip == 0x40000 || ShowsTips(systems, event->tip)) {
        STipsInfo *info = new STipsInfo;
        info->tip = event->tip;
        hud->Add(GetScreenForParadigm("TipsPopup", CScreen::Instance()->device, systems), info, -1, 0);
        Pause(false);
      }
      break;
    }
    case 10: {
      CHintEvent *event = dynamic_cast<CHintEvent *>(popup);
      CHintsScreen *hints = dynamic_cast<CHintsScreen *>(GetScreenForParadigm("HintsPopup", CScreen::Instance()->device, systems));
      if (hints) {
        if (hints->SetHint(event->round, data->difficulty)) hud->Add(hints, 0, -0.5f, 0);
        else delete hints;
      }
      break;
    }
  }
  popups.pop();
  delete popup;
}

bool CGameScreen::CanGiveAchievement(SAchievementProgress a) {
  const std::string &id = a.id;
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

static unsigned long Clamp(unsigned long n, unsigned long low, unsigned long high) {
  return n <= low ? low : n > high ? high : n;
}
static const unsigned long kSunGodType = 0x800, kBananaFarmType = 0x4000;  // names are guesses

// Works out how far every achievement is, shows the new ones and sends all of them.
void CGameScreen::ReportProgress() {
  SAchievementProgress a;
  SScore score;
  CSocial *social = systems->social;
  CPlayerProfile *player = profile;
  bool online = social->IsLoggedIn();
  std::vector<SAchievementProgress> list;
  if (player->unknown378) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQXQ";
    list.push_back(a);
  }
  unsigned heroes = systems->towers->CountHeroes();
  if (heroes >= 3) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQXA";
    list.push_back(a);
  }
  int sunGods = systems->towers->CountOf(kSunGodType);
  if (sunGods) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQXw";
    list.push_back(a);
  }
  int farms = systems->towers->CountOf(kBananaFarmType);
  if (farms) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQXg";
    list.push_back(a);
  }
  score.board = "BTD5_Popped";
  score.score = player->popped;
  social->SendScore(score);
  a.unknown1c = Clamp(player->unknown350, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 5000.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQHA";
  list.push_back(a);
  a.unknown1c = Clamp(player->unknown358, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 2000.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQHQ";
  list.push_back(a);
  a.unknown1c = Clamp(player->unknown360, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 1000.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQHg";
  list.push_back(a);
  a.unknown1c = Clamp(player->unknown368, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 250000.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQHw";
  list.push_back(a);
  a.unknown1c = Clamp(player->unknown370, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 250000.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQIA";
  list.push_back(a);
  a.unknown1c = Clamp(player->unknown378, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 250000.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQIQ";
  list.push_back(a);
  a.unknown1c = Clamp(player->popped, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 50000000.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQIg";
  list.push_back(a);
  a.unknown1c = Clamp(player->unknown380, 0ul, 0x7ffffffful);
  a.percent = (float)(a.unknown1c / 50.0) * 100;
  a.id = "CgkIg-LfnpgSEAIQEA";
  list.push_back(a);
  if (SLabInfo *lab = systems->labs->GetInfo("StartingCash.json")) {
    unsigned most = lab->levelGateway.back();
    if (profile->GetLabValue("StartingCash") >= most) {
      a.percent = 100;
      a.unknown1c = -1;
      a.id = "CgkIg-LfnpgSEAIQEQ";
      list.push_back(a);
    }
  }
  if (SLabInfo *lab = systems->labs->GetInfo("DoublePierce.json")) {
    unsigned most = lab->levelGateway.back();
    if (profile->GetLabValue("DoublePierce") >= most) {
      a.percent = 100;
      a.unknown1c = -1;
      a.id = "CgkIg-LfnpgSEAIQEg";
      list.push_back(a);
    }
  }
  if (SLabInfo *lab = systems->labs->GetInfo("AttackSpeed.json")) {
    unsigned most = lab->levelGateway.back();
    if (profile->GetLabValue("AttackSpeed") >= most) {
      a.percent = 100;
      a.unknown1c = -1;
      a.id = "CgkIg-LfnpgSEAIQEw";
      list.push_back(a);
    }
  }
  if (SLabInfo *lab = systems->labs->GetInfo("SellAmount.json")) {
    unsigned most = lab->levelGateway.back();
    if (profile->GetLabValue("SellAmount") >= most) {
      a.percent = 100;
      a.unknown1c = -1;
      a.id = "CgkIg-LfnpgSEAIQFA";
      list.push_back(a);
    }
  }
  if (SLabInfo *lab = systems->labs->GetInfo("StartingLives.json")) {
    unsigned most = lab->levelGateway.back();
    if (profile->GetLabValue("StartingLives") >= most) {
      a.percent = 100;
      a.unknown1c = -1;
      a.id = "CgkIg-LfnpgSEAIQFQ";
      list.push_back(a);
    }
  }
  if (SLabInfo *lab = systems->labs->GetInfo("BigBloonSabotage.json")) {
    unsigned most = lab->levelGateway.back();
    if (profile->GetLabValue("BigBloonSabotage") >= most) {
      a.percent = 100;
      a.unknown1c = -1;
      a.id = "CgkIg-LfnpgSEAIQFg";
      list.push_back(a);
    }
  }
  if (SLabInfo *lab = systems->labs->GetInfo("AbilityCooldown.json")) {
    unsigned most = lab->levelGateway.back();
    if (profile->GetLabValue("AbilityCooldown") >= most) {
      a.percent = 100;
      a.unknown1c = -1;
      a.id = "CgkIg-LfnpgSEAIQFw";
      list.push_back(a);
    }
  }
  unsigned specials = profile->CountQuestsSeen();
  a.unknown1c = std::min(specials, 0x7fffffffu);
  a.percent = (float)(specials / 10) * 100;
  a.id = "CgkIg-LfnpgSEAIQCg";
  list.push_back(a);
  a.percent = (float)(specials / 50) * 100;
  a.id = "CgkIg-LfnpgSEAIQDA";
  list.push_back(a);
  a.percent = (float)(specials / 100) * 100;
  a.id = "CgkIg-LfnpgSEAIQDQ";
  list.push_back(a);
  a.percent = (float)(specials / 200) * 100;
  a.id = "CgkIg-LfnpgSEAIQDg";
  list.push_back(a);
  a.percent = (float)(specials / 250) * 100;
  a.id = "CgkIg-LfnpgSEAIQDw";
  list.push_back(a);
  float tracks = TrackProgress();
  a.unknown1c = tracks * 22;
  a.percent = tracks * 100;
  a.id = "CgkIg-LfnpgSEAIQGA";
  list.push_back(a);
  {
  CPlayerProfile *owner = systems->profile;
  if (owner->HasTower(0x100000000000) &&
      owner->HasTower(0x40000000000) &&
      owner->HasTower(0x4000000) &&
      owner->HasTower(0x100000000) &&
      owner->HasTower(0x1000000) &&
      owner->HasTower(0x10000000000) &&
      owner->HasTower(0x4000000000) &&
      owner->HasTower(0x400000000) &&
      owner->HasTower(0x1000000000) &&
      owner->HasTower(0x10000000) &&
      owner->HasTower(0x40000000)) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQGg";
    list.push_back(a);
  }
  }
  if (profile->GetSpecialtyLevel("AcePrivateHangar.json") == 4 &&
      profile->GetSpecialtyLevel("BombingRange.json") == 4 &&
      profile->GetSpecialtyLevel("BoomerangDojo.json") == 4 &&
      profile->GetSpecialtyLevel("DartlingAmmoDump.json") == 4 &&
      profile->GetSpecialtyLevel("DartTrainingFacility.json") == 4 &&
      profile->GetSpecialtyLevel("GlueSupplyDepot.json") == 4 &&
      profile->GetSpecialtyLevel("HeloHangar.json") == 4 &&
      profile->GetSpecialtyLevel("IceFortress.json") == 4 &&
      profile->GetSpecialtyLevel("MageSpire.json") == 4 &&
      profile->GetSpecialtyLevel("MortarEmplacement.json") == 4 &&
      profile->GetSpecialtyLevel("NinjaAcademy.json") == 4 &&
      profile->GetSpecialtyLevel("PirateCove.json") == 4 &&
      profile->GetSpecialtyLevel("RifleRange.json") == 4 &&
      profile->GetSpecialtyLevel("SpikesRUs.json") == 4 &&
      profile->GetSpecialtyLevel("SuperMonkeyLair.json") == 4 &&
      profile->GetSpecialtyLevel("TackResearchCenter.json") == 4) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQGw";
    list.push_back(a);
  }
  if (data->unknown78 == 2) BadgeProgress(&list);
  unsigned medals = profile->CountMedals(32);
  if (medals) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "BTD5_Poppable";
    list.push_back(a);
  }
  a.unknown1c = std::min(medals, 0x7fffffffu);
  a.percent = medals >= 25 ? 100 : medals / 25.f * 100;
  a.id = "BTD5_NighImpoppable";
  list.push_back(a);
  unsigned char kinds = profile->wonNormal + profile->wonHard + profile->wonExtreme + profile->wonWeekly;
  a.unknown1c = kinds;
  a.percent = kinds == 4 ? 100 : kinds / 4.f * 100;
  a.id = "BTD5_4OfAKind";
  list.push_back(a);
  int week = profile->wonNormalThisWeek + profile->wonHardThisWeek + profile->wonExtremeThisWeek + profile->wonWeeklyThisWeek;
  a.unknown1c = week;
  a.percent = week >= 28 ? 100 : week / 28.f * 100;
  a.id = "BTD5_PerfectWeek";
  list.push_back(a);
  int challenges = profile->challengesWon;
  a.unknown1c = challenges;
  a.percent = challenges >= 100 ? 100.f : challenges;
  a.id = "BTD5_Centurion";
  list.push_back(a);
  MedalProgress(&list);
  unsigned long rank = systems->profile->rank;
  a.unknown1c = std::min(rank, 0x7ffffffful);
  a.percent = rank >= 20 ? 100 : rank / 20.f * 100;
  a.id = "CgkIg-LfnpgSEAIQYw";
  list.push_back(a);
  a.unknown1c = std::min(rank, 0x7ffffffful);
  a.percent = rank >= 50 ? 100 : rank / 50.f * 100;
  a.id = "CgkIg-LfnpgSEAIQZA";
  list.push_back(a);
  for (size_t i = 0; i < list.size(); i++) {
    SAchievementProgress p = list[i];
    if (p.percent >= 100) {
      p.percent = 100;
      if (CanGiveAchievement(p)) popups.push(new CAchievementUnlockedEvent(p));
    }
    player->SetAchievementProgress(p);
    if (online) social->SendAchievement(p);
  }
}

float CGameScreen::TrackProgress() {
  float n = 0;
  const NamePair *track = TrackNames();
  for (long i = 0; i < TrackCount() && i < 22; i++, track++) {
    CPlayerProfile::Medals *m = profile->GetTrack(track->name);
    if (m && (m->easy || m->medium || m->hard)) n += 1;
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

void CGameScreen::On(CBloonPoppedEvent *event, bool *stop) {
  if (over) return;
  if (event->bloon == boss) {
    if (event->bloon->GetTypeFlag() == 0x10000) CSound::Play(21);
    CSound::Play(20);
    boss = 0;
    if (bossEffect) {
      bossEffect->SetParent(0);
      bossEffect->on = false;
    }
  }
  if (hitBloon && event->bloon == hitBloon && !unknown529) {
    hero->SetTargetPoint(hitBloon->GetPosition());
    unknown529 = true;
    if (huntTrail) {
      huntTrail->SetParent(0);
      huntTrail->on = false;
    }
    {
      CParticleEmitter *burst = new CParticleEmitter(hitBloon->GetPosition(), textures->GetSpriteInfoPtr("bloonhunt_sheet", "golden_bloon_sparkle"), 0);
      burst->SetCount(100);
      burst->SetAngle(-90, 180);
      burst->SetLife(0.5f, 0.2f);
      burst->SetUnknown78(150, 50);
      PARTICLES::CParticleModifier *modifier = unknown8e0;
      burst->modifiers.push_back(modifier);
      burst->SetDuration(0);
      burst->Update(0.4f);
      burst->ends = false;
      burst->duration = 0;
      snow.push_back(burst);
    }
    {
      CParticleEmitter *burst = new CParticleEmitter(hitBloon->GetPosition(), textures->GetSpriteInfoPtr("bloonhunt_sheet", "golden_bloon_glow"), 0);
      burst->SetCount(20);
      burst->SetAngle(-90, 180);
      burst->SetLife(0.7f, 0.2f);
      burst->SetUnknown78(200, 70);
      PARTICLES::CParticleModifier *modifier = unknown8e0;
      burst->modifiers.push_back(modifier);
      burst->SetDuration(0);
      burst->Update(0.4f);
      burst->ends = false;
      burst->duration = 0;
      snow.push_back(burst);
    }
    for (size_t i = 0; i < hero->weapons.size(); i++) {
      CHuntWeapon *weapon = (CHuntWeapon *)hero->weapons[i]->GetWeapon();
      if (!weapon) continue;
      if (weapon->kind == 198) {
        weapon->target = hitBloon;
        weapon->unknown15c = 5;
        for (int shot = 0; shot < 5; shot++) weapon->Fire();
      } else if (weapon->kind == 199) {
        weapon->target = hitBloon;
        weapon->Fire();
      }
    }
    CTracking::Get()->Send(CTrackingEvent("BloonHunt")
                               .Add("Victory", 1)
                               .Add("Map", setup.track)
                               .Add("Round", systems->rounds->round)
                               .Add("Type", systems->bloonFactory->names.Name(0, (unsigned)setup.unknowne4))
                               .Add("TimePlayed", (int)systems->data->time),
                           true, false, 2);
    systems->data->ForgetHunt();
    systems->data->Save();
  }
  unsigned pops = event->whole ? event->bloon->GetRBE() : 1;
  if (setup.kind != 3) {
    float count = pops;
    if (event->bloon->givesCash && rules->canEarnMoney) {
      float cash = event->bloon->cashWithBonus * count * rules->GetCashRoundModifier(systems->rounds->round);
      if (profile->HasPremium("btd5doublecashmode") || profile->HasPremium("btd5doublecash_sub")) cash *= 2;
      if (unknown4d0) {
        cash = 1;
        if (bossType == 0x80000) {
          cash = 1.5f;
          int level = systems->bosses->level;
          if (level >= 10) {
            cash = level * -0.5f;
            cash += 20;
            cash /= 10;
            if (cash < 1) cash = 1;
          }
        }
      }
      data->AddCash((setup.coop ? 0.5 : 1.0) * systems->rules->cashPerPopModifier * cash);
    }
    CPlayerProfile *player = profile;
    if (player->AddXP((systems->rounds->round >= 70 ? 0.3f : 1.f) * count)) systems->events->Dispatch(new CRankUpEvent(player->rank));
    player->CountPop(event->bloon);
  }
  if (event->bloon->paysWhenHit) {
    systems->rounds->unknown34 = true;
    unknown4d1 = true;
    systems->data->unknownf0 = true;
    unknown850->visible = true;
    unknown850->timeline->Loop(true);
    unknown850->SetPosition(event->bloon->GetPosition());
    unknown850->SetAngle(event->bloon->angle);
    if (!unknown840) unknown840 = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "boss_death.json", true), 0);
    else unknown840->SetDefinition(textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "boss_death.json", true), true, true);
    unknown840->timeline->Play(false);
    unknown840->timeline->LoopChildren(true);
    unknown840->SetPosition(event->bloon->GetPosition());
    speed = 1;
    systems->events->Dispatch(new CFastForwardUpdated(false));
    CBaseScreen *hud = screens->Find("GameHudScreen");
    hud->flags |= 0x28;
  }
}

// Clipping. Everything until ClipEnd is drawn in this rectangle only.
void ClipBegin(float x, float y, float width, float height);  // 0x8299ac, names are guesses
void ClipEnd();                                               // 0x829a50

void CGameScreen::vf19() {
  textures->Begin();
  float left = map->area.left, right = map->area.right;
  if (border) border->Draw(1);
  map->DrawBottom();
  if (bossEffect && !unknown868) bossEffect->Draw(1);
  float width = right - left;
  ClipBegin(left, 0, width, CScreen::Instance()->height);
  systems->bloons->Draw(8);
  map->DrawLayer2();
  systems->bloons->Draw(1);
  ClipEnd();
  map->DrawLayer4();
  ClipBegin(left, 0, width, CScreen::Instance()->height);
  systems->bloons->Draw(2);
  systems->tasks->Draw(1);
  systems->towers->Draw();
  systems->tasks->Draw(2);
  ClipEnd();
  map->DrawLayer8();
  systems->abilities->DrawBelow();
  if (unknown848) unknown848->Draw(1);
  systems->abilities->DrawAbove();
  ClipBegin(left, 0, width, CScreen::Instance()->height);
  systems->bloons->Draw(4);
  systems->bloons->DrawHits();
  systems->aircraft->Draw();
  systems->tasks->Draw(4);
  systems->tasks->Draw(8);
  if (unknown808) unknown808->Draw(1);
  for (unsigned i = 0; i < unknown8a8.size(); i++) unknown8a8[i]->Draw(1);
  for (unsigned i = 0; i < snow.size(); i++) snow[i]->Draw();
  if (setup.coop && waiting) waiting->DrawParts(1);
  ClipEnd();
  if (unknown850) unknown850->Draw(1);
  if (unknown840) unknown840->Draw(1);
  if (unknown858) unknown858->Draw(1);
  if (bossEffect && unknown868) bossEffect->Draw(1);
  for (size_t i = 0; i < unknown870.size(); i++) unknown870[i]->Draw(1);
  if (huntTrail) huntTrail->Draw(1);
  if (flyingAgent) flyingAgent->Draw(1);
  textures->End();
}

// Back to the tracks. The saved game goes.
void CGameScreen::QuitBloonHunt() {
  std::string track = systems->data->track;
  STransitionScreenData data;
  data.screen = GetScreenForParadigm("TrackSelectionScreen", CScreen::Instance()->device, systems);
  data.data = new CTrackSelectData(track, std::vector<int>(), false, true, false, false, false, false, false);
  screens->Add(new CTransitionScreen(systems), &data, 5, 0);
  std::string file = CGameData::GetFileName(setup.mode);
  if (files->Exists(file, files->policy)) files->FileDelete(file, files->policy);
}

// The best round goes to the online lists of the two special ways to play.
void CGameScreen::SendScore() {
  SScore score;
  if (systems->data->GetMode()) return;
  CSocial *social = systems->social;
  switch (systems->data->unknown80) {
  case 1:
    score.board = "BTD5_apopalypse";
    score.score = systems->rounds->round;
    social->SendScore(score);
    break;
  case 2:
    score.board = "BTD5_deflation";
    score.score = systems->rounds->round;
    social->SendScore(score);
    break;
  }
}

std::string TrackAchievement(std::string track);  // 0x3afea0

void CGameScreen::MedalProgress(std::vector<SAchievementProgress> *out) {
  SAchievementProgress a;
  std::string track = data->track;
  if (setup.coop) track = CoopTrackName(track);
  CPlayerProfile::Medals *medals = profile->GetTrack(track);
  if (!medals) return;
  float percent = 0;
  if (medals->easy) percent += 33.4f;
  if (medals->medium) percent += 33.4f;
  if (medals->hard) percent += 33.4f;
  if (percent > 0) {
    a.percent = percent;
    a.unknown1c = -1;
    a.id = TrackAchievement(track);
    out->push_back(a);
  }
  if (medals->unknown1c) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQPQ";
    out->push_back(a);
  }
  if (medals->easy) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQYA";
    out->push_back(a);
  }
  if (medals->medium) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQYQ";
    out->push_back(a);
  }
  if (medals->hard) {
    a.percent = 100;
    a.unknown1c = -1;
    a.id = "CgkIg-LfnpgSEAIQYg";
    out->push_back(a);
  }
}

// Only the smoke. The callers mark the tower as sold.
void CGameScreen::SellTower(CBaseTower *tower) {
  if (!tower) return;
  CCompoundSprite *smoke = new CCompoundSprite(tower->GetPosition(), textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", "white_smoke.json", true), 0);
  smoke->timeline->SetStart(smoke->timeline->length - 0.0001f);
  unknown8a8.push_back(smoke);
}

// Sparks around a new tower.
void CGameScreen::ShowPlaced(CBaseTower *tower) {
  if (!tower) return;
  CParticleEmitter *burst = new CParticleEmitter(tower->GetTotalPosition().xy(), spark, 0);
  burst->SetCount(50);
  burst->SetAngle(0, 180);
  burst->SetLife(0.25f, 0.05f);
  burst->SetUnknown78(200, 30);
  PARTICLES::CParticleModifier *modifier = unknown8e0;
  burst->modifiers.push_back(modifier);
  burst->SetDuration(0);
  burst->Update(0.4f);
  burst->ends = false;
  burst->duration = 0;
  snow.push_back(burst);
}

bool CGameScreen::IsPartnerDone() {
  if (setup.coop) return data->round <= partnerRound;
  return true;
}

// A Special Agent flies to its button.
void CGameScreen::On(CGiveAgentEvent *event, bool *stop) {
  flyingAgentType = CGameRewardData::GetProAgentIfUnlocked((unsigned long)setup.unknownf8, *systems);
  profile->GiveFreeTower(flyingAgentType);
  float x = event->at.x, y = event->at.y;
  int height = CScreen::Instance()->height;
  CGameHudScreen_Phone *hud = dynamic_cast<CGameHudScreen_Phone *>(screens->Find("GameHudScreen"));
  Vec2 to = hud ? hud->GetAgentPlace() : Vec2(30, height - 30);
  flight[0] = Vec2(x, y);
  flight[1] = Vec2(x, y - 30);
  flight[2] = Vec2(x, y - 10);
  flight[3] = to;
  flyingAgent = new CBasePositionableObject();
  flyingAgent->SetPosition(event->at);
  CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(flyingAgentType);
  SSpriteInfo *icon = textures->GetSpriteInfoPtr("in_game_hud", info->icon);
  CSprite *sprite = new CSprite(Vec2(0, 0), icon, false);
  sprite->SetParent(flyingAgent);
  sprite->SetScale(0.8f, 0.8f);
  sequencer->Restart(flightAt);
  sequencer->Restart(flightScale);
  sequencer->Resume(flightAt);
  sequencer->Resume(flightScale);
}

void CGameScreen::On(CBloonStunProjectileEvent *event, bool *stop) {
  CTimedEffect *projectile = new CBossStunProjectile(systems, event->from, event->to);
  unknown870.push_back(projectile);
}

void CGameScreen::On(CTowerMovedEvent *event, bool *stop) {
  if (!systems->rules->waterTowerCrucible || !event->done) return;
  if (!systems->crucible) return;
  void *which = 0;
  CBaseTower *tower = event->tower;
  bool on = systems->map->OnPlinth(tower, &which);
  if (on && !tower->unknown2ee) systems->crucible->ApplyPlinthBoost(tower, hero);
}

// Keeps the best round of a track for the menus.
void CGameScreen::SaveResult(int round, bool won) {
  if (!setup.unknownb0.empty()) profile->bloonvasionRound = round;
  if (systems->data->unknown80 || systems->data->GetMode()) return;
  std::string track = data->track;
  if (setup.coop) track = CoopTrackName(track);
  std::string unused = track;
  if (setup.mastery) track = ReverseTrackName(track);
  CPlayerProfile::Medals *old = profile->GetTrack(track);
  int difficulty = systems->data->difficulty;
  if (old) {
    bool better = difficulty == old->difficulty ? old->round < (unsigned)round : difficulty > old->difficulty;
    if (!better || (unsigned)rules->targetRound > (unsigned)round) {
      round = old->round;
      difficulty = old->difficulty;
    }
  }
  profile->SetResult(track, round, difficulty);
}

void CGameScreen::OnBossLost() {
  CTracking::Get()->Send(CTrackingEvent("BossEnd")
                             .Add("Victory", 0)
                             .Add("Event", systems->bosses->GetId())
                             .Add("Index", profile->bossIndex)
                             .Add("Attempt", profile->bossAttempt)
                             .Add("TimePlayed", (int)systems->data->time),
                         true, false, 2);
}

void CGameScreen::On(CBloonEscapedEvent *event, bool *stop) {
  if (setup.coop && setup.side) {
    CBaseTower *tower = hero;
    if (!tower) return;
    CBloon *bloon = event->bloon;
    if (bloon && bloon->GetTypeFlag() < 0x2000) tower->OnBloonEscape(bloon);
    return;
  }
  if (event->bloon == boss) {
    data->lives = 0;
    boss = 0;
    if (bossEffect) {
      bossEffect->SetParent(0);
      bossEffect->on = false;
    }
  }
  bool hunted = event->bloon == hitBloon;
  if (hunted) {
    hitBloon = 0;
    if (huntTrail) {
      huntTrail->SetParent(0);
      huntTrail->on = false;
    }
    CTracking::Get()->Send(CTrackingEvent("BloonHunt")
                               .Add("Victory", 0)
                               .Add("Map", setup.track)
                               .Add("Round", systems->rounds->round)
                               .Add("Type", systems->bloonFactory->names.Name(0, (unsigned)setup.unknowne4))
                               .Add("TimePlayed", (int)systems->data->time),
                           true, false, 2);
    systems->data->ForgetHunt();
    systems->data->Save();
  }
  if (setup.kind == 3) return;
  CBloon *bloon = event->bloon;
  if (!bloon) return;
  CBaseTower *tower = hero;
  if (tower && !hunted && bloon->GetTypeFlag() < 0x2000) tower->OnBloonEscape(bloon);
  if (event->bloon->health > 0 && !hunted) data->LoseLives(event->bloon->GetRBE());
  if (data->lives <= 0) {
    data->lives = 0;
    if (setup.mode == 4) systems->hunt->health = 0;
    if (!over) {
      int round = systems->rounds->round;
      SaveResult(round > 0 ? round - 1 : round, false);
      systems->events->Dispatch(new CLostGameEvent(0));
      if (unknown4d0) OnBossLost();
    }
  }
  SendNetworkEvent(SOpponentSyncRetrieved(data->lives), connection);
}

void CGameScreen::On(CRoundStartedEvent *event, bool *stop) {
  if (!setup.coop || IsGuest()) {
  if (fast && !StartsAlone()) {
    speed = 4;
    systems->events->Dispatch(new CFastForwardUpdated(true));
  }
} else {
    speed = fast ? 4 : 1;
    systems->events->Dispatch(new CFastForwardUpdated(fast));
    SendNetworkEvent(SFastForward(speed > 2, false), connection);
}
  unknown90c &= ~1;
  if (CanSave() && !lostIsQuit) data->Save();
  profile->SaveTo(files, true, true);
  systems->rounds->GiveRoundBonuses(systems->rounds->round);
  data->round = systems->rounds->round;
  CTracking::Get()->Log("Game Round", StringHelper::Format("%d", systems->rounds->round));
  loseLivesWait = systems->rules->loseLivesGracePeriod + systems->rules->loseLivesTimer;
  if (setup.kind == 0 && setup.mode == 0) {
    int round = event->round;
    int tip = 0;
    if (round == 17) tip |= 8;
    if (round == 20) tip |= 1;
    if (round == 24) tip |= 4;
    if (round == 28) tip |= 2;
    if (round == 40) tip |= 0x10;
    if (round == 46) tip |= 0x20;
    if (round == 85) tip |= 0x40;
    systems->events->Dispatch(new CTipPopupEvent(tip));
    if (round == rules->targetRound + 1) systems->events->Dispatch(new CTipPopupEvent(0x800));
  } else if (setup.mode == 4 && event->round == 1 && systems->hunt->index <= 0) {
    systems->events->Dispatch(new CTipPopupEvent(0x40000));
  }
  if (!setup.unknownb0.empty()) profile->SetBloonvasionPlayed(CServerTime::Get()->Now());
}

void CGameScreen::On(CRoundEndedEvent *event, bool *stop) {
  if (over) return;
  SendScore();
  SaveResult(systems->rounds->round, false);
  if (setup.kind != 1) {
 if (setup.coop) {
    speed = 1;
    systems->events->Dispatch(new CFastForwardUpdated(false));
  } else if (systems->data->unknown80 == 3 || !profile->autoStart) {
    speed = 1;
    systems->events->Dispatch(new CFastForwardUpdated(false));
  }
}
  if (systems->rules->towerLifespan != -1) {
    unsigned lifespan = systems->rules->towerLifespan;
    std::vector<CBaseTower *> towers = systems->towers->towers;
    int count = towers.size();
    for (int i = 0; i < count; i++) {
      CBaseTower *tower = towers[i];
      if (++tower->age >= lifespan) {
        SellTower(tower);
        tower->sold = true;
      }
    }
  }
  int rounds = systems->rules->consumeMostExpensiveTowerRounds;
  if (rounds != -1 && event->round % rounds == 0) {
    std::vector<CBaseTower *> towers = systems->towers->towers;
    CBaseTower *best = 0;
    int most = -1;
    int count = towers.size();
    for (int i = 0; i < count; i++) {
      CBaseTower *tower = towers[i];
      std::string name = systems->towerFactory->names.Name(0, tower->type);
      if (name != "WizardLord" && tower->worth > most && !tower->unknown2d8) {
        most = tower->worth;
        best = tower;
      }
    }
    if (best) {
      SellTower(best);
      best->sold = true;
    } else {
      paused = true;
      systems->events->Dispatch(new CLostGameEvent(1));
    }
  }
  systems->rounds->GiveFreeTowers(systems->rounds->round);
  if (systems->rules->towersAutoUpgraded) {
    std::vector<CBaseTower *> towers = systems->towers->towers;
    int count = towers.size();
    for (int i = 0; i < count; i++) {
      CBaseTower *tower = towers[i];
      if (tower->wasFree) continue;
      int level[2] = {tower->level[0], tower->level[1]};
      int path = level[0] == 4 || level[1] == 4 ? level[0] > level[1] : level[0] < level[1];
      if (level[path] < 4 && (level[!path] < 3 || level[path] < 2)) systems->towers->UpgradeTower(tower, path, false);
    }
  }
  CPlayerProfile *player = profile;
  int lives = 0;
  if (player->HasPremium("btd5healthybananas") && setup.unknown8 != 3) {
    std::vector<CBaseTower *> towers = systems->towers->towers;
    unsigned count = towers.size();
    for (unsigned i = 0; i < count; i++) {
      CBaseTower *tower = towers[i];
      if (tower->type == 0x4000) lives += tower->level[0] + tower->level[1] + 1;
    }
  }
  data->lives += lives;
  SOpponentSyncRetrieved sync(data->lives);
  SendNetworkEvent(sync, systems->connection);
  systems->towers->OnRoundEnded(event->round, systems->rounds->unknown2c);
  if (rules->canEarnMoney && setup.kind != 1) {
    int money = systems->rules->moneyPerRound + (int)(event->round + 99.f);
    if (player->HasPremium("btd5doublecashmode") || player->HasPremium("btd5doublecash_sub")) money *= 2;
    data->AddCash(money);
  }
  systems->towerFactory->SetRank(systems->profile->rank);
  if (setup.kind == 0 && setup.mode == 0) {
    if (!systems->rules->disableHints && profile->hints) {
      CPopupEvent *popup = new CHintEvent(event->round);
      popups.push(popup);
    }
  }
  if (setup.mode == 4) {
    systems->hunt->SetHealth(data->lives);
    systems->hunt->OnRoundEnded();
  }
  SendNetworkEvent(SOpponentRoundComplete(data->round), connection);
}

// The won and lost messages: a pop-up, and what the seasonal events report. A lost game ends here.
void CGameScreen::On(CLostGameEvent *event, bool *stop) {
  AddPopup(new CLostGameEvent(event->why));
  fast = false;
  speed = 1;
  systems->events->Dispatch(new CFastForwardUpdated(false));
  over = true;
  data->unknownf0 = true;
  ReportProgress();
  if (systems->map->flags & 1) unknown90c |= 1;
  if (!setup.unknownb0.empty()) {
    systems->bloonvasion->OnPlayed();
    profile->SetBloonvasionPlayed(CServerTime::Get()->Now());
    CTracking::Get()->Send(CTrackingEvent("BloonvasionEnd")
                               .Add("Won", 0)
                               .Add("EventID", std::string(profile->bloonvasionId))
                               .Add("DayIndex", profile->bloonvasionDay)
                               .Add("Round", systems->rounds->round)
                               .Add("TimePlayed", (int)systems->data->time),
                           true, false, 2);
  }
  {
    const SPreferredMonkeyInfo *info = data->GetPreferredMonkey();
    if (info->IsActive()) {
      CTracking::Get()->Send(CTrackingEvent("PrefMonkeyEnd")
                                 .Add("Won", 0)
                                 .Add("RewardConditionsMet", (int)data->preferredTowersBuilt)
                                 .Add("PrefSpecialtyAvailable", (int)!info->building.empty())
                                 .Add("PrefSpecialtyActive", (int)profile->HasBuilding(info->building))
                                 .Add("EventID", info->id)
                                 .Add("EventCycle", info->index)
                                 .Add("Round", systems->rounds->round)
                                 .Add("TimePlayed", (int)systems->data->time)
                                 .Add("Coop", (int)setup.coop)
                                 .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty])),
                             true, false, 2);
    }
  }
  const SMonkeyTeamInfo *team = data->GetMonkeyTeam();
  if (team->IsActive()) {
    CTracking::Get()->Send(CTrackingEvent("ChallengeMonkeyEnd")
                               .Add("Won", 0)
                               .Add("EventID", team->id)
                               .Add("EventCycle", team->index)
                               .Add("Round", systems->rounds->round)
                               .Add("TimePlayed", (int)systems->data->time)
                               .Add("Coop", (int)setup.coop)
                               .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty])),
                           true, false, 2);
  }
}

void CGameScreen::On(CWonGameEvent *event, bool *stop) {
  popups.push(new CWonGameEvent(*event));
  if (systems->map->flags & 1) unknown90c |= 1;
  if (!setup.unknownb0.empty()) {
    systems->bloonvasion->OnPlayed();
    profile->SetBloonvasionPlayed(CServerTime::Get()->Now());
    CTracking::Get()->Send(CTrackingEvent("BloonvasionEnd")
                               .Add("Won", 1)
                               .Add("EventID", std::string(profile->bloonvasionId))
                               .Add("DayIndex", profile->bloonvasionDay)
                               .Add("Round", systems->rounds->round)
                               .Add("TimePlayed", (int)systems->data->time),
                           true, false, 2);
  }
  if (!setup.crucible.name.empty()) {
    const SCrucibleInfo *info = data->GetCrucible();
    if (info->IsActive()) {
      profile->crucibleDone = info->id;
      profile->SetCrucibleDone(info->index);
    }
  }
  if (!setup.mixNMatch.name.empty()) {
    const SMixNMatchInfo *info = data->GetMixNMatch();
    if (info->IsActive()) {
      profile->mixNMatchDone = info->id;
      profile->SetMixNMatchDone(info->index);
    }
  }
  {
    const SPreferredMonkeyInfo *info = data->GetPreferredMonkey();
    if (info->IsActive()) {
      CTracking::Get()->Send(CTrackingEvent("PrefMonkeyEnd")
                                 .Add("Won", 1)
                                 .Add("RewardConditionsMet", (int)data->preferredTowersBuilt)
                                 .Add("PrefSpecialtyAvailable", (int)!info->building.empty())
                                 .Add("PrefSpecialtyActive", (int)profile->HasBuilding(info->building))
                                 .Add("EventID", info->id)
                                 .Add("EventCycle", info->index)
                                 .Add("Round", systems->rounds->round)
                                 .Add("TimePlayed", (int)systems->data->time)
                                 .Add("Coop", (int)setup.coop)
                                 .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty])),
                             true, false, 2);
    }
  }
  const SMonkeyTeamInfo *team = data->GetMonkeyTeam();
  if (team->IsActive()) {
    CTracking::Get()->Send(CTrackingEvent("PrefMonkeyEnd")
                               .Add("Won", 1)
                               .Add("EventID", team->id)
                               .Add("EventCycle", team->index)
                               .Add("Round", systems->rounds->round)
                               .Add("TimePlayed", (int)systems->data->time)
                               .Add("Coop", (int)setup.coop)
                               .Add("Difficulty", std::string(kDifficultyNames[(unsigned)systems->data->difficulty])),
                           true, false, 2);
  }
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

void CGameScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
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
  systems->weaponFactory->ApplySkins(skins[me]);
  systems->towerFactory->ApplySkins(skins[me], 0);
  systems->upgradeFactory->ApplySkins(skins[me]);
  systems->towerFactory->ApplySkins(skins[me], 1);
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
      else if (tower->worth) data->AddCash((unsigned)tower->worth);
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

// The Engineer's boost of another tower, `at` from the Engineer. Sending needs no pick, so the task gets it here.
void CGameScreen::Overclock(CGameSystemPointers *systems, CBaseTower *tower, CWeapon *weapon, const Vec2 &at) {
  CModifierStack modifiers = tower->modifiers;
  std::vector<CWeaponTask *> tasks;
  CWeaponTaskManager *manager = systems->tasks;
  (&systems->weaponFactory)[tower->owner]->GetTasks(weapon, tasks);
  for (CWeaponTask *task : tasks) {
    task->SetWeapon(weapon);
    task->SetTower(weapon->GetTower());
    task->SetModifiers(modifiers);
    manager->Add(task);
    if (task->kind == 30) {
      COverclockTowerTask *overclock = dynamic_cast<COverclockTowerTask *>(task);
      overclock->picked = true;
      overclock->at = tower->GetPosition() + at;
    }
    task->Fire(0, tower->GetWeaponOrigin(), Vec2(1, 0));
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

// The partner built a tower. The host checks the place and answers when it starts to work.
ON(18) {
  SOpponentBuiltATower *m = AS(SOpponentBuiltATower);
  std::string name = systems->towerFactory->names.Name(0, m->type);
  CBaseTower *tower = systems->towerFactory->CreateByName(name + ".tower", data->side == 0);
  const PlayArea &area = systems->map->area;
  tower->SetPosition(Vec2((area.left + area.right) * 0.5f, (area.top + area.bottom) * 0.5f) + m->at);
  tower->id = m->tower;
  tower->Seed(m->seed);
  if (setup.side == 0) {
    CMap::Place *place = 0;
    bool valid = map->CanPlace(tower, &place);
    float when = data->time + Now() * 0.5 * speed + 0.2f;
    SendNetworkEvent(SOpponentConfirmBuiltATower(tower->id, when, valid), connection);
    if (!valid) {
      delete tower;
      return;
    }
    systems->towers->AddLater(tower, when);
    if (place) place->towers.push_back(tower);
  } else {
    systems->towers->AddLater(tower, m->time);
  }
  if (!tower->parts.empty()) {
    tower->MoveMade(tower->GetPosition());
    tower->TurnMade(90);
    for (unsigned i = 0; i < tower->parts.size(); i++) {
      systems->aircraft->AddPart(tower->parts[i]);
      systems->aircraft->AddLater(tower->parts[i], -1);
    }
    for (unsigned i = 0; i < tower->parts.size() && i < m->parts.size(); i++) {
      tower->parts[i]->Seed(m->seed);
      tower->parts[i]->SetId(m->parts[i]);
    }
  }
  systems->towers->Sort();
  tower->PlaceMade();
  if (tower->targetMode == 0x80) tower->SetTargetPoint(tower->GetPosition() + Vec2(1, 0));
  else if (tower->targetMode == 0x40) tower->SetTargetPoint(tower->GetPosition() + Vec2(-0.f, -1));
  ShowPlaced(tower);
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
