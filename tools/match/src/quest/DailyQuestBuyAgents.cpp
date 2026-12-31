// Daily quest: buy special agents.
// MATCH 0x44a384 _GLOBAL__sub_I_DailyQuestBuyAgents.cpp
// MATCH 0x44a8c8 _ZN20CDailyQuestBuyAgentsC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x44a9b4 _ZNK20CDailyQuestBuyAgents14GetDescriptionEP19CGameSystemPointers
// MATCH 0x44ae60 _ZN20CDailyQuestBuyAgents19SetTypeDataFromJSONE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEP19CGameSystemPointers
// MATCH 0x44afa0 _ZN20CDailyQuestBuyAgents9SubscribeEP13CEventManager
// MATCH 0x44aff8 _ZN20CDailyQuestBuyAgents11UnsubscribeEP13CEventManager
// MATCH 0x44b064 _ZN20CDailyQuestBuyAgents2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x44b08c _ZThn192_N20CDailyQuestBuyAgents2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x44b0b8 _ZN11CDailyQuest15SubscribeToGameEP13CEventManager
// MATCH 0x44b0bc _ZN11CDailyQuest19UnsubscribeFromGameEP13CEventManager
// MATCH 0x44b0c0 _ZN11CDailyQuest9CheckDoneEP19CGameSystemPointers
// MATCH 0x44b0c4 _ZN20CDailyQuestBuyAgentsD2Ev
// MATCH 0x44b168 _ZN20CDailyQuestBuyAgentsD0Ev
// MATCH 0x44b180 _ZThn192_N20CDailyQuestBuyAgentsD1Ev
// MATCH 0x44b188 _ZThn192_N20CDailyQuestBuyAgentsD0Ev
// MATCH 0x44b1a4 _ZN9CObserverI24CTowerPurchaseAgentEventE7ReceiveEP6IEventPb
// MATCH 0x44b1e4 _ZN9CObserverI24CTowerPurchaseAgentEventE11ManagerGoneEv
// MATCH 0x44b1ec _ZN9CObserverI24CTowerPurchaseAgentEventE2OnEPS0_
// MATCH 0x44b1f0 _ZN11CDailyQuest9SubscribeEP13CEventManager
// MATCH 0x44b1f4 _ZN11CDailyQuest11UnsubscribeEP13CEventManager
// MATCH 0x44b1f8 _ZN11CDailyQuest19SetTypeDataFromJSONE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEP19CGameSystemPointers
// MATCH 0x44b1fc _ZN9CObserverI24CTowerPurchaseAgentEventED2Ev
// MATCH 0x44b238 _ZN9CObserverI24CTowerPurchaseAgentEventED0Ev
// MATCH 0x44b274 _ZN9CObserverI24CTowerPurchaseAgentEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "daily_quest.h"

class CTowerPurchaseAgentEvent : public IEvent {
public:
  unsigned long unknown8;
  unsigned long tower;                              // +0x10
  bool unknown18;                                   // these don't count
};
class CDailyQuestBuyAgents : public CDailyQuest, public CObserver<CTowerPurchaseAgentEvent> {
public:
  CDailyQuestBuyAgents(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);
  virtual void Subscribe(CEventManager *events) { Observe(events); }
  virtual void Unsubscribe(CEventManager *events) { CObserver<CTowerPurchaseAgentEvent>::Unsubscribe(events); }
  virtual void SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data, CGameSystemPointers *systems);
  virtual std::string GetDescription(CGameSystemPointers *systems) const;
  virtual void On(CTowerPurchaseAgentEvent *event, bool *stop);

  unsigned long tower;                              // +0xd0, 0 = any
};

CDailyQuestBuyAgents::CDailyQuestBuyAgents(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue)
    : CDailyQuest(id, target, isLong, descriptionId, descriptionUsesValue), tower(0) {}
void CDailyQuestBuyAgents::SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data,
                                                 CGameSystemPointers *systems) {
  std::vector<std::string> list;
  std::string name = "";
  reader.SetObject(data);
  reader.TryRead(name, "Type");
  if (name != "") tower = systems->towerTypes->Find(0, name);
}
std::string CDailyQuestBuyAgents::GetDescription(CGameSystemPointers *systems) const {
  std::string number = QUEST_NUMBER(target);
  if (tower != 0) {
    std::string name = systems->towerTypes->Name(0, tower);
    std::string key = StringHelper::Format("LOC_%s_TOWER_PLURAL", name.c_str());
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_BUYAGENTS_OFTYPE_n"), number.c_str(), systems->loc->GetText(key).c_str());
  }
  return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_BUYAGENTS_n"), number.c_str());
}
void CDailyQuestBuyAgents::On(CTowerPurchaseAgentEvent *event, bool *stop) {
  if ((tower == 0 || tower == event->tower) && !event->unknown18) AddProgress(1);
}
