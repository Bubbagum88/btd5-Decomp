// The Monkey Team event: the towers of the day are cheaper on a map that changes every few hours
// (Game/Managers/MonkeyTeamManager.cpp). CMonkeyTeamManager, CMonkeyTeamInfo and the methods with a comment "in the binary" have
// their original names.
#pragma once
#include "../ability/tower_manager.h"
#include "timed_event_helper.h"

struct CMonkeyTeamInfo {
  CMonkeyTeamInfo(std::string id) : end(0), id(id), index(-1), discount(0), upgradeDiscount(0), rewardMultiplier(4) {}
  std::vector<std::string> towers;
  std::string track;                                // +0x18
  unsigned long end;                                // +0x30, of this map
  std::string id;                                   // +0x38
  int index;                                        // +0x50
  float discount, upgradeDiscount;                  // +0x54
  float rewardMultiplier;                           // +0x5c
};

class CMonkeyTeamManager {
public:
  typedef CBTD5SpecialEvents::MonkeyTeamEvent MonkeyTeamEvent;
  CMonkeyTeamManager();                             // 0x41f5f0
  virtual ~CMonkeyTeamManager();                    // 0x41f61c
  void Update();                                    // 0x41f68c, empty
  void SetupSKUData();                              // in the binary
  MonkeyTeamEvent *GetEvent(std::string id) const;  // 0x41fd4c, "" = the running one
  void SetupBuiltInTrackLists();                    // in the binary
  CMonkeyTeamInfo GetInfo(int index, const std::string &id);  // 0x4208c8
  CMonkeyTeamInfo GetMonkeyTeamInfo(uint64 time, std::string id);  // in the binary, 0 = now

  std::string FindEventId() const {
    MonkeyTeamEvent *event = GetEvent("");
    return event ? event->id : "";
  }

  CGameSystemPointers *systems;                     // +0x8
  std::map<std::string, std::vector<std::string>> trackLists;  // +0x10
  bool ready;                                       // +0x28, the server's settings are there
  std::string eventId;                              // +0x30
};
