// The boss event: which boss, map, health and reward each attack has.
// MATCH 0x40a9dc _GLOBAL__sub_I_BossManager.cpp
// MATCH 0x40b210 _ZN12CBossManagerC2Ev
// NEAR  0x40b290 _ZN12CBossManager6UpdateEv
// MATCH 0x40b784 _ZN12CBossManager10NextAttackEv
// MATCH 0x40b854 _ZN12CBossManager8SetEventEbNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x40b910 _ZN12CBossManager11SetupAttackEPKN18CBTD5SpecialEvents9BossEventE
// MATCH 0x40bb84 _ZNK12CBossManager10GetEventIdEv
// MATCH 0x40bbf4 _ZNK12CBossManager8GetEventEv
// MATCH 0x40c34c _ZN12CBossManager22GetMapDataJSONForEventEPKN18CBTD5SpecialEvents9BossEventE
// MATCH 0x40c4e8 _ZN12CBossManager25GetAttackDataJSONForEventEPKN18CBTD5SpecialEvents9BossEventEi
// MATCH 0x40c698 _ZN12CBossManager25GetRewardDataJSONForEventEPKN18CBTD5SpecialEvents9BossEventEi
// MATCH 0x40c848 _ZN12CBossManager32GetAttackDataForEventAttackIndexEi
// MATCH 0x40c948 _ZN12CBossManager28GetRewardDataForCurrentEventEv
// MATCH 0x40ca9c _ZN12CBossManager32GetRewardDataForEventAttackIndexEi
// MATCH 0x40cc6c _ZN12CBossManager34GetRewardDataForJustCompletedEventEv
// MATCH 0x40ccbc _ZN12CBossManager12OnBossBeatenEv
// MATCH 0x40cd9c _ZNK12CBossManager9IsWaitingEv
// MATCH 0x40ce08 _ZN12CBossManager24GetTextColourForBossTypeEi
// MATCH 0x40cee8 _ZN12CBossManager20GetDefaultTextColourEi
// MATCH 0x40cf00 _ZN12CBossManager23GetTimeIntoCurrentEventEv
// MATCH 0x40cfe0 _ZN12CBossManager12SetupSKUDataEv
// MATCH 0x40d8e4 _ZN17CBossUpdatedEventD0Ev
// MATCH 0x40d8e8 _ZNSt6__ndk16vectorIN12CBossManager14BossAttackDataENS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
// MATCH 0x40dad8 _ZNSt6__ndk114__split_bufferIN12CBossManager14BossAttackDataERNS_9allocatorIS2_EEED2Ev
// MATCH 0x40bc74 _ZN12CBossManager9LoadEventEPKN18CBTD5SpecialEvents9BossEventE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <algorithm>
#include <ctime>
#define SOURCE "Game/Managers/BossManager.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "systems.h"
#include "../ability/colour.h"

extern const char *const kBossEvent __attribute__((visibility("default")));  // "btd5_boss"
unsigned long ReadDifficulty(const std::string &name, int &out);             // 0x45eb6c
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define PROBLEM(line, text) Problem(0, text, SOURCE, __PRETTY_FUNCTION__, line)

CBossManager::CBossManager()
    : systems(0), active(false), oneBoss(true), unusedA(false), unusedB(true), ready(false), eventId(""), map(""), boss(""),
      index(0), unusedD0(0), duration(14400000) {}
inline std::string CBossManager::GetMapNameForAttackIndex(uint32 index) const {
  if (maps.size() == 0) {
    PROBLEM(0x195, "GetMapNameForAttackIndex : NO map data found!");
    return "monkey_lane";
  }
  if (index >= maps.size()) index %= maps.size();
  return maps[(int)index];
}
void CBossManager::Update() {
  if (systems->profile->rank < 25) {
    if (eventId != "") {
      eventId = "";
      index = 0;
      unusedD0 = 0;
      map = "";
      attack.health = 0;
      attack.difficulty = 0;
      attack.level = 1;
      active = false;
    }
    return;
  }
  std::string running = "";
  unsigned long now = ServerClock::Get()->Now();
  CSpecialEvents *events = CSpecialEvents::Get();
  CSpecialEvents::SpecialEvent *event = events->FindRunning(kBossEvent, ServerClock::Get()->Now());
  if (event) running = event->id;
  std::string last = systems->profile->GetBossEvent();
  if (running != last) {
    systems->profile->ClearBossEvent();
    if (running != "") systems->profile->SetBossEvent(running);
    systems->profile->Save(systems->files, true, true);
  }
  if (event) {
    bool over = active && systems->profile->bossStarted && now > systems->profile->nextBossTime + duration;
    if (over) NextAttack();
    if (ready && running != "" && !active) {
      SetEvent(true, running);
      active = true;
    }
  } else {
    active = false;
  }
}
void CBossManager::NextAttack() {
  ++index;
  unusedD0 = 0;
  systems->profile->bossTries = 0;
  systems->profile->bossAttack = index;
  systems->profile->bossStarted = 0;
  systems->events->Send(new CBossUpdatedEvent);
  systems->profile->Save(systems->files, true, true);
  SetupAttack(dynamic_cast<BossEvent *>(CSpecialEvents::Get()->FindById(eventId)));
}
void CBossManager::SetEvent(bool load, std::string id) {
  CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindById(id);
  eventId = event->id;
  bossType = 1;
  map = "none";
  attack.health = 0;
  attack.difficulty = 0;
  attack.level = 1;
  index = systems->profile->bossAttack;
  if (event && load) {
    BossEvent *boss = dynamic_cast<BossEvent *>(event);
    LoadEvent(boss);
    SetupAttack(boss);
  }
}
void CBossManager::SetupAttack(const BossEvent *event) {
  map = GetMapNameForAttackIndex(index);
  boss = event->GetBoss(index);
  bossType = systems->bloonTypes->Find(0, boss);
  attack = GetAttackDataForEventAttackIndex(index);
  if (attack.health == 0) attack.health = GetDefaultHealthForBossType(bossType);
  duration = event->secondsAvailable * 1000;
  if (duration == 0) duration = 14400000;
  oneBoss = event->HasOneBoss();
}
std::string CBossManager::GetEventId() const {
  if (eventId == "") return "";
  return eventId;
}
CBossManager::BossEvent *CBossManager::GetEvent() const {
  if (eventId == "") return 0;
  return dynamic_cast<BossEvent *>(CSpecialEvents::Get()->FindById(eventId));
}
void CBossManager::LoadEvent(const BossEvent *event) {
  maps.clear();
  attacks.clear();
  rewards.clear();
  JSON_PropertyReader reader;
  {
    json_spirit::mArray list = GetMapDataJSONForEvent(event);
    reader.SetArray(list);
    for (size_t i = 0; i < list.size(); ++i) {
      reader.SetArray(list);
      std::string name;
      reader.ReadElement(name, i);
      maps.push_back(name);
    }
  }
  for (size_t i = 0; event->attackData.size() > i; ++i) {
    BossAttackData data;
    json_spirit::mObject json = GetAttackDataJSONForEvent(event, i);
    reader.SetObject(json);
    reader.TryRead(data.health, "bossHealth");
    reader.TryRead(data.level, "bossLevel");
    reader.TryRead(data.additionalRules, "additionalRules");
    std::string difficulty = "";
    reader.TryRead(difficulty, "difficultyStr");
    if (difficulty != "") ReadDifficulty(difficulty, data.difficulty);
    attacks.push_back(data);
  }
  for (size_t i = 0; event->rewardsData.size() > i; ++i) {
    json_spirit::mObject json = GetRewardDataJSONForEvent(event, i);
    reader.SetObject(json);
    CGameRewardData reward = CGameRewardData::ReadFromJSON(json, systems, true);
    rewards.push_back(reward);  }
}
#define READ_FOR_EVENT(type, source, from, line, what)                                             \
  std::string name = source;                                                                       \
  JSON_PropertyReader reader;                                                                      \
  reader.SetObject(from);                                                                          \
  type out;                                                                                        \
  if (!reader.TryRead(out, name)) {                                                                \
    LOG(line, "Get" what "DataJSONForEvent object not found %s...using default", name.c_str());    \
    if (!reader.TryRead(out, "default"))
json_spirit::mArray CBossManager::GetMapDataJSONForEvent(const CBTD5SpecialEvents::BossEvent *event) {
  READ_FOR_EVENT(json_spirit::mArray, event->mapSelection, mapSelectors, 0x260, "Map")
      PROBLEM(0x265, "Default map data not found for boss event");
  }
  return out;
}
json_spirit::mObject CBossManager::GetAttackDataJSONForEvent(const CBTD5SpecialEvents::BossEvent *event, int32 index) {
  READ_FOR_EVENT(json_spirit::mObject, event->attackData[index], attackSelectors, 0x277, "Attack")
      PROBLEM(0x27c, "Default attack data not found for boss event");
  }
  return out;
}
json_spirit::mObject CBossManager::GetRewardDataJSONForEvent(const CBTD5SpecialEvents::BossEvent *event, int32 index) {
  READ_FOR_EVENT(json_spirit::mObject, event->rewardsData[index], rewardSelectors, 0x28d, "Reward")
      PROBLEM(0x292, "Default reward data not found for boss event");
  }
  return out;
}
CBossManager::BossAttackData CBossManager::GetAttackDataForEventAttackIndex(int32 index) {
  BossEvent *event = dynamic_cast<BossEvent *>(CSpecialEvents::Get()->FindById(eventId));
  if (!event) {
    PROBLEM(0x177, "Boss event no longer exists!");
    return BossAttackData();
  }
  if (attacks.size() == 1) return attacks[0];
  if (index >= attacks.size()) {
    if (event->wrapAttackData)
      index %= attacks.size();
    else
      index = attacks.size() - 1;
  }
  return attacks[index];
}
CGameRewardData CBossManager::GetRewardDataForCurrentEvent() {
  CGameRewardData none;
  BossEvent *event = dynamic_cast<BossEvent *>(CSpecialEvents::Get()->FindById(eventId));
  if (!event) {
    PROBLEM(0x13c, "Boss event no longer exists!");
    return none;
  }
  return GetRewardDataForEventAttackIndex(this->index);
}
CGameRewardData CBossManager::GetRewardDataForEventAttackIndex(int32 index) {
  BossEvent *event = dynamic_cast<BossEvent *>(CSpecialEvents::Get()->FindById(eventId));
  if (!event) {
    PROBLEM(0x158, "Boss event no longer exists!");
    return CGameRewardData();
  }
  if (rewards.size() == 1) return rewards[0];
  if (index >= rewards.size()) {
    if (event->wrapRewardsData)
      index %= rewards.size();
    else
      index = rewards.size() - 1;
  }
  return rewards[index];
}
CGameRewardData CBossManager::GetRewardDataForJustCompletedEvent() {
  if (index == 0) {
    PROBLEM(0x148, "Reward data requested for attack that hasnt been completed");
    return CGameRewardData();
  }
  return GetRewardDataForEventAttackIndex(index - 1);
}
void CBossManager::OnBossBeaten() {
  CGameRewardData reward = GetRewardDataForCurrentEvent();
  reward.Give(systems->profile, systems);
  NextAttack();
  unsigned long next = systems->profile->nextBossTime + duration;
  if (next > ServerClock::Get()->Now()) systems->profile->nextBossTime = next;
}
bool CBossManager::IsWaiting() const { 
  unsigned long now = ServerClock::Get()->Now();
  return systems->profile->nextBossTime > now;
 }
float CBossManager::GetDefaultHealthForBossType(int32 type) {
  switch (type) {
  case 0x10000: return 3000;
  case 0x20000: return 2500;
  case 0x40000: return 2500;
  case 0x80000: return 1800;
  }
  LOG(0x1e2, "Invalid boss type passed to GetDefaultHealthForBossType");
  return 1000;
}
CRGBA CBossManager::GetTextColourForBossType(int32 type) {
  switch (type) {
  case 0x10000: return CRGBA(0xaa, 0xf0, 0x16, 0xff);
  case 0x20000: return CRGBA(0xff, 0x69, 0x32, 0xff);
  case 0x40000: return CRGBA(0x2d, 0xd7, 0xff, 0xff);
  case 0x80000: return CRGBA(0xff, 0xe3, 0x76, 0xff);
  }
  LOG(0x1f7, "Invalid boss type passed to GetTextColourForBossType");
  return CRGBA(0xff, 0xff, 0xff, 0xff);
}
CRGBA CBossManager::GetDefaultTextColour(int32) { return CRGBA(0xaa, 0xf0, 0x16, 0xff); }
uint64_t CBossManager::GetTimeIntoCurrentEvent() {
  BossEvent *event = dynamic_cast<BossEvent *>(CSpecialEvents::Get()->FindById(eventId));
  if (!event) {
    PROBLEM(0x21b, "Boss event no longer exists!");
    return 0;
  }
  return (ServerClock::Get()->Now() - event->start) / 1000;
}
void CBossManager::SetupSKUData() {
  const json_spirit::mValue settings = NKSKUSettings::Get()->GetValue("settings", true);
  if (settings.type() == json_spirit::obj_type) try {
    JSON_PropertyReader reader;
    reader.SetObject(settings.get_obj());
    json_spirit::mObject data;
    if (reader.TryRead(data, "bossData")) {
      reader.SetObject(data);
      reader.TryRead(mapSelectors, "mapSelectors");
      reader.TryRead(attackSelectors, "attackSelectors");
      reader.TryRead(rewardSelectors, "rewardSelectors");
    }
  } catch (const JSON_PropertyException &e) {
    LOG(0x241, "JSON Error : CBossManager : %s", e.what());
  }
  if (mapSelectors.empty() || attackSelectors.empty() || rewardSelectors.empty()) {
    LOG(0x248, "BOSS MANAGER : One of the selectors is empty... events aint gonna work!!!");
    ready = false;
  } else {
    ready = true;
  }
}
// Not exact yet: same calls and order, other block layout (1,412 bytes for 1,348).
std::string CBossManager::GetTimeText(bool onlyTime) const {
  BossEvent *event = GetEvent();
  std::string time = "";
  unsigned long before = ServerClock::Get()->Now();
  unsigned long next = systems->profile->nextBossTime;
  unsigned long now = ServerClock::Get()->Now();
  if (next <= before) next += systems->bosses->duration;
  unsigned long left = (next - now) / 1000;
  unsigned long eventLeft = event && event->end >= now ? (event->end - now) / 1000 : 0;
  time_t seconds = left > eventLeft ? eventLeft : left;
  tm *parts = gmtime(&seconds);
  if (parts->tm_mday > 1)
    time = StringHelper::Format(systems->loc->GetText("LOC_TIMEFORMAT_D_H"), parts->tm_mday - 1, parts->tm_hour);
  else if (parts->tm_hour > 0)
    time = StringHelper::Format(systems->loc->GetText("LOC_TIMEFORMAT_H_M"), parts->tm_hour, parts->tm_min);
  else if (parts->tm_min > 0)
    time = StringHelper::Format(systems->loc->GetText("LOC_DURATIONFORMATSHORT_Minutes"), parts->tm_min);
  else
    return systems->loc->GetText("LOC_BOSS_LASTCHANCE");
  if (onlyTime) return time;
  return StringHelper::Format(systems->loc->GetText("LOC_BOSS_ATTACK_TIME_REMAINING"), time.c_str());
}
