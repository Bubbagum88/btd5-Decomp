// Daily quest: use special abilities.
// MATCH 0x45163c _GLOBAL__sub_I_DailyQuestSpecialAbility.cpp
// MATCH 0x451b80 _ZN25CDailyQuestSpecialAbilityC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x451c70 _ZNK25CDailyQuestSpecialAbility14GetDescriptionEP19CGameSystemPointers
// MATCH 0x4520bc _ZN25CDailyQuestSpecialAbility19SetTypeDataFromJSONE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEP19CGameSystemPointers
// MATCH 0x452200 _ZN25CDailyQuestSpecialAbility15SubscribeToGameEP13CEventManager
// MATCH 0x452258 _ZN25CDailyQuestSpecialAbility19UnsubscribeFromGameEP13CEventManager
// MATCH 0x4522c4 _ZN25CDailyQuestSpecialAbility2OnEP25SFiredSpecialAbilityEventPb
// MATCH 0x4522e4 _ZThn192_N25CDailyQuestSpecialAbility2OnEP25SFiredSpecialAbilityEventPb
// MATCH 0x452308 _ZN25CDailyQuestSpecialAbilityD2Ev
// MATCH 0x4523e0 _ZN25CDailyQuestSpecialAbilityD0Ev
// MATCH 0x4523f8 _ZThn192_N25CDailyQuestSpecialAbilityD1Ev
// MATCH 0x452400 _ZThn192_N25CDailyQuestSpecialAbilityD0Ev
// MATCH 0x45241c _ZN9CObserverI25SFiredSpecialAbilityEventE7ReceiveEP6IEventPb
// MATCH 0x45245c _ZN9CObserverI25SFiredSpecialAbilityEventE11ManagerGoneEv
// MATCH 0x452464 _ZN9CObserverI25SFiredSpecialAbilityEventE2OnEPS0_
// MATCH 0x452468 _ZN9CObserverI25SFiredSpecialAbilityEventED2Ev
// MATCH 0x4524a4 _ZN9CObserverI25SFiredSpecialAbilityEventED0Ev
// MATCH 0x4524e0 _ZN9CObserverI25SFiredSpecialAbilityEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "daily_quest.h"

struct SFiredSpecialAbilityEvent : public IEvent {
  unsigned long ability;                            // +0x8
};
class CWeaponFactoryBase {
public:
  virtual ~CWeaponFactoryBase();
  char pad8[0x78];
};
class CWeaponFactory : public CWeaponFactoryBase, public CFlagStringConvertor {};  // the names of its flags are abilities

class CDailyQuestSpecialAbility : public CDailyQuest, public CObserver<SFiredSpecialAbilityEvent> {
public:
  CDailyQuestSpecialAbility(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);
  virtual void SubscribeToGame(CEventManager *events) { Observe(events); }
  virtual void UnsubscribeFromGame(CEventManager *events) { CObserver<SFiredSpecialAbilityEvent>::Unsubscribe(events); }
  virtual void SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data, CGameSystemPointers *systems);
  virtual std::string GetDescription(CGameSystemPointers *systems) const;
  virtual void On(SFiredSpecialAbilityEvent *event, bool *stop);

  std::string name;                                 // +0xd0
  unsigned long ability;                            // +0xe8, 0 = any
};

CDailyQuestSpecialAbility::CDailyQuestSpecialAbility(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue)
    : CDailyQuest(id, target, isLong, descriptionId, descriptionUsesValue), name(""), ability(0) {}
void CDailyQuestSpecialAbility::SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data,
                                                    CGameSystemPointers *systems) {
  std::string text = "";
  reader.SetObject(data);
  reader.TryRead(text, "Ability");
  if (text != "") {
    name = text;
    ability = systems->weapons[0]->Find(0, text);
  }
}
std::string CDailyQuestSpecialAbility::GetDescription(CGameSystemPointers *systems) const {
  std::string number = QUEST_NUMBER(target);
  if (name == "")
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_SPECIALABILITY_n"), number.c_str());
  std::string key = StringHelper::Format("LOC_SPECIALABILITY_%s", name.c_str());
  std::string text = name;
  if (systems->loc->HasText(key)) text = systems->loc->GetText(key);
  return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_SPECIALABILITY_TYPE_n"), number.c_str(), text.c_str());
}
void CDailyQuestSpecialAbility::On(SFiredSpecialAbilityEvent *event, bool *stop) {
  if (ability == 0 || ability == event->ability) AddProgress(1);
}
