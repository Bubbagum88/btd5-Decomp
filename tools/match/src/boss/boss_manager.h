// The boss event: which boss, map, health and reward each attack has (Game/Managers/BossManager.cpp).
// CBossManager, BossAttackData and the methods with a comment "in the binary" have their original names.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "special_events.h"

typedef int int32;  // in the error texts
struct CGameSystemPointers;
class CPlayerProfile;
struct CRGBA;                                       // ../ability/colour.h
struct CGameRewardData {                            // in the binary
  CGameRewardData();                                // 0x4ac070
  static CGameRewardData ReadFromJSON(const json_spirit::mObject &json, CGameSystemPointers *systems, bool combine);  // 0x4ac09c
  void Give(CPlayerProfile *profile, CGameSystemPointers *systems) const;  // 0x4aca20
  int CountAgents() const;                          // 0x4ae3e8
  int CountOthers() const;                          // 0x4ae464
  static const uint64 GetProAgentIfUnlocked(uint64 agent, CGameSystemPointers &systems);  // 0x4acc40
  unsigned monkeyMoney, tokens, unused8, unusedC;       // names after the calls in Give, the last two not traced
  int item;                                         // +0x10, -1 when none
  std::map<unsigned long, unsigned> agents, others;  // +0x18, how many of each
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
  CRGBA GetDefaultTextColour(int32 type);                     // 0x40cee8
  uint64_t GetTimeIntoCurrentEvent();
  std::string GetBoss() const { return boss; }
  std::string GetMap() const { return map; }
  json_spirit::mObject GetAdditionalRules() const { return attack.additionalRules; }
  void SetupSKUData();
  std::string GetTimeText(bool onlyTime) const;     // 0x40d3a0

  std::string GetMapNameForAttackIndex(uint32 index) const;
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
