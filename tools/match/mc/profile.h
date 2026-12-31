// The player's profile and the cities in it. CCity is in the binary, member names
// are ours.
#pragma once
#include <map>
#include <vector>
#include "game_event.h"
#include "tile.h"

// A value with an upper limit; Add returns what did not fit.
class CappedCounter {
public:
  CappedCounter();                // 0x7f4fd8
  double Add(const double &amount);
  ObfuscatedDouble value;
  ObfuscatedDouble floor;         // +0x20, the limit before this one
  ObfuscatedDouble limit;         // +0x40
};

// A quest that is going on, with a number per goal.
class QuestProgress {
public:
  QuestProgress(std::string id_) : id(id_) {}
  std::string Id() const { return id; }
  float Get(std::string goal) const { return goals.find(goal) == goals.end() ? 0 : goals.at(goal); }
  void Set(std::string goal, float value) { goals[goal] = value; }

private:
  std::string id;
  std::map<std::string, float> goals;     // +0x18
};

// A battle that this city has left open. The members are not known.
struct OpenBattle {
  std::string unknown0, unknown18;
};

class CCity {
public:
  CCity();                                                      // 0x7e6218
  void Reset();                                                 // 0x7e6ac8
  void SetProfile(void *files, Profile *profile);      // 0x7e7088
  void LoadRankGateway(void *files);                                     // 0x7e7104
  float TowerXP(const unsigned long &tower) const;              // 0x7e77b4
  void AddTowerXP(unsigned long tower, float amount);           // 0x7e7f98
  bool HasQuest(const std::string &id) const;                   // 0x7e81a4
  float GetQuestProgress(const std::string &id, const std::string &goal) const;   // 0x7e83a0
  bool IsQuestCompleted(const std::string &id) const;           // 0x7e86f4
  bool IsQuestRewarded(const std::string &id) const;            // 0x7e87e0
  void AddQuest(const std::string &id);                         // 0x7e88cc
  void SetQuestProgress(const std::string &id, const std::string &goal, float value);  // 0x7e8b34
  void CompleteQuest(const std::string &id);                    // 0x7e8ec0
  void SetQuestRewarded(const std::string &id);                 // 0x7e9368
  unsigned long LevelCash(unsigned long level) const;           // 0x7e9464
  unsigned long LevelBloonstones(unsigned long level) const;    // 0x7e9490
  void SetTowerUpgrade(const unsigned long &tower, unsigned path, int level);   // 0x7e96d0
  bool HasUnknown188(int id) const;                             // 0x7e99d0
  void AddUnknown188(int id);                                   // 0x7e9a00
  void AddUnknown1a0(const std::string &id);                    // 0x7e9a74
  bool HasUnknown1a0(std::string id) const;                     // 0x7e9c2c
  bool SpendBloontonium(unsigned amount);                       // 0x7ea004
  void SetWallType(const std::string &type);                    // 0x7ea18c
  void AddTile(int x, int y);                                   // 0x7ea21c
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
  Profile *profile;
  long unknown10;
  std::vector<GridPoint> tiles;   // +0x18
  ObfuscatedUInt level;           // +0x30
  CappedCounter xp;               // +0x40, limit = XP for the next level
  ObfuscatedInt xpDebt;           // +0xa0, paid off before XP counts
  std::map<unsigned long, float> towerXP;        // +0xb0
  std::vector<std::string> completedQuests;      // +0xc8
  std::vector<std::string> rewardedQuests;       // +0xe0
  std::vector<QuestProgress> quests;             // +0xf8, the ones going on
  std::vector<ObfuscatedU64> levelXP;           // +0x110, by level
  std::vector<ObfuscatedU64> levelCash;         // +0x128, level-up rewards
  std::vector<ObfuscatedU64> levelBloonstones;  // +0x140
  std::map<unsigned long, std::vector<int> > ownedUpgrades;  // +0x158, tower -> level per path
  std::map<unsigned long, std::vector<int> > unknown170;
  std::vector<int> unknown188;
  std::vector<std::string> unknown1a0, unknown1b8;
  ObfuscatedU64 cash;             // +0x1d0
  ObfuscatedU64 bloontonium;      // +0x1f0
  ObfuscatedU64 honor;            // +0x210
  ObfuscatedInt bloonResearch;    // +0x230, finished levels
  unsigned items;                 // +0x240, one bit per special item
  std::string wallType;           // +0x248
  bool mvmStarted;                // +0x260
  GridPoint mvmTile;              // +0x264
  int mvmRound, mvmRounds;        // +0x26c
  OpenBattle openBattle;          // +0x278
  bool unknown2a8;                // the constructor leaves these three alone, Reset clears them
  long unknown2b0, unknown2b8;
  std::string unknown2c0;
  long unknown2d8;
  int unknown2e0;
};

struct Profile {
  CCity &CurrentCity() { return cities[currentCity]; }
  int CityLevel() {
    if (cities.size() == 0) return 0;
    return CurrentCity().level.Get();
  }
  int GetKnowledgeRank(unsigned kind) const;
  int RankForPoints(int points) const;
  void AddBloonstones(const long &n);
  int GetInputKind() const;       // 0x7fea08, 0 = fingers, 1 = with buttons, 2 = mouse; meanings guessed
  void Save(bool now);            // 0x7fe564
  unsigned GetStoredBuildingCount(unsigned id) const;
  char pad0[0x80];
  GameSystems *systems;           // +0x80
  char pad88[0xf0];
  std::map<unsigned, ObfuscatedUInt> storedBuildings;  // +0x178
  char pad190[0x68];
  std::vector<CCity> cities;      // +0x1f8
  int currentCity;                // +0x210
  char pad214[0x34];
  ObfuscatedU64 bloonstones;      // +0x248
  ObfuscatedUInt bonusSpins;      // +0x268
  ObfuscatedUInt redHotSpikes;    // +0x278
  ObfuscatedUInt towerBoosts;     // +0x288
  char pad298[0x178];
  ObfuscatedU64 crates;           // +0x410
  char pad430[0x150];
  long bloonstonesEarned;         // +0x580
  unsigned long bloontoniumEarned;  // +0x588
  unsigned long honorEarned;      // +0x590
  char pad598[0x88];
  bool seenMOAB, seenBFB, seenZOMG, seenDDT;  // +0x620, already met in a tile's rounds
  char pad624[0x334];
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
