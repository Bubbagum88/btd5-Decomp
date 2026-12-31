// Daily quest: collect cash from farms, or from another tower.
// MATCH 0x44b754 _GLOBAL__sub_I_DailyQuestCollectCash.cpp
// MATCH 0x44bc98 _ZN22CDailyQuestCollectCashC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x44bd84 _ZNK22CDailyQuestCollectCash14GetDescriptionEP19CGameSystemPointers
// MATCH 0x44c308 _ZN22CDailyQuestCollectCash19SetTypeDataFromJSONE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEP19CGameSystemPointers
// MATCH 0x44c448 _ZN22CDailyQuestCollectCash15SubscribeToGameEP13CEventManager
// MATCH 0x44c4a0 _ZN22CDailyQuestCollectCash19UnsubscribeFromGameEP13CEventManager
// MATCH 0x44c50c _ZN22CDailyQuestCollectCash2OnEP19SCollectedCashEventPb
// MATCH 0x44c52c _ZThn192_N22CDailyQuestCollectCash2OnEP19SCollectedCashEventPb
// MATCH 0x44c550 _ZN22CDailyQuestCollectCashD2Ev
// MATCH 0x44c5f4 _ZN22CDailyQuestCollectCashD0Ev
// MATCH 0x44c60c _ZThn192_N22CDailyQuestCollectCashD1Ev
// MATCH 0x44c614 _ZThn192_N22CDailyQuestCollectCashD0Ev
// MATCH 0x44c630 _ZN9CObserverI19SCollectedCashEventE7ReceiveEP6IEventPb
// MATCH 0x44c670 _ZN9CObserverI19SCollectedCashEventE11ManagerGoneEv
// MATCH 0x44c678 _ZN9CObserverI19SCollectedCashEventE2OnEPS0_
// MATCH 0x44c67c _ZN9CObserverI19SCollectedCashEventED2Ev
// MATCH 0x44c6b8 _ZN9CObserverI19SCollectedCashEventED0Ev
// MATCH 0x44c6f4 _ZN9CObserverI19SCollectedCashEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "daily_quest.h"

struct SCollectedCashEvent : public IEvent {
  int amount;                                       // +0x8
  unsigned long tower;                              // +0x10
};
class CDailyQuestCollectCash : public CDailyQuest, public CObserver<SCollectedCashEvent> {
public:
  CDailyQuestCollectCash(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);
  virtual void SubscribeToGame(CEventManager *events) { Observe(events); }
  virtual void UnsubscribeFromGame(CEventManager *events) { CObserver<SCollectedCashEvent>::Unsubscribe(events); }
  virtual void SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data, CGameSystemPointers *systems);
  virtual std::string GetDescription(CGameSystemPointers *systems) const;
  virtual void On(SCollectedCashEvent *event, bool *stop);

  unsigned long tower;                              // +0xd0, 0 = any
};

CDailyQuestCollectCash::CDailyQuestCollectCash(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue)
    : CDailyQuest(id, target, isLong, descriptionId, descriptionUsesValue), tower(0) {}
void CDailyQuestCollectCash::SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data,
                                                 CGameSystemPointers *systems) {
  std::vector<std::string> list;
  std::string name = "";
  reader.SetObject(data);
  reader.TryRead(name, "Type");
  if (name != "") tower = systems->towerTypes->Find(0, name);
}
std::string CDailyQuestCollectCash::GetDescription(CGameSystemPointers *systems) const {
  std::string number = QUEST_NUMBER(target);
  if (tower != 0) {
    std::string name = systems->towerTypes->Name(0, tower);
    std::string key = StringHelper::Format("LOC_%s_TOWER_PLURAL", name.c_str());
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_COLLECTFROMTOWER"), number.c_str(), systems->loc->GetText(key.c_str()).c_str());
  }
  return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_COLLECTFROMFARMS"), number.c_str());
}
void CDailyQuestCollectCash::On(SCollectedCashEvent *event, bool *stop) {
  if (tower == 0 || event->tower == tower) AddProgress(event->amount);
}
