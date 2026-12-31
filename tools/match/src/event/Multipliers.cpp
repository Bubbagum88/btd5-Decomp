// The running events that change prices and rewards, and the promotions in the menu. See "Event multipliers" in btd5/docs/loaders.md.
// MATCH 0x434be0 _GLOBAL__sub_I_Multipliers.cpp
// MATCH 0x435530 _ZN12CMultipliers3GetEv
// MATCH 0x43558c _ZN12CMultipliersC2Ev
// MATCH 0x435644 _ZN12CMultipliers9ParseTypeENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x43594c _ZN12CMultipliers4FindEi
// MATCH 0x435a28 _ZN12CMultipliers4InitEP19CGameSystemPointersRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE
// MATCH 0x435a70 _ZN12CMultipliers7RefreshEv
// MATCH 0x435c78 _ZN12CMultipliers5ClearEv
// MATCH 0x435d6c _ZN12CMultipliers3SetENS_5EntryEi
// MATCH 0x43602c _ZN12CMultipliers5EntryC2ERKS0_
// MATCH 0x4361c4 _ZN12CMultipliers5EntryD2Ev
// MATCH 0x436284 _ZN12CMultipliers6UpdateEv
// MATCH 0x43745c _ZN12CMultipliers8AddEventEN14CSpecialEvents12SpecialEventE
// MATCH 0x437ea8 _ZN14CSpecialEvents12SpecialEventC2ERKS0_
// MATCH 0x43809c _ZN12CMultipliers8GetEntryEi
// MATCH 0x4380e4 _ZN12CMultipliers6RemoveEi
// MATCH 0x4381f4 _ZN12CMultipliers10GetButtonsEv
// MATCH 0x438438 _ZN20CSpecialsLoadedEventD0Ev
// MATCH 0x43843c _ZNSt6__ndk16__treeINS_12__value_typeIiN12CMultipliers5EntryEEENS_19__map_value_compareIiS4_NS_4lessIiEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x438480 _ZNSt6__ndk16__treeINS_12__value_typeIiN12CMultipliers5EntryEEENS_19__map_value_compareIiS4_NS_4lessIiEELb1EEENS_9allocatorIS4_EEE16__construct_nodeIJRKNS_21piecewise_construct_tENS_5tupleIJRKiEEENSG_IJEEEEEENS_10unique_ptrINS_11__tree_nodeIS4_PvEENS_22__tree_node_destructorINS9_ISO_EEEEEEDpOT_
// MATCH 0x438550 _ZNSt6__ndk110unique_ptrINS_11__tree_nodeINS_12__value_typeIiN12CMultipliers5EntryEEEPvEENS_22__tree_node_destructorINS_9allocatorIS7_EEEEED2Ev
// MATCH 0x438584 _ZNSt6__ndk16__treeINS_12__value_typeIiN12CMultipliers5EntryEEENS_19__map_value_compareIiS4_NS_4lessIiEELb1EEENS_9allocatorIS4_EEE16__construct_nodeIJNS_4pairIiS3_EEEEENS_10unique_ptrINS_11__tree_nodeIS4_PvEENS_22__tree_node_destructorINS9_ISI_EEEEEEDpOT_
#include "../constants/social_urls.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <boost/thread/mutex.hpp>
#include <map>
#include <string>
#include <vector>
#include "multipliers.h"

CMultipliers *CMultipliers::s_instance;
CMultipliers *CMultipliers::Get() {
  if (!s_instance) s_instance = new CMultipliers;
  return s_instance;
}
CMultipliers::CMultipliers() : systems(0), files(0), events(0) {
  refreshed = ready = false;
}
int CMultipliers::ParseType(std::string type) {
  if (type == "MonkeyMoneyModify") return kMonkeyMoney;
  if (type == "TokensModify") return kTokens;
  if (type == "ProAgent") return kProAgent;
  if (type == "IAPSale") return kSale;
  if (type == "PromoSAS4") return kPromoSAS4;
  if (type == "PromoBFTG") return kPromoBFTG;
  if (type == "PromoBMC") return kPromoBMC;
  if (type == "PromoBMCMenu") return kPromoBMCMenu;
  if (type == "PromoLGR") return kPromoLGR;
  if (type == "PromoBattles") return kPromoBattles;
  if (type == "PromoBTD6") return kPromoBTD6;
  if (type == "PreferredMonkey") return kPreferredMonkey;
  if (type == "TheCrucible") return kTheCrucible;
  if (type == "MixNMatch") return kMixNMatch;
  if (type == "MonkeyTeam") return kMonkeyTeam;
  return 0;
}
float CMultipliers::Find(int kind) {
  boost::mutex::scoped_lock lock(mutex);
  std::map<int, Entry>::iterator i = entries.find(kind);
  if (i != entries.end()) return i->second.modifier;
  switch (kind) {
  case kPromoSAS4: case kPromoBFTG: case kPromoBMC: case kPromoBMCMenu: case kPromoLGR: case kPromoBattles: case kPromoBTD6:
  case kPreferredMonkey: case kMonkeyTeam: case kTheCrucible: case kMixNMatch: case kProAgent: case kSale:
    return 0;
  }
  return 1;
}
void CMultipliers::Init(CGameSystemPointers *newSystems, const std::string &newName) {
  systems = newSystems;
  files = systems->files;
  events = systems->events;
  name = newName;
  version = systems->app->version;
  ready = true;
}
void CMultipliers::Refresh() {
  if (refreshed) return;
  refreshed = true;
  Clear();
  if (!CSkuSettings::Get()->IsReady() && systems->app->IsOnline()) CSkuSettings::Get()->Load(false);
  bool bought = systems->profile->HasBought("btd5monkeymoneybooster_sub");
  bool boosted = systems->profile->IsMoneyBoosted();
  if (bought || boosted) {
    float boost = systems->profile->GetMoneyBoost();
    if (bought) boost *= 1.5f;
    Entry entry;
    entry.kind = kMonkeyMoney;
    entry.icon = "mm_multiplier_icon.json";
    entry.modifier = boost;
    Set(entry, entry.kind);
  }
}
void CMultipliers::Clear() {
  boost::mutex::scoped_lock lock(mutex);
  for (std::map<int, Entry>::iterator i = entries.begin(); i != entries.end();) i = entries.erase(i);
}
void CMultipliers::Set(Entry entry, int kind) {
  boost::mutex::scoped_lock lock(mutex);
  if (entries.find(kind) != entries.end()) entries[kind] = entry;
  else entries.insert(std::pair<int, Entry>(kind, entry));
}
void CMultipliers::Update() {
  if (!ready) return;
  uint64 now = ServerClock::Get()->Now();
  if (CSpecialEvents::Get()->IsRunning(kPromoEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kPromoEvent, now);
    AddEvent(*event);
  }
  if (CSpecialEvents::Get()->IsRunning(kMoneyEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kMoneyEvent, now);
    AddEvent(*event);
  }
  if (CSpecialEvents::Get()->IsRunning(kTokensEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kTokensEvent, now);
    AddEvent(*event);
  }
  if (CSpecialEvents::Get()->IsRunning(kProAgentEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kProAgentEvent, now);
    AddEvent(*event);
  }
  if (CSpecialEvents::Get()->IsRunning(kSaleEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kSaleEvent, now);
    AddEvent(*event);
    // No sale for who has one of its upgrades already.
    if (Entry *sale = Get()->GetEntry(kSale)) {
      bool owned = false;
      {
        std::vector<std::string> ids = sale->ids;
        for (std::vector<std::string>::iterator i = ids.begin(); i != ids.end(); ++i) {
          if (systems->premiumUpgrades->HasInfo(*i)) {
            owned = true;
            break;
          }
        }
      }
      if (owned && !systems->store->unknown2c) Remove(kSale);
    }
  }
  if (CSpecialEvents::Get()->IsRunning(kPreferredMonkeySkinEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kPreferredMonkeySkinEvent, now);
    AddEvent(*event);
  } else if (CSpecialEvents::Get()->IsRunning(kPreferredMonkeyEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kPreferredMonkeyEvent, now);
    AddEvent(*event);
  }
  if (CSpecialEvents::Get()->IsRunning(kMonkeyTeamEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kMonkeyTeamEvent, now);
    AddEvent(*event);
  }
  if (CSpecialEvents::Get()->IsRunning(kTheCrucibleEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kTheCrucibleEvent, now);
    AddEvent(*event);
  }
  if (CSpecialEvents::Get()->IsRunning(kMixNMatchEvent, now)) {
    CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kMixNMatchEvent, now);
    AddEvent(*event);
  }
  refreshed = false;
  events->Post(new CSpecialsLoadedEvent);
}
void CMultipliers::AddEvent(CSpecialEvents::SpecialEvent event) {
  json_spirit::mObject data = event.metadata;
  try {
    JSON_PropertyReader reader;
    reader.SetObject(data);
    Entry entry;
    reader.TryRead(entry.uid, "UID");
    reader.TryRead(entry.modifier, "Modifier");
    std::string type;
    reader.TryRead(type, "type");
    entry.kind = ParseType(type);
    if (!HasOwnButton(entry)) reader.TryRead(entry.text, "Text");
    if (entry.kind == kMonkeyMoney) {
      float now = Find(kMonkeyMoney);
      if (now > 1) entry.modifier *= now;
    }
    json_spirit::mObject ids;
    if (reader.TryRead(ids, "ids")) {
      reader.SetObject(ids);
      for (json_spirit::mObject::iterator i = ids.begin(); i != ids.end(); ++i) {
        std::string id = i->first;
        bool on = false;
        if (reader.TryRead(on, id)) {
          if (on) entry.ids.push_back(id);
        }
      }
      reader.SetObject(data);
    }
    switch (entry.kind) {
    case 0:
      return;
    case kMonkeyMoney:
      entry.icon = "mm_multiplier_icon.json";
      break;
    case kTokens:
      entry.icon = "token_multiplier_icon.json";
      break;
    case kProAgent:
      entry.icon = "pro_agents_icon_large";
      break;
    case kSale:
      entry.icon = "sale_icon";
      break;
    case kPreferredMonkey:
      entry.icon = "preferred_monkey_icon";
      entry.text = "LOC_PREFERREDMONKEY";
      entry.colour = kPreferredMonkeyColour;
      entry.hasTimer = true;
      entry.end = event.end;
      break;
    case kMonkeyTeam:
      entry.icon = "challenge_monkey_icon";
      entry.text = "LOC_MONKEYTEAM";
      entry.colour = kPreferredMonkeyColour;
      entry.hasTimer = true;
      entry.end = event.end;
      break;
    case kTheCrucible:
      entry.icon = "the_crucible_icon.json";
      entry.text = "LOC_NULL";
      entry.colour = kItemColour;
      entry.hasTimer = true;
      entry.end = event.end;
      break;
    case kMixNMatch:
      entry.icon = "mix_n_match_icon.json";
      entry.text = "LOC_NULL";
      if (CSpecialEvents::Get()->IsRunning(kMixNMatchEvent, ServerClock::Get()->Now())) {
        if (CSpecialEvents::SpecialEvent *running = CSpecialEvents::Get()->FindRunning(kMixNMatchEvent, ServerClock::Get()->Now())) {
          CBTD5SpecialEvents::MixNMatchEvent *mix = dynamic_cast<CBTD5SpecialEvents::MixNMatchEvent *>(running);
          if (mix->halloween) {
            entry.icon = "trick_or_treat_icon.json";
            entry.text = "LOC_NULL";
          } else if (mix->christmas) {
            entry.icon = "stocking_fillers_icon.json";
            entry.text = "LOC_NULL";
          }
        }
      }
      entry.hasTimer = true;
      entry.end = event.end;
      break;
    case kPromoBMCMenu:
      entry.icon = "monkey_city_icon.json";
      entry.text = "LOC_GUI_Free1";
      break;
    case kPromoBTD6:
      entry.icon = "btd6_icon_iphone.json";
      entry.colour = CRGBA(0, 0, 0, 0);
      entry.hasTimer = true;
      break;
    }
    Set(entry, entry.kind);
  } catch (JSON_PropertyException &) {
  }
}
CMultipliers::Entry *CMultipliers::GetEntry(int kind) {
  std::map<int, Entry>::iterator i = entries.find(kind);
  if (i == entries.end()) return 0;
  return &i->second;
}
void CMultipliers::Remove(int kind) {
  boost::mutex::scoped_lock lock(mutex);
  std::map<int, Entry>::iterator i = entries.find(kind);
  if (i != entries.end()) entries.erase(i);
}
std::vector<CMultipliers::Entry *> CMultipliers::GetButtons() {
  boost::mutex::scoped_lock lock(mutex);
  std::vector<Entry *> all;
  for (std::map<int, Entry>::iterator i = entries.begin(); i != entries.end(); ++i)
    if (HasOwnButton(i->second)) all.push_back(&i->second);
  return all;
}
