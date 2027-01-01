// The achievements: a deck with a card for each. The class name is in the binary, member names are ours.
#pragma once
#include "../coop/popup.h"
#include "../hud/achievement_scroller_item.h"
#include "../hud/building_name.h"
#include "../menu/friend_selection_screen.h"

struct SHallOfFameScreenData : public IScreenData {
  SHallOfFameScreenData() {}
  SHallOfFameScreenData(std::string a) { achievement = a; }
  std::string achievement;                         // +0x8, to begin with
};

class CHallOfFameScreen : public CPopupScreenBase, public CDynamicScrollerDelegate, public CAchievementScoreDelegate {
public:
  CHallOfFameScreen(CGameSystemPointers *systems);
  virtual ~CHallOfFameScreen();
  virtual void LoadAssets();
  virtual void Uninit();
  virtual void Init(IScreenData *data);
  void AddSocialButtons();                         // names without `virtual` are guesses, but for CreateAchievements
  void CreateAchievements();
  void GoTo(std::string achievement);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  void ShowHelp(int);
  void ShowChallenges(int);
  void ChallengeFriends(int);
  void ShowLeaderboards(int);
  virtual void UpdateInput(const float &dt);
  void UpdateNames();
  virtual void OnBack();
  virtual void Update(const float &dt);
  virtual void OnChallenges();
  virtual void OnFriends(const std::vector<std::string> &friends, SAchievementProgress a);
  virtual void OnNoFriends();
  virtual void OnMiddle(CDynamicScroller *scroller, int item);
  virtual void OnTap(CDynamicScroller *scroller, int item);
  virtual void OnTouch(CDynamicScroller *scroller, int item);
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void OnRefresh();
  virtual void OnLoggedIn();
  virtual void OnLoggedOut();

private:
  CSpriteButton *helpButton;                       // +0x410
  CDeck *achievements;                             // +0x418
  CMainButton *leaderboardButton;                  // +0x420
  CMainButton *achievementsButton;                 // +0x428, those of Google Play
  CMainButton *challengesButton;                   // +0x430, never made
  CSprite *playIcon;                               // +0x438, on achievementsButton
  CMainButton *friendsButton;                      // +0x440, never made
  void *unknown448;
  CSprite *badge;                                  // +0x450, how many challenges there are
  CTextObject *badgeText;                          // +0x458
  void *unknown460, *unknown468;
  CCompoundSprite *spinner;                        // +0x470
  bool isTouched;                                  // +0x478, never set
  int unknown47c;
  int middle;                                      // +0x480
  std::vector<CBuildingName *> names;              // +0x488, always empty
  bool closesName;                                 // +0x4a0
  bool ignoresTap;                                 // +0x4a1
  float timeLeft, nameTime;                        // +0x4a4
};
