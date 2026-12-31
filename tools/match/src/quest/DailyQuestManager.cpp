// The daily quests of a player: which run, when they end, what they give.
// MATCH 0x40e004 _GLOBAL__sub_I_DailyQuestManager.cpp
// MATCH 0x40e838 _ZN18CDailyQuestManagerC2Ev
// MATCH 0x40e904 _ZNSt6__ndk110__list_impIP11CDailyQuestNS_9allocatorIS2_EEED2Ev
// MATCH 0x40e960 _ZN18CDailyQuestManager11CreateQuestENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_ibS6_b
// MATCH 0x40ef78 _ZN18CDailyQuestManager13LoadQuestDataEv
// MATCH 0x40fbc8 _ZN18CDailyQuestManager25PopulateQuestsFromProfileEv
// MATCH 0x4100c0 _ZN18CDailyQuestManager7RefreshEb
// MATCH 0x41018c _ZN18CDailyQuestManager15RemoveOldQuestsEv
// MATCH 0x4105c8 _ZN18CDailyQuestManager14StartNewQuestsEv
// MATCH 0x410a44 _ZN18CDailyQuestManager15SubscribeToGameEi
// MATCH 0x410a9c _ZN18CDailyQuestManager19UnsubscribeFromGameEv
// MATCH 0x410ae8 _ZNSt6__ndk14listIP11CDailyQuestNS_9allocatorIS2_EEE6removeERKS2_
// MATCH 0x410d08 _ZN18CDailyQuestManager11ResetQuestsEv
// MATCH 0x410db0 _ZN18CDailyQuestManager14WriteToProfileEv
// MATCH 0x410e58 _ZNK18CDailyQuestManager14GetActiveQuestEi
// MATCH 0x410eac _ZNK18CDailyQuestManager18HasUnclaimedRewardEv
// MATCH 0x410f10 _ZN18CDailyQuestManager10GiveRewardEP11CDailyQuest
// MATCH 0x4112dc _ZN18CDailyQuestManager19GetQuestDisplayNameEP11CDailyQuest
// MATCH 0x41154c _ZN18CDailyQuestManager19GetQuestDescriptionEP11CDailyQuest
// MATCH 0x411790 _ZN18CDailyQuestManager11GetTimeTextEP11CDailyQuest
// MATCH 0x41184c _ZN18CDailyQuestManager2OnEP25CDailyQuestRefreshRequestPb
// MATCH 0x411854 _ZN18CDailyQuestManagerD2Ev
// MATCH 0x4118fc _ZN18CDailyQuestManagerD0Ev
// MATCH 0x4119a4 _ZN9CObserverI25CDailyQuestRefreshRequestE7ReceiveEP6IEventPb
// MATCH 0x4119e4 _ZN9CObserverI25CDailyQuestRefreshRequestE11ManagerGoneEv
// MATCH 0x4119ec _ZN9CObserverI25CDailyQuestRefreshRequestE2OnEPS0_
// MATCH 0x4119f0 _ZN19CDailyQuestsUpdatedD0Ev
// MATCH 0x4119f4 _ZN25CDailyQuestRefreshRequestD0Ev
// MATCH 0x4119f8 _ZN9CObserverI25CDailyQuestRefreshRequestED2Ev
// MATCH 0x411a34 _ZN9CObserverI25CDailyQuestRefreshRequestED0Ev
// MATCH 0x411a70 _ZN9CObserverI25CDailyQuestRefreshRequestE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "daily_quest_manager.h"
#include "../boss/json_read.h"
#include "../ability/json_wrapper.h"
#include "../ability/logger.h"
#include "../event/analytics.h"

#define SOURCE "Game/Managers/DailyQuestManager.cpp"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)

// The kinds of quests: their own files have the members.
#define QUEST_KIND(name, size)                                                                                     \
  class name : public CDailyQuest {                                                                                \
  public:                                                                                                          \
    name(std::string id, int target, bool isLong, std::string descriptionId, bool descriptionUsesValue);           \
    virtual std::string GetDescription(CGameSystemPointers *systems) const;                                        \
    char rest[size - sizeof(CDailyQuest)];                                                                         \
  };
QUEST_KIND(CDailyQuestPopBloon, 0x138)
QUEST_KIND(CDailyQuestSpecialtyBuilding, 0xd0)
QUEST_KIND(CDailyQuestCollectCash, 0xd8)
QUEST_KIND(CDailyQuestBuyAgents, 0xd8)
QUEST_KIND(CDailyQuestSpecialAbility, 0xf0)
QUEST_KIND(CDailyQuestEarnItem, 0xd0)
QUEST_KIND(CDailyQuestTrackCompleted, 0xe0)

class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &n) : amount(n) {}
  unsigned long amount;
};
enum { kSecondsPerDay = 86400, kQuestsAtOnce = 3, kLongQuestPercent = 20 };
static const unsigned long kWaterTower = 1 << 23;

CDailyQuestManager::CDailyQuestManager() : today(0), longCount(0), shortCount(0), changed(false) {
  today = (unsigned long)time(0) / kSecondsPerDay;
  random.seed(today);
}
CDailyQuest *CDailyQuestManager::CreateQuest(std::string type, std::string id, int target, bool isLong,
                                             std::string descriptionId, bool descriptionUsesValue) {
  if (type == "PopBloon") return new CDailyQuestPopBloon(id, target, isLong, descriptionId, descriptionUsesValue);
  if (type == "SpecialityBuilding")
    return new CDailyQuestSpecialtyBuilding(id, target, isLong, descriptionId, descriptionUsesValue);
  if (type == "CollectCash") return new CDailyQuestCollectCash(id, target, isLong, descriptionId, descriptionUsesValue);
  if (type == "BuyAgents") return new CDailyQuestBuyAgents(id, target, isLong, descriptionId, descriptionUsesValue);
  if (type == "SpecialAbility")
    return new CDailyQuestSpecialAbility(id, target, isLong, descriptionId, descriptionUsesValue);
  if (type == "Earn") return new CDailyQuestEarnItem(id, target, isLong, descriptionId, descriptionUsesValue);
  if (type == "TracksCompleted")
    return new CDailyQuestTrackCompleted(id, target, isLong, descriptionId, descriptionUsesValue);
  return 0;
}
void CDailyQuestManager::LoadQuestData() {
  Observe(systems->events);
  quests.clear();
  active.clear();
  longCount = 0;
  shortCount = 0;
  std::string name = "Assets/JSON/Challenges/DailyQuests.json";
  try {
    CJSONWrapper files(systems->files);
    json_spirit::mObject json = files.ReadObject(name);
    json_spirit::mArray all;
    JSON_PropertyReader reader;
    reader.SetObject(json);
    reader.Read(all, "Data");
    for (unsigned i = 0; i < all.size(); ++i) {
      reader.SetArray(all);
      json_spirit::mObject one;
      reader.ReadElement(one, i);
      reader.SetObject(one);
      std::string id;
      std::string type;
      int target = 0;
      bool isLong = false;
      bool descriptionUsesValue = false;
      std::string descriptionId = "";
      reader.Read(id, "_ID");
      reader.Read(type, "Type");
      reader.Read(target, "Target");
      reader.TryRead(isLong, "Long");
      if (reader.TryRead(descriptionId, "DescID")) reader.TryRead(descriptionUsesValue, "DescUseValue");
      CDailyQuest *quest = CreateQuest(type, id, target, isLong, descriptionId, descriptionUsesValue);
      quest->SetSystems(systems);
      json_spirit::mObject reward;
      reader.Read(reward, "Reward");
      quest->ReadReward(reader, reward, systems);
      json_spirit::mObject typeData;
      if (reader.TryRead(typeData, "TypeData")) quest->SetTypeDataFromJSON(reader, typeData, systems);
      if (isLong) {
        longCount++;
      } else {
        shortCount++;
      }
      quests.push_back(quest);
    }
  } catch (const std::exception &e) {
    LOG(0xa2, "%s", e.what());
  }
  PopulateQuestsFromProfile();
}
void CDailyQuestManager::PopulateQuestsFromProfile() {
  int count = 0;
  for (std::vector<CDailyQuest *>::iterator i = quests.begin(); i != quests.end(); ++i) {
    CDailyQuest *quest = *i;
    SQuestProgress *saved = systems->profile->GetQuest(quest->GetId());
    if (!saved) continue;
    int day = saved->startDay;
    if (day > today) {
      CTracking::Get()->Send(CTrackingEvent("questStartedOnFutureDay")
                                 .Add("questID", std::string(quest->GetId().c_str()))
                                 .Add("currentDay", today)
                                 .Add("questDay", day),
                             true, false, 2);
      day = today;
    }
    quest->rewarded = saved->rewarded;
    quest->SetProgress(saved->progress);
    quest->SetStartDay(day);
    if (IsActive(quest)) continue;
    if (count < kQuestsAtOnce) {
      quest->SetStartDay(day);
      quest->active = true;
      quest->CheckDone(systems);
      quest->Subscribe(systems->events);
      active.push_back(quest);
      ++count;
    } else {
      Problem(0, "TOO many quests found in profile data", SOURCE, __PRETTY_FUNCTION__, 0x1cb);
    }
  }
}
void CDailyQuestManager::Refresh(bool fromProfile) {
  today = (unsigned long)time(0) / kSecondsPerDay;
  if (fromProfile) PopulateQuestsFromProfile();
  bool removed = RemoveOldQuests();
  bool started = StartNewQuests();
  systems->profile->Save(systems->files, true, true);
  changed = false;
  if (removed || started) {
    updated = true;
    systems->events->Send(new CDailyQuestsUpdated);
  }
}
bool CDailyQuestManager::RemoveOldQuests() {
  bool any = false;
  for (std::vector<CDailyQuest *>::iterator i = quests.begin(); i != quests.end(); ++i) {
    CDailyQuest *quest = *i;
    if (!quest || !quest->active) continue;
    if (quest->GetDays() + quest->startDay > today) continue;
    if (quest->IsComplete() && !quest->rewarded) continue;
    if (!quest->IsComplete())
      CTracking::Get()->Send(CTrackingEvent("questExpired")
                                 .Add("questID", std::string(quest->GetId().c_str()))
                                 .Add("progress", quest->progress)
                                 .Add("goal", quest->target),
                             true, false, 2);
    systems->profile->RemoveQuest(quest->GetId());
    quest->active = false;
    quest->Unsubscribe(systems->events);
    quest->Reset();
    any = true;
  }
  return any;
}
inline CDailyQuest *CDailyQuestManager::GetQuest(int index, bool isLong) const {
  int n = 0;
  for (std::vector<CDailyQuest *>::const_iterator i = quests.begin(); i != quests.end(); ++i) {
    if ((*i)->IsLong() != isLong) continue;
    if (n == index) return *i;
    ++n;
  }
  return 0;
}
inline bool CDailyQuestManager::IsActive(CDailyQuest *quest) const {
  for (std::list<CDailyQuest *>::const_iterator i = active.begin(); i != active.end(); ++i)
    if (*i == quest) return true;
  return false;
}
inline CDailyQuest *CDailyQuestManager::GetNewQuest(int slot) {
  bool isLong = random() % 100 < kLongQuestPercent;
  int start = today * kQuestsAtOnce + slot;
  int count = isLong ? longCount : shortCount;
  int tries = 0;
  while (true) {
    CDailyQuest *quest = GetQuest((start + tries) % count, isLong);
    if (!IsActive(quest) && (!quest->hasWaterTower || systems->profile->IsTowerUnlocked(kWaterTower))) return quest;
    ++tries;
  }
}
bool CDailyQuestManager::StartNewQuests() {
  bool any = false;
  std::list<CDailyQuest *> old;
  int slot = 0;
  for (std::list<CDailyQuest *>::iterator i = active.begin(); i != active.end(); ++i, ++slot) {
    if ((*i)->active) continue;
    CDailyQuest *quest = GetNewQuest(slot);
    StartQuest(quest);
    active.insert(i, quest);
    old.push_back(*i);
    any = true;
  }
  for (std::list<CDailyQuest *>::iterator i = old.begin(); i != old.end(); ++i) active.remove(*i);
  for (int i = active.size(); i < kQuestsAtOnce; ++i) {
    CDailyQuest *quest = GetNewQuest(i);
    StartQuest(quest);
    active.push_back(quest);
    any = true;
  }
  return any;
}
void CDailyQuestManager::SubscribeToGame(int kind) {
  if (kind != 3)
    for (std::list<CDailyQuest *>::iterator i = active.begin(); i != active.end(); ++i)
      (*i)->SubscribeToGame(systems->events);
}
void CDailyQuestManager::UnsubscribeFromGame() {
  for (std::list<CDailyQuest *>::iterator i = active.begin(); i != active.end(); ++i)
    (*i)->UnsubscribeFromGame(systems->events);
}
void CDailyQuestManager::ResetQuests() {
  for (std::list<CDailyQuest *>::iterator i = active.begin(); i != active.end(); ++i) {
    CDailyQuest *quest = *i;
    quest->active = false;
    quest->Unsubscribe(systems->events);
    quest->Reset();
  }
  active.clear();
}
void CDailyQuestManager::WriteToProfile() {
  systems->profile->ClearQuests();
  for (std::list<CDailyQuest *>::iterator i = active.begin(); i != active.end(); ++i) {
    CDailyQuest *quest = *i;
    systems->profile->SetQuest(quest->GetId(), quest->rewarded, quest->startDay, quest->progress);
  }
}
CDailyQuest *CDailyQuestManager::GetActiveQuest(int index) const {
  if (index < 0 || index > active.size()) return 0;
  for (std::list<CDailyQuest *>::const_iterator i = active.begin(); i != active.end(); ++i)
    if (index-- == 0) return *i;
  return 0;
}
bool CDailyQuestManager::HasUnclaimedReward() const {
  for (std::vector<CDailyQuest *>::const_iterator i = quests.begin(); i != quests.end(); ++i) {
    CDailyQuest *quest = *i;
    if (quest->IsComplete() && !quest->rewarded) return true;
  }
  return false;
}
void CDailyQuestManager::GiveReward(CDailyQuest *quest) {
  if (quest->rewarded) return;
  CGameRewardData reward = quest->reward;
  reward.Give(systems->profile, systems);
  quest->rewarded = true;
  CTracking::Get()->Send(CTrackingEvent("questComplete").Add("questID", std::string(quest->GetId().c_str())), true, false, 2);
  systems->profile->Save(systems->files, true, true);
  changed = false;
  systems->events->Send(new CDailyQuestsUpdated);
  systems->events->Send(new CMonkeyMoneyUpdated(systems->profile->monkeyMoney));
  systems->events->Send(new CDailyQuestRefreshRequest);
}
std::string CDailyQuestManager::GetQuestDisplayName(CDailyQuest *quest) {
  if (!quest) {
    LOG(0x2a1, "Invalid quest passed to GetQuestDisplayName");
    return "";
  }
  std::string key = StringHelper::Format("LOC_DAILYQUEST_NAME_%s", quest->GetId().c_str());
  if (systems->loc->HasText(key)) return systems->loc->GetText(key);
  LOG(0x2ad, "TEXT ID NOT FOUND (%s)!", key.c_str());
  return quest->GetId().c_str();
}
std::string CDailyQuestManager::GetQuestDescription(CDailyQuest *quest) {
  if (!quest) {
    LOG(0x2b7, "Invalid quest passed to GetQuestDescription");
    return "";
  }
  if (quest->descriptionId == "") return quest->GetDescription(systems);
  std::string text = systems->loc->GetText(quest->GetDescriptionId());
  if (quest->descriptionUsesValue) return StringHelper::Format(text, quest->target);
  return text.c_str();
}
std::string CDailyQuestManager::GetTimeText(CDailyQuest *quest) {
  long end = quest->end;
  long now = time(0);
  long left = end - now;
  if (end < now) return systems->loc->GetText("LOC_DAILYQUEST_EXPIRED");
  return systems->loc->FormatTime(left);
}
void CDailyQuestManager::On(CDailyQuestRefreshRequest *event, bool *stop) { Refresh(false); }
