// Daily quest: win maps, special missions or daily challenges.
// MATCH 0x45406c _GLOBAL__sub_I_DailyQuestTrackCompleted.cpp
// MATCH 0x4545b0 _ZN25CDailyQuestTrackCompletedC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEibS6_b
// MATCH 0x4546b0 _ZNK25CDailyQuestTrackCompleted14GetDescriptionEP19CGameSystemPointers
// MATCH 0x455054 _ZN25CDailyQuestTrackCompleted19SetTypeDataFromJSONE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEP19CGameSystemPointers
// MATCH 0x455344 _ZN25CDailyQuestTrackCompleted9SubscribeEP13CEventManager
// MATCH 0x45539c _ZN25CDailyQuestTrackCompleted11UnsubscribeEP13CEventManager
// MATCH 0x455408 _ZN25CDailyQuestTrackCompleted2OnEP20CTrackCompletedEventPb
// MATCH 0x45546c _ZThn192_N25CDailyQuestTrackCompleted2OnEP20CTrackCompletedEventPb
// MATCH 0x4554d4 _ZN25CDailyQuestTrackCompletedD2Ev
// MATCH 0x455578 _ZN25CDailyQuestTrackCompletedD0Ev
// MATCH 0x455590 _ZThn192_N25CDailyQuestTrackCompletedD1Ev
// MATCH 0x455598 _ZThn192_N25CDailyQuestTrackCompletedD0Ev
// MATCH 0x4555b4 _ZN9CObserverI20CTrackCompletedEventE7ReceiveEP6IEventPb
// MATCH 0x4555f4 _ZN9CObserverI20CTrackCompletedEventE11ManagerGoneEv
// MATCH 0x4555fc _ZN9CObserverI20CTrackCompletedEventE2OnEPS0_
// MATCH 0x455600 _ZN9CObserverI20CTrackCompletedEventED2Ev
// MATCH 0x45563c _ZN9CObserverI20CTrackCompletedEventED0Ev
// MATCH 0x455678 _ZN9CObserverI20CTrackCompletedEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "daily_quest.h"

extern const char *const kTrackDifficulties[] __attribute__((visibility("hidden")));  // 0xb06ce0, "Beginner" to "Extreme"
extern const int kTrackDifficultyCount __attribute__((visibility("default")));         // 0x24c590, 5
enum { kAnyTrack = 5, kAnyDifficulty = 4 };
enum eGameType { kStandard, kRandom, kSpecial, kChallenge, kAnyType = 9 };  // the first four of nine
class CGameProfile {
public:
  static bool ParseDifficulty(const std::string &name, eGameDifficulty &difficulty);  // 0x45eb6c
  static bool ParseType(const std::string &name, eGameType &type);                    // 0x45ecec
};

class CTrackCompletedEvent : public IEvent {
public:
  eGameType type;                                   // +0x8
  eGameDifficulty difficulty;
  unsigned track;                                   // +0x10, the map's own difficulty
};

class CDailyQuestTrackCompleted : public CDailyQuest, public CObserver<CTrackCompletedEvent> {
public:
  CDailyQuestTrackCompleted(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);
  virtual void Subscribe(CEventManager *events) { Observe(events); }
  virtual void Unsubscribe(CEventManager *events) { CObserver<CTrackCompletedEvent>::Unsubscribe(events); }
  virtual void SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data, CGameSystemPointers *systems);
  virtual std::string GetDescription(CGameSystemPointers *systems) const;
  virtual void On(CTrackCompletedEvent *event, bool *stop);

  unsigned track;                                   // +0xd0
  eGameDifficulty difficulty;                       // +0xd4
  eGameType type;                                   // +0xd8
  bool orAbove;                                     // +0xdc, a harder game counts too
};

static const char *GetDifficultyName(eGameDifficulty difficulty) {
  static const char *const names[] = {"Easy", "Medium", "Hard", "Impoppable"};
  return names[difficulty];
}

CDailyQuestTrackCompleted::CDailyQuestTrackCompleted(std::string id, int target, bool isLong, std::string descriptionId,
                                                     bool descriptionUsesValue)
    : CDailyQuest(id, target, isLong, descriptionId, descriptionUsesValue), track(kAnyTrack),
      difficulty((eGameDifficulty)kAnyDifficulty), type(kAnyType), orAbove(false) {}
void CDailyQuestTrackCompleted::SetTypeDataFromJSON(JSON_PropertyReader reader, json_spirit::mObject data,
                                                    CGameSystemPointers *systems) {
  reader.SetObject(data);
  std::string trackText = "";
  if (reader.TryRead(trackText, "MapDifficulty")) {
    for (int i = 0; i < kTrackDifficultyCount; ++i) {
      if (trackText == kTrackDifficulties[i]) {
        track = i;
        break;
      }
    }
  }
  std::string difficultyText = "";
  if (reader.TryRead(difficultyText, "GameDifficulty")) {
    reader.TryRead(orAbove, "GameDifficultyAndAbove");
    CGameProfile::ParseDifficulty(difficultyText, difficulty);
  }
  std::string typeText = "";
  if (reader.TryRead(typeText, "Type")) CGameProfile::ParseType(typeText, type);
}
std::string CDailyQuestTrackCompleted::GetDescription(CGameSystemPointers *systems) const {
  std::string number = QUEST_NUMBER(target);
  switch (type) {
    case kChallenge:
      return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_COMPLETIONTYPE_DailyChallenges"), number.c_str());
    case kSpecial:
      if (target == 1) return systems->loc->GetText("LOC_DAILYQUEST_DESC_SPECIALMISSION");
      return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_DESC_SPECIALMISSION_n"), number.c_str());
    default: break;
  }
  std::string trackText = "", difficultyText = "";
  if (track != kAnyTrack) trackText = systems->loc->GetText(std::string("LOC_PACK_") + kTrackDifficulties[track]);
  if (difficulty != kAnyDifficulty)
    difficultyText = systems->loc->GetText(std::string("LOC_GM_") + GetDifficultyName(difficulty));
  if (track != kAnyTrack && difficulty != kAnyDifficulty) {
    if (orAbove)
      return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_COMPLETIONTYPE_MapsTypeAtLevelOrAbove"), number.c_str(),
                                  trackText.c_str(), difficultyText.c_str());
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_COMPLETIONTYPE_MapsTypeAtLevel"), number.c_str(),
                                trackText.c_str(), difficultyText.c_str());
  }
  if (track != kAnyTrack)
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_COMPLETIONTYPE_MapsType"), number.c_str(), trackText.c_str());
  if (difficulty != kAnyDifficulty) {
    if (orAbove)
      return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_COMPLETIONTYPE_MapsAtLevelOrAbove"), number.c_str(),
                                  difficultyText.c_str());
    return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_COMPLETIONTYPE_MapsAtLevel"), number.c_str(),
                                difficultyText.c_str());
  }
  return StringHelper::Format(systems->loc->GetText("LOC_DAILYQUEST_COMPLETIONTYPE_Maps"), number.c_str());
}
void CDailyQuestTrackCompleted::On(CTrackCompletedEvent *event, bool *stop) {
  if (difficulty != kAnyDifficulty) {
    if (orAbove) {
      if (event->difficulty < difficulty) return;
    } else if (event->difficulty != difficulty) {
      return;
    }
  }
  if (type != kAnyType && type != event->type) return;
  if (track != kAnyTrack && track != event->track) return;
  AddProgress(1);
}
