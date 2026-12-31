#pragma once
// CPlayerProfileV1: what a player owns, has unlocked and has done. Saved as JSON; the names follow its keys.
#include <map>
#include <string>
#include <vector>
#include <boost/cstdint.hpp>
#include "../ability/mc_min.h"
class CFileSystem;
class CGameSystemPointers;
class CBaseFileIO;

// XP within a rank.
struct SStoreItem;
const SStoreItem *FindStoreItem(const std::string &id);  // 0x4766ec, by name or by the id of a store

struct Progress {
  Progress();                                // 0x4730f0
  float GetFraction() const;                 // 0x4730fc
  double Add(const double &xp);              // 0x47315c, fills up to `required` and returns the rest
  double value, previous, required;
};

struct SProfileVersion {
  SProfileVersion(int a, int b, int c) : major(a), minor(b), patch(c) {}
  int major, minor, patch;
};

struct SQuestMedals {                         // what was won in a special mission, 0x28 bytes
  SQuestMedals() : flag1(false), flag2(false), flag3(false), flag4(false), flag5(false), flag6(false), count1(0), count2(0) {}
  std::string id;
  bool flag1, flag2, flag3, flag4, flag5, flag6;  // +0x18
  int count1, count2;                         // +0x20
};

struct SQuestState {                          // a daily quest, 0x28 bytes
  SQuestState() : id(""), done(false), step(-1), progress(0) {}
  std::string id;
  bool done;                                  // +0x18
  int step, progress;                         // +0x1c
};

struct SAchievementProgress {
  SAchievementProgress() : value(0), steps(-1) {}
  std::string id;
  float value;                                // +0x18
  int steps;
};

class FakeSubscription {                     // a reward that comes every day for a while, 0x38 bytes
public:
  FakeSubscription();                         // 0x413da4
  int type;
  ObfuscatedInt awards;                       // +0x4, how many are left
  ObfuscatedU64 lastCollected;                // +0x18
};

struct CollectibleMap {                      // 0x20 bytes
  std::string id;
  int value;
};

class CPlayerProfileV1 {
public:
  typedef boost::uint64_t uint64;
  explicit CPlayerProfileV1();                                       // 0x474008
  void Reset();                                                      // 0x4746dc
  ~CPlayerProfileV1();                                               // 0x474f60
  float &GetLabLevel(const std::string &lab);                        // 0x4756a4
  int GetTowerCount(const uint64 &tower) const;                      // 0x4757d8
  float &GetTowerXP(const uint64 &tower);                            // 0x475828
  void GetTowerXP(uint64 tower, uint32_t &xp, uint32_t &needed);               // 0x47594c
  bool IsTowerFinished(uint64 tower);                                // 0x4759b0
  bool HasViewedAgent(uint64 agent) const;                           // 0x475a04
  bool HasViewedAchievementUnlock(const std::string &id) const;      // 0x475a38
  bool HasViewedMapUnlock(const std::string &id) const;              // 0x475b30
  bool HasViewedTowerUnlock(const std::string &id) const;            // 0x475c28
  bool HasViewedScreenHelp(const std::string &id) const;             // 0x475d20
  bool HasViewedGenericUnlock(const std::string &id) const;          // 0x475e18
  bool HasViewedEventInfo(const std::string &id) const;              // 0x475f10
  bool HasUpgrade(const std::string &id) const;                      // 0x476008
  void AddSpecialItem(int item);                                     // 0x476104
  void SetUpgrade(const std::string &id, bool on);                   // 0x476120
  void TurnOffOthers(const std::string &sku);                        // 0x476318
  void SetViewedAgent(uint64 agent, bool on);                        // 0x4767e4
  void SetViewedAchievementUnlock(const std::string &id, bool on);   // 0x47696c
  void SetViewedMapUnlock(const std::string &id, bool on);           // 0x476b7c
  void SetViewedTowerUnlock(const std::string &id, bool on);         // 0x476d8c
  void SetViewedScreenHelp(const std::string &id, bool on);          // 0x476f9c
  void SetViewedGenericUnlock(const std::string &id, bool on);       // 0x4771ac
  void SetViewedEventInfo(const std::string &id, bool on);           // 0x4773bc
  bool HasLabItem(const std::string &id) const;                      // 0x4775b4
  void SetLabItem(const std::string &id, bool on);                   // 0x4776b0
  void AddTower(uint64 tower);                                       // 0x4778ac
  void AddLabXP(float xp, const std::string &lab);                   // 0x477a4c
  bool AddXP(const float &xp);                                       // 0x477b94, true if the rank went up
  void AddTowerXP(uint64 tower, float xp);                           // 0x478110
  void Init(CFileSystem *files);                                // 0x478304
  void SetAchievementIds();                                          // 0x478364
  void LoadRankGateway(CFileSystem *files);                     // 0x47d8f0
  void ReplaceTowers(uint64 from, uint64 to);                        // 0x47da34
  bool Load(CBaseFileIO *files, bool reset);                         // 0x47db6c
  void ClearBossEvent();                                             // 0x48913c
  void StartBloonvasionDay();                                        // 0x489168
  void ClearCrucibleEvent();                                         // 0x489180
  void ClearMixNMatchEvent();                                        // 0x4891c0
  void ClearBloonvasionEvent();                                      // 0x489200
  // In the binary.
  const bool InternalLoad(class CBaseFileIO *const files, std::string file, bool full);  // 0x47dbf0

  void SetQuestMedal(std::string id, int medal);                    // 0x48929c, a bit
  void SetQuestCounts(std::string id, int count1, int count2);      // 0x489558
  bool SetQuestState(std::string id, bool done, int step, int progress);  // 0x4897c0, true if something changed
  void UnlockLevelUp(const uint64 &tower, unsigned path, unsigned level);  // 0x489bd0
  void SetLevelSeen(const uint64 &tower, unsigned path, int level);        // 0x489d38
  uint64 GetTowerByName(const std::string &name);                          // 0x489e54
  std::string GetSku(std::string id);                                      // 0x48a028
  bool AddPremiumUpgrade(std::string id);                                  // 0x48a1fc, false if it is there already
  void SetAchievement(SAchievementProgress a);                             // 0x48a3ec
  void AddFakeSubscription(FakeSubscription *reward);                                // 0x48a4d0
  void FillLevelSeen();                                                    // 0x48a5cc
  bool HasTower(const uint64 &tower) const;                                // 0x48a834
  bool HasLevelUp(const uint64 &tower, unsigned path, unsigned level);     // 0x48a8c4
  bool SaveIfChanged(CBaseFileIO *files);                                  // 0x48ab20
  void Save(CBaseFileIO *files, bool backup, bool unknown);                // 0x48ab5c
  void LoadFromCloud(bool replace);                                        // 0x4a521c
  void SaveToCloud();                                                      // 0x4a5350
  const bool ReadCloudFileDateTime(time_t &time) const;                    // 0x4a53d0
  bool ShouldAskToSave(uint64 minRank, unsigned short days, const std::string &help);  // 0x4a5698
  void AddMonkeyMoney(unsigned amount, bool announce);                     // 0x4a5898
  void AddTokens(unsigned amount);                                         // 0x4a5910
  bool SpendMonkeyMoney(unsigned amount, const std::string &description, const std::string &map);  // 0x4a5930
  bool SpendTokens(unsigned amount);                                       // 0x4a5bbc
  bool UseTower(uint64 tower);                                             // 0x4a5c1c
  bool HasTowerWithoutUpgrades() const;                                    // 0x4a5c78, one that can be placed: a special agent
  int GetMasteryRank() const;                                              // 0x4a5ecc
  bool HasLevel4(const uint64 &tower) const;                               // 0x4a5ed8
  void UnlockTower(const uint64 &tower);                                   // 0x4a5f68
  void UnlockLevel4(const uint64 &tower);                                  // 0x4a6064
  int GetLevelSeen(const uint64 &tower, unsigned path);                    // 0x4a6160
  void StartRewardMultiplier(int multiplier, unsigned hours);              // 0x4a62a4
  bool HasRewardMultiplier();                                              // 0x4a62e4
  int GetRewardMultiplier();                                               // 0x4a6334
  void BuyPremiumUpgrade(const std::string &id);                           // 0x4a638c, and turns it on
  bool HasPremiumUpgrade(std::string id) const;                            // 0x4a641c
  void SetSubscriptions(const std::map<std::string, long> &all);         // 0x4a657c
  SQuestMedals *GetQuest(std::string id) const;                            // 0x4a6598
  int CountMedals(int medal) const;                                        // 0x4a6698
  int GetMedals(const std::string &id) const;                              // 0x4a69dc, a bit each
  uint64 GetTowerPops(const uint64 &tower) const;                          // 0x4a6b2c
  void AddQuestSeen(int quest);                                            // 0x4a6b7c
  void AddSpecial(const std::string &id);                                  // 0x4a6ce8
  void AddOdysseyCompleted(const std::string &id);                         // 0x4a6dc4
  bool HasQuestSeen(int quest) const;                                      // 0x4a6ea0
  bool HasSpecial(const std::string &id) const;                            // 0x4a6ef0
  bool HasOdysseyCompleted(const std::string &id) const;                   // 0x4a6f54
  int CountQuestsSeen() const;                                             // 0x4a6fb8
  void ClearQuestsSeen();                                                  // 0x4a6fc8
  void ClearQuestStates();                                                 // 0x4a6fd4
  void RemoveQuestState(std::string id);                                   // 0x4a6fe0
  SQuestState *GetQuestState(std::string id) const;                        // 0x4a70d8
  bool HasSpecialtyUpgrade(const std::string &id) const;                   // 0x4a74fc
  void SetSpecialtyLevel(const std::string &id, int value);                  // 0x4a75f8, only one that is there
  int GetSpecialtyLevel(const std::string &id) const;                        // 0x4a762c
  void SetSpecialtyUpgrade(const std::string &id, bool on);                // 0x4a7660, on only with the subscription
  bool HasSpecialty(const std::string &id) const;                       // 0x4a7840
  std::vector<std::string> &GetSpecialtyUpgrades();                        // 0x4a7864
  void AddSpecialty(const std::string &id);                             // 0x4a786c
  void ClearSpecialtyUpgrades();                                           // 0x4a78e0
  std::vector<std::string> &GetUpgrades();                                 // 0x4a7934
  void CountPop(class CBloon *bloon);                                      // 0x4a793c
  float GetAchievement(const std::string &id);                             // 0x4a7b78
  void SendAchievements();                                                 // 0x4a7bac
  int ToggleControlScheme();                                               // 0x4a7d24
  int GetControlScheme() const;                                            // 0x4a7d88, 1 or 2 with a mouse, 0 is the default
  void AddTokensQuietly(uint64 amount);                                    // 0x4a7dc0
  void SetLanguage(const std::string &l);                                  // 0x4a7dd0
  int GetAdViews(const std::string &id) const;                             // 0x4a7f9c
  void AddAdViews(const std::string &id, int n);                           // 0x4a7fd0
  void CheckDailyChallenges();                                             // 0x4a805c, starts them again after their day
  bool IsOdysseyRunning() const;                                           // 0x4a8108
  std::string GetOdysseyId() const;                                        // 0x4a8128
  int GetOdysseyPath() const;                                              // 0x4a8134
  int GetOdyssey490(int i) const;                                          // 0x4a813c
  int GetOdyssey48c() const;                                               // 0x4a816c
  void SetOdysseyInProgress(bool on);                                      // 0x4a8174
  void SetOdysseyWarningSeen(bool on);                                     // 0x4a817c
  void SetOdyssey(const std::string &id, int levels);                      // 0x4a8184
  void SetOdysseyPath(int path);                                           // 0x4a8364
  void SetOdyssey490(int i, int value);                                    // 0x4a836c
  void SetOdyssey4d8(const std::string &id, const std::vector<std::string> &all);  // 0x4a8378
  std::vector<std::string> GetOdyssey4d8(const std::string &id) const;     // 0x4a83b8, empty for another id
  void SetOdyssey48c(int value);                                           // 0x4a8588
  void SetMasteryLevel(int level);                                         // 0x4a8590
  bool IsPreferredMonkeyCompleted(std::string event, int cycle) const;         // 0x4a8598
  bool IsCrucibleCompleted(std::string event, int cycle) const;            // 0x4a866c
  bool IsMixNMatchCompleted(std::string event, int cycle) const;           // 0x4a8740
  bool IsMonkeyTeamCompleted(std::string event, int cycle) const;          // 0x4a8814
  void AddCurrency(unsigned n);                                            // 0x4a88e8
  bool SpendCurrency(unsigned n);                                          // 0x4a88f8
  bool CanCollectOnMap(const std::string &map) const;                      // 0x4a8928
  bool HasCollected(const std::string &map, int day) const;                // inlined
  void FinishCollectibleMap(int day, const std::string &map, eGameDifficulty difficulty);  // 0x4a8c38
  void StartCollectibleTimer();                                            // 0x4a8f20
  void SkipCollectibleMap();                                               // 0x4a90e8
  void ResetCollectibles();                                                // 0x4a9104
  void ClearBloonHunt();                                                   // 0x4a916c
  bool HasBloonHuntReward(const std::string &map) const;                   // 0x4a9194
  void RemoveFakeSubscription(int type);                                  // 0x4a9358
  FakeSubscription *GetFakeSubscription(int type) const;                       // 0x4a9438

  std::string GetAchievementId(std::string name) const {
    std::map<std::string, std::string>::const_iterator i = achievementIds.find(name);
    if (i != achievementIds.end()) return i->second;
    return name;
  }
  float GetRequiredXP(const uint64 &r) const { return r < rankXP.size() ? (float)rankXP[r] : 1e37f; }

  CGameSystemPointers *systems;
  bool unknown8;
  SProfileVersion version;                             // +0xc
  SProfileVersion lastGame;                            // +0x18
  uint64 rank;                                         // +0x28
  Progress xp;                                         // +0x30
  std::vector<uint64> rankXP;                          // +0x48
  std::map<uint64, float> towerXP;                     // +0x60
  std::map<std::string, float> labs;                   // +0x78
  std::vector<std::string> viewedScreenHelp;           // +0x90
  std::vector<std::string> viewedMapUnlocks;           // +0xa8
  std::vector<std::string> viewedAchievementUnlocks;   // +0xc0
  std::vector<std::string> viewedTowerUnlocks;         // +0xd8
  std::vector<std::string> viewedGenericUnlocks;       // +0xf0
  std::vector<std::string> viewedEventInfo;            // +0x108
  std::vector<uint64> viewedAgents;                    // +0x120
  std::map<uint64, bool> unlockedTowers;               // +0x138
  std::map<uint64, bool> unlockedLevel4;               // +0x150
  std::map<uint64, std::vector<std::vector<bool> > > unlockedLevelUps;  // +0x168
  std::map<uint64, std::vector<int> > levelSeen;       // +0x180, one number per path
  unsigned tipsSeen;                                        // +0x198
  bool sandboxUnlocked, fastTrackUnlocked, fastTrackActive;
  bool unknown19f, unknown1a0;
  uint64 unknown1a8;
  std::vector<SQuestMedals *> quests1;                 // +0x1b0
  std::vector<SQuestState *> quests2;                  // +0x1c8
  std::vector<int> quests3;                            // +0x1e0
  std::vector<std::string> special;                    // +0x1f8
  std::vector<std::string> odysseysCompleted;          // +0x210
  uint64 monkeyMoney;                                  // +0x228
  uint64 tokens;
  std::map<uint64, uint32_t> towers;                   // +0x238, how many of each
  std::vector<std::string> premiumUpgrades;            // +0x250
  std::map<std::string, int> specialties;            // +0x268
  std::map<std::string, long> subscriptions;             // +0x280
  uint64 specialItems;                                 // +0x298, one bit each
  int controlScheme;                                   // +0x2a0
  bool showHints, musicOn, sfxOn, everyplayOn, autoRoundOn, usedQuickPlay;
  std::string language;                                // +0x2b0
  bool pushedCoopButton;                               // +0x2c8
  std::vector<std::string> upgrades;                   // +0x2d0
  std::vector<std::string> specialtyUpgrades;          // +0x2e8
  std::vector<std::string> labItems;                   // +0x300
  uint64 nextChest;                                    // +0x318, seconds
  int daysInRow, chestReward;
  int rewardMultiplier;                                // +0x328, of the Monkey Money for a while, 0 when it's off
  time_t rewardMultiplierEnd;                          // +0x330
  uint64 savedTime, lastCloudSavePrompt;
  uint64 bloonsPopped, moabsPopped, bfbsPopped, zomgsPopped, leadsPopped, ceramicsPopped, camosPopped;  // +0x348
  uint64 tokensEarned;                                 // +0x380
  std::map<uint64, uint64> towerPops;                    // +0x388
  std::map<std::string, float> achievements;           // +0x3a0
  std::map<std::string, std::string> achievementIds;   // +0x3b8, Google Play
  std::string file;                                    // +0x3d0
  std::map<std::string, int> adViews;                  // +0x3e8
  unsigned gamePlaysSinceAd;                                // +0x400
  bool unknown404, pushedChallengeButton;
  time_t challengeTime;                                // +0x408
  int challengeSeed;                                   // +0x410
  // The four daily challenges are single members, not an array: Reset() needs it.
  bool challengeCompletedEasy;                            // +0x414
  int challengeSeedEasy;
  bool challengeLockedEasy;
  unsigned challengeThisWeekEasy, challengeSpinsEasy;
  bool challengeCompletedMedium;                          // +0x428
  int challengeSeedMedium;
  bool challengeLockedMedium;
  unsigned challengeThisWeekMedium, challengeSpinsMedium;
  bool challengeCompletedHard;                            // +0x43c
  int challengeSeedHard;
  bool challengeLockedHard;
  unsigned challengeThisWeekHard, challengeSpinsHard;
  bool challengeCompletedImpoppable;                      // +0x450
  int challengeSeedImpoppable;
  bool challengeLockedImpoppable;
  unsigned challengeThisWeekImpoppable, challengeSpinsImpoppable;
  bool odysseyInProgress, odysseyWarningSeen;          // +0x464
  int unknown468;
  std::string odysseyId;                               // +0x470
  int odysseyPath, odyssey48c;                         // +0x488
  std::vector<int> odyssey490;
  bool odysseyRandom;                                  // +0x4a8
  int odysseySeed;
  uint64 odysseyStart;                                 // +0x4b0
  int odysseySessions;
  std::string odyssey4c0;
  std::vector<std::string> odyssey4d8;
  unsigned masteryLevel;                                    // +0x4f0
  bool masteryEnabled;
  unsigned currency, rewardIndex;                      // +0x4f8, of the collectible event
  unsigned currentMap;                                      // +0x500
  uint64 mapStart, mapEnd;                             // +0x508
  std::string collectiblePopup;                        // +0x518
  std::vector<CollectibleMap> collectibles;            // +0x530
  std::string bossEvent;                               // +0x548
  uint64 bossStart, bossSeen;                          // +0x560
  int bossAttempt, bossIndex;                          // +0x570
  std::vector<std::string> bloonvasionPrizes;          // +0x578
  std::string bloonvasionEvent;                        // +0x590
  time_t bloonvasionAttempt;                           // +0x5a8
  int bloonvasionDay, bloonvasionPrizeSeen, bloonvasionPrevRound, bloonvasionRound;  // +0x5b0
  std::string crucibleEvent, crucibleCompleted;        // +0x5c0
  int crucibleCycle;                                   // +0x5f0
  std::string mixNMatchEvent, mixNMatchCompleted;      // +0x5f8
  int mixNMatchCycle;                                  // +0x628
  std::string bloonHuntEvent;                          // +0x630
  int bloonHuntIndex;                                  // +0x648
  uint64 bloonHuntStart;                               // +0x650
  std::string preferredMonkeyPopup, preferredMonkeyCompleted;  // +0x658
  int preferredMonkeyCycle;                            // +0x688
  std::string monkeyTeamPopup, monkeyTeamCompleted;    // +0x690
  int monkeyTeamCycle;                                 // +0x6c0
  std::map<int, FakeSubscription *> fakeSubscriptions;    // +0x6c8, owned
  bool seenServerTime, unknown6e1;                     // +0x6e0
  uint64 firstServerTime, offlineTimer;                // +0x6e8
  bool canEarnXP, unknown6f9;                          // +0x6f8
  uint64 unknown700;
};
