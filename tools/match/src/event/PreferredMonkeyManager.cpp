// The Preferred Monkey event: its map, towers and special building by time.
// MATCH 0x42c744 _GLOBAL__sub_I_PreferredMonkeyManager.cpp
// MATCH 0x42d09c _ZN23CPreferredMonkeyManagerC2Ev
// MATCH 0x42d0c8 _ZN23CPreferredMonkeyManagerD2Ev
// MATCH 0x42d0fc _ZN23CPreferredMonkeyManagerD0Ev
// MATCH 0x42d138 _ZN23CPreferredMonkeyManager6UpdateEv
// MATCH 0x42d13c _ZN23CPreferredMonkeyManager12SetupSKUDataEv
// MATCH 0x42d7f8 _ZNK23CPreferredMonkeyManager8GetEventENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x42da4c _ZN23CPreferredMonkeyManager22SetupBuiltInTrackListsEv
// MATCH 0x42e420 _ZN23CPreferredMonkeyManager7GetInfoEiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x42e600 _ZN23CPreferredMonkeyManager22GetPreferredMonkeyInfoEmNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x42f978 _ZN20CPreferredMonkeyInfoD2Ev
// MATCH 0x42f9e0 _ZN5boost6random23mersenne_twister_engineIjLm32ELm351ELm175ELm19ELj3433795303ELm11ELj4294967295ELm7ELj834054912ELm15ELj4293197824ELm17ELj1812433253EE5twistEv
// MATCH 0x42fcac _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x42fcf8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSJ_IJEEEEEENS_4pairINS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEbEERKT_DpOT0_
// MATCH 0x42fdc4 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISJ_EERKT_
// MATCH 0x42fed8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE30__emplace_hint_unique_key_argsIS7_JRKNS_4pairIKS7_iEEEEENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEENS_21__tree_const_iteratorIS8_SP_lEERKT_DpOT0_
// MATCH 0x42ffb0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_SH_EElEERPNS_15__tree_end_nodeISJ_EESK_RKT_
// MATCH 0x4302a4 _ZNSt6__ndk113__tree_removeIPNS_16__tree_node_baseIPvEEEEvT_S5_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <algorithm>
#define SOURCE "Game/Managers/PreferredMonkeyManager.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "preferred_monkey_manager.h"
#include "../ability/json_wrapper.h"
#include "../ability/tower.h"

extern const char *const kPreferredMonkeySkinEvent __attribute__((visibility("default")));  // "btd5_preferredmonkeyskin"
extern const char *const kPreferredMonkeyEvent __attribute__((visibility("default")));  // "btd5_preferredmonkey"
struct SSpecialty { std::string id; };
class CSpecialtyFactory {
public:
  const SSpecialty *FindByTower(const std::string &tower) const;  // 0x3d0cc4
};
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define PROBLEM(line, text) Problem(0, text, SOURCE, __PRETTY_FUNCTION__, line)

CPreferredMonkeyManager::CPreferredMonkeyManager() : systems(0), ready(false) {}
CPreferredMonkeyManager::~CPreferredMonkeyManager() {}
void CPreferredMonkeyManager::Update() {}
void CPreferredMonkeyManager::SetupSKUData() {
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
    LOG(0x5e, "JSON Error : CPreferredMonkeyManager : %s", e.what());
  }
  if (trackLists.empty()) {
    LOG(0x65, "PREFERRED MONKEY MANAGER : Map selector is empty... events aint gonna work!!!");
  } else {
    eventId = FindEventId();
    ready = true;
  }
}
CPreferredMonkeyManager::PreferredMonkeyEvent *CPreferredMonkeyManager::GetEvent(std::string id) const {
  CSpecialEvents::SpecialEvent *event;
  if (id.empty()) {
    unsigned long now = ServerClock::Get()->Now();
    event = CSpecialEvents::Get()->FindRunning(kPreferredMonkeySkinEvent, now);
    if (!event) event = CSpecialEvents::Get()->FindRunning(kPreferredMonkeyEvent, now);
  } else {
    event = CSpecialEvents::Get()->FindById(id);
  }
  if (!event || !systems) return 0;
  PreferredMonkeyEvent *team = dynamic_cast<PreferredMonkeyEvent *>(event);
  if (team && (!systems->profile || systems->profile->rank < team->rankUnlock)) return 0;
  return team;
}
void CPreferredMonkeyManager::SetupBuiltInTrackLists() {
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
    LOG(0xa3, "JSON Error : CPreferredMonkeyManager : %s", e.what());
  }
}
CPreferredMonkeyInfo CPreferredMonkeyManager::GetInfo(int index, const std::string &id) {
  if (index >= 0 && !id.empty()) {
    PreferredMonkeyEvent *event = GetEvent(id);
    if (event) {
      unsigned long length = event->refreshHours * 60.0 * 60.0 * 1000.0;
      return GetPreferredMonkeyInfo(event->start + length * index, id);
    }
  }
  return CPreferredMonkeyInfo("");
}
CPreferredMonkeyInfo CPreferredMonkeyManager::GetPreferredMonkeyInfo(uint64 time, std::string id) {
  if (time == 0) time = ServerClock::Get()->Now();
  if (id.empty()) {
    if (eventId.empty()) eventId = FindEventId();
    id = eventId;
  }
  CPreferredMonkeyInfo info(id);
  if (!id.empty()) {
    PreferredMonkeyEvent *event = dynamic_cast<PreferredMonkeyEvent *>(CSpecialEvents::Get()->FindById(id));
    if (event && time >= event->start && time < event->end) {
      info.discount = event->discount;
      info.upgradeDiscount = event->upgradeDiscount;
      info.rewardMultiplier = event->rewardMultiplier;
      info.buildingBonus = event->buildingBonus;
      info.skin = event->type == "btd5_preferredmonkeyskin";
      if (info.skin && !systems->settings->normalRewards) info.skin = false;
      std::vector<std::string> maps;
      unsigned long length = event->refreshHours * 60.0 * 60.0 * 1000.0;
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
      if (maps.size() == 0 && !PROBLEM(0x10c, "No maps in map pool!")) {
        std::map<std::string, std::vector<std::string>>::iterator all = trackLists.find("*all_maps");
        Append(maps, all->second, false);
      }
      unsigned seed = Hash(id.c_str()) + index + event->start;
      CRandomNumberGenerator random(seed);
      uint32 count = 1;
      std::vector<int>::const_iterator n = Pick(event->counts, random);
      if (n != event->counts.end()) count = *n;
      count = std::min<size_t>(event->towers.size(), count);
      bool needsWater = false;
      if (count > 0) {
        std::vector<std::string> towers = event->towers;
        int used = 0;
        for (uint32 i = 0; i < count; ++i) {
          std::string name = "DartMonkey";
          std::vector<std::string>::const_iterator picked = Pick(towers, random);
          if (picked != towers.end()) {
            name = *picked;
            towers.erase(picked);
          }
          int left = count - (i + 1);
          int high = std::max(1, std::min(event->maxTotalRequired - used - event->minRequired * left, event->maxRequired));
          int low = std::min(high, event->minRequired);
          int number = low + random.Next(high - low);
          used += number;
          unsigned long type = systems->towerTypes->Find(0, name);
          if (type == 0 && !PROBLEM(0x14e, StringHelper::Format("Invalid tower type: '%s', current vector size: %d", name.c_str(),
                                                               towers.size()).c_str()))
            continue;
          STowerInfo *tower = systems->towerTypes->GetInfoByType(type);
          if (tower && tower->tower->inWater && !tower->tower->ground.land) needsWater = true;
          info.towers[name] = number;
        }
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
      if (!maps.empty() || PROBLEM(0x180, "Track pool empty, cannot pick a random map.")) {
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
      if (event->addBuilding == 1 || (event->addBuilding == 2 && random.NextBool())) {
        std::map<std::string, int> names = info.towers;
        do {
          std::map<std::string, int>::const_iterator name = Pick(names, random);
          if (name != names.end()) {
            const SSpecialty *building = systems->specialties->FindByTower(name->first);
            if (building) {
              info.building = building->id;
            } else {
              names.erase(name);
              if (names.empty()) break;
            }
          }
        } while (info.building.empty());
      }
    }
  }
  return info;
}
