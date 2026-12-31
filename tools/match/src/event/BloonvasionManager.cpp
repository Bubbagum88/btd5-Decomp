// The Bloonvasion event: which day it is, its towers and prizes.
// MATCH 0x405088 _GLOBAL__sub_I_BloonvasionManager.cpp
// MATCH 0x4058bc _ZN19CBloonvasionManagerC2Ev
// MATCH 0x405e74 _ZNSt6__ndk16vectorINS0_I15CGameRewardDataNS_9allocatorIS1_EEEENS2_IS4_EEED2Ev
// MATCH 0x405f54 _ZN19CBloonvasionManager6UpdateEv
// MATCH 0x406728 _ZN19CBloonvasionManager11GiveRewardsENSt6__ndk16vectorI15CGameRewardDataNS0_9allocatorIS2_EEEEll
// MATCH 0x4068c0 _ZN19CBloonvasionManager10GetRewardsENSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE
// MATCH 0x406b38 _ZNSt6__ndk16vectorI15CGameRewardDataNS_9allocatorIS1_EEED2Ev
// MATCH 0x406bbc _ZN19CBloonvasionManager30GetTimeIntoCurrentEventSecondsEv
// MATCH 0x406cd8 _ZNK19CBloonvasionManager10GetEventIdEv
// MATCH 0x406d48 _ZNK19CBloonvasionManager8GetEventEv
// MATCH 0x406dc8 _ZN19CBloonvasionManager7LoadDayEv
// MATCH 0x406de4 _ZN19CBloonvasionManager8SetEventEbPN14CSpecialEvents12SpecialEventE
// MATCH 0x406f54 _ZN19CBloonvasionManager9LoadEventEPKN18CBTD5SpecialEvents16BloonvasionEventE
// MATCH 0x407988 _ZN19CBloonvasionManager25GetRewardDataJSONForEventEPKN18CBTD5SpecialEvents16BloonvasionEventEii
// MATCH 0x407b7c _ZN15CGameRewardDataD2Ev
// MATCH 0x407ba0 _ZN19CBloonvasionManager28GetRewardDataForCurrentEventEi
// MATCH 0x407ca8 _ZN19CBloonvasionManager21GetRewardDataForEventEi
// MATCH 0x407e14 _ZN19CBloonvasionManager31GetAllowedTowersForCurrentEventEi
// MATCH 0x407f40 _ZNSt6__ndk16vectorI15CGameRewardDataNS_9allocatorIS1_EEEC2ERKS4_
// MATCH 0x408098 _ZN19CBloonvasionManager27GetRewardDataJSONFromStringENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x408220 _ZN19CBloonvasionManager12SetupSKUDataEv
// MATCH 0x4085dc _ZN19JSON_PropertyReader12TryReadValueIlEEbRT_RKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x408794 _ZNK19CBloonvasionManager14GetSecondsLeftEv
// MATCH 0x4088b4 _ZNK19CBloonvasionManager19GetSecondsLeftTodayEv
// MATCH 0x4088e4 _ZNK19CBloonvasionManager19GetSecondsToNextTryEv
// MATCH 0x408aa0 _ZNK19CBloonvasionManager15GetTimeLeftTextEv
// MATCH 0x408c9c _ZN12StringHelper6FormatIJiiEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_DpT_
// MATCH 0x408eb4 _ZNK19CBloonvasionManager20GetTimeLeftTodayTextEv
// MATCH 0x4090cc _ZNK19CBloonvasionManager20GetTimeToNextTryTextEv
// MATCH 0x4092c8 _ZNK19CBloonvasionManager16GetPrizeForRoundEi
// MATCH 0x4092f8 _ZN19CBloonvasionManager18CacheCurrentPrizesEv
// MATCH 0x409530 _ZN19CBloonvasionManager10LoadPrizesEv
// MATCH 0x409604 _ZNK14CPlayerProfile20GetBloonvasionPrizesEv
// MATCH 0x40971c _ZN19CBloonvasionManager18GiveCurrentRewardsEv
// MATCH 0x4097d0 _ZN29CBloonvasionEventChangedEventD2Ev
// MATCH 0x409810 _ZN29CBloonvasionEventChangedEventD0Ev
// MATCH 0x409864 _ZN27CBloonvasionDayChangedEventD0Ev
// MATCH 0x409868 _ZNSt6__ndk113__vector_baseI15CGameRewardDataNS_9allocatorIS1_EEED2Ev
// MATCH 0x4098ec _ZNSt6__ndk16vectorI15CGameRewardDataNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x409bcc _ZNSt6__ndk114__split_bufferI15CGameRewardDataRNS_9allocatorIS1_EEED2Ev
// MATCH 0x409c30 _ZNSt6__ndk16vectorINS0_I15CGameRewardDataNS_9allocatorIS1_EEEENS2_IS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// MATCH 0x409e34 _ZNSt6__ndk114__split_bufferINS_6vectorI15CGameRewardDataNS_9allocatorIS2_EEEERNS3_IS5_EEED2Ev
// MATCH 0x409ef4 _ZNSt6__ndk16vectorI15CGameRewardDataNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x40a1cc _ZN5boost15optional_detail13optional_baseINSt6__ndk16vectorINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEENS7_IS9_EEEEE9constructERKSB_
// MATCH 0x40a2e8 _ZN19JSON_PropertyReader9ReadValueIlEEvRT_NSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x40a434 _Z18GetValueFromObjectIlEbPKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEERT_S7_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <algorithm>
#include <ctime>
#define SOURCE "Game/Managers/BloonvasionManager.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "bloonvasion_manager.h"
#include "../ability/colour.h"

extern const char *const kBloonvasionEvent __attribute__((visibility("default")));  // "btd5_bloonvasion"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define PROBLEM(line, text) Problem(0, text, SOURCE, __PRETTY_FUNCTION__, line)

CBloonvasionManager::CBloonvasionManager()
    : systems(0), secondsPerDay(86400), cooldown(7200000), prizesPaid(0), prizesRounds(0), active(false), ready(false),
      dayLoaded(false), eventId(""), day(0) {
  prizeRounds.push_back(5);
  prizeRounds.push_back(10);
  prizeRounds.push_back(15);
  prizeRounds.push_back(20);
  prizeRounds.push_back(25);
  prizeRounds.push_back(35);
  prizeRounds.push_back(50);
}
static inline CSpecialEvents::SpecialEvent *FindEvent(std::string id) { return CSpecialEvents::Get()->FindById(id); }
void CBloonvasionManager::Update() {
  CPlayerProfile *profile = systems->profile;
  if (ready && !prizes.empty() && prizesRounds != 0) {
    profile->bloonvasionPrizes.clear();
    GiveRewards(GetRewards(prizes), prizesPaid, prizesRounds);
    prizes.clear();
    prizesPaid = 0;
    prizesRounds = 0;
  }
  bool playing = systems->screen != 0;
  std::string running = "";
  unsigned long now = ServerClock::Get()->Now();
  CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kBloonvasionEvent, now);
  if (event) running = event->id;
  std::string last = systems->profile->GetBloonvasionEvent();
  bool different = running != last;
  bool changed = false;
  if (!playing && different) {
    systems->profile->ClearBloonvasionEvent();
    if (running != "") systems->profile->SetBloonvasionEvent(running);
    systems->profile->Save(systems->files, true, true);
    changed = true;
    active = false;
  }
  if (event) {
    if (ready && running != "" && !active) {
      SetEvent(true, FindEvent(running));
      active = true;
    }
    int before = day, today = before;
    if (active && dayLoaded) {
      uint64_t number = GetTimeIntoCurrentEventSeconds() / secondsPerDay;
      today = day;
      bool newDay = number != today;
      if (!playing && (newDay || changed)) {
        systems->profile->StartBloonvasionDay();
        today = number;
        day = today;
      }
    }
    if (changed)
      systems->events->Send(new CBloonvasionEventChangedEvent(last, running));
    else if (before != today)
      systems->events->Send(new CBloonvasionDayChangedEvent(before, today));
  } else {
    active = false;
  }
}
void CBloonvasionManager::GiveRewards(std::vector<CGameRewardData> prizes, long before, long now) {
  CPlayerProfile *profile = systems->profile;
  int from = GetPrizeForRound(before);
  int to = GetPrizeForRound(now);
  if (!prizes.empty()) {
    std::vector<CGameRewardData> all = prizes;
    for (int i = from + 1; i <= to; ++i) {
      int index = std::min(i, (int)all.size() - 1);
      if (index >= 0) all[index].Give(profile, systems);
    }
  }
  profile->bloonvasionPaid = profile->bloonvasionRounds;
  profile->Save(systems->files, true, true);
}
std::vector<CGameRewardData> CBloonvasionManager::GetRewards(std::vector<std::string> names) {
  std::vector<CGameRewardData> out;
  JSON_PropertyReader reader;
  for (std::string name : names) {
    json_spirit::mObject json = GetRewardDataJSONFromString(name);
    reader.SetObject(json);
    CGameRewardData reward = CGameRewardData::ReadFromJSON(json, systems, true);
    out.push_back(reward);
  }
  return out;
}
uint64_t CBloonvasionManager::GetTimeIntoCurrentEventSeconds() {
  BloonvasionEvent *event = GetEvent();
  if (!event) {
    PROBLEM(0x1d9, "Bloonvasion event no longer exists!");
    return 0;
  }
  return (ServerClock::Get()->Now() - event->start) / 1000;
}
std::string CBloonvasionManager::GetEventId() const {
  if (eventId == "") return "";
  return eventId;
}
CBloonvasionManager::BloonvasionEvent *CBloonvasionManager::GetEvent() const {
  if (eventId == "") return 0;
  return dynamic_cast<BloonvasionEvent *>(CSpecialEvents::Get()->FindById(eventId));
}
void CBloonvasionManager::LoadDay() {
  day = systems->profile->bloonvasionDay;
  dayLoaded = true;
}
void CBloonvasionManager::SetEvent(bool load, CSpecialEvents::SpecialEvent *event) {
  eventId = event->id;
  if (event && load) {
    BloonvasionEvent *bloonvasion = dynamic_cast<BloonvasionEvent *>(event);
    LoadEvent(bloonvasion);
    unsigned long start = GetEvent()->start;
    unsigned long end = GetEvent()->end;
    if (bloonvasion->days.size() != 0) secondsPerDay = (end - start) / bloonvasion->days.size() / 1000;
  }
}
void CBloonvasionManager::LoadEvent(const BloonvasionEvent *event) {
  rewards.clear();
  JSON_PropertyReader reader;
  for (uint32 i = 0; i < event->days.size(); ++i) {
    std::vector<CGameRewardData> today;
    for (size_t j = 0; event->days[i].rewards.size() > j; ++j) {
      json_spirit::mObject json = GetRewardDataJSONForEvent(event, i, j);
      reader.SetObject(json);
      CGameRewardData reward = CGameRewardData::ReadFromJSON(json, systems, true);
      today.push_back(reward);
    }
    rewards.push_back(today);
  }
}
json_spirit::mObject CBloonvasionManager::GetRewardDataJSONForEvent(const CBTD5SpecialEvents::BloonvasionEvent *event, int32 day,
                                                                    int32 index) {
  json_spirit::mObject out;
  if (event && event->days.size() > day && event->days[day].rewards.size() > index) {
    std::string name = event->days[day].rewards[index];
    JSON_PropertyReader reader;
    reader.SetObject(rewardSelectors);
    if (!reader.TryRead(out, name)) {
      LOG(0x1ae, "GetRewardDataJSONForEvent object not found %s...using default", name.c_str());
      if (!reader.TryRead(out, "default")) PROBLEM(0x1b3, "Default reward data not found for bloonvasion event");
    }
  }
  return out;
}
std::vector<CGameRewardData> CBloonvasionManager::GetRewardDataForCurrentEvent(int32 day) {
  int today = day == -1 ? std::max(this->day, 0) : day;
  if (!GetEvent()) {
    PROBLEM(0x11b, "Bloonvasion event no longer exists!");
    std::vector<CGameRewardData> none;
    none.resize(7);
    return none;
  }
  return GetRewardDataForEvent(today);
}
std::vector<CGameRewardData> CBloonvasionManager::GetRewardDataForEvent(int32 day) {
  if (!GetEvent()) {
    PROBLEM(0x147, "Bloonvasion event no longer exists!");
    std::vector<CGameRewardData> none;
    none.resize(7);
    return none;
  }
  if (day < 0 || day >= rewards.size()) {
    LOG(0x151, "Day index out of bounds (%d).", day);
    std::vector<CGameRewardData> none;
    none.resize(7);
    return none;
  }
  return rewards[day];
}
boost::optional<std::vector<std::string>> CBloonvasionManager::GetAllowedTowersForCurrentEvent(int32 day) {
  int today = day == -1 ? std::max(this->day, 0) : day;
  BloonvasionEvent *event = GetEvent();
  if (event && !event->days.empty()) {
    if (today < 0 || today >= event->days.size()) {
      LOG(0x13a, "Day index out of bounds (%d).", today);
      return event->days[0].allowedTowers;
    }
    return event->days[today].allowedTowers;
  }
  return boost::none;
}
json_spirit::mObject CBloonvasionManager::GetRewardDataJSONFromString(std::string name) {
  json_spirit::mObject out;
  if (!name.empty()) {
    JSON_PropertyReader reader;
    reader.SetObject(rewardSelectors);
    if (!reader.TryRead(out, name)) {
      LOG(0x1c8, "GetRewardDataJSONForEvent object not found %s...using default", name.c_str());
      if (!reader.TryRead(out, "default")) PROBLEM(0x1cd, "Default reward data not found for bloonvasion event");
    }
  }
  return out;
}
void CBloonvasionManager::SetupSKUData() {
  const json_spirit::mValue settings = NKSKUSettings::Get()->GetValue("settings", true);
  if (settings.type() == json_spirit::obj_type) try {
    JSON_PropertyReader reader;
    reader.SetObject(settings.get_obj());
    reader.TryRead(rewardSelectors, "globalRewardSelectors");
    json_spirit::mObject data;
    if (reader.TryRead(data, "bloonvasionData")) {
      reader.SetObject(data);
      reader.TryRead(cooldown, "cooldown_ms");
      reader.TryRead(prizeRounds, "prize_rounds");
    }
  } catch (const JSON_PropertyException &e) {
    LOG(0x187, "JSON Error : CBloonvasionManager : %s", e.what());
  }
  if (rewardSelectors.empty()) {
    LOG(0x18e, "BLOONVASION MANAGER : One of the selectors is empty... events aint gonna work!!!");
    ready = false;
  }
  ready = true;
}
uint64_t CBloonvasionManager::GetSecondsLeft() const {
  BloonvasionEvent *event = GetEvent();
  unsigned long now = ServerClock::Get()->Now();
  if (event && event->end >= now) return (event->end - now) / 1000;
  return 0;
}
int64_t CBloonvasionManager::GetSecondsLeftToday() const {
  int64_t left = GetSecondsLeft();
  if (secondsPerDay > 0) {
    do left -= secondsPerDay; while (left > 0);
    left += secondsPerDay;
  }
  return left;
}
uint64_t CBloonvasionManager::GetSecondsToNextTry() const {
  unsigned long now = ServerClock::Get()->Now();
  unsigned long played = 0;
  if (systems->profile->GetBloonvasionEvent() == eventId) played = systems->profile->bloonvasionPlayed;
  unsigned long next = played + cooldown;
  if (next > now) return (next - now) / 1000;
  return 0;
}
// The same text in each of the three functions: days and hours, hours and minutes, minutes, or seconds.
#define RETURN_TIME_TEXT(time)                                                                              \
  time_t seconds = time;                                                                                    \
  tm *parts = gmtime(&seconds);                                                                             \
  std::string text = "";                                                                                    \
  if (parts->tm_mday > 1)                                                                                   \
    text = StringHelper::Format(systems->loc->GetText(0x16), parts->tm_mday - 1, parts->tm_hour);           \
  else if (parts->tm_hour > 0)                                                                              \
    text = StringHelper::Format(systems->loc->GetText(0x17), parts->tm_hour, parts->tm_min);                \
  else if (parts->tm_min > 0)                                                                               \
    text = StringHelper::Format(systems->loc->GetText(0xe), parts->tm_min);                                 \
  else                                                                                                      \
    text = StringHelper::Format(systems->loc->GetText(0xc), parts->tm_sec);                                 \
  return text
std::string CBloonvasionManager::GetTimeLeftText() const { RETURN_TIME_TEXT(GetSecondsLeft()); }
std::string CBloonvasionManager::GetTimeLeftTodayText() const { RETURN_TIME_TEXT(GetSecondsLeftToday()); }
std::string CBloonvasionManager::GetTimeToNextTryText() const { RETURN_TIME_TEXT(GetSecondsToNextTry()); }
int CBloonvasionManager::GetPrizeForRound(int round) const {
  int prize = -1;
  for (std::vector<int>::const_iterator i = prizeRounds.begin(); i < prizeRounds.end() && *i <= round; ++prize) ++i;
  return prize;
}
void CBloonvasionManager::CacheCurrentPrizes() {
  BloonvasionEvent *event = GetEvent();
  if (!event) {
    PROBLEM(0x27b, "tried to cache prizes without an active event");
    return;
  }
  systems->profile->SetBloonvasionPrizes(event->days[day].rewards);
}
void CBloonvasionManager::LoadPrizes() {
  std::vector<std::string> cached = systems->profile->GetBloonvasionPrizes();
  if (!cached.empty()) {
    prizes = cached;
    prizesPaid = systems->profile->bloonvasionPaid;
    prizesRounds = systems->profile->bloonvasionRounds;
  }
}
void CBloonvasionManager::GiveCurrentRewards() {
  CPlayerProfile *profile = systems->profile;
  GiveRewards(GetRewardDataForCurrentEvent(), profile->bloonvasionPaid, profile->bloonvasionRounds);
}
