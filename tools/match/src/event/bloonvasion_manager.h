// The Bloonvasion event: every day has other towers and seven prizes, by the rounds that were survived (Game/Managers/BloonvasionManager.cpp).
// CBloonvasionManager, the two events and the methods with a comment "in the binary" have their original names.
#pragma once
#include <boost/optional.hpp>
#include "../boss/systems.h"

struct CBloonvasionEventChangedEvent : IEvent {     // in the binary
  CBloonvasionEventChangedEvent(std::string before, std::string now) : before(before), now(now) {}
  std::string before, now;
};
struct CBloonvasionDayChangedEvent : IEvent {       // in the binary
  CBloonvasionDayChangedEvent(int before, int now) : before(before), now(now) {}
  int before, now;
};

class CBloonvasionManager {
public:
  typedef CBTD5SpecialEvents::BloonvasionEvent BloonvasionEvent;
  CBloonvasionManager();                            // 0x4058bc
  void Update();                                    // 0x405f54
  void GiveRewards(std::vector<CGameRewardData> prizes, long before, long now);  // 0x406728
  std::vector<CGameRewardData> GetRewards(std::vector<std::string> names);  // 0x4068c0
  uint64_t GetTimeIntoCurrentEventSeconds();        // in the binary
  std::string GetEventId() const;                   // 0x406cd8
  BloonvasionEvent *GetEvent() const;               // 0x406d48
  void LoadDay();                                   // 0x406dc8
  void SetEvent(bool load, CSpecialEvents::SpecialEvent *event);  // 0x406de4
  void LoadEvent(const BloonvasionEvent *event);    // 0x406f54
  // The next six: in the binary.
  json_spirit::mObject GetRewardDataJSONForEvent(const CBTD5SpecialEvents::BloonvasionEvent *event, int32 day, int32 index);
  std::vector<CGameRewardData> GetRewardDataForCurrentEvent(int32 day = -1);
  std::vector<CGameRewardData> GetRewardDataForEvent(int32 day);
  boost::optional<std::vector<std::string>> GetAllowedTowersForCurrentEvent(int32 day = -1);
  json_spirit::mObject GetRewardDataJSONFromString(std::string name);
  void SetupSKUData();
  uint64_t GetSecondsLeft() const;                  // 0x408794, of the event
  int64_t GetSecondsLeftToday() const;              // 0x4088b4
  uint64_t GetSecondsToNextTry() const;             // 0x4088e4
  std::string GetTimeLeftText() const;              // 0x408aa0
  std::string GetTimeLeftTodayText() const;         // 0x408eb4
  std::string GetTimeToNextTryText() const;         // 0x4090cc
  int GetPrizeForRound(int round) const;            // 0x4092c8, -1 below the first
  void CacheCurrentPrizes();                        // in the binary
  void LoadPrizes();                                // 0x409530
  void GiveCurrentRewards();                        // 0x40971c

  CGameSystemPointers *systems;
  int64_t secondsPerDay;                            // +0x8
  uint64_t cooldown;                                // +0x10, milliseconds between two tries
  std::vector<int> prizeRounds;                     // +0x18
  std::vector<std::string> prizes;                  // +0x30, of the last game when the app was closed before they were given
  long prizesPaid, prizesRounds;                    // +0x48
  bool active;                                      // +0x58
  bool ready;                                       // +0x59, the server's settings are there
  bool dayLoaded, unused5B;                         // +0x5a
  std::string eventId;                              // +0x60
  std::vector<std::vector<CGameRewardData>> rewards;  // +0x78, by day
  int day;                                          // +0x90
  json_spirit::mObject rewardSelectors;             // +0x98
};
