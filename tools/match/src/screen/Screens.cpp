// The list of all screens (Game/Screens/Screens.cpp).
// MATCH 0x59b94c _GLOBAL__sub_I_Screens.cpp
// MATCH 0x59bfd8 _Z20GetScreenForParadigmRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE22eUserInterfaceParadigmP19CGameSystemPointers
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "logger.h"
#include <string>

class CGameSystemPointers;
class CBloonsBaseScreen {
public:
  virtual ~CBloonsBaseScreen();
  char pad8[0x188 - 0x8];
};
class CScreen {
public:
  static CScreen *Instance();  // 0x7a4e2c
  static bool HasSideBar() { return Instance()->device == 0 && (float)Instance()->width / Instance()->scale >= Instance()->minWidth; }
  int width, height;
  char pad8[0x2c - 0x8];
  float scale;                 // +0x2c
  char pad30[0x40 - 0x30];
  int device;                  // +0x40
  char pad44[0x4c - 0x44];
  int minWidth;                // +0x4c
};

#define SCREEN(name, size)                                    \
  class name : public CBloonsBaseScreen {                     \
  public:                                                     \
    name(CGameSystemPointers *systems);                       \
    char more[size - 0x188];                                  \
  };
// The shop has another base in front.
class CShopBase {
public:
  virtual ~CShopBase();
  char pad8[0x20 - 0x8];
};
#define SCREEN2(name, size)                                   \
  class name : public CShopBase, public CBloonsBaseScreen {   \
  public:                                                     \
    name(CGameSystemPointers *systems);                       \
    char more[size - 0x1a8];                                  \
  };
// Sizes and constructors.
SCREEN(CCoopWelcomePopup, 0x408)  // 0x5a9220
SCREEN(CGameHudScreen_Phone, 0x7a0)  // 0x71b9ec
SCREEN(CTowerUpgradeScreen_Phone, 0x5e8)  // 0x72bc0c
SCREEN(CGameScreen, 0x938)  // 0x5b9198
SCREEN(CTowerSelectionScreen_Phone, 0x2c8)  // 0x72204c
SCREEN(CAbilitiesSelectionScreen_Phone, 0x2c0)  // 0x70de94
SCREEN(CBloonSpawningScreen_Phone, 0x260)  // 0x718424
SCREEN(CGameModeScreen, 0x520)  // 0x656c20
SCREEN(CMainMenuScreen_Phone, 0x658)  // 0x7397b8
SCREEN(CGameModeAddonScreen, 0x508)  // 0x6502ec
SCREEN(CTowerSelectionScreen_Phone5, 0x2a8)  // 0x726a8c
SCREEN(CAbilitiesSelectionScreen_Phone5, 0x338)  // 0x7134d4
SCREEN(CTowerPlacementScreen, 0x2b0)  // 0x5ed464
SCREEN(CBloonSpawningScreen_Phone5, 0x258)  // 0x719dbc
SCREEN(CHintsScreen, 0x430)  // 0x5d9f3c
SCREEN(CTipsScreen, 0x490)  // 0x5e6f78
SCREEN(CTrackSelectionScreen, 0x7e0)  // 0x6dd050
SCREEN(CSpecialMissionSelectionScreen, 0x360)  // 0x6c6064
SCREEN(CMissionSelectionScreen, 0x310)  // 0x68c8a8
SCREEN(CTowerInfoScreen, 0x4b8)  // 0x6d5230
SCREEN(CSpecialtiesScreen, 0x488)  // 0x6cafe4
SCREEN(CHallOfFameScreen, 0x4b0)  // 0x66eb84
SCREEN(CHallOfFameLeaderboardsScreen, 0x510)  // 0x666ef8
SCREEN(CSaveDataScreen, 0x4e8)  // 0x6ad9e4
SCREEN(CMonkeyLabScreen, 0x470)  // 0x6924f8
SCREEN(CGameSelectPopup, 0x468)  // 0x65d934
SCREEN(CManualTargetScreen, 0x1d0)  // 0x5e037c
SCREEN(CSpecialAgentScreen, 0x578)  // 0x6c1d70
SCREEN(CDGSplashScreen, 0x1b0)  // 0x701cf4
SCREEN(CTowerUnlockScreen, 0x420)  // 0x5f56ec
SCREEN(CTowerLevelUpScreen, 0x448)  // 0x5eb2f0
SCREEN2(CUpgradeShopScreen, 0x520)  // 0x6f83a0
SCREEN(CProcessingScreen, 0x200)  // 0x6aa780
SCREEN(CTransitionScreen, 0x1f0)  // 0x6f65bc
SCREEN(CInGameTowerSelectionScreen, 0x240)  // 0x5ddf3c
SCREEN(CAircraftPathScreen, 0x1f8)  // 0x5a0f40
SCREEN(CWinScreen, 0x5b8)  // 0x5f91bc
SCREEN(CCoopFreeplayChoice, 0x488)  // 0x5a5304
SCREEN(CCoopWinScreen, 0x530)  // 0x5abbc8
SCREEN(CCoopGameOverScreen, 0x420)  // 0x5a7348
SCREEN(CGameOverScreen, 0x498)  // 0x5b1938
SCREEN(CPauseScreen, 0x470)  // 0x5e23d0
SCREEN(CMoreGamesScreen, 0x538)  // 0x696fe4
SCREEN(CPromoScreen, 0x648)  // 0x6ab858
SCREEN(CChallengeAchievementReceivedScreen, 0x230)  // 0x614c70
SCREEN(CChallengeScoreReceivedScreen, 0x230)  // 0x6166cc
SCREEN(CChallengeSelectionScreen, 0x460)  // 0x6181ac
SCREEN(CFriendSelectionScreen, 0x4f8)  // 0x649afc
SCREEN(CInfoBoxPopUp, 0x418)  // 0x6748ac
SCREEN(CShopPopUp, 0x4a0)  // 0x6b66c8
SCREEN(CConfirmationScreen, 0x420)  // 0x61b480
SCREEN(CSettingsScreen, 0x458)  // 0x6b278c
SCREEN(CLanguageScreen, 0x430)  // 0x676a0c
SCREEN(CMapUnlockPopup, 0x440)  // 0x6886a4
SCREEN(CMasteryUnlockPopup, 0x440)  // 0x68b060
SCREEN(CAchievementPopupScreen, 0x418)  // 0x59eedc
SCREEN(CBuyPopup, 0x418)  // 0x60fdf4
SCREEN(CBuyPopupCard, 0x420)  // 0x612558
SCREEN(CToggleUnlockPopup, 0x428)  // 0x6d2d6c
SCREEN(CAlertScreen, 0x408)  // 0x60110c
SCREEN(CGenericConfirmationScreen, 0x418)  // 0x665c70
SCREEN(CLicenseScreen, 0x460)  // 0x67851c
SCREEN(CDailyChallengeSelectDifficulty, 0x440)  // 0x63e6c8
SCREEN(CDailyChallengeScreen, 0x448)  // 0x635370
SCREEN(COdysseyPathSelectionScreen, 0x2a0)  // 0x69a824
SCREEN(COdysseyConfirmationScreen, 0x450)  // 0x699268
SCREEN(CCoopGameSelectPopup, 0x410)  // 0x622294
SCREEN(CCoopQuickMatchScreen, 0x5d8)  // 0x62e18c
SCREEN(CCoopHostPrivateGameScreen, 0x5d8)  // 0x624568
SCREEN(CCoopJoinGameScreen, 0x678)  // 0x628ac4
SCREEN(CCoopAvailableGameScreen, 0x420)  // 0x61c6f8
SCREEN(CCoopEnterCodeScreen, 0x4f0)  // 0x61e33c
SCREEN(CTowerTargetScreen, 0x1d8)  // 0x5f36c0
SCREEN(CTrackListPopup, 0x520)  // 0x6d884c
SCREEN(CPresentPopUp, 0x458)  // 0x6a7f64
SCREEN(CDailyQuestsPopup, 0x438)  // 0x6423e8
SCREEN(CBossFightPopUp, 0x480)  // 0x60b0e8
SCREEN(CDailyRewardPopup, 0x4b0)  // 0x644594
SCREEN(CBloonHuntInfoScreen, 0x418)  // 0x6034dc
SCREEN(CFakeSubscriptionAwardScreen, 0x410)  // 0x6484bc

enum eUserInterfaceParadigm { PHONE, TABLET };

CBloonsBaseScreen *GetScreenForParadigm(const std::string &name, eUserInterfaceParadigm paradigm, CGameSystemPointers *systems) {
  std::string paradigmName;
  switch (paradigm) {
    case TABLET: paradigmName = "Tablet"; break;
    case PHONE: paradigmName = "Phone"; break;
    default: paradigmName = "Undefined"; break;
  }
  if (name == "GameHudScreen") return new CGameHudScreen_Phone(systems);
  if (name == "TowerUpgradeMenu") return new CTowerUpgradeScreen_Phone(systems);
  if (name == "TowerSelectionScreen") {
    if (CScreen::HasSideBar()) return new CTowerSelectionScreen_Phone5(systems);
    return new CTowerSelectionScreen_Phone(systems);
  }
  if (name == "AbilitiesSelectionScreen") {
    if (CScreen::HasSideBar()) return new CAbilitiesSelectionScreen_Phone5(systems);
    return new CAbilitiesSelectionScreen_Phone(systems);
  }
  if (name == "BloonSpawningScreen") {
    if (CScreen::HasSideBar()) return new CBloonSpawningScreen_Phone5(systems);
    return new CBloonSpawningScreen_Phone(systems);
  }
  if (name == "MainMenuScreen") return new CMainMenuScreen_Phone(systems);
  if (name == "CoopWelcomePopup") return new CCoopWelcomePopup(systems);
  if (name == "GameScreen") return new CGameScreen(systems);
  if (name == "GameModeScreen") return new CGameModeScreen(systems);
  if (name == "GameModeAddonScreen") return new CGameModeAddonScreen(systems);
  if (name == "TowerPlacementScreen") return new CTowerPlacementScreen(systems);
  if (name == "HintsPopup") return new CHintsScreen(systems);
  if (name == "TipsPopup") return new CTipsScreen(systems);
  if (name == "TrackSelectionScreen") return new CTrackSelectionScreen(systems);
  if (name == "SpecialMissionSelectionScreen") return new CSpecialMissionSelectionScreen(systems);
  if (name == "MissionSelectionScreen") return new CMissionSelectionScreen(systems);
  if (name == "TowerInfoScreen") return new CTowerInfoScreen(systems);
  if (name == "SpecialtiesScreen") return new CSpecialtiesScreen(systems);
  if (name == "HallOfFameScreen") return new CHallOfFameScreen(systems);
  if (name == "HallOfFameLeaderboards") return new CHallOfFameLeaderboardsScreen(systems);
  if (name == "SaveDataScreen") return new CSaveDataScreen(systems);
  if (name == "MonkeyLabScreen") return new CMonkeyLabScreen(systems);
  if (name == "GameSelectionScreen") return new CGameSelectPopup(systems);
  if (name == "ManualTargetScreen") return new CManualTargetScreen(systems);
  if (name == "SpecialAgentScreen") return new CSpecialAgentScreen(systems);
  if (name == "DGSplashScreen") return new CDGSplashScreen(systems);
  if (name == "TowerUnlockScreen") return new CTowerUnlockScreen(systems);
  if (name == "TowerLevelUpScreen") return new CTowerLevelUpScreen(systems);
  if (name == "UpgradeShop") return new CUpgradeShopScreen(systems);
  if (name == "ProcessingScreen") return new CProcessingScreen(systems);
  if (name == "TransitionScreen") return new CTransitionScreen(systems);
  if (name == "InGameTowerSelectionScreen") return new CInGameTowerSelectionScreen(systems);
  if (name == "AircraftPathScreen") return new CAircraftPathScreen(systems);
  if (name == "WinScreen") return new CWinScreen(systems);
  if (name == "CoopFreeplayChoice") return new CCoopFreeplayChoice(systems);
  if (name == "CoopWinScreen") return new CCoopWinScreen(systems);
  if (name == "CoopGameOverScreen") return new CCoopGameOverScreen(systems);
  if (name == "GameOverScreen") return new CGameOverScreen(systems);
  if (name == "PauseScreen") return new CPauseScreen(systems);
  if (name == "MoreGames") return new CMoreGamesScreen(systems);
  if (name == "PromoScreen") return new CPromoScreen(systems);
  if (name == "ChallengeAchievementReceivedScreen") return new CChallengeAchievementReceivedScreen(systems);
  if (name == "ChallengeScoreReceivedScreen") return new CChallengeScoreReceivedScreen(systems);
  if (name == "ChallengeSelectionScreen") return new CChallengeSelectionScreen(systems);
  if (name == "FriendSelectionScreen") return new CFriendSelectionScreen(systems);
  if (name == "InfoBoxPopUp") return new CInfoBoxPopUp(systems);
  if (name == "ShopPopUp") return new CShopPopUp(systems);
  if (name == "ConfirmationScreen") return new CConfirmationScreen(systems);
  if (name == "SettingsScreen") return new CSettingsScreen(systems);
  if (name == "LanguageScreen") return new CLanguageScreen(systems);
  if (name == "MapUnlockPopupScreen") return new CMapUnlockPopup(systems);
  if (name == "MasteryUnlockPopupScreen") return new CMasteryUnlockPopup(systems);
  if (name == "AchievementPopupScreen") return new CAchievementPopupScreen(systems);
  if (name == "SpecialAgentPopup") return new CSpecialAgentScreen(systems);
  if (name == "BuyPopup") return new CBuyPopup(systems);
  if (name == "BuyPopupCard") return new CBuyPopupCard(systems);
  if (name == "ToggleUnlockPopup") return new CToggleUnlockPopup(systems);
  if (name == "AlertScreen") return new CAlertScreen(systems);
  if (name == "GenericConfirmationScreen") return new CGenericConfirmationScreen(systems);
  if (name == "LicenseScreen") return new CLicenseScreen(systems);
  if (name == "DailyChallengeSelectDifficulty") return new CDailyChallengeSelectDifficulty(systems);
  if (name == "DailyChallengeScreen") return new CDailyChallengeScreen(systems);
  if (name == "OdysseyPathSelectionScreen") return new COdysseyPathSelectionScreen(systems);
  if (name == "OdysseyConfirmationScreen") return new COdysseyConfirmationScreen(systems);
  if (name == "CoopGameSelectScreen") return new CCoopGameSelectPopup(systems);
  if (name == "CoopQuickMatchScreen") return new CCoopQuickMatchScreen(systems);
  if (name == "CoopHostPrivateGameScreen") return new CCoopHostPrivateGameScreen(systems);
  if (name == "CoopJoinGameScreen") return new CCoopJoinGameScreen(systems);
  if (name == "CoopAvailableGameScreen") return new CCoopAvailableGameScreen(systems);
  if (name == "CoopEnterCodeScreen") return new CCoopEnterCodeScreen(systems);
  if (name == "TowerTargetScreen") return new CTowerTargetScreen(systems);
  if (name == "TrackListPopup") return new CTrackListPopup(systems);
  if (name == "PresentPopUp") return new CPresentPopUp(systems);
  if (name == "DailyQuests") return new CDailyQuestsPopup(systems);
  if (name == "BossFightPopUp") return new CBossFightPopUp(systems);
  if (name == "DailyRewardPopup") return new CDailyRewardPopup(systems);
  if (name == "BloonHuntInfoScreen") return new CBloonHuntInfoScreen(systems);
  if (name == "FakeSubscriptionAwardScreen") return new CFakeSubscriptionAwardScreen(systems);
  Logger::Get().Log("Game/Screens/Screens.cpp", __PRETTY_FUNCTION__, 0xec, "No screen by name %s for paradigm %s", name.c_str(), paradigmName.c_str());
  return 0;
}
