// What the seasonal events with short cycles (a new map or prize every few hours) share.
// MATCH 0x7083c0 _ZN23SpecialTimedEventHelper14GetSecondsLeftEPKN14CSpecialEvents12SpecialEventE
// MATCH 0x708470 _ZN23SpecialTimedEventHelper21GetSecondsLeftInCycleEPKN14CSpecialEvents12SpecialEventEf
// MATCH 0x70856c _ZN23SpecialTimedEventHelper8GetCycleEPKN14CSpecialEvents12SpecialEventEf
// MATCH 0x708628 _ZN23SpecialTimedEventHelper11GetTimeTextEmP19CGameSystemPointers
// MATCH 0x708810 _ZN23SpecialTimedEventHelper18SetupRewardsHelperEP23CBasePositionableObjectffP19CGameSystemPointersNSt6__ndk16vectorI15CGameRewardDataNS4_9allocatorIS6_EEEE
// MATCH 0x7094a8 _ZN23SpecialTimedEventHelper14AddRewardIconsERK15CGameRewardDataP23CBasePositionableObjectP19CGameSystemPointers
// MATCH 0x709e30 _ZN23SpecialTimedEventHelper8MakeItemENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_fiS6_12SFloatColouribP19CGameSystemPointers
// MATCH 0x70a0c4 _ZN23SpecialTimedEventHelper13AddTrackListsERNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS0_6vectorIS7_NS5_IS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SA_EEEEEEP19CGameSystemPointers
// MATCH 0x70aa1c _ZN23SpecialTimedEventHelper26PopulateCycleRewardsHelperEPKN14CSpecialEvents12SpecialEventERNSt6__ndk16vectorINS4_12basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEENS9_ISB_EEEESB_jjP19CGameSystemPointersRNS5_ISD_NS9_ISD_EEEERNS4_3mapIi15CGameRewardDataNS4_4lessIiEENS9_INS4_4pairIKiSL_EEEEEENSK_ISB_N11json_spirit10Value_implINSU_10Config_mapISB_EEEENSM_ISB_EENS9_INSO_IKSB_SY_EEEEEE
// MATCH 0x70bf30 _ZN23SpecialTimedEventHelper25GetRewardDataJSONForEventEPKN14CSpecialEvents12SpecialEventEiiRNSt6__ndk16vectorINS5_INS4_12basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEENS9_ISB_EEEENS9_ISD_EEEENS4_3mapISB_N11json_spirit10Value_implINSI_10Config_mapISB_EEEENS4_4lessISB_EENS9_INS4_4pairIKSB_SM_EEEEEE
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include <boost/random/mersenne_twister.hpp>
#include "main_menu.h"
#include "json_wrapper.h"

#define HELPER_FILE "Game/Utilities/SpecialTimedEventHelper.cpp"
#define PROBLEM(line, text) Problem(0, text, HELPER_FILE, __PRETTY_FUNCTION__, line)
#define LOG(line, ...) Logger::Get().Log(HELPER_FILE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
typedef float f32;
typedef int int32;

class CRewardItem : public CBasePositionableObject {  // a picture with a number
public:
  CRewardItem(CGameSystemPointers *systems, CSprite *picture, boost::shared_ptr<CFont> font, SFloatColour colour, int count,
              const std::string &format, void *unknown, int place, bool unknown2);  // 0x5107d4
  int padc8[(0x120 - 0xc8) / 4];
};
unsigned Hash(const char *text);                                                                  // 0x83d450
class CRandomNumberGenerator {                                                                    // in the binary
public:
  CRandomNumberGenerator(unsigned seed);                                                          // 0x8259ec
  virtual ~CRandomNumberGenerator();                                                              // 0x825b28
  unsigned Next();                                                                                // 0x825b30
  boost::random::mt11213b engine;                                                                 // +0x8
  unsigned seed, count;                                                                           // +0x590
};
inline SFloatColour ToFloat(const CColour &c) {
  SFloatColour f = {c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f};
  return f;
}

// SpecialTimedEventHelper and the names of the methods marked so are in the binary, the others are ours.
namespace SpecialTimedEventHelper {
  unsigned long GetSecondsLeft(const CSpecialEvents::SpecialEvent *event);
  unsigned long GetSecondsLeftInCycle(const CSpecialEvents::SpecialEvent *event, float hours);
  int GetCycle(const CSpecialEvents::SpecialEvent *event, float hours);
  std::string GetTimeText(unsigned long seconds, CGameSystemPointers *systems);
  void SetupRewardsHelper(CBasePositionableObject *parent, f32 width, f32 height, CGameSystemPointers *const systems,
                                 std::vector<CGameRewardData> rewards);                           // in the binary
  void AddRewardIcons(const CGameRewardData &reward, CBasePositionableObject *parent, CGameSystemPointers *const systems);  // in the binary
  CRewardItem *MakeItem(std::string sheet, std::string name, float scale, int count, std::string format, SFloatColour colour, int place, bool unknown, CGameSystemPointers *systems);
  void AddTrackLists(std::map<std::string, std::vector<std::string>> &lists, CGameSystemPointers *systems);
  void PopulateCycleRewardsHelper(const CSpecialEvents::SpecialEvent *event, std::vector<std::string> &pool, std::string none,
                                         uint32 cycles, uint32 amount, CGameSystemPointers *const systems,
                                         std::vector<std::vector<std::string>> &names, std::map<int32, CGameRewardData> &rewards,
                                         json_spirit::mObject selectors);                         // in the binary
  json_spirit::mObject GetRewardDataJSONForEvent(const CSpecialEvents::SpecialEvent *event, int32 cycle, int32 at,
                                                        std::vector<std::vector<std::string>> &names,
                                                        json_spirit::mObject selectors);          // in the binary
}

unsigned long SpecialTimedEventHelper::GetSecondsLeft(const CSpecialEvents::SpecialEvent *event) {
  unsigned long now = CServerTime::Get()->Now();
  if (event && now <= event->end) return (event->end - now) / 1000;
  return 0;
}
// `hours` is the length of a cycle.
unsigned long SpecialTimedEventHelper::GetSecondsLeftInCycle(const CSpecialEvents::SpecialEvent *event, float hours) {
  unsigned long now = CServerTime::Get()->Now();
  if (event) {
    unsigned long length = hours * 60.0 * 60.0 * 1000.0;
    unsigned cycle = (now - event->start) / length;
    unsigned long next = event->start + (cycle + 1) * length;
    if (now <= next) return (next - now) / 1000;
  }
  return 0;
}
int SpecialTimedEventHelper::GetCycle(const CSpecialEvents::SpecialEvent *event, float hours) {
  unsigned long now = CServerTime::Get()->Now();
  if (event) {
    unsigned long length = hours * 60.0 * 60.0 * 1000.0;
    return (now - event->start) / length;
  }
  return -1;
}
// The two largest units: days and hours, hours and minutes, minutes, seconds.
std::string SpecialTimedEventHelper::GetTimeText(unsigned long seconds, CGameSystemPointers *systems) {
  time_t left = seconds;
  tm *time = gmtime(&left);
  std::string text = "";
  if (time->tm_mday > 1) {
    text = StringHelper::Format(systems->loc->GetText(0x16, 0), time->tm_mday - 1, time->tm_hour);
  } else if (time->tm_hour > 0) {
    text = StringHelper::Format(systems->loc->GetText(0x17, 0), time->tm_hour, time->tm_min);
  } else if (time->tm_min > 0) {
    text = StringHelper::Format(systems->loc->GetText(0xe, 0), time->tm_min);
  } else {
    text = StringHelper::Format(systems->loc->GetText(0xc, 0), time->tm_sec);
  }
  return text;
}

// Shows the sum of the rewards on a panel of that size, each kind with its own icon.
void SpecialTimedEventHelper::SetupRewardsHelper(CBasePositionableObject *parent, f32 width, f32 height,
                                                 CGameSystemPointers *const systems, std::vector<CGameRewardData> rewards) {
  boost::shared_ptr<CFont> font = systems->fonts->Get("oetztype_16_black_stroke");
  if (!font) {
    PROBLEM(99, "oetztype_16_black_stroke font not found in mix n match NK");
    font = systems->fonts->Get("oetztype_20_black_stroke");
  }
  CBasePositionableObject *icons = new CBasePositionableObject;
  icons->SetPosition(Vec2(width / 8 - width / 2 + width / 32, height * 5 * 0.125));
  icons->SetParent(parent);
  CTextObject *label = new CTextObject(Vec2(0, 0), font, systems->loc->GetText(0xc9f, 0));
  label->SetPosition(Vec2(width / 4 - width, height * 5 * 0.125));
  label->SetWidth(width / 2 - width / 8);
  label->SetParent(parent);
  CGameRewardData all;
  for (int i = 0; i < rewards.size(); i++) {
    if (i == 0)
      all = rewards[i];
    else
      all.Add(rewards[i]);
  }
  std::vector<CGameRewardData> parts;
  if (all.monkeyMoney != 0) {
    CGameRewardData part;
    part.monkeyMoney = all.monkeyMoney;
    parts.push_back(part);
  }
  if (all.tokens != 0) {
    CGameRewardData part;
    part.tokens = all.tokens;
    parts.push_back(part);
  }
  if (all.GetAgentCount() > 0) {
    for (CGameRewardData::Counts::iterator i = all.agents.begin(); i != all.agents.end(); ++i) {
      CGameRewardData part;
      part.agents[i->first] = i->second;
      parts.push_back(part);
    }
  }
  if (all.GetTowerCount() > 0) {
    for (CGameRewardData::Counts::iterator i = all.towers.begin(); i != all.towers.end(); ++i) {
      CGameRewardData part;
      part.towers[i->first] = i->second;
      parts.push_back(part);
    }
  }
  for (uint32 i = 0; i < parts.size(); i++) {
    CBasePositionableObject *icon = new CBasePositionableObject;
    icon->SetPosition(Vec2(width / 2 * i, 6));
    icon->SetParent(icons);
    const CGameRewardData &part = parts[i];
    AddRewardIcons(part, icon, systems);
  }
}
void SpecialTimedEventHelper::AddRewardIcons(const CGameRewardData &reward, CBasePositionableObject *parent,
                                             CGameSystemPointers *const systems) {
  unsigned money = reward.monkeyMoney;
  if (money != 0) {
    float factor = CMultipliers::Get()->Find(0x65);
    CRewardItem *item = MakeItem("prize_sheet", "prize_money", 1.67f, factor * money, "$%d", ToFloat(CColour::kMoney), 1, false, systems);
    item->SetParent(parent);
  }
  if (reward.tokens != 0) {
    CRewardItem *item = MakeItem("prize_sheet", "prize_token", 1.67f, reward.tokens, "%d", ToFloat(CColour::kLabel), 1, false, systems);
    item->SetParent(parent);
  }
  for (CGameRewardData::Counts::const_iterator i = reward.agents.begin(); i != reward.agents.end(); ++i) {
    unsigned long type = CGameRewardData::GetProAgentIfUnlocked(i->first, *systems);
    CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(type);
    if (info) {
      int count = i->second;
      std::string icon = info->avatar;
      if (icon == "") {
        LOG(0xd7, "NO ICON FOUND FOR AGENT %s", icon.c_str());
      } else {
        CRewardItem *item = MakeItem("special_agent_hut_avatars_icons", icon, 1, count, "x%d", ToFloat(CColour::kWhite), 1, false, systems);
        item->SetParent(parent);
      }
    }
  }
  for (CGameRewardData::Counts::const_iterator i = reward.towers.begin(); i != reward.towers.end(); ++i) {
    unsigned long type = i->first;
    CTowerFactory::Info *info = systems->towerFactory->GetInfoByType(type);
    if (info) {
      int count = i->second;
      std::string icon = systems->towerFactory->names.Name(0, type) + "_avatar";
      if (icon == "") {
        LOG(0xeb, "NO ICON FOUND FOR TOWER %s", icon.c_str());
      } else {
        CRewardItem *item = MakeItem("basic_avatars", icon, 1, count, "x%d", ToFloat(CColour::kWhite), 1, false, systems);
        item->SetParent(parent);
      }
    }
  }
}
CRewardItem *SpecialTimedEventHelper::MakeItem(std::string sheet, std::string name, float scale, int count,
                                               std::string format, SFloatColour colour, int place, bool unknown, CGameSystemPointers *systems) {
  boost::shared_ptr<CFont> font = systems->fonts->Get("oetztype_22_black_stroke");
  SSpriteInfo *info = systems->textures->GetSpriteInfoPtr(sheet, name);
  CSprite *picture = new CSprite(Vec2(0, 0), info, false);
  CRewardItem *item = new CRewardItem(systems, picture, font, colour, count, format, 0, place, unknown);
  float x = picture->scale.x * scale, y = picture->scale.y * scale;
  picture->SetScale(x, y);
  return item;
}

// Names of all maps and of those of each difficulty.
void SpecialTimedEventHelper::AddTrackLists(std::map<std::string, std::vector<std::string>> &lists, CGameSystemPointers *systems) {
  CJSONWrapper files(systems->files);
  std::string file = "tracklist.json";
  json_spirit::mObject json = files.ReadObject("Assets/JSON/" + file);
  JSON_PropertyReader reader;
  reader.SetObject(json);
  json_spirit::mArray tracks;
  reader.Read(tracks, "Tracks");
  for (size_t i = 0; i < tracks.size(); i++) {
    reader.SetArray(tracks);
    json_spirit::mArray track;
    reader.ReadElement(track, i);
    reader.SetArray(track);
    int difficulty;
    std::string name;
    reader.ReadElementValue(difficulty, 0);
    reader.ReadElementValue(name, 1);
    lists["*all_maps"].push_back(name);
    switch (difficulty) {
      case 0: lists["*all_beginner"].push_back(name); break;
      case 1: lists["*all_intermediate"].push_back(name); break;
      case 2: lists["*all_advanced"].push_back(name); break;
      case 3: lists["*all_expert"].push_back(name); break;
      case 4: lists["*all_extreme"].push_back(name); break;
    }
  }
}

// Picks `amount` names from the pool for each cycle, at random but the same on every device, and adds up what they stand for.
void SpecialTimedEventHelper::PopulateCycleRewardsHelper(const CSpecialEvents::SpecialEvent *event, std::vector<std::string> &pool,
                                                         std::string none, uint32 cycles, uint32 amount,
                                                         CGameSystemPointers *const systems,
                                                         std::vector<std::vector<std::string>> &names,
                                                         std::map<int32, CGameRewardData> &rewards, json_spirit::mObject selectors) {
  if (pool.size() == 0) {
    PROBLEM(0x137, "Reward pool empty, cannot pick a random reward. Mix n match");
    pool.push_back(none);
  }
  for (uint32 i = 0; i < cycles; i++) {
    std::vector<std::string> picked;
    for (uint32 j = 0; j < amount; j++) {
      unsigned hash = Hash(event->id.c_str());
      unsigned start = event->start;
      CRandomNumberGenerator random((i + 1) * 10 + (j + 1) + hash + start);
      picked.push_back(pool[random.Next() % pool.size()]);
    }
    names.push_back(picked);
  }
  if (names.size() == 0) {
    PROBLEM(0x14b, "Reward string pool empty after setup, cannot pick a random reward. Mix n match");
    for (uint32 i = 0; i < cycles; i++) {
      std::vector<std::string> picked;
      for (uint32 j = 0; j < amount; j++) picked.push_back(none);
      names.push_back(picked);
    }
  }
  JSON_PropertyReader reader;
  for (uint32 i = 0; i < names.size(); i++) {
    CGameRewardData all;
    for (int j = 0; j < names[i].size(); j++) {
      json_spirit::mObject json = GetRewardDataJSONForEvent(event, i, j, names, selectors);
      reader.SetObject(json);
      if (j == 0) {
        all = CGameRewardData::ReadFromJSON(json, *systems, true);
      } else {
        CGameRewardData more = CGameRewardData::ReadFromJSON(json, *systems, true);
        all.Add(more);
      }
    }
    rewards[i] = all;
  }
}
json_spirit::mObject SpecialTimedEventHelper::GetRewardDataJSONForEvent(const CSpecialEvents::SpecialEvent *event, int32 cycle, int32 at,
                                                                        std::vector<std::vector<std::string>> &names,
                                                                        json_spirit::mObject selectors) {
  json_spirit::mObject out;
  if (event && cycle < names.size() && !names.empty() && !names[cycle].empty() && at < names[cycle].size()) {
    std::string name = names[cycle][at];
    JSON_PropertyReader reader;
    reader.SetObject(selectors);
    if (!reader.TryRead(out, name)) {
      LOG(0x18c, "GetRewardDataJSONForEvent object not found %s...using default", name.c_str());
      if (!reader.TryRead(out, "default")) PROBLEM(0x191, "Default reward data not found for event");
    }
  }
  return out;
}
