// The boss event: which boss, map, health and reward each attack has (Game/Managers/BossManager.cpp).
// CBossManager, BossAttackData and the methods with a comment "in the binary" have their original names.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "special_events.h"

typedef int int32;  // in the error texts
class CFileSystem;
class CGameSystemPointers;
class IEvent {
public:
  virtual ~IEvent() {}
};
struct CBossUpdatedEvent : IEvent {};               // in the binary
class CEventManager {
public:
  void Dispatch(IEvent *event);                     // 0x799920
};
class CRGBA {
public:
  CRGBA(int red, int green, int blue, int alpha);   // 0x879afc
  CRGBA(const CRGBA &o);
  float r, g, b, a;
};
// The server's time, milliseconds.
class ServerClock {
public:
  ServerClock();                                    // 0x7f6700
  unsigned long Now() const;                        // 0x7f6cf0
  static ServerClock *Get() {
    if (!s_instance) s_instance = new ServerClock;
    return s_instance;
  }
  char pad0[0x90];
  static ServerClock *s_instance __attribute__((visibility("default")));                   // 0xbf9e20
};
// Settings that the server sends for this version of the app.
class CSkuSettings {
public:
  static CSkuSettings *Get();                       // 0x80b760
  json_spirit::mValue GetValue(const std::string &name, bool inherit);  // 0x80b774
};
class CLoc {
public:
  std::string GetText(const std::string &key, const SLanguage *language = 0) const;  // 0x7d56e8
};

class CPlayerProfile {
public:
  void ClearBossEvent();                            // 0x48913c
  void Save(CFileSystem *files, bool now, bool upload);  // 0x48ab5c, meaning of the two flags not traced
  void SetBossEvent(std::string id) { bossEvent = id; }
  std::string GetBossEvent() const { return bossEvent; }
  char pad0[0x28];
  unsigned long rank;                               // +0x28
  char pad30[0x548 - 0x30];
  std::string bossEvent;                            // +0x548
  unsigned long nextBossTime;                       // +0x560
  unsigned long bossStarted;                        // +0x568
  int bossTries;                                    // +0x570
  int bossAttack;                                   // +0x574
};

struct CGameRewardData {                            // in the binary
  CGameRewardData();                                // 0x4ac070
  static CGameRewardData ReadFromJSON(const json_spirit::mObject &json, CGameSystemPointers *systems, bool combine);  // 0x4ac09c
  void Give(CPlayerProfile *profile, CGameSystemPointers *systems) const;  // 0x4aca20
  int monkeyMoney, tokens, unused8, unusedC;        // names after the calls in Give, the last two not traced
  int item;                                         // +0x10, -1 when none
  std::map<unsigned long, unsigned> agents, others;  // +0x18, how many of each
};

struct CBloonFactory {
  char pad0[0x80];
  CFlagStringConvertor names;                       // +0x80
};
class CBossManager;
class CGameSystemPointers {
public:
  char pad0[0x30];
  CFileSystem *files;                               // +0x30
  char pad38[0x80];
  CLoc *loc;                                        // +0xb8
  char padc0[8];
  CEventManager *events;                            // +0xc8
  char padd0[0x80];
  CBloonFactory *bloonTypes;                        // +0x150
  char pad158[0x28];
  CPlayerProfile *profile;                          // +0x180
  char pad188[0x50];
  CBossManager *bosses;                             // +0x1d8
};

class CBossManager {
public:
  typedef CBTD5SpecialEvents::BossEvent BossEvent;
  struct BossAttackData {                           // in the binary
    BossAttackData() {
      health = 0;
      difficulty = 0;
      level = 1;
    }
    float health;                                   // 0: the boss' own
    int difficulty;                                 // +0x4
    unsigned level;                                 // +0x8
    json_spirit::mObject additionalRules;           // +0x10
  };

  CBossManager();                                   // 0x40b210
  void Update();                                    // 0x40b290
  void NextAttack();                                // 0x40b784
  void SetEvent(bool load, std::string id);  // 0x40b854
  void SetupAttack(const BossEvent *event);         // 0x40b910
  std::string GetEventId() const;                   // 0x40bb84
  BossEvent *GetEvent() const;                      // 0x40bbf4
  void LoadEvent(const BossEvent *event);           // 0x40bc74
  json_spirit::mArray GetMapDataJSONForEvent(const CBTD5SpecialEvents::BossEvent *event);  // the rest: in the binary
  json_spirit::mObject GetAttackDataJSONForEvent(const CBTD5SpecialEvents::BossEvent *event, int32 index);
  json_spirit::mObject GetRewardDataJSONForEvent(const CBTD5SpecialEvents::BossEvent *event, int32 index);
  BossAttackData GetAttackDataForEventAttackIndex(int32 index);
  CGameRewardData GetRewardDataForCurrentEvent();
  CGameRewardData GetRewardDataForEventAttackIndex(int32 index);
  CGameRewardData GetRewardDataForJustCompletedEvent();
  void OnBossBeaten();                              // 0x40ccbc
  bool IsWaiting() const;                           // 0x40cd9c, the next attack hasn't started
  CRGBA GetTextColourForBossType(int32 type);
  CRGBA GetDefaultTextColour();                     // 0x40cee8
  uint64_t GetTimeIntoCurrentEvent();
  void SetupSKUData();
  std::string GetTimeText(bool onlyTime) const;     // 0x40d3a0

private:
  bool IsOver(unsigned long now) const {
    return active && systems->profile->bossStarted && now > systems->profile->nextBossTime + duration;
  }
  std::string GetMapNameForAttackIndex(uint32 index) const {
    if (maps.size() == 0) {
      Problem(0, "GetMapNameForAttackIndex : NO map data found!", "Game/Managers/BossManager.cpp", __PRETTY_FUNCTION__, 0x195);
      return "monkey_lane";
    }
    if (index >= maps.size()) index %= maps.size();
    return maps[(int)index];
  }
  float GetDefaultHealthForBossType(int32 type);

  CGameSystemPointers *systems;
  bool active, oneBoss, unusedA, unusedB;           // +0x8
  bool ready;                                       // +0xc, the server's settings are there
  std::string eventId;                              // +0x10
  std::string map;                                  // +0x28
  std::string boss;                                 // +0x40
  BossAttackData attack;                            // +0x58, the running one
  std::vector<std::string> maps;                    // +0x80
  std::vector<CGameRewardData> rewards;             // +0x98
  std::vector<BossAttackData> attacks;              // +0xb0
  int bossType;                                     // +0xc8
  unsigned index;                                   // +0xcc, of the attack
  int unusedD0;
  unsigned long duration;                           // +0xd8, of an attack, milliseconds
  json_spirit::mObject mapSelectors, attackSelectors, rewardSelectors;  // +0xe0
};
