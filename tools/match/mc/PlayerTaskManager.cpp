// The quests that are running: each has goals, and each goal a task that counts events.
// CPlayerTaskManager and the event names are in the binary, the rest of the names are ours.
// MATCH 0x75403c _ZN18CPlayerTaskManagerC2Ev
// MATCH 0x754168 _ZN18CPlayerTaskManagerD2Ev
// MATCH 0x7573a0 _ZN18CPlayerTaskManager5CountEiP6IEvent
// MATCH 0x7578f8 _ZN18CPlayerTaskManager7RefreshEv
// MATCH 0x754750 _ZN18CPlayerTaskManager5ClearEv
// MATCH 0x757988 _ZN18CPlayerTaskManager14CompleteQuestsEb
// MATCH 0x759254 _ZN18CPlayerTaskManager3AddEP6CQuest
// MATCH 0x758904 _ZN18CPlayerTaskManager17CheckAchievementsEv
// NEAR  0x758e18 _ZNK18CPlayerTaskManager10IsPossibleEPK6CQuest
// MATCH 0x7599bc _ZN18CPlayerTaskManager10GiveRewardEPK6CQuest
// MATCH 0x759ba0 _ZN18CPlayerTaskManager4FindENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x759da8 _ZN18CPlayerTaskManager8SetShownEP12CAchievement
// MATCH 0x7597b4 _ZN18CPlayerTaskManager9FindQuestENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// NEAR  0x757fd8 _ZN18CPlayerTaskManager11StartQuestsEv
// MATCH 0x757344 _ZN18CPlayerTaskManager11HandleEventEP16CCityLoadedEventRb
// MATCH 0x757350 _ZN18CPlayerTaskManager11HandleEventEP24CCityPlacedBuildingEventRb
// MATCH 0x7575e8 _ZN18CPlayerTaskManager11HandleEventEP22CBuildingBuildCompleteRb
// MATCH 0x75760c _ZN18CPlayerTaskManager11HandleEventEP30CTowerUpgradeCompletedAndSavedRb
// MATCH 0x757630 _ZN18CPlayerTaskManager11HandleEventEP28CBloonResearchLevelIncreasedRb
// MATCH 0x757678 _ZN18CPlayerTaskManager11HandleEventEP28CCityReturnedFromAttackEventRb
// MATCH 0x75770c _ZN18CPlayerTaskManager11HandleEventEP21CAttackHistoryUpdatedRb
// MATCH 0x757730 _ZN18CPlayerTaskManager11HandleEventEP25CAchievementUpdateRequestRb
// MATCH 0x757748 _ZN18CPlayerTaskManager11HandleEventEP14CResourceEventRb
// MATCH 0x75776c _ZN18CPlayerTaskManager11HandleEventEP22CCityMvMAttackReturnedRb
// MATCH 0x757790 _ZN18CPlayerTaskManager11HandleEventEP18CCityMvMAttackSentRb
// MATCH 0x757654 _ZN18CPlayerTaskManager11HandleEventEP14CCityLeveledUpRb
// MATCH 0x7577b4 _ZN18CPlayerTaskManager11HandleEventEP23CFinishedReturnFromCityRb
// MATCH 0x7577d8 _ZN18CPlayerTaskManager11HandleEventEP30CCompletedBloonPoppingMinigameRb
// MATCH 0x7577fc _ZN18CPlayerTaskManager11HandleEventEP22CrateSendFinishedEventRb
// MATCH 0x757820 _ZN18CPlayerTaskManager11HandleEventEP25CrateRequestFinishedEventRb
// MATCH 0x757844 _ZN18CPlayerTaskManager11HandleEventEP29SeasonalGiftSendFinishedEventRb
// MATCH 0x757868 _ZN18CPlayerTaskManager11HandleEventEP28CContestedTerritoryCompletedRb
// MATCH 0x75788c _ZN18CPlayerTaskManager11HandleEventEP16CUsedTowersEventRb
// MATCH 0x7578b0 _ZN18CPlayerTaskManager11HandleEventEP18CEventActorClickedRb
// MATCH 0x7578d4 _ZN18CPlayerTaskManager11HandleEventEP17CFireworkLaunchedRb
// MATCH 0x75487c _ZThn16_N18CPlayerTaskManagerD1Ev
// MATCH 0x754884 _ZThn32_N18CPlayerTaskManagerD1Ev
// MATCH 0x75488c _ZThn48_N18CPlayerTaskManagerD1Ev
// MATCH 0x754894 _ZThn64_N18CPlayerTaskManagerD1Ev
// MATCH 0x75489c _ZThn80_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548a4 _ZThn96_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548ac _ZThn112_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548b4 _ZThn128_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548bc _ZThn144_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548c4 _ZThn160_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548cc _ZThn176_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548d4 _ZThn192_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548dc _ZThn208_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548e4 _ZThn224_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548ec _ZThn240_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548f4 _ZThn256_N18CPlayerTaskManagerD1Ev
// MATCH 0x7548fc _ZThn272_N18CPlayerTaskManagerD1Ev
// MATCH 0x754904 _ZThn288_N18CPlayerTaskManagerD1Ev
// MATCH 0x75490c _ZThn304_N18CPlayerTaskManagerD1Ev
// MATCH 0x754914 _ZThn320_N18CPlayerTaskManagerD1Ev
// MATCH 0x75491c _ZN18CPlayerTaskManagerD0Ev
// MATCH 0x754940 _ZThn16_N18CPlayerTaskManagerD0Ev
// MATCH 0x754968 _ZThn32_N18CPlayerTaskManagerD0Ev
// MATCH 0x754990 _ZThn48_N18CPlayerTaskManagerD0Ev
// MATCH 0x7549b8 _ZThn64_N18CPlayerTaskManagerD0Ev
// MATCH 0x7549e0 _ZThn80_N18CPlayerTaskManagerD0Ev
// MATCH 0x754a08 _ZThn96_N18CPlayerTaskManagerD0Ev
// MATCH 0x754a30 _ZThn112_N18CPlayerTaskManagerD0Ev
// MATCH 0x754a58 _ZThn128_N18CPlayerTaskManagerD0Ev
// MATCH 0x754a80 _ZThn144_N18CPlayerTaskManagerD0Ev
// MATCH 0x754aa8 _ZThn160_N18CPlayerTaskManagerD0Ev
// MATCH 0x754ad0 _ZThn176_N18CPlayerTaskManagerD0Ev
// MATCH 0x754af8 _ZThn192_N18CPlayerTaskManagerD0Ev
// MATCH 0x754b20 _ZThn208_N18CPlayerTaskManagerD0Ev
// MATCH 0x754b48 _ZThn224_N18CPlayerTaskManagerD0Ev
// MATCH 0x754b70 _ZThn240_N18CPlayerTaskManagerD0Ev
// MATCH 0x754b98 _ZThn256_N18CPlayerTaskManagerD0Ev
// MATCH 0x754bc0 _ZThn272_N18CPlayerTaskManagerD0Ev
// MATCH 0x754be8 _ZThn288_N18CPlayerTaskManagerD0Ev
// MATCH 0x754c10 _ZThn304_N18CPlayerTaskManagerD0Ev
// MATCH 0x754c38 _ZThn320_N18CPlayerTaskManagerD0Ev
// MATCH 0x757598 _ZThn16_N18CPlayerTaskManager11HandleEventEP24CCityPlacedBuildingEventRb
// MATCH 0x7575f8 _ZThn32_N18CPlayerTaskManager11HandleEventEP22CBuildingBuildCompleteRb
// MATCH 0x75761c _ZThn48_N18CPlayerTaskManager11HandleEventEP30CTowerUpgradeCompletedAndSavedRb
// MATCH 0x757640 _ZThn64_N18CPlayerTaskManager11HandleEventEP28CBloonResearchLevelIncreasedRb
// MATCH 0x757664 _ZThn80_N18CPlayerTaskManager11HandleEventEP14CCityLeveledUpRb
// MATCH 0x7576c0 _ZThn96_N18CPlayerTaskManager11HandleEventEP28CCityReturnedFromAttackEventRb
// MATCH 0x75771c _ZThn112_N18CPlayerTaskManager11HandleEventEP21CAttackHistoryUpdatedRb
// MATCH 0x75773c _ZThn128_N18CPlayerTaskManager11HandleEventEP25CAchievementUpdateRequestRb
// MATCH 0x757758 _ZThn144_N18CPlayerTaskManager11HandleEventEP14CResourceEventRb
// MATCH 0x75777c _ZThn160_N18CPlayerTaskManager11HandleEventEP22CCityMvMAttackReturnedRb
// MATCH 0x7577a0 _ZThn176_N18CPlayerTaskManager11HandleEventEP18CCityMvMAttackSentRb
// MATCH 0x7577c4 _ZThn192_N18CPlayerTaskManager11HandleEventEP23CFinishedReturnFromCityRb
// MATCH 0x7577e8 _ZThn208_N18CPlayerTaskManager11HandleEventEP30CCompletedBloonPoppingMinigameRb
// MATCH 0x75780c _ZThn224_N18CPlayerTaskManager11HandleEventEP22CrateSendFinishedEventRb
// MATCH 0x757830 _ZThn240_N18CPlayerTaskManager11HandleEventEP25CrateRequestFinishedEventRb
// MATCH 0x757854 _ZThn256_N18CPlayerTaskManager11HandleEventEP29SeasonalGiftSendFinishedEventRb
// MATCH 0x757878 _ZThn272_N18CPlayerTaskManager11HandleEventEP28CContestedTerritoryCompletedRb
// MATCH 0x75789c _ZThn288_N18CPlayerTaskManager11HandleEventEP16CUsedTowersEventRb
// MATCH 0x7578c0 _ZThn304_N18CPlayerTaskManager11HandleEventEP18CEventActorClickedRb
// MATCH 0x7578e4 _ZThn320_N18CPlayerTaskManager11HandleEventEP17CFireworkLaunchedRb
// MATCH 0x6aa448 _ZN19SQuestInfoPanelDataD2Ev
// MATCH 0x75a6b0 _ZN19CQuestCompleteEventD2Ev
// MATCH 0x75a6d4 _ZN19CQuestCompleteEventD0Ev
// MATCH 0x75a714 _ZN19CQuestsUpdatedEventD0Ev
// MATCH 0x75a718 _ZN25CAchievementCompleteEventD2Ev
// MATCH 0x75a73c _ZN25CAchievementCompleteEventD0Ev
// MATCH 0x75b800 _ZN19SQuestInfoPanelDataD0Ev
#include "game_event.h"
#include "buildings.h"
#include "events.h"
#include "profile.h"
#include "report.h"
#include "special_events.h"
#include <boost/make_shared.hpp>
#include <list>

#define EVENT(name) class name : public IEvent {}
EVENT(CCityLoadedEvent);
class CCityPlacedBuildingEvent : public IEvent {
public:
  int unknown8;
  bool isNew;                  // +0xc
};
EVENT(CBuildingBuildComplete);
EVENT(CTowerUpgradeCompletedAndSaved);
EVENT(CBloonResearchLevelIncreased);
EVENT(CCityReturnedFromAttackEvent);
EVENT(CAttackHistoryUpdated);
EVENT(CAchievementUpdateRequest);
EVENT(CResourceEvent);
EVENT(CCityMvMAttackReturned);
EVENT(CCityMvMAttackSent);
EVENT(CFinishedReturnFromCity);
EVENT(CCompletedBloonPoppingMinigame);
EVENT(CrateSendFinishedEvent);
EVENT(CrateRequestFinishedEvent);
EVENT(SeasonalGiftSendFinishedEvent);
EVENT(CContestedTerritoryCompleted);
EVENT(CUsedTowersEvent);
EVENT(CEventActorClicked);
EVENT(CFireworkLaunched);

class CQuestCompleteEvent : public IEvent {
public:
  CQuestCompleteEvent(const std::string &id_) : id(id_) {}
  std::string id;
};
class CQuestsUpdatedEvent : public IEvent {};

struct SQuestInfoPanelData {
  SQuestInfoPanelData() : unknown8(true), unknown18(false) {}
  virtual ~SQuestInfoPanelData() {}
  bool unknown8;
  struct CQuest *quest;        // +0x10
  bool unknown18;
  bool flag19, flag1a;
};
class CPanelInitEvent : public CPopupEvent {
public:
  CPanelInitEvent(boost::shared_ptr<SQuestInfoPanelData> d) : CPopupEvent(0x1a), data(d), unknown20(false), unknown21(false) {}
  boost::shared_ptr<SQuestInfoPanelData> data;  // +0x10
  bool unknown20, unknown21;
};

class CPlayerTask {
public:
  virtual ~CPlayerTask();
  virtual void vf2();
  virtual float GetProgress();
  virtual void vf4();
  virtual void Refresh();
  virtual void HandleEvent(IEvent *event);
};

struct QuestGoal {
  std::string id;
  CPlayerTask *task;           // +0x18
  int kind;                    // +0x20, of the events it counts
};

struct CQuest {
  ~CQuest();                   // 0x7a37b8
  char pad0[0x10];
  std::string id;              // +0x10
  std::string Id() const { return id; }
  std::string RequiredQuest() const { return requiredQuest; }
  std::string RequiredEvent() const { return requiredEvent; }
  std::string Requirement() const { return requirement; }
  bool IsComplete() const;      // 0x7a38a0
  void Start();                 // 0x7a385c
  std::string requiredQuest;   // +0x28
  std::string requiredEvent;   // +0x40
  std::string requirement;     // +0x58
  char pad70[0x18];
  ObfuscatedInt cash;          // +0x88
  ObfuscatedInt experience;    // +0x98
  ObfuscatedInt minLevel;      // +0xa8
  char padb8[4];
  bool showsPopup;             // +0xbc
  std::vector<QuestGoal *> goals;  // +0xc0
  QuestGoal *GetGoal(int i) const { return goals[i]; }
};

struct AchievementValue {
  std::string id;
  long value;                  // +0x18
};

struct CAchievement {
  ~CAchievement();             // 0x77b244, the class is a guess
  void Update();               // 0x77b2b0
  bool IsComplete();           // 0x77b4e8
  char pad0[0x10];
  AchievementValue progress;   // +0x10
  std::string name;            // +0x30
  AchievementValue Progress() const { return progress; }
  std::string Name() const { return name; }
};

class CPlayerTaskManager : public CObserver<CCityLoadedEvent>,
                           public CObserver<CCityPlacedBuildingEvent>,
                           public CObserver<CBuildingBuildComplete>,
                           public CObserver<CTowerUpgradeCompletedAndSaved>,
                           public CObserver<CBloonResearchLevelIncreased>,
                           public CObserver<CCityLeveledUp>,
                           public CObserver<CCityReturnedFromAttackEvent>,
                           public CObserver<CAttackHistoryUpdated>,
                           public CObserver<CAchievementUpdateRequest>,
                           public CObserver<CResourceEvent>,
                           public CObserver<CCityMvMAttackReturned>,
                           public CObserver<CCityMvMAttackSent>,
                           public CObserver<CFinishedReturnFromCity>,
                           public CObserver<CCompletedBloonPoppingMinigame>,
                           public CObserver<CrateSendFinishedEvent>,
                           public CObserver<CrateRequestFinishedEvent>,
                           public CObserver<SeasonalGiftSendFinishedEvent>,
                           public CObserver<CContestedTerritoryCompleted>,
                           public CObserver<CUsedTowersEvent>,
                           public CObserver<CEventActorClicked>,
                           public CObserver<CFireworkLaunched> {
public:
  CPlayerTaskManager();                            // 0x75403c
  virtual ~CPlayerTaskManager();                   // 0x754168
  virtual void HandleEvent(CCityLoadedEvent *event, bool &stop);
  virtual void HandleEvent(CCityPlacedBuildingEvent *event, bool &stop);
  virtual void HandleEvent(CBuildingBuildComplete *event, bool &stop);
  virtual void HandleEvent(CTowerUpgradeCompletedAndSaved *event, bool &stop);
  virtual void HandleEvent(CBloonResearchLevelIncreased *event, bool &stop);
  virtual void HandleEvent(CCityReturnedFromAttackEvent *event, bool &stop);
  virtual void HandleEvent(CAttackHistoryUpdated *event, bool &stop);
  virtual void HandleEvent(CAchievementUpdateRequest *event, bool &stop);
  virtual void HandleEvent(CResourceEvent *event, bool &stop);
  virtual void HandleEvent(CCityMvMAttackReturned *event, bool &stop);
  virtual void HandleEvent(CCityMvMAttackSent *event, bool &stop);
  virtual void HandleEvent(CCityLeveledUp *event, bool &stop);
  virtual void HandleEvent(CFinishedReturnFromCity *event, bool &stop);
  virtual void HandleEvent(CCompletedBloonPoppingMinigame *event, bool &stop);
  virtual void HandleEvent(CrateSendFinishedEvent *event, bool &stop);
  virtual void HandleEvent(CrateRequestFinishedEvent *event, bool &stop);
  virtual void HandleEvent(SeasonalGiftSendFinishedEvent *event, bool &stop);
  virtual void HandleEvent(CContestedTerritoryCompleted *event, bool &stop);
  virtual void HandleEvent(CUsedTowersEvent *event, bool &stop);
  virtual void HandleEvent(CEventActorClicked *event, bool &stop);
  virtual void HandleEvent(CFireworkLaunched *event, bool &stop);

  void Refresh();                                  // 0x7578f8
  void Clear();                                    // 0x754750
  void Add(CQuest *q);                             // 0x759254
  void CheckAchievements();                        // 0x758904
  bool IsPossible(const CQuest *q) const;          // 0x758e18
  void GiveReward(const CQuest *q);                // 0x7599bc
  CAchievement *Find(std::string name);            // 0x759ba0
  CQuest *FindQuest(std::string id);               // 0x7597b4
  void SetShown(CAchievement *a);                  // 0x759da8
  void CompleteQuests(bool changedAnyway);         // 0x757988
  void StartQuests();                              // 0x757fd8
  void Count(int kind, IEvent *event);             // 0x7573a0

  GameSystems *systems;                            // +0x150
  std::list<CQuest *> quests;                      // +0x158
  std::vector<CQuest *> all;                      // +0x170, owns them
  std::vector<CAchievement *> achievements;       // +0x188
  bool changed;                                    // +0x1a0
  void *unknown1a8;
};

void CPlayerTaskManager::Count(int kind, IEvent *event) {
  for (std::list<CQuest *>::iterator i = quests.begin(); i != quests.end(); ++i) {
    CQuest *q = *i;
    for (int j = 0; j < (int)q->goals.size(); ++j) {
      if (q->goals[j]->kind != kind) continue;
      q->goals[j]->task->HandleEvent(event);
      CPlayerProfile *p = systems->profile;
      p->cities[p->currentCity].SetQuestProgress(q->Id(), q->goals[j]->id, q->goals[j]->task->GetProgress());
    }
  }
  systems->profile->Save(0);
  changed = true;
}

void CPlayerTaskManager::HandleEvent(CCityLoadedEvent *, bool &) { changed = true; }

void CPlayerTaskManager::HandleEvent(CCityPlacedBuildingEvent *event, bool &) {
  if (event->isNew) {
    Count(2, event);
    Count(9, event);
  }
}

#define COUNT(type, kind) \
  void CPlayerTaskManager::HandleEvent(type *event, bool &) { Count(kind, event); }
COUNT(CBuildingBuildComplete, 2)
COUNT(CTowerUpgradeCompletedAndSaved, 0)
COUNT(CBloonResearchLevelIncreased, 4)
COUNT(CCityLeveledUp, 6)

void CPlayerTaskManager::HandleEvent(CCityReturnedFromAttackEvent *event, bool &) {
  Count(3, event);
  Count(4, event);
  Count(10, event);
}

COUNT(CAttackHistoryUpdated, 4)

void CPlayerTaskManager::HandleEvent(CAchievementUpdateRequest *, bool &) { changed = true; }

COUNT(CResourceEvent, 1)
COUNT(CCityMvMAttackReturned, 4)
COUNT(CCityMvMAttackSent, 4)
COUNT(CFinishedReturnFromCity, 7)
COUNT(CCompletedBloonPoppingMinigame, 7)
COUNT(CrateSendFinishedEvent, 7)
COUNT(CrateRequestFinishedEvent, 7)
COUNT(SeasonalGiftSendFinishedEvent, 7)
COUNT(CContestedTerritoryCompleted, 5)
COUNT(CUsedTowersEvent, 8)
COUNT(CEventActorClicked, 5)
COUNT(CFireworkLaunched, 5)

void CPlayerTaskManager::CompleteQuests(bool changedAnyway) {
  bool completed = false;
  for (std::list<CQuest *>::iterator i = quests.begin(); i != quests.end();) {
    CQuest *q = *i;
    if (q->IsComplete()) {
    CPlayerProfile *p = systems->profile;
    p->cities[p->currentCity].CompleteQuest(q->Id());
    i = quests.erase(i);
    CQuestCompleteEvent *e = new CQuestCompleteEvent(q->Id());
    systems->bus->Send(e);
    Reporter::Get()->Send(ReportEvent("questComplete") << "quest_name" << q->Id() << "city_level" << systems->profile->CityLevel(),
                          1, 0, 2);
    completed = true;
    } else {
      ++i;
    }
  }
  if (!completed && !changedAnyway) return;
  systems->profile->Save(0);
  systems->bus->Send(new CQuestsUpdatedEvent());
}

static inline bool Built(CCityManager *city, const std::string &name) { return city->CountBuiltBuildings(HashBuildingId(name)) > 0; }

void CPlayerTaskManager::Add(CQuest *q) {
  CPlayerProfile *p = systems->profile;
  CCityProfile &city = p->cities[p->currentCity];
  if (!city.HasQuest(q->Id()) && !city.IsQuestCompleted(q->Id())) {
    quests.push_back(q);
    CPlayerProfile *profile = systems->profile;
    profile->cities[profile->currentCity].AddQuest(q->Id());
    q->Start();
    for (int i = 0; i < (int)q->goals.size(); ++i) {
      CPlayerProfile *pp = systems->profile;
      CCityProfile &c = pp->cities[pp->currentCity];
      std::string id = q->Id();
      QuestGoal *g = q->goals[i];
      c.SetQuestProgress(id, g->id, g->task->GetProgress());
    }
    CompleteQuests(true);
  }
}

void CPlayerTaskManager::CheckAchievements() {
  for (size_t i = 0; i < achievements.size(); ++i) {
    achievements[i]->Update();
    if (achievements[i]->IsComplete() && !systems->profile->IsAchievementViewed(achievements[i]->Name())) {
      CAchievementCompleteEvent *e = new CAchievementCompleteEvent(achievements[i]->Name());
      systems->bus->Send(e);
      Reporter::Get()->Send(ReportEvent("unlockAchievement") << "achievement_name" << achievements[i]->Name(), 1, 0, 2);
    }
  }
}

bool CPlayerTaskManager::IsPossible(const CQuest *q) const {
  std::string what = q->requirement;
  CCityManager *city = systems->cityManager;
  if (what == "MonkeyAcademy") return Built(city, "MonkeyAcademy");
  if (what == "Sub2SpacesAway") return city->CanReachSpecial(11);
  if (what == "FinishedDefending") return *(int *)((char *)city + 0xd8) == 1;
  if (what == "TreasureChestVisible") return city->SeesChest();
  if (what == "SpecialTerrainVisible") return city->SeesSpecial();
  if (what == "Bloonchipper2SpacesAway") return city->CanReachSpecial(10);
  if (what == "BoomerangInstitute") return Built(city, "BoomerangInstitute");
  if (what == "Engineer2SpacesAway") return city->CanReachSpecial(12);
  if (what == "Helipilot2SpacesAway") return city->CanReachSpecial(9);
  return false;
}

void CPlayerTaskManager::GiveReward(const CQuest *q) {
  CPlayerProfile *p = systems->profile;
  CCityProfile &city = p->cities[p->currentCity];
  city.AddXP(q->experience.Get(), StringHelper::Format(std::string("questComplete_%s"), q->Id().c_str()));
  city.AddCash(q->cash.Get());
}

CAchievement *CPlayerTaskManager::Find(std::string name) {
  for (size_t i = 0; i < achievements.size(); ++i) {
    if (achievements[i]->Name() == name) return achievements[i];
  }
  return 0;
}

void CPlayerTaskManager::SetShown(CAchievement *a) {
  systems->profile->SetAchievementViewed(a->Name(), true);
  systems->profile->SetAchievementValue(a->Progress());
  systems->profile->Save(0);
}

CQuest *CPlayerTaskManager::FindQuest(std::string id) {
  for (size_t i = 0; i < all.size(); ++i) {
    if (all[i]->Id() == id) return all[i];
  }
  return 0;
}

void CPlayerTaskManager::StartQuests() {
  SpecialEventManager *events = SpecialEventManager::Get();
  CPlayerProfile *p = systems->profile;
  CCityProfile &city = p->cities[p->currentCity];
  int level = city.level.Get();
  bool popped = false;
  for (size_t i = 0; i < all.size(); ++i) {
    if (all[i]->minLevel.Get() > level) continue;
    bool possible = true;
    if (!all[i]->RequiredQuest().empty()) possible = city.IsQuestCompleted(all[i]->RequiredQuest());
    if (!all[i]->requiredEvent.empty())
      possible = possible && events->FindActive(all[i]->requiredEvent, ServerClock::Get()->Now());
    if (!possible) continue;
    if (!all[i]->Requirement().empty()) {
      if (!IsPossible(all[i])) continue;
    }
    Add(all[i]);
    if (!popped) {
      CPlayerProfile *pp = systems->profile;
      bool show = !pp->cities[pp->currentCity].IsQuestViewed(all[i]->Id()) && all[i]->showsPopup;
      if (show) {
        boost::shared_ptr<SQuestInfoPanelData> data = boost::make_shared<SQuestInfoPanelData>();
        data->quest = systems->questManager->FindQuest(all[i]->Id());
        data->flag19 = true;
        data->flag1a = false;
        systems->bus->Send(new CPanelInitEvent(data));
        CPlayerProfile *viewer = systems->profile;
        viewer->cities[viewer->currentCity].SetQuestViewed(all[i]->Id());
        popped = true;
      }
    } else {
      popped = true;
    }
    systems->profile->Save(0);
  }
}

void CPlayerTaskManager::Refresh() {
  for (std::list<CQuest *>::iterator i = quests.begin(); i != quests.end(); ++i) {
    CQuest *q = *i;
    for (size_t j = 0; j < q->goals.size(); ++j) q->GetGoal(j)->task->Refresh();
  }
}

CPlayerTaskManager::CPlayerTaskManager() : changed(true), unknown1a8(0) {}

void CPlayerTaskManager::Clear() {
  changed = true;
  for (std::vector<CQuest *>::iterator i = all.begin(); i != all.end(); ++i) {
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  all.clear();
  quests.clear();
  for (std::vector<CAchievement *>::iterator i = achievements.begin(); i != achievements.end(); ++i) {
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  achievements.clear();
}

CPlayerTaskManager::~CPlayerTaskManager() { Clear(); }
