// Achievements, scores and challenges of the player's account. CAchievementScoreInterface and CAchievementScoreDelegate are in
// the binary, the other names are ours. src/menu/ has the same classes with what the friends' screens need.
#pragma once
#include <string>
#include <vector>
#include "../hud/base_screen.h"

class CAchievementScoreDelegate;

struct SScore {
  SScore() : score(0), unknown50(0), unknown54(false) {}
  std::string board;
  long score;                                      // +0x18
  std::string unknown20, unknown38;
  int unknown50;                                   // +0x50
  bool unknown54;                                  // +0x54
};
struct SAchievementProgress {
  SAchievementProgress() : value(0), steps(-1) {}
  std::string id;
  float value;                                     // +0x18, percent
  int steps;
};
// Of a friend, to do better than they did.
struct SChallenge {
  std::string unknown0, unknown18, unknown30, unknown48, unknown60, unknown78;
  long unknown90;
  bool unknown98;
};
class CAchievementScoreInterface {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6)
  virtual void AddDelegate(CAchievementScoreDelegate *d);     // slot 7
  virtual void RemoveDelegate(CAchievementScoreDelegate *d);  // slot 8
  V(9) V(10)
  virtual void LogIn(bool unknown);                // slot 11
  virtual bool IsLoggedIn();                       // slot 12
  V(13) V(14) V(15)
  virtual bool HasAchievements();                  // slot 16
  virtual bool HasLeaderboards();                  // slot 17
  V(18) V(19) V(20) V(21) V(22)
  virtual void ShareAchievement(SAchievementProgress a);  // slot 23
  V(24)
  virtual void ShowAchievements();                 // slot 25
  V(26) V(27) V(28) V(29) V(30) V(31)
  virtual void LoadChallenges();                   // slot 32
  virtual std::vector<SChallenge> GetChallenges();  // slot 33
  V(34) V(35) V(36)
  virtual void LoadFriends(SAchievementProgress a);  // slot 37, that can be challenged with it
  V(38) V(39) V(40) V(41) V(42) V(43) V(44)
  virtual void LoadPictures();                     // slot 45
  virtual bool HasPictures();                      // slot 46
#undef V
};
class CAchievementScoreDelegate {
public:
  virtual ~CAchievementScoreDelegate() {}
#define V(n) virtual void score##n() {}
  virtual void OnLoggedIn() {}                     // slot 2, names are guesses
  virtual void OnLoggedOut() {}                    // slot 3
  V(4)
  virtual void OnFriends(const std::vector<std::string> &friends, SAchievementProgress a) {}  // slot 5
  virtual void OnNoFriends() {}                    // slot 6
  V(7) V(8) V(9) V(10) V(11)
  virtual void OnChallenges() {}                   // slot 12
  V(13)
#undef V
};

// Which friends to challenge, with a score or an achievement.
struct SFriendSelectionScreenData : public IScreenData {
  SFriendSelectionScreenData(std::vector<std::string> f, SAchievementProgress a, bool) : friends(f), achievement(a) {}
  std::vector<std::string> friends;                // their ids
  SScore score;                                    // +0x20
  SAchievementProgress achievement;                // +0x78
  bool keepsPictures;                              // +0x98
};
struct SChallengeSelectionScreenData : public IScreenData {
  SChallengeSelectionScreenData(bool u) : unknown8(u) {}
  bool unknown8;
};
