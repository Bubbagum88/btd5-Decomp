// CGameRewardData: rewards of quests and missions, how they are given and shown.
// MATCH 0x4ab9e4 _GLOBAL__sub_I_GameRewards.cpp
// MATCH 0x4ac070 _ZN15CGameRewardDataC2Ev
// MATCH 0x4ac09c _ZN15CGameRewardData12ReadFromJSONERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEER19CGameSystemPointersb
// MATCH 0x4aca20 _ZNK15CGameRewardData4GiveEP14CPlayerProfileR19CGameSystemPointers
// MATCH 0x4acc40 _ZN15CGameRewardData21GetProAgentIfUnlockedEmR19CGameSystemPointers
// MATCH 0x4acde4 _ZNK15CGameRewardData7GetTextER19CGameSystemPointersb
// MATCH 0x4ae1c0 _ZN12StringHelper6FormatIjPKcEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_T_T0_
// MATCH 0x4ae3e8 _ZNK15CGameRewardData13GetAgentCountEv
// MATCH 0x4ae464 _ZNK15CGameRewardData13GetTowerCountEv
// MATCH 0x4ae4e0 _ZN15CGameRewardData3AddERKS_
// MATCH 0x4ae984 _ZN15CGameRewardData11CreateIconsER19CGameSystemPointersRKN5boost10shared_ptrI5CFontEEf
// MATCH 0x4b0128 _ZN15CGameRewardData16CreateRewardIconER19CGameSystemPointersN5boost10shared_ptrI5CFontEENSt6__ndk112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEESC_SC_5CRGBAf
// MATCH 0x363b6c _ZN5boost10shared_ptrI5CFontED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "../tower/status_effect.h"
#include "../tower/sprite.h"
#include "../tower/text_object.h"
#include "tower_factory.h"
#include "game_rewards.h"

#define REWARDS_FILE "Game/Objects/Rules/GameRewards.cpp"

struct SLanguage;
class CLoc {
public:
  std::string GetText(const std::string &key, const SLanguage *language = 0);     // 0x7d56e8, in the binary
  std::string GetText(unsigned text, const SLanguage *language = 0);              // 0x7d5b10, in the binary
};
class CPlayerProfile {
public:
  void AddMonkeyMoney(unsigned amount, bool announce);                            // 0x4a5898
  void AddTokens(unsigned amount);                                                // 0x4a5910
  void AddSpecialItem(int item);                                                  // 0x476104
  void AddAgent(unsigned long type);                                              // 0x4778ac
  void StartMoneyBoost(unsigned multiplier, unsigned hours);                      // 0x4a62a4
  bool IsMoneyBoosted();                                                          // 0x4a62e4
  int GetMoneyBoost();                                                            // 0x4a6334
  bool HasBought(const std::string &product) const;                               // 0x476008
  const float &GetTowerXP(const unsigned long &type) const;                       // 0x475828
  char pad0[0x228];
  unsigned long monkeyMoney;                                                      // +0x228
  unsigned long tokens;                                                           // +0x230
};
class CMultipliers {
public:
  static CMultipliers *Get();                                                     // 0x435530
  float Find(int kind) const;                                                     // 0x43594c
  void Refresh();                                                                 // 0x435a70
};
class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &n) : amount(n) {}
  unsigned long amount;                         // +0x8
};
class CTokensUpdated : public IEvent {
public:
  CTokensUpdated(const unsigned long &n) : amount(n) {}
  unsigned long amount;                         // +0x8
};
static CPlayerProfile *Profile(CGameSystemPointers &s) { return (CPlayerProfile *)s.unlocks; }
static CEventManager *Events(CGameSystemPointers &s) { return *(CEventManager **)((char *)&s + 0xc8); }
static CLoc *Loc(CGameSystemPointers &s) { return *(CLoc **)((char *)&s + 0xb8); }

int GetSpecialItem(const std::string &name);                                      // 0x4aafac, -1 if there is none

extern const CRGBA kMoneyColour, kTokenColour, kTowerColour;                      // 0xb851f0, 0xb851ec, 0xb8521c

CGameRewardData::CGameRewardData() : monkeyMoney(0), tokens(0), multiplier(0), multiplierHours(0), specialItem(-1) {}

CGameRewardData CGameRewardData::ReadFromJSON(const json_spirit::mObject &object, CGameSystemPointers &systems, bool doubled) {
  CTowerFactory *factory = systems.towerFactory;
  CGameRewardData reward;
  try {
    JSON_PropertyReader reader;
    reader.SetObject(object);
    {
      int value = 0;
      if (reader.TryRead(value, "MonkeyMoney")) {
        reward.monkeyMoney = value;
        if (doubled && !systems.settings->normalRewards) reward.monkeyMoney *= 2.f;
      } else {
        reward.monkeyMoney = 0;
      }
    }
    {
      int value = 0;
      if (reader.TryRead(value, "Tokens"))
        reward.tokens = value;
      else
        reward.tokens = 0;
    }
    {
      int multiplier = 1;
      int hours = 0;
      reader.TryRead(hours, "MultiplyMonkeyMoney_Hours");
      if (hours > 0) reader.TryRead(multiplier, "MultiplyMonkeyMoney_Multiplier");
      reward.multiplierHours = hours;
      reward.multiplier = multiplier;
    }
    {
      std::string item;
      if (reader.TryRead(item, "SpecialItem"))
        reward.specialItem = GetSpecialItem(item);
      else
        reward.specialItem = -1;
    }
    {
      json_spirit::mArray names;
      if (reader.TryRead(names, "Agents")) {
        for (size_t i = 0; i < names.size(); ++i) {
          reader.SetArray(names);
          std::string name;
          reader.ReadElement(name, i);
          unsigned long type = factory->Find(0, name);
          if (!type) {
            Logger::Get().Log(REWARDS_FILE, __PRETTY_FUNCTION__, 0x7b,
                              "Couldnt find the tower specified when adding reward data: %s", name.c_str());
          } else {
            Towers::iterator old = reward.agents.find(type);
            if (old == reward.agents.end())
              reward.agents[type] = 1;
            else
              old->second++;
          }
        }
        reader.SetObject(object);
      }
    }
    {
      json_spirit::mArray names;
      if (reader.TryRead(names, "Towers")) {
        for (size_t i = 0; i < names.size(); ++i) {
          reader.SetArray(names);
          std::string name;
          reader.ReadElement(name, i);
          unsigned long type = factory->Find(0, name);
          if (!type) {
            Logger::Get().Log(REWARDS_FILE, __PRETTY_FUNCTION__, 0x9d,
                              "Couldnt find the tower specified when adding reward data: %s", name.c_str());
          } else {
            Towers::iterator old = reward.towers.find(type);
            if (old == reward.towers.end())
              reward.towers[type] = 1;
            else
              old->second++;
          }
        }
        reader.SetObject(object);
      }
    }
  } catch (std::exception &e) {
    Logger::Get().Log(REWARDS_FILE, __PRETTY_FUNCTION__, 0xb3, "CGameRewardData : %s", e.what());
  }
  return reward;
}

void CGameRewardData::Give(CPlayerProfile *profile, CGameSystemPointers &systems) const {
  profile->AddMonkeyMoney(monkeyMoney, true);
  profile->AddTokens(tokens);
  if (specialItem != -1) profile->AddSpecialItem(specialItem);
  for (Towers::const_iterator i = agents.begin(); i != agents.end(); ++i) {
    unsigned long type = GetProAgentIfUnlocked(i->first, systems);
    for (unsigned n = 0; n < i->second; ++n) profile->AddAgent(type);
  }
  for (Towers::const_iterator i = towers.begin(); i != towers.end(); ++i) {
    unsigned long type = i->first;
    for (unsigned n = 0; n < i->second; ++n) profile->AddAgent(type);
  }
  if (multiplierHours) {
    Profile(systems)->StartMoneyBoost(multiplier, multiplierHours);
    CMultipliers::Get()->Refresh();
  }
  if (monkeyMoney) Events(systems)->Send(new CMonkeyMoneyUpdated(Profile(systems)->monkeyMoney));
  if (tokens) Events(systems)->Send(new CTokensUpdated(Profile(systems)->tokens));
}

// The Pro version of an agent once the player has the XP for it, or while special event 0x70 is on.
const uint64 CGameRewardData::GetProAgentIfUnlocked(uint64 agent, CGameSystemPointers &systems) {
  unsigned xp = Profile(systems)->GetTowerXP(agent);
  STowerInfo *info = systems.towerFactory->GetInfo(agent);
  if (!info) {
    Problem(false, StringHelper::Format("Couldnt find the tower info for this agent!!! (%d)", agent).c_str(), REWARDS_FILE,
            __PRETTY_FUNCTION__, 0xfc);
    return agent;
  }
  unsigned needed = info->levels[0][0].xp;
  bool everyone = CMultipliers::Get()->Find(0x70) > 0.5f;
  if ((xp >= needed || everyone) && systems.towerFactory->HasPro(agent)) return systems.towerFactory->GetProVersion(agent);
  return agent;
}

std::string CGameRewardData::GetText(CGameSystemPointers &systems, bool byName) const {
  std::string text = "";
  if (monkeyMoney) text += StringHelper::Format("%d %s", monkeyMoney, Loc(systems)->GetText(0x1a2).c_str());
  if (tokens) {
    if (text != "") text += ", ";
    text += StringHelper::Format("%d %s", tokens, Loc(systems)->GetText(0x175).c_str());
  }
  if (agents.size()) {
    if (!byName) {
      if (text != "") text += ", ";
      text += StringHelper::Format("%d %s", GetAgentCount(), Loc(systems)->GetText(0xe2).c_str());
    } else {
      for (Towers::const_iterator i = agents.begin(); i != agents.end(); ++i) {
        unsigned long type = GetProAgentIfUnlocked(i->first, systems);
        std::string name = systems.towerFactory->Name(0, type);
        if (text != "") text += ", ";
        std::string key = "";
        if (i->second == 1)
          key = StringHelper::Format("LOC_%s_TOWER", name.c_str());
        else
          key = StringHelper::Format("LOC_%s_TOWER_PLURAL", name.c_str());
        text += StringHelper::Format("%dx %s", i->second, Loc(systems)->GetText(key.c_str()).c_str());
      }
    }
  }
  if (towers.size()) {
    if (!byName) {
      if (text != "") text += ", ";
      text += StringHelper::Format("%d %s", GetTowerCount(), Loc(systems)->GetText(0xe4).c_str());
    } else {
      for (Towers::const_iterator i = towers.begin(); i != towers.end(); ++i) {
        std::string name = systems.towerFactory->Name(0, i->first);
        if (text != "") text += ", ";
        std::string key = "";
        if (i->second == 1)
          key = StringHelper::Format("LOC_%s_TOWER", name.c_str());
        else
          key = StringHelper::Format("LOC_%s_TOWER_PLURAL", name.c_str());
        text += StringHelper::Format("%dx %s", i->second, Loc(systems)->GetText(key.c_str()).c_str());
      }
    }
  }
  if (multiplier > 1) {
    int days = multiplierHours / 24;
    text += StringHelper::Format(Loc(systems)->GetText(0xb9a).c_str(), days);
  }
  return text;
}

int CGameRewardData::GetAgentCount() const {
  int n = 0;
  for (Towers::const_iterator i = agents.begin(); i != agents.end(); ++i) n += i->second;
  return n;
}

int CGameRewardData::GetTowerCount() const {
  int n = 0;
  for (Towers::const_iterator i = towers.begin(); i != towers.end(); ++i) n += i->second;
  return n;
}

void CGameRewardData::Add(const CGameRewardData &o) {
  monkeyMoney += o.monkeyMoney;
  tokens += o.tokens;
  if (o.multiplier > multiplier) multiplier = o.multiplier;
  multiplierHours += o.multiplierHours;
  for (Towers::const_iterator i = o.agents.begin(); i != o.agents.end(); ++i) {
    if (agents.find(i->first) != agents.end())
      agents[i->first] += i->second;
    else
      agents[i->first] = i->second;
  }
  for (Towers::const_iterator i = o.towers.begin(); i != o.towers.end(); ++i) {
    if (towers.find(i->first) != towers.end())
      towers[i->first] += i->second;
    else
      towers[i->first] = i->second;
  }
}

// A row of icons, 50 apart, around the middle.
CBasePositionableObject *CGameRewardData::CreateIcons(CGameSystemPointers &systems, const boost::shared_ptr<CFont> &font,
                                                      float size) {
  CBasePositionableObject *row = new CBasePositionableObject();
  std::vector<CBasePositionableObject *> icons;
  unsigned money = monkeyMoney;
  if (money) {
    bool subscribed = Profile(systems)->HasBought("btd5monkeymoneybooster_sub");
    bool boosted = Profile(systems)->IsMoneyBoosted();
    if (subscribed || boosted) {
      float by = Profile(systems)->GetMoneyBoost();
      if (subscribed) by *= 1.5f;
      money *= by;
    }
    std::string amount = StringHelper::Format("$%d", money);
    CBasePositionableObject *icon =
        CreateRewardIcon(systems, font, "daily_quests_money", amount.c_str(), "", kMoneyColour, size);
    icon->SetParent(row);
    icons.push_back(icon);
  }
  if (tokens) {
    std::string amount = StringHelper::Format("%d", tokens);
    CBasePositionableObject *icon =
        CreateRewardIcon(systems, font, "daily_quests_tokens", amount.c_str(), "", kTokenColour, size);
    icon->SetParent(row);
    icons.push_back(icon);
  }
  if (agents.size()) {
    for (Towers::iterator i = agents.begin(); i != agents.end(); ++i) {
      std::string name = systems.towerFactory->Name(0, i->first);
      std::string sprite = StringHelper::Format("daily_quests_%s", StringHelper::ToLower(name.c_str()).c_str());
      std::string amount = StringHelper::Format("x%d", i->second);
      CBasePositionableObject *icon = CreateRewardIcon(systems, font, sprite.c_str(), amount.c_str(), "", kTowerColour, size);
      icon->SetParent(row);
      icons.push_back(icon);
    }
  }
  if (towers.size()) {
    for (Towers::iterator i = towers.begin(); i != towers.end(); ++i) {
      std::string name = systems.towerFactory->Name(0, i->first);
      std::string sprite = StringHelper::Format("daily_quests_%s", StringHelper::ToLower(name.c_str()).c_str());
      std::string amount = StringHelper::Format("x%d", i->second);
      CBasePositionableObject *icon = CreateRewardIcon(systems, font, sprite.c_str(), amount.c_str(), "", kTowerColour, size);
      icon->SetParent(row);
      icons.push_back(icon);
    }
  }
  float half = (icons.size() * 50 - 50) / 2;
  for (size_t i = 0; i < icons.size(); ++i) icons[i]->SetX((int)i * 50 - half);
  return row;
}

CBasePositionableObject *CGameRewardData::CreateRewardIcon(CGameSystemPointers &systems, boost::shared_ptr<CFont> font,
                                                           std::string icon, std::string text, std::string prefix,
                                                           CRGBA colour, float size) {
  CBasePositionableObject *all = new CBasePositionableObject();
  CSprite *back = new CSprite(0, 0, systems.textures->GetSpriteInfoPtr("daily_quests", "daily_quests_prize"), false);
  back->SetParent(all);
  back->SetScale(Vec2(size, size));
  SSpriteInfo *info = systems.textures->GetSpriteInfoPtr("quest_icons", icon.c_str());
  if (info) {
    CSprite *sprite = new CSprite(0, 0, info, false);
    sprite->SetParent(back);
  } else {
    Logger::Get().Log(REWARDS_FILE, __PRETTY_FUNCTION__, 0x22f, "Couldnt find the icon for the daily quest reward (%s)!!",
                      icon.c_str());
  }
  if (text != "") {
    if (prefix != "") {
      SSpriteInfo *info = systems.textures->GetSpriteInfoPtr("quest_icons", prefix.c_str());
      if (info) {
        CSprite *sprite = new CSprite(0, 0, info, false);
        sprite->SetParent(back);
      } else {
        Logger::Get().Log(REWARDS_FILE, __PRETTY_FUNCTION__, 0x241,
                          "Couldnt find the icon prefix for the daily quest reward (%s)!!", prefix.c_str());
      }
    }
    CTextObject *label = new CTextObject(Vec2(0, 15), font, text.c_str());
    label->SetParent(all);
    label->SetColour((const CColour &)colour, 0);
  }
  return all;
}
