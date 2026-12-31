// A daily quest: its progress, prize and end.
// MATCH 0x44cbd4 _GLOBAL__sub_I_DailyQuest.cpp
// MATCH 0x44d408 _ZN11CDailyQuestC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x44d50c _ZN11CDailyQuest5ResetEv
// MATCH 0x44d518 _ZN11CDailyQuest10SetSystemsEP19CGameSystemPointers
// MATCH 0x44d520 _ZN11CDailyQuest11AddProgressEi
// MATCH 0x44d540 _ZN11CDailyQuest11SetProgressEi
// MATCH 0x44d558 _ZNK11CDailyQuest10IsCompleteEv
// MATCH 0x44d56c _ZN11CDailyQuest10ReadRewardE19JSON_PropertyReaderRKNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEP19CGameSystemPointers
// MATCH 0x44d6c0 _ZNK11CDailyQuest7GetDaysEv
// MATCH 0x44d6d4 _ZN11CDailyQuest11SetStartDayEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "daily_quest_manager.h"

CDailyQuest::CDailyQuest(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue)
    : id(id), descriptionId(descriptionId), hasWaterTower(false), descriptionUsesValue(descriptionUsesValue), isLong(isLong), target(target),
      systems(0) {
  Reset();
}
void CDailyQuest::Reset() {
  active = rewarded = false;
  progress = 0;
  startDay = 0;
}
void CDailyQuest::SetSystems(CGameSystemPointers *s) { systems = s; }
void CDailyQuest::AddProgress(int amount) {
  progress += amount;
  systems->quests->changed = true;
}
void CDailyQuest::SetProgress(int amount) {
  progress = amount;
  systems->quests->changed = true;
}
bool CDailyQuest::IsComplete() const { return progress >= target; }
void CDailyQuest::ReadReward(JSON_PropertyReader reader, const json_spirit::mObject &data, CGameSystemPointers *systems) {
  reward = CGameRewardData::ReadFromJSON(data, systems, true);
  if (!hasWaterTower) hasWaterTower = reward.others.find(1 << 23) != reward.others.end();
}
int CDailyQuest::GetDays() const { return isLong ? 5 : 1; }
void CDailyQuest::SetStartDay(int day) {
  startDay = day;
  end = (GetDays() + day) * 86400;
}
