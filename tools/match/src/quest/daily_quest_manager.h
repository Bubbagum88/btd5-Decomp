// The daily quests of a player.
#pragma once
#include <ctime>
#include <list>
#include <boost/random/linear_congruential.hpp>
#include "daily_quest.h"

// What the profile keeps of a quest.
struct SQuestProgress {
  std::string id;
  bool rewarded;                                    // +0x18
  int startDay, progress;                           // +0x1c
};
class CDailyQuestsUpdated : public IEvent {};
class CDailyQuestRefreshRequest : public IEvent {};

class CDailyQuestManager : public CObserver<CDailyQuestRefreshRequest> {
public:
  CDailyQuestManager();                             // 0x40e838
  virtual void On(CDailyQuestRefreshRequest *event, bool *stop);
  void LoadQuestData();                             // in the binary
  void PopulateQuestsFromProfile();                 // in the binary
  void Refresh(bool fromProfile);                   // 0x4100c0
  void SubscribeToGame(int kind);                   // 0x410a44, 3 = no real game
  void UnsubscribeFromGame();                       // 0x410a9c
  void ResetQuests();                               // 0x410d08
  void WriteToProfile();                            // 0x410db0
  CDailyQuest *GetActiveQuest(int index) const;     // 0x410e58
  bool HasUnclaimedReward() const;                  // 0x410eac
  void GiveReward(CDailyQuest *quest);              // 0x410f10
  std::string GetQuestDisplayName(CDailyQuest *quest);   // in the binary
  std::string GetQuestDescription(CDailyQuest *quest);   // in the binary
  std::string GetTimeText(CDailyQuest *quest);      // 0x411790

  CGameSystemPointers *systems;                     // +0x10
  std::vector<CDailyQuest *> quests;                // +0x18, all that there are
  std::list<CDailyQuest *> active;                  // +0x30, the three of now
  int today;                                        // +0x48, days since 1970
  int longCount, shortCount;                        // +0x4c
  boost::random::minstd_rand random;                          // +0x54, seeded with the day
  bool updated;                                     // +0x58
  bool changed;                                     // +0x59

private:
  CDailyQuest *CreateQuest(std::string type, std::string id, int target, bool isLong, std::string descriptionId,
                           bool descriptionUsesValue);  // 0x40e960
  bool RemoveOldQuests();                           // 0x41018c
  bool StartNewQuests();                            // 0x4105c8
  CDailyQuest *GetNewQuest(int slot) ;
  CDailyQuest *GetQuest(int index, bool isLong) const;
  bool IsActive(CDailyQuest *quest) const;
  void StartQuest(CDailyQuest *quest) {
    quest->SetStartDay(today);
    quest->active = true;
    quest->CheckDone(systems);
    quest->Subscribe(systems->events);
  }
};
