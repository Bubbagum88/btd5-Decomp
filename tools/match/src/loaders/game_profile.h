// CGameProfile: the state of a battle that is saved and loaded. The class name and the names of the four event infos are in
// the binary, members are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "game_rewards.h"
#include "game_setup.h"
#include "../tower/vec2.h"

typedef std::map<unsigned long, unsigned> TowerInventory;

// The event battles. An info without an event ID is empty, `cycle` then is -1.
class CPreferredMonkeyInfo {
public:
  CPreferredMonkeyInfo(std::string id = "")
      : amount(0), eventID(id), cycle(-1), finished(false), towerDiscount(0), upgradeDiscount(0), scale(1), unknown7c(0) {}
  std::map<std::string, int> towers;
  std::string map;                     // +0x18
  std::string mode;                    // +0x30
  unsigned long amount;                // +0x48
  std::string eventID;                 // +0x50
  int cycle;                           // +0x68
  bool finished;                       // +0x6c
  float towerDiscount;                 // +0x70
  float upgradeDiscount;               // +0x74
  float scale;                         // +0x78
  float unknown7c;
};
class CMonkeyTeamInfo {
public:
  CMonkeyTeamInfo(std::string id = "")
      : amount(0), eventID(id), cycle(-1), towerDiscount(0), upgradeDiscount(0), scale(4) {}
  std::vector<std::string> towers;
  std::string text;                    // +0x18
  unsigned long amount;                // +0x30
  std::string eventID;                 // +0x38
  int cycle;                           // +0x50
  float towerDiscount;                 // +0x54
  float upgradeDiscount;               // +0x58
  float scale;                         // +0x5c
};
class CTheCrucibleInfo {
public:
  CTheCrucibleInfo(std::string id = "") : map("the_crucible"), amount(0), eventID(id), cycle(-1) {}
  std::string map;
  CGameRewardData reward;              // +0x18
  unsigned long amount;                // +0x60
  std::string eventID;                 // +0x68
  int cycle;                           // +0x80
};
class CMixNMatchInfo {
public:
  CMixNMatchInfo(std::string id = "")
      : map("monkey_lane"), unknown18(false), unknown19(false), amount(0), eventID(id), cycle(-1) {}
  std::string map;
  bool unknown18, unknown19;
  CGameRewardData reward;              // +0x20
  unsigned long amount;                // +0x68
  std::string eventID;                 // +0x70
  int cycle;                           // +0x88
};

// What the partner of a co-op battle brings.
struct Loadout {
  Loadout() : name(""), unknown18(0), unknown20(0), unknowna0(0) {}
  std::string name;
  unsigned long unknown18, unknown20;
  std::vector<std::string> specialties;         // +0x28
  std::vector<unsigned> specialtyLevels;        // +0x40
  std::vector<std::string> premiumUpgrades;     // +0x58
  std::vector<std::string> labUpgrades;         // +0x70
  std::vector<unsigned> labLevels;              // +0x88
  unsigned long unknowna0;
};

struct SVersion {
  SVersion() : major(0), minor(0), patch(0) {}
  SVersion(int v) {
    major = v / 10000;
    v -= major * 10000;
    minor = v / 100;
    v -= minor * 100;
    patch = v;
  }
  int major, minor, patch;
};

enum eGameMode { kModeStandard, kModeApopalypse, kModeDeflation, kModeSandbox, kModeNone };
enum eGameDifficulty { kEasy, kMedium, kHard, kImpoppable, kDifficultyNone };  // name in the binary
enum eGameType { kStandard, kRandom, kSpecial, kChallenge, kOdyssey, kBoss, kBloonvasion, kTheCrucible, kMixNMatch };  // name in the binary


class CGameProfile {
public:
  CGameProfile(CGameSystemPointers *s, int player);                              // 0x45f024
  ~CGameProfile();                                                               // 0x45f4a8
  void AddCash(double amount);                                                   // 0x4713a8
  void SpendCash(double amount);                                                 // 0x4713f0
  static std::string GetDifficultyName(unsigned difficulty);                     // 0x45e948
  static bool ParseMode(const std::string &name, eGameMode &mode);                     // 0x45e9ec
  static bool ParseDifficulty(const std::string &name, eGameDifficulty &difficulty);         // 0x45eb6c
  static bool ParseType(const std::string &name, eGameType &type);                     // 0x45ecec
  int CountInInventory(unsigned long tower) const;                               // 0x45f804
  bool HasPathTowerInInventory() const;                                          // 0x45f84c
  void Add(unsigned long tower);                                                 // 0x45faa0
  static std::string GetFileName(eGameType type);                                      // 0x45fc50
  bool Load(eGameType type, bool full);                                                // 0x45fcd8
  unsigned long GetUsableTower(const std::string &name) const;                   // 0x4655b0
  void ReadMapDifficulty();                                                      // 0x465784
  void AdvanceClock(const float &dt);                                            // 0x465be8
  bool Save() const;                                                                 // 0x465c08
  void Setup(const std::string &map, const std::string &missionID, const std::string &missionLocID, eGameType type,
             eGameDifficulty difficulty, eGameMode mode, const SGameSetup &setup, const std::vector<std::string> &names, bool reverse, bool classic, bool mastery,
             int masteryLevel, const std::string &collectibleEventID, int collectibleReward, int collectibleStartDay,
             const std::string &huntEventID, int huntType, int huntRound, int huntIndex, int huntMoney, Vec2 huntMoneyRange,
             unsigned long huntAgents, int huntRespawnTime, const json_spirit::mObject &huntRules,
             unsigned long allowedTowers);                                       // 0x470ee4
  void ClearBloonHunt();                                                         // 0x471378
  bool Take(unsigned long tower);                                                // 0x471444
  std::string GetMapName() const;                                                // 0x47149c
  void SetPreferredMonkey(const CPreferredMonkeyInfo &o);                        // 0x471978
  const CPreferredMonkeyInfo *GetPreferredMonkey() const;                        // 0x4719e8
  void SetMonkeyTeam(const CMonkeyTeamInfo &o);                                  // 0x4719f0
  const CMonkeyTeamInfo *GetMonkeyTeam() const;                                  // 0x471a48
  void SetTheCrucible(const CTheCrucibleInfo &o);                                // 0x471a50
  const CTheCrucibleInfo *GetTheCrucible() const;                                // 0x471ac8
  std::string GetTheCrucibleID() const;                                          // 0x471ad0
  long GetTheCrucibleCycle() const;                                              // 0x471ae0
  void SetMixNMatch(const CMixNMatchInfo &o);                                    // 0x471aec
  const CMixNMatchInfo *GetMixNMatch() const;                                    // 0x471b6c
  std::string GetMixNMatchID() const;                                            // 0x471b74
  long GetMixNMatchCycle() const;                                                // 0x471b84

  class CBaseTower *dummy;             // the tower GameDummy, only in The Crucible and MixNMatch
  CGameSystemPointers *systems;        // +0x8
  bool loaded;                         // +0x10
  double timePlayed;                   // +0x18
  bool clockRuns;                      // +0x20
  SVersion version;                    // +0x24, of the game that saved it
  std::string missionID;
  std::string missionLocID;             // +0x48
  std::string map;                     // +0x60, its file
  eGameType type;                      // +0x78
  int mapDifficulty;                   // +0x7c, 5 = unknown
  eGameMode mode;                      // +0x80
  eGameDifficulty difficulty;          // +0x84
  unsigned long allowedTowers;         // +0x88
  int lives;                           // +0x90
  double cash;                         // +0x98
  int currentRound;                    // +0xa0
  TowerInventory inventory;            // +0xa8
  std::vector<std::string> unknownc0;
  std::vector<std::string> unknownd8;
  bool unknownf0;
  bool fastTrack, reverse, classic, mastery;  // +0xf1
  int masteryLevel;                    // +0xf8
  std::string collectibleEventID;      // +0x100
  int collectibleReward, collectibleStartDay;  // +0x118
  // The Bloon Hunt that is played.
  std::string huntEventID;             // +0x120
  int huntType, huntRound, huntIndex, huntMoney;
  Vec2 huntMoneyRange;                 // +0x148
  unsigned long huntAgents;            // +0x150
  int huntRespawnTime;                 // +0x158
  json_spirit::mObject huntRules;      // +0x160
  bool usedBloonScrambler;             // +0x178
  CPreferredMonkeyInfo *preferredMonkey;  // +0x180
  bool preferredMonkeyRewardMet;       // +0x188
  CMonkeyTeamInfo *monkeyTeam;         // +0x190
  CTheCrucibleInfo *theCrucible;       // +0x198
  CMixNMatchInfo *mixNMatch;           // +0x1a0
  int side;                            // +0x1a8, of a co-op battle
  std::string unknown1b0;
  Loadout partner;                     // +0x1c8
  int player;                          // +0x270
  Vec2 mapOffset;                      // +0x274
  int unknown27c;
};
