// CGameScreen's handlers (Game/Screens/Generic/Game/GameScreen.cpp). Clang puts the whole body of
// a small handler in its thunk too, so most of them stand twice in the library.
// MATCH 0x5b7f18 _GLOBAL__sub_I_GameScreen.cpp
// MATCH 0x5c04cc _ZN11CGameScreen7CanSaveEv
// MATCH 0x5c2870 _ZN11CGameScreen10AddScreensEPv
// MATCH 0x5c2988 _ZN11CGameScreen10StartMusicEv
// MATCH 0x5c39a4 _ZN11CGameScreen10ResetMusicEv
// MATCH 0x5c3a2c _ZN11CGameScreen12SendPopCountEv
// MATCH 0x5c3c08 _ZN11CGameScreen3vf5Ev
// MATCH 0x5c3ce4 _ZN11CGameScreen5PauseEb
// MATCH 0x5c4968 _ZN11CGameScreen11GetPlayAreaERKi
// MATCH 0x5c499c _ZN11CGameScreen6ResumeEv
// MATCH 0x5c49b8 _ZN11CGameScreen17ToggleFastForwardEv
// MATCH 0x5c4abc _ZN11CGameScreen4SaveEv
// MATCH 0x5c4b00 _ZN11CGameScreen3vf7Ev
// NEAR  0x5c4b4c _ZN11CGameScreen14LostConnectionEv
// MATCH 0x5c4d40 _ZN11CGameScreen14ReloadProfilesEv
// MATCH 0x5c54c8 _ZN6IEventD2Ev
// NEAR  0x5ca25c _ZN11CGameScreen10StartRoundEb
// MATCH 0x5ca7d0 _ZN11CGameScreen11SendNetTickEv
// MATCH 0x5ccf2c _ZN6SScoreD2Ev
// MATCH 0x5cd25c _ZN11CGameScreen18CanGiveAchievementERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x5cd4fc _ZN11CGameScreen13TrackProgressEv
// MATCH 0x5cd5e8 _ZN11CGameScreen13BadgeProgressEPNSt6__ndk16vectorI20SAchievementProgressNS0_9allocatorIS2_EEEE
// NEAR  0x5ce0a8 _ZN11CGameScreen15UpdateFixedStepERKf
// NEAR  0x5ced90 _ZN11CGameScreen2OnEP18CBloonDamagedEventPb
// MATCH 0x5cee20 _ZN11CGameScreen16OnSuperMonkeyHitEf
// NEAR  0x5cef24 _ZThn752_N11CGameScreen2OnEP18CBloonDamagedEventPb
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
// MATCH 0x5d7f18 _ZN19CTowerUnlockedEventD0Ev
// MATCH 0x5d7f1c _ZN20CTowerLeveledUpEventD0Ev
// MATCH 0x5d7f20 _ZN19CFastForwardUpdatedD0Ev
// MATCH 0x5d7f24 _ZN12SGameHudDataD0Ev
// MATCH 0x5d7f28 _ZN18SInGameBordersDataD0Ev
// MATCH 0x5d7f2c _ZN14CLostGameEventD0Ev
// MATCH 0x5d7f30 _ZN14CTipPopupEventD0Ev
// MATCH 0x5d7f34 _ZN17CGameNetworkEventIL17eNetworkEventType39EED0Ev
// MATCH 0x5d8068 _ZN24CTowerPurchaseAgentEventD0Ev
// MATCH 0x5d8074 _ZN19SCollectedCashEventD0Ev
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
      unknown529(false), unknown52a(false), unknown52c(20), hitDamage(0), hitLimit(10), unknown7b8(0), unknown7bc(0),
      step(1.0f / 60), left(0), speed(1), paused(false), fast(false), unknown7df(false), unknown7e0(0),
      unknown800(false), unknown808(0), unknown810(0), unknown818(0), mode(0), unknown828(0), data(0),  unknown840(0), unknown848(0), unknown850(0), unknown858(0), unknown860(0), unknown868(0), unknown86c(1), hero(0),
      profile(s->profile), profiles(), unknown8d8(0), unknown8e0(0), unknown8e8(0), partnerReady(false),
      partnerRound(0), unknown900(0.1f), moneyChanged(true), unknown908(-1), unknown90c(0), unknown910(-1) {}

CGameScreen::~CGameScreen() {}

bool CGameScreen::CanSave() {
  if (setup.kind == 3 || setup.mode == 5 || setup.coop || setup.mode == 7 || setup.mode == 8) return false;
  return true;
}

void CGameScreen::AddScreens(void *unknown) {
  SGameHudData hud(this, unknown);
  Add(CreateScreen("GameHudScreen", CScreen::Instance()->device, systems), &hud, -1, 1);
  SInGameBordersData borders(this);
  Add(new CInGameBorders(systems), &borders, -1, 0);
}

void CGameScreen::StartMusic() {
  CMusic::Get()->Play(unknown818->music);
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
  PlayArea a = unknown818->area;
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

void CGameScreen::LostConnection() {
  systems->events->Dispatch(new CDisconnectGameEvent(loc->GetText(260, 0)));
  std::map<int, CFriend *>::iterator i = friends->find(setup.unknown1b0);
  if (i != friends->end() && i->second) i->second->Left();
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
  if (setup.coop && setup.side) {
    SRequestStartRound m(systems->rounds->round);
    SendNetworkEvent(m, connection);
    CGameHudScreen_Phone *hud = dynamic_cast<CGameHudScreen_Phone *>(screens->Find("GameHudScreen"));
    if (hud) hud->ShowWaiting(true);
  } else {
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
  systems->profile->Update(unknown30);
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
      delete flyingAgent;
      flyingAgent = 0;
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
  if (over || !mode->canEarn) return;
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
  if (!systems->rules->plinth || !systems->plinthTowers) return;
  void *which = 0;
  CBaseTower *tower = event->tower;
  if (systems->map->OnPlinth(tower, &which) && !tower->unknown2ee) systems->plinthTowers->ApplyPlinthBoost(tower, hero);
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
  if (event->bloon->paysWhenHit) data->AddCash((setup.coop ? 0.5 : 1.0) * systems->rules->moneyPerPop * systems->rules->multiplier);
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
  data->AddCash(data->partnerCash);
  data->partnerCash = 0;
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
  data->freeplayDecision = 2;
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

ON(40) { data->freeplayDecision = AS(SAllyFreeplayDecision)->decision; }

ON(39) { data->partnerCash = AS(SAllySentMoneyUpdate)->money; }

ON(42) {
  SGameNetTick *m = AS(SGameNetTick);
  data->partnerCash = m->money;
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
