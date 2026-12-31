// The player's profile and the cities in it. CCityProfile is in the binary, member names
// are ours.
#pragma once
#include <boost/unordered_set.hpp>
#include <boost/shared_ptr.hpp>
#include <map>
#include <vector>
#include "game_event.h"
#include "profile_parts.h"
#include "tile.h"

// A value with an upper limit; Add returns what did not fit.
class CappedCounter {
public:
  CappedCounter();                // 0x7f4fd8
  double Add(const double &amount);
  template <class A> void Serialize(A &a, A &);
  ObfuscatedDouble value;
  ObfuscatedDouble floor;         // +0x20, the limit before this one
  ObfuscatedDouble limit;         // +0x40
};

// A quest that is going on, with a number per goal.
class QuestProgress {
public:
  template <class A> void Serialize(A &a, A &);
  QuestProgress() : id("Invalid") {}
  QuestProgress(std::string id_) : id(id_) {}
  std::string Id() const { return id; }
  float Get(std::string goal) const { return goals.find(goal) == goals.end() ? 0 : goals.at(goal); }
  void Set(std::string goal, float value) { goals[goal] = value; }

private:
  std::string id;
  std::map<std::string, float> goals;     // +0x18
};

// A battle against a player that this city has left open.
struct BattleMatch {
  template <class A> void Serialize(A &a, A &);
  std::string matchId, gameId;
};
struct OpenBattle {
  template <class A> void Serialize(A &a, A &);
  BattleMatch match;
  bool pacifist;                  // +0x30
};

// How far the player came in an attack on this city.
struct DefenseProgress {
  template <class A> void Serialize(A &a, A &);
  DefenseProgress() : tile(0, 0) {}
  CVec2i tile;
  unsigned roundReached, totalRounds;
};

class CCityProfile {
public:
  CCityProfile();                                                      // 0x7e6218
  void Reset();                                                 // 0x7e6ac8
  template <class A> void Serialize(A &a, A &);
  void SetProfile(void *files, CPlayerProfile *profile);      // 0x7e7088
  void LoadRankGateway(void *files);                                     // 0x7e7104
  float TowerXP(const unsigned long &tower) const;              // 0x7e77b4
  void AddTowerXP(unsigned long tower, float amount);           // 0x7e7f98
  bool HasQuest(const std::string &id) const;                   // 0x7e81a4
  float GetQuestProgress(const std::string &id, const std::string &goal) const;   // 0x7e83a0
  bool IsQuestCompleted(const std::string &id) const;           // 0x7e86f4
  bool IsQuestViewed(const std::string &id) const;            // 0x7e87e0
  void AddQuest(const std::string &id);                         // 0x7e88cc
  void SetQuestProgress(const std::string &id, const std::string &goal, float value);  // 0x7e8b34
  void CompleteQuest(const std::string &id);                    // 0x7e8ec0
  void SetQuestViewed(const std::string &id);                 // 0x7e9368
  unsigned long LevelCash(unsigned long level) const;           // 0x7e9464
  unsigned long LevelBloonstones(unsigned long level) const;    // 0x7e9490
  void SetTowerUpgrade(const unsigned long &tower, unsigned path, int level);   // 0x7e96d0
  bool IsBuildingUnlocked(unsigned id) const;                             // 0x7e99d0
  void UnlockBuilding(unsigned id);                                   // 0x7e9a00
  void SetItemSeen(const std::string &id);                    // 0x7e9a74
  bool IsItemSeen(std::string id) const;                     // 0x7e9c2c
  bool SpendBloontonium(unsigned amount);                       // 0x7ea004
  void SetWallType(const std::string &type);                    // 0x7ea18c
  void AddTerrainChange(unsigned tile, unsigned change);                           // 0x7ea21c
  void StartMVMBattle(CVec2i tile, int round, int rounds);   // 0x7ea1fc
  bool AddXP(const float &amount, const std::string &reason);
  float XPForLevel(unsigned l) const { return l < levelXP.size() ? levelXP[l].Get() : 1e37f; }
  void AddCash(unsigned long amount);
  bool SpendCash(unsigned amount, const std::string &reason);
  void AddBloontonium(unsigned amount);
  bool SpendHonor(unsigned amount);
  bool HasItem(unsigned bit) const { return (items & bit) != 0; }
  void AddHonor(unsigned amount);
  bool IsTowerUpgradeOwned(const unsigned long &tower, unsigned path, int level) const;
  int CountUpgradesFrom(const unsigned long &tower, int level) const;
  int HighestUpgrade(const unsigned long &tower) const;         // 0x7e9574, 1 = the first
  GameSystems *systems;
  CPlayerProfile *profile;
  unsigned terrainSeed, terrainVersion;  // +0x10
  std::vector<std::pair<unsigned, unsigned> > terrainChanges;  // +0x18
  ObfuscatedUInt level;           // +0x30
  CappedCounter xp;               // +0x40, limit = XP for the next level
  ObfuscatedInt xpDebt;           // +0xa0, paid off before XP counts
  std::map<unsigned long, float> towerXP;        // +0xb0
  std::vector<std::string> completedQuests;      // +0xc8
  std::vector<std::string> viewedQuests;       // +0xe0
  std::vector<QuestProgress> quests;             // +0xf8, the ones going on
  std::vector<ObfuscatedU64> levelXP;           // +0x110, by level
  std::vector<ObfuscatedU64> levelCash;         // +0x128, level-up rewards
  std::vector<ObfuscatedU64> levelBloonstones;  // +0x140
  std::map<unsigned long, std::vector<int> > ownedUpgrades;  // +0x158, tower -> level per path
  std::map<unsigned long, std::vector<int> > seenUpgrades;
  std::vector<unsigned> unlockedBuildings;
  std::vector<std::string> seenItems, completedMissions;
  ObfuscatedU64 cash;             // +0x1d0
  ObfuscatedU64 bloontonium;      // +0x1f0
  ObfuscatedU64 honor;            // +0x210
  ObfuscatedInt bloonResearch;    // +0x230, finished levels
  unsigned items;                 // +0x240, one bit per special item
  std::string wallType;           // +0x248
  bool mvmStarted;                // +0x260
  DefenseProgress defense;        // +0x264
  OpenBattle openBattle;          // +0x278
  long pacifistPrompt, territoryReminder;  // +0x2b0
  std::pair<std::string, unsigned long> territoryMilestone;  // +0x2c0, contested territory: id, reached
  int territoryReward;            // +0x2e0, the last one collected
};

// One time that Bloonstones were spent.
struct Spending {
  Spending() : time(0), amount(0) {}
  template <class A> void Serialize(A &a, A &);
  unsigned long time;
  std::string on;
  unsigned amount;
};
// Friends and the days of a crate or gift, in two lists of the same length.
struct DayNames {
  std::vector<unsigned> days;
  std::vector<std::string> names;  // +0x18
};

class IFile;
class JSONInArchive;
class JSONOutArchive;
class CProfileControl;
// Monkey vs Monkey matches: who was attacked and when.
struct PlayedMatches {
  std::vector<std::string> matchIds, playerIds, playerNames;
  std::vector<long> times;        // +0x48
  std::map<std::string, bool> extraStrong;  // +0x60
};

class CPlayerProfile {
public:
  // Purchases the store reported that haven't been granted yet. Names are ours.
  bool HasPendingPurchase();                // 0x8feb28
  const std::string &NextPendingPurchase();  // 0x8feb38
  void PopPendingPurchase();                 // 0x8feb40
  // While one of these is alive, the profile isn't written.
  struct SPlayerProfileLock {
    SPlayerProfileLock(CPlayerProfile *p) : profile(p) { ++profile->locks; }
    ~SPlayerProfileLock() { --profile->locks; }
    CPlayerProfile *profile;
  };
  CCityProfile &CurrentCity() { return cities[currentCity]; }
  int CityLevel() {
    if (cities.size() == 0) return 0;
    return CurrentCity().level.Get();
  }
  void WriteJSON(JSONOutArchive &a, JSONOutArchive &);  // 0x804aa0
  void ReadJSON(JSONInArchive &a, JSONInArchive &);  // 0x80b03c
  bool Upload(bool now);                            // 0x7f9aa0
  void SetSystems(GameSystems *systems);            // 0x7fd90c
  void AddCity();                                   // 0x7fd930
  void Reset();                                     // 0x7fbf24
  void Load(class CProfile_CityState *city, bool checkAccount);   // 0x7fd9e4
  void Save(int urgency);                           // 0x7fe564
  void SaveNow();                                   // 0x7fe5a0
  void SetUser(const std::string &user, int kind);  // 0x7fe5c0
  void SetId(const std::string &id);                // 0x7fe6cc
  std::string FilePath(const std::string &name = std::string(), const std::string &folder = std::string()) const {
    return user + (user.size() == 0 ? "" : "/") + folder + (name.size() == 0 ? id : name);
  }
  bool HasFile() const;                             // 0x7fe7d0
  boost::shared_ptr<SPlayerProfileLock> Lock();     // 0x7fe87c
  bool NeedsSave() const;                           // 0x7fe99c
  int SwitchInputKind();                            // 0x7fe9a8
  int GetInputKind() const;                         // 0x7fea08, 0 = fingers, 1 = with buttons, 2 = mouse; meanings guessed
  void AddPurchase(const std::string &item);        // 0x7fea40
  bool HasPurchase() const;                         // 0x7feb28
  const std::string &NextPurchase() const;          // 0x7feb38
  void RemovePurchase();                            // 0x7feb40
  void AddUnlock(const std::string &item);          // 0x7fec10
  bool HasUnlock(const std::string &item) const;    // 0x7fec1c
  void AddStoredBuildings(unsigned id, int count);  // 0x7fecdc
  void RemoveStoredBuildings(unsigned id, unsigned count);  // 0x7ff144
  unsigned GetStoredBuildingCount(unsigned id) const;       // 0x7ff0d8
  void SetCrateRequest(unsigned day, const std::string &name);     // 0x7ff328
  void SetCrateSent(unsigned day, const std::string &name);     // 0x7ff4d8
  void SetGiftSent(unsigned day, const std::string &name);     // 0x7ff688
  int CountCrateRequests(unsigned day) const;                       // 0x7ff838
  int CountCratesSent(unsigned day) const;                       // 0x7ff880
  int CountGiftsSent(unsigned day) const;                       // 0x7ff8c8
  bool HasCrateRequest(unsigned day, const std::string &name) const;  // 0x7ff910
  bool HasCrateSent(unsigned day, const std::string &name) const;  // 0x7ffa64
  bool HasGiftSent(unsigned day, const std::string &name) const;  // 0x7ffbb8
  void ClearGiftsSent();                                  // 0x7ffd0c
  void AddBloonstones(const long &n);               // 0x7ffd8c
  bool SpendBloonstones(const unsigned &amount, const std::string &type, const std::string &on, const std::string &from);  // 0x7ffe1c
  void CountSpending(unsigned amount, const std::string &on, long time);   // 0x800264
  void GiveFestivalPacks();                         // 0x8004f4
  void AddEventCurrency(int amount);                       // 0x800c54
  bool SpendEventCurrency(unsigned amount);                // 0x800d8c
  bool SpendCrates(const unsigned &amount);         // 0x800eec
  bool IsAchievementViewed(const std::string &id) const;   // 0x800f58
  void SetAchievementViewed(const std::string &id, bool done);  // 0x801048
  void CountPopIn(int round, const class CBloon *bloon) { CountPop(bloon); }
  void CountPop(const class CBloon *bloon);         // 0x8012fc
  void CountMvMSent(bool ranked);                   // 0x8013d4
  void CountMvMEnd(bool ranked, bool won, bool streak, int honor);   // 0x8013f4
  void CountDefense(bool won);                       // 0x801450
  void SetAchievementValue(const struct AchievementValue &v);   // 0x801488
  int GetKnowledgeRank(unsigned kind) const;
  int RankForPoints(int points) const;

  long syncClock;
  bool seenAgeGate, acceptedTerms;  // +0x8
  AlienEvent alienEvent;          // +0x10
  bool flags68[2];               // +0x68
  boost::shared_ptr<CProfileControl> control;   // +0x70
  GameSystems *systems;           // +0x80
  bool synced;                    // +0x88, a guess; false after a change of the user
  std::string id;                 // +0x90
  std::string user;               // +0xa8
  int userKind;                   // +0xc0, 1 = another folder for the file
  int locks;                      // +0xc4
  long lastSave, createdTime;     // +0xc8
  bool hasAccountId, preventAutoSignIn;  // +0xd8
  std::string accountId;          // +0xe0
  int inputKind;                  // +0xf8
  bool music, sounds, autoRoundStart, everyplay;  // +0xfc
  std::string language;           // +0x100
  std::vector<std::string> purchases;  // +0x118, paid for, not given yet
  boost::unordered_set<std::string> unlocks;  // +0x130
  std::map<std::string, long> offerTimers;    // +0x160
  std::map<unsigned, ObfuscatedUInt> storedBuildings;  // +0x178
  std::vector<std::string> activePremiums, ownedPremiums;  // +0x190
  std::vector<Spending> spendings;  // +0x1c0, the last ones, newest first
  std::map<std::string, unsigned> adViews;  // +0x1d8
  unsigned playsSinceAd;          // +0x1f0
  std::vector<CCityProfile> cities;      // +0x1f8
  int currentCity;                // +0x210
  boost::unordered_set<std::string> unlockedTracks;  // +0x218
  ObfuscatedU64 bloonstones;      // +0x248
  ObfuscatedUInt bonusSpins;      // +0x268
  ObfuscatedUInt redHotSpikes;    // +0x278
  ObfuscatedUInt towerBoosts;     // +0x288
  ObfuscatedUInt bossBanes, bossChills, bossBlasts, bossWeakens;  // +0x298
  ObfuscatedUInt eventCurrency;   // +0x2d8
  unsigned easterIndex;           // +0x2e8
  ObfuscatedUInt beaconRecharges;  // +0x2ec
  unsigned long lastFirework;     // +0x300
  std::string fireworkEvent;      // +0x308
  bool seenFireworkTutorial1, seenFireworkTutorial2;  // +0x320
  bool seenKnowledgeTutorial1, seenKnowledgeTutorial2;
  ObfuscatedU64 festivalSpent;    // +0x328, Bloonstones since the last pack
  ObfuscatedU64 festivalSpentAncient;  // +0x348
  std::string festivalEvent;      // +0x368
  ObfuscatedU64 landGrab;         // +0x380
  std::string landGrabEvent;      // +0x3a0
  std::string actorEvent;         // +0x3b8
  unsigned long lastActor;        // +0x3d0
  int actors;                     // +0x3d8
  std::string collectibleEvent, bossEvent;  // +0x3e0
  ObfuscatedU64 crates;           // +0x410
  ObfuscatedU64 cratesWaiting;    // +0x430
  int friendsDone;                // +0x450
  DayNames crateRequests, cratesSent, giftsSent;  // +0x458, by day
  std::vector<std::string> viewedHelp;           // +0x4e8
  std::vector<std::string> viewedAchievements;   // +0x500
  std::vector<std::string> viewedTowers;         // +0x518
  unsigned long completedTutorials;  // +0x530
  unsigned seenTips;              // +0x538
  unsigned long pops;             // +0x540
  unsigned long popsMOAB, popsBFB, popsZOMG, popsDDT, popsLead, popsCeramic;  // +0x548; kinds: see CountPop
  unsigned long popsCamo;         // +0x578
  long bloonstonesEarned;         // +0x580
  unsigned long bloontoniumEarned;  // +0x588
  unsigned long honorEarned;      // +0x590
  unsigned long chests;           // +0x598
  unsigned long sentAttacks, wonAttacks, sentRevenge, wonRevenge;   // +0x5a0
  unsigned long defenses, defensesWon;  // +0x5c0
  unsigned long attackStreak, bestAttackStreak;  // +0x5d0
  unsigned long defenseStreak, bestDefenseStreak;  // +0x5e0
  unsigned long honorPillaged;    // +0x5f0
  unsigned long spies;            // +0x5f8
  unsigned long territoryPlays, territoryWins;  // +0x600
  unsigned long battles, battlesWon;  // +0x610
  bool seenMOAB, seenBFB, seenZOMG, seenDDT;  // +0x620, already met in a tile's rounds
  std::map<std::string, float> achievements;   // +0x628
  std::map<std::string, unsigned long> messageTimes;  // +0x640
  boost::unordered_set<unsigned> linkAttempts;  // +0x658
  long lastAttack;                // +0x688
  PlayedMatches matches;          // +0x690
  TerritoryData territory;        // +0x708
  std::string lastMission;        // +0x7b8
  AdTracking ads;                 // +0x7d0
  std::vector<FriendPresent> presents;  // +0x830
  std::vector<std::string> friendsVisited, friendBunnies;  // +0x848
  std::vector<unsigned> friendBunnyCounts;  // +0x878
  std::vector<Gift> gifts;        // +0x890
  long lastReset;                 // +0x8a8
  SavedVersion version;           // +0x8b0
  std::vector<NoteData> notes;    // +0x8c0
  // The chance of a Monkey Knowledge pack; bloon beacons have their own.
  struct PackChance {
    char pad0[0xc];
    float growthRate, curve;
    int charges;
    char pad18[0x10];
    float bonusProbability;       // +0x28
    int generationsSinceHit;
    char pad30[0x10];
  } packChance, beaconPackChance;  // +0x8d8
  ObfuscatedInt knowledgePoints[26];  // +0x958, one per kind, from 1
  std::vector<int> seenKnowledge;  // +0xaf8
  std::vector<ObfuscatedInt> wildCards;  // +0xb10
  bool knowledgeCards[26][4];     // +0xb28
  void AddPacks(int kind, int n) { packs[kind] += n; }
  ObfuscatedInt packs[3];         // +0xb90, Monkey Knowledge packs: normal, ancient, wild card
  unsigned packQualitySeed, ancientPackQualitySeed;  // +0xbc0
  unsigned packTypeSeed, ancientPackTypeSeed, wildCardPackSeed, bountySeed;
  ObfuscatedFloat bossHealth;     // +0xbd8, 0 = the normal health of that round
  ObfuscatedInt bossRound;        // +0xbe8, where the next boss battle starts
  ObfuscatedInt bossAttempt;      // +0xbf8
  int hackCheck;                  // +0xc08
  unsigned long newsPrompt;       // +0xc10
  unsigned newsHash;              // +0xc18
  bool seenServerTime, unknownc1d;
  unsigned long firstServerTime, offlineTimer;  // +0xc20
  bool xpEnabled;                 // +0xc30, nothing earns XP while it is false
  long clockOffset;               // +0xc38
  char padc40[8];
  bool beaconValid;               // +0xc48
  int beaconX, beaconY;
};

// The layout as the code uses it.
typedef char CheckProfileCities[__builtin_offsetof(CPlayerProfile, cities) == 0x1f8 ? 1 : -1];
typedef char CheckProfileCrates[__builtin_offsetof(CPlayerProfile, crates) == 0x410 ? 1 : -1];
typedef char CheckProfileSeen[__builtin_offsetof(CPlayerProfile, seenMOAB) == 0x620 ? 1 : -1];
typedef char CheckProfileBuildings[__builtin_offsetof(CPlayerProfile, storedBuildings) == 0x178 ? 1 : -1];
typedef char CheckProfileBeacon[__builtin_offsetof(CPlayerProfile, beaconValid) == 0xc48 ? 1 : -1];
typedef char CheckProfileCards[__builtin_offsetof(CPlayerProfile, knowledgeCards) == 0xb28 ? 1 : -1];
