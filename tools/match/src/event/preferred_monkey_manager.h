// The Preferred Monkey event: a map that has to be won with some towers, which are cheaper
// (Game/Managers/PreferredMonkeyManager.cpp). CPreferredMonkeyManager, CPreferredMonkeyInfo and the methods with a comment "in the binary" have
// their original names.
#pragma once
#include "../ability/tower_manager.h"
#include "timed_event_helper.h"

struct CPreferredMonkeyInfo {
  CPreferredMonkeyInfo(std::string id)
      : end(0), id(id), index(-1), skin(false), discount(0), upgradeDiscount(0), rewardMultiplier(1), buildingBonus(0) {}
  std::map<std::string, int> towers;                // how many of each are needed
  std::string building;                             // +0x18, the special building that comes with it
  std::string track;                                // +0x30
  unsigned long end;                                // +0x48, of this map
  std::string id;                                   // +0x50
  int index;                                        // +0x68
  bool skin;                                        // +0x6c, the event of btd5_preferredmonkeyskin
  float discount, upgradeDiscount;                  // +0x70
  float rewardMultiplier;                           // +0x78
  float buildingBonus;                              // +0x7c
};

class CPreferredMonkeyManager {
public:
  typedef CBTD5SpecialEvents::PreferredMonkeyEvent PreferredMonkeyEvent;
  CPreferredMonkeyManager();                             // 0x42d09c
  virtual ~CPreferredMonkeyManager();                    // 0x42d0c8
  void Update();                                    // 0x42d138, empty
  void SetupSKUData();                              // in the binary
  PreferredMonkeyEvent *GetEvent(std::string id) const;  // 0x42d7f8, "" = the running one
  void SetupBuiltInTrackLists();                    // in the binary
  CPreferredMonkeyInfo GetInfo(int index, const std::string &id);  // 0x42e420
  CPreferredMonkeyInfo GetPreferredMonkeyInfo(uint64 time, std::string id);  // in the binary, 0 = now

  std::string FindEventId() const {
    PreferredMonkeyEvent *event = GetEvent("");
    return event ? event->id : "";
  }

  CGameSystemPointers *systems;                     // +0x8
  std::map<std::string, std::vector<std::string>> trackLists;  // +0x10
  bool ready;                                       // +0x28, the server's settings are there
  std::string eventId;                              // +0x30
};
