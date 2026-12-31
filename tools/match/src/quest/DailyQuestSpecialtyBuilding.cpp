// Daily quest: buy a specialty building. Done at once when the player has all of them at level 4.
// MATCH 0x4529c0 _GLOBAL__sub_I_DailyQuestSpecialtyBuilding.cpp
// MATCH 0x452f04 _ZN28CDailyQuestSpecialtyBuildingC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x452fec _ZNK28CDailyQuestSpecialtyBuilding14GetDescriptionEP19CGameSystemPointers
// MATCH 0x453030 _ZN28CDailyQuestSpecialtyBuilding9CheckDoneEP19CGameSystemPointers
// MATCH 0x453910 _ZN28CDailyQuestSpecialtyBuilding9SubscribeEP13CEventManager
// MATCH 0x453968 _ZN28CDailyQuestSpecialtyBuilding11UnsubscribeEP13CEventManager
// MATCH 0x4539d4 _ZN28CDailyQuestSpecialtyBuilding2OnEP33SSpecialityBuildingPurchasedEventPb
// MATCH 0x4539dc _ZThn192_N28CDailyQuestSpecialtyBuilding2OnEP33SSpecialityBuildingPurchasedEventPb
// MATCH 0x4539e8 _ZN28CDailyQuestSpecialtyBuildingD2Ev
// MATCH 0x453a8c _ZN28CDailyQuestSpecialtyBuildingD0Ev
// MATCH 0x453aa4 _ZThn192_N28CDailyQuestSpecialtyBuildingD1Ev
// MATCH 0x453aac _ZThn192_N28CDailyQuestSpecialtyBuildingD0Ev
// MATCH 0x453ac8 _ZN9CObserverI33SSpecialityBuildingPurchasedEventE7ReceiveEP6IEventPb
// MATCH 0x453b08 _ZN9CObserverI33SSpecialityBuildingPurchasedEventE11ManagerGoneEv
// MATCH 0x453b10 _ZN9CObserverI33SSpecialityBuildingPurchasedEventE2OnEPS0_
// MATCH 0x453b14 _ZN9CObserverI33SSpecialityBuildingPurchasedEventED2Ev
// MATCH 0x453b50 _ZN9CObserverI33SSpecialityBuildingPurchasedEventED0Ev
// MATCH 0x453b8c _ZN9CObserverI33SSpecialityBuildingPurchasedEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "daily_quest.h"

struct SSpecialityBuildingPurchasedEvent : public IEvent {};
class CDailyQuestSpecialtyBuilding : public CDailyQuest, public CObserver<SSpecialityBuildingPurchasedEvent> {
public:
  CDailyQuestSpecialtyBuilding(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);
  virtual void Subscribe(CEventManager *events) { Observe(events); }
  virtual void Unsubscribe(CEventManager *events) { CObserver<SSpecialityBuildingPurchasedEvent>::Unsubscribe(events); }
  virtual std::string GetDescription(CGameSystemPointers *systems) const;
  virtual void CheckDone(CGameSystemPointers *systems);
  virtual void On(SSpecialityBuildingPurchasedEvent *event, bool *stop);
};

CDailyQuestSpecialtyBuilding::CDailyQuestSpecialtyBuilding(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue)
    : CDailyQuest(id, target, isLong, descriptionId, descriptionUsesValue) {}
std::string CDailyQuestSpecialtyBuilding::GetDescription(CGameSystemPointers *systems) const {
  return "TODO: SPECIALITY BUILDINGS";
}
void CDailyQuestSpecialtyBuilding::CheckDone(CGameSystemPointers *systems) {
  if (systems->profile->GetSpecialtyLevel("AcePrivateHangar.json") == 4 &&
      systems->profile->GetSpecialtyLevel("BombingRange.json") == 4 &&
      systems->profile->GetSpecialtyLevel("BoomerangDojo.json") == 4 &&
      systems->profile->GetSpecialtyLevel("DartlingAmmoDump.json") == 4 &&
      systems->profile->GetSpecialtyLevel("DartTrainingFacility.json") == 4 &&
      systems->profile->GetSpecialtyLevel("GlueSupplyDepot.json") == 4 &&
      systems->profile->GetSpecialtyLevel("HeloHangar.json") == 4 &&
      systems->profile->GetSpecialtyLevel("IceFortress.json") == 4 &&
      systems->profile->GetSpecialtyLevel("MageSpire.json") == 4 &&
      systems->profile->GetSpecialtyLevel("MortarEmplacement.json") == 4 &&
      systems->profile->GetSpecialtyLevel("NinjaAcademy.json") == 4 &&
      systems->profile->GetSpecialtyLevel("PirateCove.json") == 4 &&
      systems->profile->GetSpecialtyLevel("RifleRange.json") == 4 &&
      systems->profile->GetSpecialtyLevel("SpikesRUs.json") == 4 &&
      systems->profile->GetSpecialtyLevel("SuperMonkeyLair.json") == 4 &&
      systems->profile->GetSpecialtyLevel("TackResearchCenter.json") == 4)
    SetProgress(target);
}
void CDailyQuestSpecialtyBuilding::On(SSpecialityBuildingPurchasedEvent *event, bool *stop) { AddProgress(1); }
