// The Monkey Team event: its map and towers by time.
// MATCH 0x41ec98 _GLOBAL__sub_I_MonkeyTeamManager.cpp
// MATCH 0x41f5f0 _ZN18CMonkeyTeamManagerC2Ev
// MATCH 0x41f61c _ZN18CMonkeyTeamManagerD2Ev
// MATCH 0x41f650 _ZN18CMonkeyTeamManagerD0Ev
// MATCH 0x41f68c _ZN18CMonkeyTeamManager6UpdateEv
// MATCH 0x41f690 _ZN18CMonkeyTeamManager12SetupSKUDataEv
// MATCH 0x41fd4c _ZNK18CMonkeyTeamManager8GetEventENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x41fef4 _ZN18CMonkeyTeamManager22SetupBuiltInTrackListsEv
// MATCH 0x4208c8 _ZN18CMonkeyTeamManager7GetInfoEiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x420a54 _ZN18CMonkeyTeamManager17GetMonkeyTeamInfoEmNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4217ac _Z6AppendINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEERNS0_6vectorIT_NS4_IS8_EEEESB_RKSA_b
// MATCH 0x42187c _ZN12StringHelper6FormatIJPKcmEEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_DpT_
// MATCH 0x421aa0 _Z6RemoveINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEiRNS0_6vectorIT_NS4_IS8_EEEES8_b
// MATCH 0x421c24 _ZN15CMonkeyTeamInfoD2Ev
// MATCH 0x421cd0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEbEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x421d1c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEbEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSJ_IJEEEEEENS_4pairINS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEbEERKT_DpOT0_
// MATCH 0x421de8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEbEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISJ_EERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <algorithm>
#define SOURCE "Game/Managers/MonkeyTeamManager.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "monkey_team_manager.h"
#include "../ability/json_wrapper.h"
#include "../ability/tower.h"

extern const char *const kMonkeyTeamEvent __attribute__((visibility("default")));  // "btd5_monkeyteam"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define PROBLEM(line, text) Problem(0, text, SOURCE, __PRETTY_FUNCTION__, line)

CMonkeyTeamManager::CMonkeyTeamManager() : systems(0), ready(false) {}
CMonkeyTeamManager::~CMonkeyTeamManager() {}
void CMonkeyTeamManager::Update() {}
void CMonkeyTeamManager::SetupSKUData() {
  ready = false;
  eventId = "";
  const json_spirit::mValue settings = NKSKUSettings::Get()->GetValue("settings", true);
  if (settings.type() == json_spirit::obj_type) try {
    JSON_PropertyReader reader;
    reader.SetObject(settings.get_obj());
    json_spirit::mObject data;
    if (reader.TryRead(data, "bossData")) {
      reader.SetObject(data);
      json_spirit::mObject selectors;
      if (reader.TryRead(selectors, "mapSelectors")) {
        reader.SetObject(selectors);
        for (json_spirit::mObject::iterator i = selectors.begin(); i != selectors.end(); ++i) {
          std::string name = i->first;
          json_spirit::mArray list = i->second.get_array();
          reader.SetArray(list);
          for (uint32 j = 0; j < list.size(); ++j) {
            std::string track;
            if (reader.TryReadElement(track, j)) trackLists[name].push_back(track);
          }
        }
      }
    }
  } catch (const JSON_PropertyException &e) {
    LOG(0x5e, "JSON Error : CMonkeyTeamManager : %s", e.what());
  }
  if (trackLists.empty()) {
    LOG(0x65, "MONKEY TEAM MANAGER : Map selector is empty... events aint gonna work!!!");
  } else {
    eventId = FindEventId();
    ready = true;
  }
}
CMonkeyTeamManager::MonkeyTeamEvent *CMonkeyTeamManager::GetEvent(std::string id) const {
  CSpecialEvents::SpecialEvent *event;
  if (id.empty()) {
    unsigned long now = ServerClock::Get()->Now();
    event = CSpecialEvents::Get()->FindRunning(kMonkeyTeamEvent, now);
  } else {
    event = CSpecialEvents::Get()->FindById(id);
  }
  if (!event || !systems) return 0;
  MonkeyTeamEvent *team = dynamic_cast<MonkeyTeamEvent *>(event);
  if (team && (!systems->profile || systems->profile->rank < team->rankUnlock)) return 0;
  return team;
}
void CMonkeyTeamManager::SetupBuiltInTrackLists() {
  try {
    CJSONWrapper files(systems->files);
    std::string name = "tracklist.json";
    json_spirit::mObject json = files.ReadObject("Assets/JSON/" + name, false);
    JSON_PropertyReader reader;
    reader.SetObject(json);
    json_spirit::mArray all;
    reader.Read(all, "Tracks");
    for (size_t i = 0; i < all.size(); ++i) {
      reader.SetArray(all);
      json_spirit::mArray one;
      reader.ReadElement(one, i);
      reader.SetArray(one);
      int difficulty;
      std::string name;
      reader.ReadElement(difficulty, 0);
      reader.ReadElement(name, 1);
      trackLists["*all_maps"].push_back(name);
      switch (difficulty) {
        case 0: trackLists["*all_beginner"].push_back(name); break;
        case 1: trackLists["*all_intermediate"].push_back(name); break;
        case 2: trackLists["*all_advanced"].push_back(name); break;
        case 3: trackLists["*all_expert"].push_back(name); break;
        case 4: trackLists["*all_extreme"].push_back(name); break;
      }
    }
  } catch (const JSON_PropertyException &e) {
    LOG(0xa3, "JSON Error : CMonkeyTeamManager : %s", e.what());
  }
}
CMonkeyTeamInfo CMonkeyTeamManager::GetInfo(int index, const std::string &id) {
  if (index >= 0 && !id.empty()) {
    MonkeyTeamEvent *event = GetEvent(id);
    if (event) {
      unsigned long length = event->mapRefreshHours * 60.0 * 60.0 * 1000.0;
      return GetMonkeyTeamInfo(event->start + length * index, id);
    }
  }
  return CMonkeyTeamInfo("");
}
CMonkeyTeamInfo CMonkeyTeamManager::GetMonkeyTeamInfo(uint64 time, std::string id) {
  if (time == 0) time = ServerClock::Get()->Now();
  if (id.empty()) {
    if (eventId.empty()) eventId = FindEventId();
    id = eventId;
  }
  CMonkeyTeamInfo info(id);
  if (!id.empty()) {
    MonkeyTeamEvent *event = dynamic_cast<MonkeyTeamEvent *>(CSpecialEvents::Get()->FindById(id));
    if (event && time >= event->start && time < event->end) {
      std::vector<std::string> maps;
      info.discount = event->discount;
      info.upgradeDiscount = event->upgradeDiscount;
      info.rewardMultiplier = event->rewardMultiplier;
      unsigned long length = event->mapRefreshHours * 60.0 * 60.0 * 1000.0;
      int index = (time - event->start) / length;
      info.index = index;
      info.end = event->start + (uint32)(index + 1) * length;
      for (uint32 i = 0; i < event->mapSelectors.size(); ++i) {
        std::string name = event->mapSelectors[i];
        std::map<std::string, std::vector<std::string>>::iterator list = trackLists.find(name);
        if (list != trackLists.end()) Append(maps, list->second, true);
      }
      if (maps.empty()) {
        std::map<std::string, std::vector<std::string>>::iterator all = trackLists.find("*all_maps");
        Append(maps, all->second, false);
      }
      Remove(maps, event->mapBlacklist, true);
      if (maps.size() == 0 && !PROBLEM(0xfe, "No maps in map pool!")) {
        std::map<std::string, std::vector<std::string>>::iterator all = trackLists.find("*all_maps");
        Append(maps, all->second, false);
      }
      unsigned seed = Hash(id.c_str()) + index + event->start;
      CRandomNumberGenerator random(seed);
      bool needsWater = false;
      for (uint32 i = 0, n = event->team.size(); i < n; ++i) {
        const std::string &name = event->team[i];
        unsigned long type = systems->towerTypes->Find(0, name);
        if (type == 0 && !PROBLEM(0x116, StringHelper::Format("Invalid tower type: '%s', current vector size: %d", name.c_str(),
                                                             info.towers.size()).c_str()))
          continue;
        STowerInfo *tower = systems->towerTypes->GetInfoByType(type);
        if (tower && tower->tower->inWater && !tower->tower->ground.land) needsWater = true;
        info.towers.push_back(name);
      }
      CJSONWrapper files(systems->files);
      json_spirit::mObject json = files.ReadObject("Assets/JSON/tracklist.json", false);
      JSON_PropertyReader reader;
      reader.SetObject(json);
      json_spirit::mArray all;
      reader.Read(all, "Tracks");
      std::map<std::string, bool> water;
      for (size_t i = 0; i < all.size(); ++i) {
        reader.SetArray(all);
        json_spirit::mArray one;
        reader.ReadElement(one, i);
        reader.SetArray(one);
        std::string name;
        bool hasWater;
        reader.ReadElement(name, 1);
        reader.ReadElement(hasWater, 5);
        water[name] = hasWater;
      }
      info.track = "monkey_lane";
      if (!maps.empty() || PROBLEM(0x144, "Track pool empty, cannot pick a random map.")) {
        do {
          std::string track = maps[random.Next() % maps.size()];
          if (!needsWater || water[track]) {
            info.track = track;
            break;
          }
          Remove(maps, track, true);
          if (maps.empty()) break;
        } while (true);
      }
    }
  }
  return info;
}
