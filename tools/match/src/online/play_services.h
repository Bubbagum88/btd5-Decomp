// The player's Google account: friends, achievements, scores and games for two. CPlayServicesInterface, CAchievementScoreInterface,
// CAchievementScoreDelegate, OpenCoreView and OpenLeaderboardView are in the binary, the other names are ours. src/menu/social.h
// has a smaller copy of the interface for the screens.
#pragma once
#include <jni.h>
#include <map>
#include <string>
#include <vector>
#include "../menu/invite_code.h"

class CApp;
class CSprite;
class CTextureManager;
class CFileSystem;

struct SPlayer {
  SPlayer() : unknown48(false) {}
  std::string id, name, unknown30;                 // the last two are the same text
  bool unknown48;
};
struct SScore {
  SScore() : score(0), unknown50(0), unknown54(false) {}
  std::string board;
  long score;                                      // +0x18
  std::string name, playerId;                      // +0x20
  int unknown50;                                   // +0x50
  bool unknown54;                                  // +0x54
};
struct SAchievementProgress {
  SAchievementProgress() : value(0), steps(-1) {}
  std::string id;
  float value;                                     // +0x18, percent
  int steps;
};
struct SAchievementInfo {                          // slot 21, never filled on Android
  SAchievementInfo() : unknown60(false) {}
  std::string unknown0, unknown18, unknown30, unknown48;
  bool unknown60;
};

class CAchievementScoreDelegate {
public:
  virtual ~CAchievementScoreDelegate() {}
  virtual void OnLogin() {}
  virtual void OnLoginFailed(int error) {}
#define V(n) virtual void score##n() {}
  V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13)
#undef V
};

class CAchievementScoreInterface {
public:
  virtual ~CAchievementScoreInterface() {}
  virtual void Init() = 0;
  virtual void SetApp(CApp *app) = 0;
  virtual void vf4() = 0;
  virtual void vf5() = 0;
  virtual void Update(const float &dt) = 0;
  virtual void AddDelegate(CAchievementScoreDelegate *delegate) = 0;
  virtual void RemoveDelegate(CAchievementScoreDelegate *delegate) = 0;
  virtual bool IsOnline() = 0;
  virtual bool IsSupported() = 0;                  // slot 10
  virtual void Login(bool ask) = 0;
  virtual bool IsLoggedIn() = 0;
  virtual bool Unknown13() = 0;
  virtual bool vf14() = 0;
  virtual bool vf15() = 0;
  virtual bool vf16() = 0;
  virtual bool vf17() = 0;
  virtual SPlayer GetPlayer() = 0;
  virtual std::string vf19() = 0;
  virtual void OpenCoreView() = 0;                 // slot 20
  virtual SAchievementInfo vf21() = 0;
  virtual void SendAchievement(SAchievementProgress achievement) = 0;
  virtual void vf23() = 0;
  virtual void vf24() = 0;
  virtual void OpenAchievementView() = 0;
  virtual std::string vf26() = 0;
  virtual void vf27() = 0;
  virtual void SendScore(SScore score) = 0;
  virtual void vf29() = 0;
  virtual SScore GetScore() = 0;                   // slot 30
  virtual void OpenLeaderboardView() = 0;
  virtual void vf32() = 0;
  virtual std::vector<SScore> vf33() = 0;
  virtual void vf34() = 0;
  virtual void vf35() = 0;
  virtual void ChallengeWithScore(std::vector<std::string> friends, SScore score, std::string text) = 0;
  virtual void vf37() = 0;
  virtual void ChallengeWithAchievement(std::vector<std::string> friends, SAchievementProgress a, std::string text) = 0;
  virtual void vf39() = 0;
  virtual void vf40() = 0;                         // slot 40
  virtual void vf41() = 0;
  virtual void vf42() = 0;
  virtual void GetFriends() = 0;
  virtual SPlayer GetFriend(std::string id) = 0;
  virtual void vf45() = 0;
  virtual bool vf46() = 0;
  virtual CSprite *CreatePicture(std::string id, CTextureManager *textures, CFileSystem *files, unsigned size) = 0;
  virtual void UsePicture(std::string texture) = 0;
  virtual bool vf49() = 0;
  virtual std::map<std::string, int> *GetPictures() = 0;  // slot 50
  virtual void SendMedals(const std::vector<int> &counts) = 0;
  virtual void vf52() = 0;
};

class CPlayServicesInterface : public CAchievementScoreInterface, public CPrivateGameInterface {
public:
  CPlayServicesInterface();                        // 0x822ce8
  virtual ~CPlayServicesInterface();               // 0x822f10

  virtual void Init();                             // 0x824100
  virtual void SetApp(CApp *app);                  // 0x824490
  virtual void vf4();
  virtual void vf5();
  virtual void Update(const float &dt);
  virtual void AddDelegate(CAchievementScoreDelegate *delegate);     // 0x824498
  virtual void RemoveDelegate(CAchievementScoreDelegate *delegate);  // 0x8245f4
  virtual bool IsOnline();                         // 0x824664
  virtual bool IsSupported();
  virtual void Login(bool ask);                    // 0x824694
  virtual bool IsLoggedIn();                       // 0x8247b4
  virtual bool Unknown13();
  virtual bool vf14();
  virtual bool vf15();
  virtual bool vf16();
  virtual bool vf17();
  virtual SPlayer GetPlayer();                     // 0x824de8
  virtual std::string vf19();
  virtual void OpenCoreView();                     // 0x824940
  virtual SAchievementInfo vf21();
  virtual void SendAchievement(SAchievementProgress achievement);    // 0x8247f4
  virtual void vf23();
  virtual void vf24();
  virtual void OpenAchievementView();              // 0x824994
  virtual std::string vf26();
  virtual void vf27();                             // 0x824ad4
  virtual void SendScore(SScore score);            // 0x8247d4, does nothing
  virtual void vf29();
  virtual SScore GetScore();                       // 0x824eb4
  virtual void OpenLeaderboardView();              // 0x824a7c
  virtual void vf32();
  virtual std::vector<SScore> vf33();
  virtual void vf34();
  virtual void vf35();
  virtual void ChallengeWithScore(std::vector<std::string> friends, SScore score, std::string text);
  virtual void vf37();
  virtual void ChallengeWithAchievement(std::vector<std::string> friends, SAchievementProgress a, std::string text);
  virtual void vf39();
  virtual void vf40();
  virtual void vf41();
  virtual void vf42();
  virtual void GetFriends();                       // 0x824f90
  virtual SPlayer GetFriend(std::string id);
  virtual void vf45();
  virtual bool vf46();
  virtual CSprite *CreatePicture(std::string id, CTextureManager *textures, CFileSystem *files, unsigned size);
  virtual void UsePicture(std::string texture);
  virtual bool vf49();
  virtual std::map<std::string, int> *GetPictures();
  virtual void SendMedals(const std::vector<int> &counts);
  virtual void vf52();

  virtual void Invite(const std::string &text, const InviteCallback &then, int unknown);
  virtual void vf3();
  virtual bool IsConnected();                      // 0x824b04
  virtual void Disconnect();                       // 0x824b1c
  virtual void ClosePanel();                       // 0x824b74
  virtual std::string GetPlayerId();               // 0x824bcc
  virtual SPrivateGameReqData GetPlayerDetails(std::string id);      // 0x824ce0
  virtual std::string GetInviteCode();             // 0x824d78, the account's id
  virtual std::string GetName();                   // 0x824d90
  virtual void ForgetGames();                      // 0x824da8

  void SetClientID(std::string id) { clientID = id; }
  const std::string &GetToken() const { return token; }

private:
  friend JNIEXPORT void JNICALL PlayServices_LoginCompleted(JNIEnv *env, jobject object, jint error, jstring token);
  friend JNIEXPORT void JNICALL PlayServices_GotPlayerDetails(JNIEnv *env, jobject object, jstring id, jstring name);
  friend JNIEXPORT void JNICALL PlayServices_FriendsCompleted(JNIEnv *env, jobject object, jobjectArray friends);
  void SetPlayer(std::string id, std::string name);    // 0x823574
  void RequestPlayer();                            // 0x823dd4
  void RequestFriends();                           // 0x823e94
  void SetFriends(std::vector<SPlayer> list) {
    friends = list;
    hasFriends = true;
  }

  CApp *app;                                       // +0x88
  bool isReady;                                    // +0x90
  std::string token;                               // +0x98, of the sign-in
  bool isSignedIn;                                 // +0xb0
  bool hasPlayer;                                  // +0xb1
public:
  int unknownb4;                                   // +0xb4, goes to Java's Init
private:
  std::string clientID;                            // +0xb8
  SPlayer player;                                  // +0xd0
  SScore score;                                    // +0x120
  std::vector<SPlayer> friends;                    // +0x178
  bool hasFriends;                                 // +0x190
  std::vector<CAchievementScoreDelegate *> delegates;  // +0x198
};
