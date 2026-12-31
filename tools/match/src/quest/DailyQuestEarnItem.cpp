// Daily quest: earn Monkey Money.
// MATCH 0x44dbd8 _GLOBAL__sub_I_DailyQuestEarnItem.cpp
// MATCH 0x44e11c _ZN19CDailyQuestEarnItemC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x44e204 _ZNK19CDailyQuestEarnItem14GetDescriptionEP19CGameSystemPointers
// MATCH 0x44e3f0 _ZN19CDailyQuestEarnItem9SubscribeEP13CEventManager
// MATCH 0x44e448 _ZN19CDailyQuestEarnItem11UnsubscribeEP13CEventManager
// MATCH 0x44e4b4 _ZN19CDailyQuestEarnItem2OnEP18CMonkeyMoneyEarnedPb
// MATCH 0x44e4bc _ZThn192_N19CDailyQuestEarnItem2OnEP18CMonkeyMoneyEarnedPb
// MATCH 0x44e4c8 _ZN19CDailyQuestEarnItemD2Ev
// MATCH 0x44e56c _ZN19CDailyQuestEarnItemD0Ev
// MATCH 0x44e584 _ZThn192_N19CDailyQuestEarnItemD1Ev
// MATCH 0x44e58c _ZThn192_N19CDailyQuestEarnItemD0Ev
// MATCH 0x44e5a8 _ZN9CObserverI18CMonkeyMoneyEarnedE7ReceiveEP6IEventPb
// MATCH 0x44e5e8 _ZN9CObserverI18CMonkeyMoneyEarnedE11ManagerGoneEv
// MATCH 0x44e5f0 _ZN9CObserverI18CMonkeyMoneyEarnedE2OnEPS0_
// MATCH 0x44e5f4 _ZN9CObserverI18CMonkeyMoneyEarnedED2Ev
// MATCH 0x44e630 _ZN9CObserverI18CMonkeyMoneyEarnedED0Ev
// MATCH 0x44e66c _ZN9CObserverI18CMonkeyMoneyEarnedE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "daily_quest.h"

class CMonkeyMoneyEarned : public IEvent {
public:
  int amount;                                       // +0x8
};
class CDailyQuestEarnItem : public CDailyQuest, public CObserver<CMonkeyMoneyEarned> {
public:
  CDailyQuestEarnItem(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);
  virtual void Subscribe(CEventManager *events) { Observe(events); }
  virtual void Unsubscribe(CEventManager *events) { CObserver<CMonkeyMoneyEarned>::Unsubscribe(events); }
  virtual std::string GetDescription(CGameSystemPointers *systems) const;
  virtual void On(CMonkeyMoneyEarned *event, bool *stop);
};

CDailyQuestEarnItem::CDailyQuestEarnItem(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue)
    : CDailyQuest(id, target, isLong, descriptionId, descriptionUsesValue) {}
std::string CDailyQuestEarnItem::GetDescription(CGameSystemPointers *systems) const {
  std::string number = QUEST_NUMBER(target);
  return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_EARN_n"), number.c_str());
}
void CDailyQuestEarnItem::On(CMonkeyMoneyEarned *event, bool *stop) { AddProgress(event->amount); }
