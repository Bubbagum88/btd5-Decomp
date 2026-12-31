// Daily quest: pop bloons: of some types, with some status, by a tower with some upgrades.
// MATCH 0x44eb4c _GLOBAL__sub_I_DailyQuestPopBloon.cpp
// MATCH 0x44f090 _ZN19CDailyQuestPopBloonC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x44f190 _ZNK19CDailyQuestPopBloon14GetDescriptionEP19CGameSystemPointers
// MATCH 0x4503dc _ZN12StringHelper6FormatIJPKcS2_S2_EEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x45060c _ZN19CDailyQuestPopBloon19SetTypeDataFromJSONE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEP19CGameSystemPointers
// MATCH 0x450d60 _ZN19CDailyQuestPopBloon15SubscribeToGameEP13CEventManager
// MATCH 0x450db8 _ZN19CDailyQuestPopBloon19UnsubscribeFromGameEP13CEventManager
// MATCH 0x450e24 _ZN19CDailyQuestPopBloon2OnEP17CBloonPoppedEventPb
// MATCH 0x450ec4 _ZThn192_N19CDailyQuestPopBloon2OnEP17CBloonPoppedEventPb
// MATCH 0x450f64 _ZN19CDailyQuestPopBloonD2Ev
// MATCH 0x45105c _ZN19CDailyQuestPopBloonD0Ev
// MATCH 0x451074 _ZThn192_N19CDailyQuestPopBloonD1Ev
// MATCH 0x45107c _ZThn192_N19CDailyQuestPopBloonD0Ev
// MATCH 0x451098 _ZN9CObserverI17CBloonPoppedEventE7ReceiveEP6IEventPb
// MATCH 0x4510d8 _ZN9CObserverI17CBloonPoppedEventE11ManagerGoneEv
// MATCH 0x4510e0 _ZN9CObserverI17CBloonPoppedEventE2OnEPS0_
// MATCH 0x4510e4 _ZN9CObserverI17CBloonPoppedEventED2Ev
// MATCH 0x451120 _ZN9CObserverI17CBloonPoppedEventED0Ev
// MATCH 0x45115c _ZN9CObserverI17CBloonPoppedEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../ability/logger.h"
#include "daily_quest.h"

#define LOG(line, ...) Logger::Get().Log("Game/Objects/DailyQuests/DailyQuestPopBloon.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)
unsigned GetUpgradeFlag(int left, int right);  // 0x4bb510

class CDailyQuestPopBloon : public CDailyQuest, public CObserver<CBloonPoppedEvent> {
public:
  CDailyQuestPopBloon(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);
  virtual void SubscribeToGame(CEventManager *events) { Observe(events); }
  virtual void UnsubscribeFromGame(CEventManager *events) { CObserver<CBloonPoppedEvent>::Unsubscribe(events); }
  virtual void SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data, class CGameSystemPointers *systems);
  virtual std::string GetDescription(CGameSystemPointers *systems) const;
  virtual void On(CBloonPoppedEvent *event, bool *stop);

  unsigned status, types;                           // +0xd0, 0 = any
  unsigned long tower, agent;                       // +0xd8, 0 = any; the pro version counts too
  unsigned upgrades;                                // +0xe8, one flag for each pair of upgrades that counts
  std::vector<unsigned> pathA, pathB;               // +0xf0
  std::vector<unsigned long> typeList;              // +0x120
};

CDailyQuestPopBloon::CDailyQuestPopBloon(std::string id, int target, bool isLong, std::string descriptionId,
                                         bool descriptionUsesValue)
    : CDailyQuest(id, target, isLong, descriptionId, descriptionUsesValue), status(0), types(0), tower(0), agent(0) {}
std::string CDailyQuestPopBloon::GetDescription(CGameSystemPointers *systems) const {
  std::string towerText = "", bloonText = "";
  std::string number = QUEST_NUMBER(target);
  if (types != 0) {
    if (types == 0xe000) {
      bloonText = systems->loc->GetText("LOC_BLOONTYPE_MOABCLASS");
    } else {
      for (size_t i = 0; i < typeList.size(); ++i) {
        std::string name = "";
        if (bloonText != "") bloonText += ", ";
        name += systems->bloonTypes->Name(0, typeList[i]);
        std::string key = StringHelper::Format("LOC_BLOONTYPE_PLURAL_%s", name.c_str());
        if (systems->loc->HasText(key))
          bloonText += systems->loc->GetText(key);
        else
          bloonText += name;
      }
    }
  }
  if (tower != 0) {
    std::string name = systems->towerTypes->Name(0, tower);
    std::string key = StringHelper::Format("LOC_%s_TOWER_PLURAL", name.c_str());
    if (systems->loc->HasText(key))
      towerText = systems->loc->GetText(key);
    else
      towerText = name;
    if (pathA.size() > 0 || pathB.size() > 0) {
      std::string a = systems->loc->GetText("LOC_BLOONINFO_PATH_X");
      std::string b = systems->loc->GetText("LOC_BLOONINFO_PATH_X");
      if (pathA.size() > 0 && (pathA[0] != 0 || pathA.size() == 1)) a = StringHelper::Format("%d", pathA[0]);
      if (pathB.size() > 0 && (pathB[0] != 0 || pathB.size() == 1)) b = StringHelper::Format("%d", pathB[0]);
      std::string format = systems->loc->GetText("LOC_TOWERINFO_TOWER_AT_LEVEL");
      towerText = StringHelper::Format(format.c_str(), a.c_str(), b.c_str(), towerText.c_str());
    }
  }
  if (status != 0) {
    if (bloonText == "") bloonText = systems->loc->GetText("LOC_BLOONINFO_BLOONS");
    if (status & 0x400) bloonText = StringHelper::Format(systems->loc->GetText("LOC_BLOONINFO_BLOONTYPE_CAMO"), bloonText.c_str());
    if (status & 0x200) bloonText = StringHelper::Format(systems->loc->GetText("LOC_BLOONINFO_BLOONTYPE_REGEN"), bloonText.c_str());
    if (status & 1) bloonText = StringHelper::Format(systems->loc->GetText("LOC_BLOONINFO_BLOONTYPE_FROZEN"), bloonText.c_str());
  }
  if (towerText != "" && bloonText != "")
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_POPBLOONS_OF_TYPE_WITHTOWER"), number.c_str(),
                                bloonText.c_str(), towerText.c_str());
  if (towerText != "")
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_POPBLOONS_WITHTOWER"), number.c_str(),
                                towerText.c_str());
  if (bloonText != "")
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_POPBLOONS_OF_TYPE"), number.c_str(), bloonText.c_str());
  return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_POPBLOONS_BASIC"), number.c_str());
}
void CDailyQuestPopBloon::SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data,
                                              class CGameSystemPointers *systems) {
  std::vector<std::string> names;
  std::string name = "";                            // for the message below, but never set
  std::string towerName = "";
  reader.SetObject(data);
  status = types = 0;
  typeList.clear();
  bool camo = false, regen = false, frozen = false;
  reader.TryRead(names, "BloonTypes");
  reader.TryRead(camo, "IsCamo");
  reader.TryRead(regen, "IsRegen");
  reader.TryRead(frozen, "IsFrozen");
  reader.TryRead(towerName, "WithTower");
  reader.TryRead(pathA, "TowerPathA");
  reader.TryRead(pathB, "TowerPathB");
  if (camo) status |= 0x400;
  if (regen) status |= 0x200;
  if (frozen) status |= 1;
  if (names.size() > 0) for (int i = 0; i < names.size(); ++i) {
    unsigned long type = systems->bloonTypes->Find(0, names[i]);
    if (type == 0) {
      LOG(0xda, "Couldnt find the specified bloon type : %s (for quest %s)", name.c_str(), id.c_str());
    } else {
      types |= type;
      typeList.push_back(type);
    }
  }
  upgrades = 0;
  if (towerName != "") {
    tower = systems->towerTypes->Find(0, towerName);
    if (tower == 0) LOG(0xeb, "Couldnt find the specified tower : %s (for quest %s)", towerName.c_str(), id.c_str());
    if (tower == 1 << 23) hasWaterTower = true;
    for (size_t i = 0; i < pathA.size(); ++i)
      for (size_t j = 0; j < pathB.size(); ++j) upgrades = upgrades | GetUpgradeFlag(pathA[i], pathB[j]);
    if (systems->towerTypes->HasProVersion(tower)) {
      unsigned long pro = systems->towerTypes->GetProVersion(tower);
      if (pro != tower) agent = pro;
    }
  }
}
void CDailyQuestPopBloon::On(CBloonPoppedEvent *event, bool *stop) {
  CBloon *bloon = event->bloon;
  if (status != 0 && !(bloon->statusFlags & status)) return;
  if (types != 0 && !(types & bloon->GetTypeFlag())) return;
  if (tower != 0 || agent != 0) {
    if (agent != 0) {
      if (bloon->killer != tower && bloon->killer != agent) return;
    } else if (bloon->killer != tower) {
      return;
    }
    if (upgrades != 0 && !(bloon->killerUpgrades & upgrades)) return;
  }
  AddProgress(1);
}
