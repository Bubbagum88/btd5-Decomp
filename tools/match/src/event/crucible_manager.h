// The Crucible event: one fixed map where a tower can stand on a plinth, with a prize for each cycle of a few hours
// (Game/Managers/TheCrucibleManager.cpp). CTheCrucibleManager and the methods with a comment "in the binary" have their original
// names.
#pragma once
#include "../ability/events.h"
#include "../boss/game_packet.h"
#include "game_data.h"
#include "timed_event_helper.h"

class CBaseTower;
class CTheCrucibleManager : public CObserver<CTowerMovedEvent>, public CObserver<CTowerSpawnedEvent> {
public:
  typedef CBTD5SpecialEvents::TheCrucibleEvent TheCrucibleEvent;
  CTheCrucibleManager();                            // 0x43a56c
  virtual ~CTheCrucibleManager();                   // 0x43a5bc
  virtual void On(CTowerMovedEvent *event, bool *stop);    // 0x43c5d8
  virtual void On(CTowerSpawnedEvent *event, bool *stop);  // 0x43c7b4
  void Update();                                    // 0x43a744
  void SetupSKUData();                              // in the binary
  TheCrucibleEvent *GetEvent(std::string id) const;  // 0x43ae80, "" = the running one
  TheCrucibleEvent *GetCurrentEvent() const;        // 0x43b030
  std::string GetTimeText(const std::string &which) const;  // 0x43b0e0, "total" or "cycle"
  SCrucibleInfo GetInfo(int cycle, const std::string &id);      // 0x43b1f0
  SCrucibleInfo GetInfoAt(unsigned long time, std::string id);  // 0x43b3a4, 0 = now
  CGameRewardData GetRewardDataForJustCompletedCycle(int32 cycle);  // in the binary, -1 = the running one
  std::string GetEventId() const;                   // 0x43b8f8
  void SetEvent(bool load, CSpecialEvents::SpecialEvent *event);  // 0x43b968
  void SetDataFromEvent(const CBTD5SpecialEvents::TheCrucibleEvent *event);  // in the binary
  json_spirit::mObject GetRewardDataJSONFromString(std::string name);        // in the binary
  std::vector<CGameRewardData> GetRewardList(std::vector<std::string> names);  // 0x43be98
  void SetupRewards(CBasePositionableObject *parent, f32 x, f32 y);          // in the binary
  CGameRewardData GetRewardsOfGame();               // 0x43c8a4
  SGameScreenPacket *BuildGamePacket(int cycle);    // 0x43cb2c
  void PlaceOnPlinth(CBaseTower *placed, CBaseTower *crucible);  // 0x43cf48

  std::string FindEventId() const {
    TheCrucibleEvent *event = GetEvent("");
    return event ? event->id : "";
  }
  int FindCycle() const {
    TheCrucibleEvent *event = GetEvent("");
    return event ? SpecialTimedEventHelper::GetCycle(event, event->refreshHours) : -1;
  }

  static const std::string kDefaultReward;
  CGameSystemPointers *systems;                     // +0x20
  std::vector<std::vector<std::string>> rewardNames;  // +0x28, by cycle
  bool ready;                                       // +0x40, the server's settings are there
  bool active;
  std::string eventId;                              // +0x48
  int cycle;                                        // +0x60
  json_spirit::mObject rewardSelectors;             // +0x68
  std::map<int32, CGameRewardData> rewards;         // +0x80, by cycle
  int cycles;                                       // +0x98
  int modifier;                                     // +0x9c, that a tower has while it is dragged over the plinth, -1 = none
};
