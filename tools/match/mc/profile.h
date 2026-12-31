// The player's profile and the cities in it. CCity is in the binary, member names
// are ours.
#pragma once
#include <boost/unordered_set.hpp>
#include <boost/shared_ptr.hpp>
#include <map>
#include <vector>
#include "game_event.h"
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
  GridPoint tile;
  unsigned roundReached, totalRounds;
};

class CCity {
public:
  CCity();                                                      // 0x7e6218
  void Reset();                                                 // 0x7e6ac8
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
  bool IsBuildingUnlocked(int id) const;                             // 0x7e99d0
  void UnlockBuilding(int id);                                   // 0x7e9a00
  void SetItemSeen(const std::string &id);                    // 0x7e9a74
  bool IsItemSeen(std::string id) const;                     // 0x7e9c2c
  bool SpendBloontonium(unsigned amount);                       // 0x7ea004
  void SetWallType(const std::string &type);                    // 0x7ea18c
  void AddTerrainChange(unsigned tile, unsigned change);                           // 0x7ea21c
  void StartMVMBattle(GridPoint tile, int round, int rounds);   // 0x7ea1fc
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
  std::vector<int> unlockedBuildings;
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
// Ids and names in two lists of the same length.
struct IdNames {
  std::vector<int> ids;
  std::vector<std::string> names;  // +0x18
};

class CFile;
class CProfileControl;
class CPlayerProfile {
public:
  // While one of these is alive, the profile isn't written.
  struct SPlayerProfileLock {
    SPlayerProfileLock(CPlayerProfile *p) : profile(p) { ++profile->locks; }
    ~SPlayerProfileLock() { --profile->locks; }
    CPlayerProfile *profile;
  };
  CCity &CurrentCity() { return cities[currentCity]; }
  int CityLevel() {
    if (cities.size() == 0) return 0;
    return CurrentCity().level.Get();
  }
  void SetSystems(GameSystems *systems);            // 0x7fd90c
  void AddCity();                                   // 0x7fd930
  bool Load(CFile *file, bool now);                 // 0x7fe3fc
  bool Load(std::string text, bool now);            // 0x82405c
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
  void Set458(int id, const std::string &name);     // 0x7ff328
  void Set488(int id, const std::string &name);     // 0x7ff4d8
  void Set4b8(int id, const std::string &name);     // 0x7ff688
  int Count458(int id) const;                       // 0x7ff838
  int Count488(int id) const;                       // 0x7ff880
  int Count4b8(int id) const;                       // 0x7ff8c8
  bool Has458(int id, const std::string &name) const;  // 0x7ff910
  bool Has488(int id, const std::string &name) const;  // 0x7ffa64
  bool Has4b8(int id, const std::string &name) const;  // 0x7ffbb8
  void Clear4b8();                                  // 0x7ffd0c
  void AddBloonstones(const long &n);               // 0x7ffd8c
  bool SpendBloonstones(const unsigned &amount, const std::string &type, const std::string &on, const std::string &from);  // 0x7ffe1c
  void CountSpending(unsigned amount, const std::string &on, long time);   // 0x800264
  void GiveFestivalPacks();                         // 0x8004f4
  void AddTokens(int amount);                       // 0x800c54
  bool SpendTokens(unsigned amount);                // 0x800d8c
  bool SpendCrates(const unsigned &amount);         // 0x800eec
  bool HasQuestDone(const std::string &id) const;   // 0x800f58
  void SetQuestDone(const std::string &id, bool done);  // 0x801048
  void CountPop(const class CBloon *bloon);         // 0x8012fc
  void CountMvMSent(bool ranked);                   // 0x8013d4
  void CountMvMEnd(bool ranked, bool won, bool streak, int honor);   // 0x8013f4
  void CountBattle(bool won);                       // 0x801450
  void SetQuestValue(const struct QuestValue &v);   // 0x801488
  int GetKnowledgeRank(unsigned kind) const;
  int RankForPoints(int points) const;

  char pad0[0x70];
  CProfileControl *control;       // +0x70
  char pad78[8];
  GameSystems *systems;           // +0x80
  bool synced;                    // +0x88, a guess; false after a change of the user
  std::string id;                 // +0x90
  std::string user;               // +0xa8
  int userKind;                   // +0xc0, 1 = another folder for the file
  int locks;                      // +0xc4
  char padc8[0x30];
  int inputKind;                  // +0xf8
  char padfc[0x1c];
  std::vector<std::string> purchases;  // +0x118, paid for, not given yet
  boost::unordered_set<std::string> unlocks;  // +0x130
  char pad160[0x18];
  std::map<unsigned, ObfuscatedUInt> storedBuildings;  // +0x178
  char pad190[0x30];
  std::vector<Spending> spendings;  // +0x1c0, the last ones, newest first
  char pad1d8[0x20];
  std::vector<CCity> cities;      // +0x1f8
  int currentCity;                // +0x210
  char pad214[0x34];
  ObfuscatedU64 bloonstones;      // +0x248
  ObfuscatedUInt bonusSpins;      // +0x268
  ObfuscatedUInt redHotSpikes;    // +0x278
  ObfuscatedUInt towerBoosts;     // +0x288
  char pad298[0x40];
  ObfuscatedUInt tokens;          // +0x2d8, what they are isn't traced
  char pad2e8[0x40];
  ObfuscatedU64 festivalSpent;    // +0x328, Bloonstones since the last pack
  ObfuscatedU64 festivalSpentAncient;  // +0x348
  std::string festivalEvent;      // +0x368
  char pad380[0x90];
  ObfuscatedU64 crates;           // +0x410
  char pad430[0x28];
  IdNames names458, names488, names4b8;  // three lists of CRewardsManager
  char pad4e8[0x18];
  std::vector<std::string> doneQuests;   // +0x500
  char pad518[0x28];
  unsigned long pops;             // +0x540
  unsigned long popsMOAB, popsBFB, popsZOMG, popsDDT, popsLead, popsCeramic;  // +0x548; kinds: see CountPop
  unsigned long popsFlagged;      // +0x578
  long bloonstonesEarned;         // +0x580
  unsigned long bloontoniumEarned;  // +0x588
  unsigned long honorEarned;      // +0x590
  char pad598[8];
  unsigned long mvmSent, mvmWon, mvmSentRanked, mvmWonRanked;   // +0x5a0
  char pad5c0[8];
  unsigned long battlesWon;       // +0x5c8
  unsigned long mvmStreak, bestMvMStreak;  // +0x5d0
  unsigned long battleStreak, bestBattleStreak;  // +0x5e0
  long honorTotal;                // +0x5f0
  char pad5f8[0x28];
  bool seenMOAB, seenBFB, seenZOMG, seenDDT;  // +0x620, already met in a tile's rounds
  std::map<std::string, float> questValues;   // +0x628
  char pad640[0x318];
  union {
    ObfuscatedInt knowledgePoints[1];  // +0x958, one per kind, length not known
    struct {
      char pad958[0x238];
      ObfuscatedInt packs;        // +0xb90, Monkey Knowledge packs
      ObfuscatedInt ancientPacks; // +0xba0
      char padbb0[0x28];
      ObfuscatedFloat bossHealth; // +0xbd8, 0 = the normal health of that round
      ObfuscatedInt bossRound;    // +0xbe8, where the next boss battle starts
      char padbf8[0x38];
    };
  };
  bool xpEnabled;                 // +0xc30, nothing earns XP while it is false
};

// The layout as the code uses it.
typedef char CheckProfileCities[__builtin_offsetof(CPlayerProfile, cities) == 0x1f8 ? 1 : -1];
typedef char CheckProfileCrates[__builtin_offsetof(CPlayerProfile, crates) == 0x410 ? 1 : -1];
typedef char CheckProfileSeen[__builtin_offsetof(CPlayerProfile, seenMOAB) == 0x620 ? 1 : -1];
typedef char CheckProfileBuildings[__builtin_offsetof(CPlayerProfile, storedBuildings) == 0x178 ? 1 : -1];
