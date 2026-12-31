// The seasonal events that the server switches on (Game/BTD5SpecialEvents.cpp and LiNK's CSpecialEvents).
#pragma once
#define KNOWS_EVENTS
#include <set>
#include <string>
#include <vector>
#include "json_read.h"

struct CFilePolicy;
class CFileSystem;
class CSpecialEvents {
public:
  class SpecialEvent {
  public:
    SpecialEvent(const json_spirit::mObject &json);  // 0x833fc4
    SpecialEvent(const SpecialEvent &o);             // 0x437ea8
    virtual ~SpecialEvent() {}
    std::string type;                              // +0x8, which class it becomes
    std::string id;                                // +0x20
    json_spirit::mObject metadata;                 // +0x38, what the classes below read
    json_spirit::mArray rewards;                   // +0x50
    unsigned long start, end;                      // +0x68, milliseconds
    std::string frequency, rewardType;             // +0x78
    std::string description, icon;                 // +0xa8
    std::string targetUrl;                         // +0xd8
    int priority;                                  // +0xf0
  };

  CSpecialEvents();                                // 0x833348
  virtual ~CSpecialEvents();                       // 0x833380
  static CSpecialEvents *Get();                    // 0x833428
  bool IsSaved(CFileSystem *files) const;               // 0x8346c4, the server's last list is on the device
  void LoadSaved(CFileSystem *files);                   // 0x834744
  void Save(CFileSystem *files, const json_spirit::mValue &list);  // 0x834858
  std::set<std::string> LoadSpecialEventList(const json_spirit::mValue &list);  // 0x833448, in the binary; returns the types that changed
  bool IsRunning(const std::string &type, unsigned long time) const;            // 0x834980
  SpecialEvent *FindRunning(const std::string &type, unsigned long time) const;  // 0x834ab0
  SpecialEvent *FindById(const std::string &id) const;                          // 0x834bbc
  std::vector<SpecialEvent *> AllRunning(const std::string &type, unsigned long time) const;  // 0x834c84
  std::vector<SpecialEvent *> AllOfType(const std::string &type) const;         // 0x834eb0
  std::string RunningId(const std::string &type, unsigned long time) const;     // 0x8350a4

protected:
  virtual SpecialEvent *Create(const std::string &type, const json_spirit::mObject &json);  // 0x8351e8
  std::vector<SpecialEvent *> events;              // +0x8, by start
  std::string listHash;                            // +0x20, MD5 of the whole list
  std::map<std::string, std::string> hashes;       // +0x38, by type
};

enum eGameDifficulty {};
typedef unsigned uint32;       // their names are in the error texts
typedef unsigned long uint64;
struct SLanguage;
class CLoc;

class CBTD5SpecialEvents : public CSpecialEvents {
public:
  // The types of events, from 0xb00fc0.
  static const char *const kCollectible, *const kBloonvasion, *const kBoss, *const kBloonHunt, *const kLeaderboard, *const kPreferredMonkey;
  static const char *const kPreferredMonkey2, *const kMonkeyTeam, *const kTheCrucible, *const kMixNMatch;  // the first one's text is not known

  // Collect things from popped bloons; the maps can change by day.
  struct CollectibleEvent : SpecialEvent {
    CollectibleEvent(const json_spirit::mObject &json);  // 0x3745c4
    virtual ~CollectibleEvent() {}
    bool IsMapOnDay(const std::string &map, unsigned day) const;       // 0x376750
    int GetDay(unsigned long time) const;                              // 0x37687c, -1 when it doesn't run
    std::string GetValueText(int count, CLoc *loc) const;         // 0x3768bc, "+5 Candy"
    unsigned GetRewards(eGameDifficulty difficulty) const;             // 0x376c04, for finishing a map
    int GetRefreshTime(eGameDifficulty difficulty) const;              // 0x376c4c, seconds until a map gives them again
    std::vector<json_spirit::mObject> rewardData;  // +0xf8
    std::vector<int> rewardLevels;                 // +0x110
    std::vector<int> rewardsForDifficulty;         // +0x128
    std::vector<int> refreshTimeForDifficulty;     // +0x140
    std::vector<std::vector<std::string> > mapsOnDay;  // +0x158
    std::string title, intro, buttonText;          // +0x170
    std::string uiIcon, mapIcon;                   // +0x1b8
    std::string valueSingle, valueMultiple;        // +0x1e8
    std::string introSheet, introTexture;          // +0x218
    std::string texture, layout;                   // +0x248
    bool canShowInCoop, usesDailyMaps;             // +0x278
    int expiryTimer;                               // +0x27c, seconds
  };
  struct BloonvasionEvent : SpecialEvent {
    struct Day {
      std::vector<std::string> rewards;            // seven of them
      std::vector<std::string> allowedTowers;      // +0x18
    };
    BloonvasionEvent(const json_spirit::mObject &json);  // 0x376c74
    virtual ~BloonvasionEvent() {}
    std::vector<Day> days;                         // +0xf8
    std::string track;                             // +0x110
    json_spirit::mObject extraRules;               // +0x128
  };
  struct BossEvent : SpecialEvent {
    BossEvent(const json_spirit::mObject &json);   // 0x3776e0
    virtual ~BossEvent() {}
    std::string GetBoss(unsigned number) const;    // 0x37860c
    bool HasOneBoss() const;                       // 0x378658
    bool IsBoss(const std::string &name) const;    // 0x378260
    json_spirit::mObject newsData;                 // +0xf8
    std::vector<std::string> attackData;           // +0x110
    std::vector<std::string> rewardsData;          // +0x128
    std::vector<std::string> bosses;               // +0x140
    std::string mapSelection;                      // +0x158
    bool wrapAttackData, wrapRewardsData;          // +0x170, start again after the last one
    unsigned long secondsAvailable;                         // +0x178
  };
  struct BloonHuntEvent : SpecialEvent {
    struct Tier {
      std::pair<float, float> drop;                // Monkey Money, least and most
      unsigned available;                          // +0x8
      std::vector<std::string> agents;             // +0x10
    };
    BloonHuntEvent(const json_spirit::mObject &json);  // 0x37866c
    virtual ~BloonHuntEvent() {}
    bool IsRewardAvailableForMap(std::string map, uint32 day) const;  // 0x379b0c
    std::pair<float, float> GetDrop(eGameDifficulty difficulty) const;  // 0x379c64
    unsigned GetAvailable(eGameDifficulty difficulty) const;       // 0x379c78
    uint64 GetRandomAgentRewardForDifficulty(eGameDifficulty difficulty, class CGameSystemPointers *systems) const;  // 0x379c88
    std::string bloonType;                         // +0xf8
    unsigned rankUnlock;                           // +0x110
    unsigned roundMin, roundMax;                   // +0x114
    unsigned respawnSeconds;                       // +0x11c
    json_spirit::mObject additionalRules;          // +0x120
    std::vector<std::vector<std::string> > mapsRotation;  // +0x138, one list a day
    Tier tiers[4];                                 // +0x150, by difficulty
  };
  struct LeaderboardEvent : SpecialEvent {
    LeaderboardEvent(const json_spirit::mObject &json);  // 0x379e9c
    virtual ~LeaderboardEvent() {}
    std::vector<std::string> towers, bloons, trackTypes;  // +0xf8
    std::vector<std::string> impoppableRewards, goldRewards, silverRewards, bronzeRewards;  // +0x140
    std::vector<float> percentiles;                // +0x1a0
    bool difficulties[4];                          // +0x1b8
  };
  struct PreferredMonkeyEvent : SpecialEvent {
    PreferredMonkeyEvent(const json_spirit::mObject &json);  // 0x37b4d0
    virtual ~PreferredMonkeyEvent() {}
    unsigned rankUnlock;                           // +0xf4
    std::vector<std::string> mapSelectors, mapBlacklist;  // +0xf8
    std::vector<int> counts;                       // +0x128, how many towers at once
    std::vector<std::string> towers;               // +0x140
    int minRequired, maxRequired;                  // +0x158, of one tower
    int maxTotalRequired;                          // +0x160
    int addBuilding;                               // +0x164, 0 never, 1 always, 2 at random
    float refreshHours;                            // +0x168
    float discount, upgradeDiscount;               // +0x16c
    float rewardMultiplier;                        // +0x174
    float buildingBonus;                           // +0x178
  };
  struct TheCrucibleEvent : SpecialEvent {
    TheCrucibleEvent(const json_spirit::mObject &json);  // 0x37cc48
    virtual ~TheCrucibleEvent() {}
    std::vector<std::string> rewardPool;           // +0xf8
    std::string map;                               // +0x110
    float refreshHours;                            // +0x128
    unsigned rewardAmount;                         // +0x12c, up to 3
  };
  struct MixNMatchEvent : SpecialEvent {
    MixNMatchEvent(const json_spirit::mObject &json);  // 0x37d168
    virtual ~MixNMatchEvent() {}
    std::vector<std::string> rewardPool;           // +0xf8
    std::vector<std::string> mapPool, mapBlacklist;  // +0x110
    float refreshHours;                            // +0x140
    unsigned rewardAmount;                         // +0x144, up to 3
    unsigned rankUnlock;                           // +0x148
    bool halloween, christmas;                     // +0x14c
  };
  struct MonkeyTeamEvent : SpecialEvent {
    MonkeyTeamEvent(const json_spirit::mObject &json);  // 0x37d9e0
    virtual ~MonkeyTeamEvent() {}
    unsigned rankUnlock;                           // +0xf4
    std::vector<std::string> mapSelectors, mapBlacklist;  // +0xf8
    std::vector<std::string> team;                 // +0x128
    float mapRefreshHours;                         // +0x140
    float discount, upgradeDiscount;               // +0x144
    float rewardMultiplier;                        // +0x14c
  };

protected:
  virtual SpecialEvent *Create(const std::string &type, const json_spirit::mObject &json) {  // 0x39c42c
    if (type == kCollectible) return new CollectibleEvent(json);
    if (type == kBloonvasion) return new BloonvasionEvent(json);
    if (type == kBoss) return new BossEvent(json);
    if (type == kBloonHunt) return new BloonHuntEvent(json);
    if (type == kLeaderboard) return new LeaderboardEvent(json);
    if (type == kPreferredMonkey) return new PreferredMonkeyEvent(json);
    if (type == kTheCrucible) return new TheCrucibleEvent(json);
    if (type == kMixNMatch) return new MixNMatchEvent(json);
    if (type == kPreferredMonkey2) return new PreferredMonkeyEvent(json);
    if (type == kMonkeyTeam) return new MonkeyTeamEvent(json);
    return CSpecialEvents::Create(type, json);
  }
};
