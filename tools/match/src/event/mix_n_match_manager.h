// The Mix 'n' Match event: every few hours another map, played on Medium with fixed prizes (Game/Managers/MixNMatchManager.cpp).
// CMixNMatchManager and the methods with a comment "in the binary" have their original names.
#pragma once
#include "../boss/game_packet.h"
#include "timed_event_helper.h"

struct SMixNMatchInfo {
  SMixNMatchInfo(std::string id) : track("monkey_lane"), halloween(false), christmas(false), end(0), id(id), cycle(-1) {}
  std::string track;
  bool halloween, christmas;
  CGameRewardData rewards;                          // +0x20
  unsigned long end;                                // +0x68, of the cycle
  std::string id;                                   // +0x70
  int cycle;                                        // +0x88
};
class CGameData {
public:
  const SMixNMatchInfo *GetMixNMatch() const;       // 0x471b6c
  std::string GetMixNMatchId() const;               // 0x471b74
  long GetMixNMatchCycle() const;                   // 0x471b84
};

class CMixNMatchManager {
public:
  typedef CBTD5SpecialEvents::MixNMatchEvent MixNMatchEvent;
  CMixNMatchManager();                              // 0x41a43c
  virtual ~CMixNMatchManager();                     // 0x41a4b4
  void Update();                                    // 0x41a628
  void SetupSKUData();                              // in the binary
  void SetupBuiltInTrackLists();                    // in the binary
  MixNMatchEvent *GetEvent(std::string id) const;  // 0x41b19c, "" = the running one
  MixNMatchEvent *GetCurrentEvent() const;          // 0x41b344
  std::string GetTimeText(const std::string &which) const;  // 0x41b3f4, "total" or "cycle"
  SMixNMatchInfo GetInfo(int cycle, const std::string &id);     // 0x41b504
  SMixNMatchInfo GetInfoAt(unsigned long time, std::string id);  // 0x41b6bc, 0 = now
  std::string GetMap(int cycle);                    // 0x41ba78, -1 = the running one
  CGameRewardData GetRewards(int cycle);            // 0x41bbf4
  std::string GetEventId() const;                   // 0x41bda4
  void UpdateCycle();                               // 0x41be14
  void SetEvent(bool load, CSpecialEvents::SpecialEvent *event);  // 0x41be9c
  void SetDataFromEvent(const CBTD5SpecialEvents::MixNMatchEvent *event);  // in the binary
  json_spirit::mObject GetRewardDataJSONFromString(std::string name);      // in the binary
  std::vector<CGameRewardData> GetRewardList(std::vector<std::string> names);  // 0x41cdbc
  void SetupRewards(CBasePositionableObject *parent, f32 x, f32 y);        // in the binary
  CGameRewardData GetRewardsOfGame();               // 0x41d4fc
  SGameScreenPacket *BuildGamePacket(int cycle, const std::string &track);  // 0x41d784

  std::string FindEventId() const {
    MixNMatchEvent *event = GetEvent("");
    return event ? event->id : "";
  }
  int FindCycle() const {
    MixNMatchEvent *event = GetEvent("");
    return event ? SpecialTimedEventHelper::GetCycle(event, event->refreshHours) : -1;
  }

  CGameSystemPointers *systems;                     // +0x8
  std::vector<std::vector<std::string>> rewardNames;  // +0x10, by cycle
  std::map<std::string, std::vector<std::string>> trackLists;  // +0x28
  bool ready;                                       // +0x40, the server's settings are there
  bool active;
  std::string eventId;                              // +0x48
  int cycle;                                        // +0x60
  std::string track;                                // +0x68
  json_spirit::mObject rewardSelectors, mapSelectors;  // +0x80
  std::map<int32, CGameRewardData> rewards;         // +0xb0, by cycle
  std::map<int, std::string> tracks;                // +0xc8
  int cycles;                                       // +0xe0
};
