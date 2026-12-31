// The Crucible event: its prizes by cycle and what the plinths do.
// MATCH 0x439b54 _GLOBAL__sub_I_TheCrucibleManager.cpp
// MATCH 0x43a56c _ZN19CTheCrucibleManagerC2Ev
// MATCH 0x43a5bc _ZN19CTheCrucibleManagerD2Ev
// MATCH 0x43a708 _ZThn16_N19CTheCrucibleManagerD1Ev
// MATCH 0x43a710 _ZN19CTheCrucibleManagerD0Ev
// MATCH 0x43a728 _ZThn16_N19CTheCrucibleManagerD0Ev
// MATCH 0x43a744 _ZN19CTheCrucibleManager6UpdateEv
// MATCH 0x43aacc _ZN19CTheCrucibleManager12SetupSKUDataEv
// MATCH 0x43ae80 _ZNK19CTheCrucibleManager8GetEventENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x43b030 _ZNK19CTheCrucibleManager15GetCurrentEventEv
// MATCH 0x43b0e0 _ZNK19CTheCrucibleManager11GetTimeTextERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x43b1f0 _ZN19CTheCrucibleManager7GetInfoEiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x43b3a4 _ZN19CTheCrucibleManager9GetInfoAtEmNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x43b724 _ZN19CTheCrucibleManager34GetRewardDataForJustCompletedCycleEi
// MATCH 0x43b8ac _ZN13SCrucibleInfoD2Ev
// MATCH 0x43b8f8 _ZNK19CTheCrucibleManager10GetEventIdEv
// MATCH 0x43b968 _ZN19CTheCrucibleManager8SetEventEbPN14CSpecialEvents12SpecialEventE
// MATCH 0x43ba2c _ZN19CTheCrucibleManager16SetDataFromEventEPKN18CBTD5SpecialEvents16TheCrucibleEventE
// MATCH 0x43bd10 _ZN19CTheCrucibleManager27GetRewardDataJSONFromStringENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x43be98 _ZN19CTheCrucibleManager13GetRewardListENSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEE
// MATCH 0x43c110 _ZN19CTheCrucibleManager12SetupRewardsEP23CBasePositionableObjectff
// MATCH 0x43c5d8 _ZN19CTheCrucibleManager2OnEP16CTowerMovedEventPb
// MATCH 0x43c7b4 _ZN19CTheCrucibleManager2OnEP18CTowerSpawnedEventPb
// MATCH 0x43c82c _ZThn16_N19CTheCrucibleManager2OnEP18CTowerSpawnedEventPb
// MATCH 0x43c8a4 _ZN19CTheCrucibleManager16GetRewardsOfGameEv
// MATCH 0x43cb2c _ZN19CTheCrucibleManager15BuildGamePacketEi
// MATCH 0x43cf48 _ZN19CTheCrucibleManager13PlaceOnPlinthEP10CBaseTowerS1_
// MATCH 0x43d524 _ZNK20CFlagStringConvertor4NameEjm
// MATCH 0x43d5f8 _ZN9CObserverI16CTowerMovedEventE7ReceiveEP6IEventPb
// MATCH 0x43d638 _ZN9CObserverI16CTowerMovedEventE11ManagerGoneEv
// MATCH 0x43d640 _ZN9CObserverI16CTowerMovedEventE2OnEPS0_
// MATCH 0x43d644 _ZN9CObserverI18CTowerSpawnedEventE7ReceiveEP6IEventPb
// MATCH 0x43d684 _ZN9CObserverI18CTowerSpawnedEventE11ManagerGoneEv
// MATCH 0x43d68c _ZN9CObserverI18CTowerSpawnedEventE2OnEPS0_
// MATCH 0x43d690 _ZN9CObserverI18CTowerSpawnedEventED2Ev
// MATCH 0x43d6cc _ZN9CObserverI18CTowerSpawnedEventED0Ev
// MATCH 0x43d708 _ZN9CObserverI18CTowerSpawnedEventE2OnEPS0_Pb
// MATCH 0x43d714 _ZN9CObserverI16CTowerMovedEventED2Ev
// MATCH 0x43d750 _ZN9CObserverI16CTowerMovedEventED0Ev
// MATCH 0x43d78c _ZN9CObserverI16CTowerMovedEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../constants/effect_names.h"
#include <algorithm>
#define SOURCE "Game/Managers/TheCrucibleManager.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "crucible_manager.h"
#include "../ability/bloon_manager.h"
#include "../ability/colour.h"
#include "../ability/map.h"
#include "../ability/tower.h"
#include "../ability/tower_manager.h"
#include "../ability/weapon_task.h"
#include "analytics.h"

// Only the part that is used here.
class CGameScreen {
public:
  char pad0[0x888];
  CBaseTower *crucible;               // +0x888, the tower that is the plinths
};
extern const char *const kCrucibleEvent __attribute__((visibility("default")));  // "btd5_thecrucible"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define PROBLEM(line, text) Problem(0, text, SOURCE, __PRETTY_FUNCTION__, line)

const std::string CTheCrucibleManager::kDefaultReward = "monkeyMoney_100";

CTheCrucibleManager::CTheCrucibleManager() : systems(0), ready(false), active(false), cycles(0), modifier(-1) {}
CTheCrucibleManager::~CTheCrucibleManager() {}
static inline CSpecialEvents::SpecialEvent *FindEvent(std::string id) { return CSpecialEvents::Get()->FindById(id); }
void CTheCrucibleManager::Update() {
  bool playing = systems->screen != 0;
  std::string running = "";
  unsigned long now = ServerClock::Get()->Now();
  CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kCrucibleEvent, now);
  if (event) running = event->id;
  std::string last = systems->profile->GetCrucibleEvent();
  bool different = running != last;
  if (!playing && different) {
    systems->profile->ClearCrucibleEvent();
    systems->profile->SetCrucibleEvent(running);
    systems->profile->Save(systems->files, true, true);
    active = false;
  }
  if (event) {
    if (ready && running != "" && !active) {
      SetEvent(true, FindEvent(running));
      active = true;
    }
  } else {
    active = false;
  }
}
void CTheCrucibleManager::SetupSKUData() {
  ready = false;
  eventId = "";
  cycle = -1;
  const json_spirit::mValue settings = NKSKUSettings::Get()->GetValue("settings", true);
  if (settings.type() == json_spirit::obj_type) try {
    JSON_PropertyReader reader;
    reader.SetObject(settings.get_obj());
    reader.TryRead(rewardSelectors, "globalRewardSelectors");
  } catch (const JSON_PropertyException &e) {
    LOG(0x78, "JSON Error : CTheCrucibleManager : %s", e.what());
  }
  if (rewardSelectors.empty()) {
    LOG(0x7f, "THE CRUCIBLE MANAGER : Reward selector is empty... events aint gonna work!!!");
    ready = false;
  } else {
    eventId = FindEventId();
    cycle = FindCycle();
    ready = true;
    CObserver<CTowerMovedEvent>::Observe(systems->events);
    CObserver<CTowerSpawnedEvent>::Observe(systems->events);
  }
}
CTheCrucibleManager::TheCrucibleEvent *CTheCrucibleManager::GetEvent(std::string id) const {
  CSpecialEvents::SpecialEvent *event;
  if (id.empty()) {
    unsigned long now = ServerClock::Get()->Now();
    event = CSpecialEvents::Get()->FindRunning(kCrucibleEvent, now);
  } else {
    event = CSpecialEvents::Get()->FindById(id);
  }
  if (!event || !systems) return 0;
  TheCrucibleEvent *crucible = dynamic_cast<TheCrucibleEvent *>(event);
  if (crucible && systems->profile) return crucible;
  return 0;
}
CTheCrucibleManager::TheCrucibleEvent *CTheCrucibleManager::GetCurrentEvent() const {
  if (eventId == "" || cycle == -1) return 0;
  return dynamic_cast<TheCrucibleEvent *>(CSpecialEvents::Get()->FindById(eventId));
}
std::string CTheCrucibleManager::GetTimeText(const std::string &which) const {
  if (which == "total") return SpecialTimedEventHelper::GetTimeText(SpecialTimedEventHelper::GetSecondsLeft(GetCurrentEvent()), systems);
  if (which == "cycle") {
    TheCrucibleEvent *event = GetCurrentEvent();
    if (event) return SpecialTimedEventHelper::GetTimeText(SpecialTimedEventHelper::GetSecondsLeftInCycle(event, event->refreshHours), systems);
  }
  return SpecialTimedEventHelper::GetTimeText(0, systems);
}
SCrucibleInfo CTheCrucibleManager::GetInfo(int cycle, const std::string &id) {
  if (cycle >= 0 && !id.empty()) {
    TheCrucibleEvent *event = GetEvent(id);
    if (event) {
      unsigned long length = event->refreshHours * 60.0 * 60.0 * 1000.0;
      return GetInfoAt(event->start + length * cycle, id);
    }  }
  return SCrucibleInfo("");
}
SCrucibleInfo CTheCrucibleManager::GetInfoAt(unsigned long time, std::string id) {
  if (time == 0) time = ServerClock::Get()->Now();
  if (id.empty()) {
    if (eventId.empty()) eventId = FindEventId();
    id = eventId;
  }
  SCrucibleInfo info(id);
  if (!id.empty()) {
    TheCrucibleEvent *event = dynamic_cast<TheCrucibleEvent *>(CSpecialEvents::Get()->FindById(id));
    if (event && time >= event->start && time < event->end) {
      unsigned long length = event->refreshHours * 60.0 * 60.0 * 1000.0;
      uint32 cycle = (time - event->start) / length;
      info.cycle = cycle;
      info.end = event->start + (cycle + 1) * length;
      info.track = event->map;
      info.rewards = GetRewardDataForJustCompletedCycle(cycle);
    }
  }
  return info;
}
CGameRewardData CTheCrucibleManager::GetRewardDataForJustCompletedCycle(int32 cycle) {
  if (cycle == -1) cycle = FindCycle();
  if (cycle != -1) {
    uint32 index = cycle;
    if (index < rewards.size()) return rewards[index];
  }
  PROBLEM(0x1ca, "Reward data requested for that cycle hasnt been completed");
  return CGameRewardData();
}
std::string CTheCrucibleManager::GetEventId() const {
  if (eventId == "") return "";
  return eventId;
}
void CTheCrucibleManager::SetEvent(bool load, CSpecialEvents::SpecialEvent *event) {
  if (event && load) {
    eventId = event->id;
    TheCrucibleEvent *crucible = dynamic_cast<TheCrucibleEvent *>(event);
    if (crucible) {
      cycle = FindCycle();
      SetDataFromEvent(crucible);
    }
  }
}
void CTheCrucibleManager::SetDataFromEvent(const CBTD5SpecialEvents::TheCrucibleEvent *event) {
  rewardNames.clear();
  rewards.clear();
  cycles = (long)((event->end - event->start) / 1000) / (long)(event->refreshHours * 3600);
  if (cycles <= 0) {
    PROBLEM(0x188, "Cycle count for the Crucible is <=0. Returning...");
    return;
  }
  std::vector<std::string> pool = event->rewardPool;
  SpecialTimedEventHelper::PopulateCycleRewardsHelper(event, pool, kDefaultReward, cycles, event->rewardAmount, systems, rewardNames,
                                                      rewards, rewardSelectors);
}
json_spirit::mObject CTheCrucibleManager::GetRewardDataJSONFromString(std::string name) {
  json_spirit::mObject out;
  if (!name.empty()) {
    JSON_PropertyReader reader;
    reader.SetObject(rewardSelectors);
    if (!reader.TryRead(out, name)) {
      LOG(0x1a4, "GetRewardDataJSONForEvent object not found %s...using default", name.c_str());
      if (!reader.TryRead(out, "default")) PROBLEM(0x1a9, "Default reward data not found for the crucible event");
    }
  }
  return out;
}
std::vector<CGameRewardData> CTheCrucibleManager::GetRewardList(std::vector<std::string> names) {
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
void CTheCrucibleManager::SetupRewards(CBasePositionableObject *parent, f32 x, f32 y) {
  std::vector<CGameRewardData> list;
  cycle = FindCycle();
  if (cycle >= rewardNames.size()) {
    PROBLEM(0x1da, "The Crucible current cycle is larger than the last cycle that the rewards have been assigned to.");
    std::vector<std::string> names;
    names.push_back(kDefaultReward);
    list = GetRewardList(names);
  } else {
    list = GetRewardList(rewardNames[cycle]);
  }
  SpecialTimedEventHelper::SetupRewardsHelper(parent, x, y, systems, list);
}
CGameRewardData CTheCrucibleManager::GetRewardsOfGame() {
  CGameRewardData reward = systems->game->GetCrucible()->rewards;
  if (reward.CountAgents() == 0 && reward.CountOthers() == 0 && reward.tokens == 0 && reward.monkeyMoney == 0) {
    if (systems->game->GetCrucibleCycle() != -1 && systems->game->GetCrucibleId() != "")
      reward = GetRewardDataForJustCompletedCycle(systems->game->GetCrucibleCycle());
    else
      reward = GetRewardDataForJustCompletedCycle(-1);
  }
  return reward;
}
SGameScreenPacket *CTheCrucibleManager::BuildGamePacket(int cycle) {
  unsigned long now = ServerClock::Get()->Now();
  TheCrucibleEvent *event = dynamic_cast<TheCrucibleEvent *>(CSpecialEvents::Get()->FindRunning(kCrucibleEvent, now));
  SGameScreenPacket *packet = new SGameScreenPacket;
  packet->modes.push_back("Default/Default.mode");
  packet->modes.push_back("Difficulty/" + std::string("Medium") + ".mode");
  packet->modes.push_back("special_missions/the_crucible.mode");
  packet->crucible.id = event->id;
  packet->crucible.cycle = cycle;
  packet->mode = 7;
  packet->unknown28 = event->map;
  packet->unknown40 = event->map;
  packet->unknown58 = event->map;
  packet->difficulty = 1;
  packet->kind = 0;
  packet->track = event->map;
  return packet;
}
// The weapon of the plinth.
static inline int PlinthWeapon(CGameSystemPointers *systems) { return systems->mode->event == 7 ? 0xc4 : 0xc5; }
void CTheCrucibleManager::On(CTowerMovedEvent *event, bool *stop) {
  if (!systems->rules->waterTowerCrucible) return;
  CBaseTower *tower = event->tower;
  bool placed = event->placed;
  CMapMaskModifier *on = 0;
  bool fits = systems->map->FitsWater(tower, &on);
  if (placed) return;
  if (fits) {
    CBaseTower *crucible = systems->screen->crucible;
    int type = PlinthWeapon(systems);
    for (size_t i = 0; i < crucible->weapons.size(); ++i) {
      if (crucible->weapons[i] && crucible->weapons[i]->GetWeapon() && crucible->weapons[i]->GetWeapon()->type == type) {
        CWeapon *weapon = crucible->weapons[i]->GetWeapon();
        if (modifier == -1) {
          std::vector<CWeaponTask *> tasks;
          systems->weapons[0]->GetTasks(weapon, tasks);
          for (CWeaponTask *task : tasks) {
            if (task->kind == 0xf) {
              CTowerStatModifier change = ((CApplyTowerModifierTask *)task)->modifier;
              modifier = tower->modifiers.Add(change, 0);
              break;
            }
          }
        }
      }
    }
  } else if (modifier != -1) {
    tower->modifiers.Remove(0, modifier);
    modifier = -1;
  }
}
void CTheCrucibleManager::On(CTowerSpawnedEvent *event, bool *stop) {
  if (systems->rules->waterTowerCrucible && modifier != -1) {
    CBaseTower *tower = event->tower;
    if (tower->type <= 1ul << 45) {
      CMapMaskModifier *on = 0;
      if (systems->map->FitsWater(tower, &on)) {
        tower->modifiers.Remove(0, modifier);
        modifier = -1;
      }
    }
  }
}
void CTheCrucibleManager::PlaceOnPlinth(CBaseTower *placed, CBaseTower *crucible) {
  int type = PlinthWeapon(systems);
  for (size_t i = 0; i < crucible->weapons.size(); ++i) {
    if (crucible->weapons[i] && crucible->weapons[i]->GetWeapon() && crucible->weapons[i]->GetWeapon()->type == type) {
      CWeapon *weapon = crucible->weapons[i]->GetWeapon();
      if (weapon && weapon->automatic && (weapon->state == CWeapon::kCooling || weapon->state == CWeapon::kReady)) {
        if (placed->type > 1ul << 45) return;
        if (placed->type == 1ul << 19 || placed->type == 1ul << 20 || placed->type == 1ul << 40 || placed->type == 1ul << 41) return;
        crucible->SetAim(placed->GetPosition());
        placed->SetNeedsWater(true);
        weapon->Fire();
        weapon->ResetCooldown();
        CPropManager *props = systems->map->props;
        std::string side = "Left";
        if (placed->GetX() <= ScreenWidth() / 2) {
          props->ShowTower("the_crucible_plinth_icons_left.json", placed->type);
          props->ShowTower("the_crucible_icons_glow_left.json", placed->type);
          props->Start("the_crucible_left_plinth_glow.json");
        } else {
          side = "Right";
          props->ShowTower("the_crucible_right_plinth_icons.json", placed->type);
          props->ShowTower("the_crucible_icons_glow_right.json", placed->type);
          props->Start("the_crucible_plinth_glow_right.json");
        }
        CTracking::Get()->Send(CTrackingEvent("TheCrucibleTowerPlaced")
                                   .Add("Tower", systems->towerTypes->Name(0, placed->type))
                                   .Add("Round", systems->mode->round)
                                   .Add("Side", side),
                               true, false, 2);
        return;
      }
    }
  }
}
