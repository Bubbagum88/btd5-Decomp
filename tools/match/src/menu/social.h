// Friends, achievements and scores of the player's account. CAchievementScoreInterface and CAchievementScoreDelegate are in the
// binary, the other names are ours. On Android it is CPlayServicesInterface.
#pragma once
#include <map>
#include <string>
#include <vector>

class CSprite;
class CTextureManager;
class CFileSystem;

struct SPlayer {
  std::string id, unknown18, name;
  bool unknown48;
};
struct SScore {
  SScore() : score(0), rank(0), isPlayer(false) {}
  std::string board;
  unsigned long long score;                        // +0x18
  std::string name, id;                            // +0x20, of the player
  unsigned rank;                                   // +0x50, 1 = the best, 0 = none
  bool isPlayer;                                   // +0x54, a guess: the row gets a picture
};
struct SAchievementProgress {
  SAchievementProgress() : value(0), steps(-1) {}
  std::string id;
  float value;                                     // +0x18
  int steps;
};
// Of a friend, to do better than they did.
struct SChallenge {
  std::string unknown0, unknown18, unknown30, unknown48, unknown60, unknown78;
  long unknown90;
  bool unknown98;
};
class CAchievementScoreDelegate;
class CAchievementScoreInterface {
public:
#define V(n) virtual void vf##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6)
  virtual void AddDelegate(CAchievementScoreDelegate *d);     // slot 7
  virtual void RemoveDelegate(CAchievementScoreDelegate *d);  // slot 8
  V(9) V(10)
  virtual void LogIn(bool unknown);                // slot 11, names from here to slot 17 are guesses
  virtual bool IsLoggedIn();                       // slot 12
  virtual bool CanChallenge();                     // slot 13, names of these three are guesses
  virtual bool HasFriendScores();                  // slot 14
  virtual bool HasChallenges();                    // slot 15
  virtual bool HasAchievements();                  // slot 16
  virtual bool HasLeaderboards();                  // slot 17
  virtual SPlayer GetPlayer();                     // slot 18
  V(19) V(20) V(21) V(22)
  virtual void ShareAchievement(SAchievementProgress a);  // slot 23, name is a guess
  V(24)
  virtual void ShowAchievements();                 // slot 25, those of Google Play
  V(26)
  virtual void LoadScores(std::string board, int from, int count, bool friendsOnly);  // slot 27, answered by OnScores
  V(28)
  virtual void ShareScore(SScore score);           // slot 29, name is a guess
  virtual SScore GetPlayerScore();                 // slot 30
  virtual void ShowLeaderboards();                 // slot 31, those of Google Play, name is a guess
  virtual void LoadChallenges();                   // slot 32, names of these two are guesses
  virtual std::vector<SChallenge> GetChallenges();  // slot 33
  V(34)
  virtual void LoadFriendsForScore(SScore score);  // slot 35, that can be challenged with it, name is a guess
  virtual void ChallengeWithScore(std::vector<std::string> friends, SScore score, std::string text);  // slot 36
  virtual void LoadFriends(SAchievementProgress a);  // slot 37, that can be challenged with it, name is a guess
  virtual void ChallengeWithAchievement(std::vector<std::string> friends, SAchievementProgress a, std::string text);  // slot 38
  V(39) V(40) V(41) V(42) V(43)
  virtual SPlayer GetFriend(std::string id);       // slot 44
  virtual void LoadPictures();                     // slot 45, names of these two are guesses
  virtual bool HasPictures();                      // slot 46
  virtual CSprite *CreatePicture(std::string id, CTextureManager *textures, CFileSystem *files, unsigned size);  // slot 47
  virtual void UsePicture(std::string texture);    // slot 48
  V(49)
  virtual std::map<std::string, int> *GetPictures();  // slot 50, not 0 = used since the last time
#undef V
};
class CAchievementScoreDelegate {
public:
  virtual ~CAchievementScoreDelegate() {}
#define V(n) virtual void score##n() {}
  virtual void OnLoggedIn() {}                     // slot 2, the names are guesses
  virtual void OnLoggedOut() {}                    // slot 3
  virtual void OnFriends(const std::vector<std::string> &friends, SScore score) {}  // slot 4
  virtual void OnFriends(const std::vector<std::string> &friends, SAchievementProgress a) {}  // slot 5
  virtual void OnNoFriends() {}                    // slot 6
  V(7) V(8) V(9) V(10) V(11)
  virtual void OnChallenges() {}                   // slot 12
  virtual void OnScores(const std::vector<SScore> &scores) {}  // slot 13
#undef V
};
