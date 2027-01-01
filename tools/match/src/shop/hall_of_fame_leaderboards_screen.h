// The leaderboards of the hall of fame: pops, Apopalypse and Deflation, of everyone or of friends. The class name is in
// the binary, member names are ours.
#pragma once
#include <list>
#include "../coop/popup.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/leaderboard_scroller_item.h"
#include "../menu/friend_selection_screen.h"

struct SHallOfFameLeaderboardScreenData : public IScreenData {
  SHallOfFameLeaderboardScreenData() {}
  SHallOfFameLeaderboardScreenData(bool f) : friendsOnly(f) {}
  bool friendsOnly;                                // +0x8, name is a guess
};

class CHallOfFameLeaderboardsScreen : public CPopupScreenBase, public CDynamicScrollerDelegate, public CAchievementScoreDelegate {
public:
  CHallOfFameLeaderboardsScreen(CGameSystemPointers *systems);
  virtual ~CHallOfFameLeaderboardsScreen();
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  void ShowFriends();                              // names without `virtual` are guesses
  void ShowGlobal();
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  void ShowChallenges(int);
  void ChallengeFriends(int);
  void ShowHelp(int);
  void ClearItems();
  virtual void UpdateInput(const float &dt);
  void UpdateMove(const float &dt);
  virtual void Update(const float &dt);
  void UsePictures();
  void UpdatePictures();
  virtual void Uninit();
  void UnloadPictures();
  virtual void OnChallenges();
  virtual void OnScores(const std::vector<SScore> &scores);
  virtual void OnFriends(const std::vector<std::string> &friends, SScore score);
  virtual void OnNoFriends();
  virtual void OnMiddle(CDynamicScroller *scroller, int item);
  virtual void OnTap(CDynamicScroller *scroller, int item);
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void OnBack();

private:
  int titleText;                                   // +0x410, number of a text
  CSpriteButton *helpButton;                       // +0x418
  CDynamicScroller *scroller;                      // +0x420
  SSpriteInfo *noPicture;                          // +0x428
  CMainButton *achievementsButton;                 // +0x430, back to the achievements
  CMainButton *challengesButton;                   // +0x438
  CMainButton *issueChallengeButton;               // +0x440
  CMainButton *shareButton;                        // +0x448
  CMainButton *playButton;                         // +0x450, never made, name is a guess
  CMainButton *friendsOnlyButton;                  // +0x458
  CMainButton *globalButton;                       // +0x460
  CSprite *badge;                                  // +0x468, how many challenges there are
  CTextObject *badgeText;                          // +0x470
  CTextObject *boardTitle;                         // +0x478
  bool moves;                                      // +0x480, to the row `target`
  int target, lastMiddle;                          // +0x484
  bool isGlobal;                                   // +0x48c
  CSprite *playerPicture;                          // +0x490
  CSprite *playerMedal;                            // +0x498
  CTextObject *playerRank, *playerName, *playerScore;  // +0x4a0
  int pageSize;                                    // +0x4b8, rows asked for at a time
  CCompoundSprite *spinner;                        // +0x4c0, shown while scores load
  std::list<CLeaderboardScrollerItem *> items;     // +0x4c8
  bool loadsAfter;                                 // +0x4e0, the last page came after the others
  unsigned lastRank;                               // +0x4e4, of the row in the middle
  std::string board;                               // +0x4e8
  CMainButton *leftButton, *rightButton;           // +0x500, the other two boards
};
