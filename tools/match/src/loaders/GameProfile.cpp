// CGameProfile: the state of a battle, how it is set up, saved and loaded.
// NEAR  0x465c08 _ZNK12CGameProfile4SaveEv
// MATCH 0x45e948 _ZN12CGameProfile17GetDifficultyNameEj
// MATCH 0x45e9ec _ZN12CGameProfile9ParseModeERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEER9eGameMode
// MATCH 0x45eb6c _ZN12CGameProfile15ParseDifficultyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEER15eGameDifficulty
// MATCH 0x45ecec _ZN12CGameProfile9ParseTypeERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEER9eGameType
// MATCH 0x45f024 _ZN12CGameProfileC2EP19CGameSystemPointersi
// MATCH 0x45f4a8 _ZN12CGameProfileD2Ev
// MATCH 0x45f804 _ZNK12CGameProfile16CountInInventoryEm
// MATCH 0x45f84c _ZNK12CGameProfile23HasPathTowerInInventoryEv
// MATCH 0x45faa0 _ZN12CGameProfile3AddEm
// MATCH 0x45fc50 _ZN12CGameProfile11GetFileNameE9eGameType
// MATCH 0x4655b0 _ZNK12CGameProfile14GetUsableTowerERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x465784 _ZN12CGameProfile17ReadMapDifficultyEv
// MATCH 0x465be8 _ZN12CGameProfile12AdvanceClockERKf
// MATCH 0x470c38 _ZN11json_spirit9Pair_implINS_13Config_vectorINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEED2Ev
// MATCH 0x470c80 _ZN11json_spirit10Value_implINS_13Config_vectorINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEED2Ev
// MATCH 0x470cac _ZNSt6__ndk16vectorIN11json_spirit9Pair_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEED2Ev
// MATCH 0x470d44 _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEED2Ev
// MATCH 0x470db4 _ZNSt6__ndk16vectorIN11json_spirit9Pair_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEEC2ERKSD_
// MATCH 0x470ee4 _ZN12CGameProfile5SetupERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_9eGameType15eGameDifficulty9eGameModeRK10SGameSetupRKNS0_6vectorIS6_NS4_IS6_EEEEbbbiS8_iiS8_iiii4Vec2miRKNS0_3mapIS6_N11json_spirit10Value_implINSM_10Config_mapIS6_EEEENS0_4lessIS6_EENS4_INS0_4pairIS7_SQ_EEEEEEm
// MATCH 0x471378 _ZN12CGameProfile14ClearBloonHuntEv
// MATCH 0x4713a8 _ZN12CGameProfile7AddCashEd
// MATCH 0x4713f0 _ZN12CGameProfile9SpendCashEd
// MATCH 0x471444 _ZN12CGameProfile4TakeEm
// MATCH 0x47149c _ZNK12CGameProfile10GetMapNameEv
// MATCH 0x471978 _ZN12CGameProfile18SetPreferredMonkeyERK20CPreferredMonkeyInfo
// MATCH 0x4719e8 _ZNK12CGameProfile18GetPreferredMonkeyEv
// MATCH 0x4719f0 _ZN12CGameProfile13SetMonkeyTeamERK15CMonkeyTeamInfo
// MATCH 0x471a48 _ZNK12CGameProfile13GetMonkeyTeamEv
// MATCH 0x471a50 _ZN12CGameProfile14SetTheCrucibleERK16CTheCrucibleInfo
// MATCH 0x471ac8 _ZNK12CGameProfile14GetTheCrucibleEv
// MATCH 0x471ad0 _ZNK12CGameProfile16GetTheCrucibleIDEv
// MATCH 0x471ae0 _ZNK12CGameProfile19GetTheCrucibleCycleEv
// MATCH 0x471aec _ZN12CGameProfile12SetMixNMatchERK14CMixNMatchInfo
// MATCH 0x471b6c _ZNK12CGameProfile12GetMixNMatchEv
// MATCH 0x471b74 _ZNK12CGameProfile14GetMixNMatchIDEv
// MATCH 0x471b84 _ZNK12CGameProfile17GetMixNMatchCycleEv
// MATCH 0x471b90 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk16vectorIN11json_spirit9Pair_implINSF_13Config_vectorINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEEEEENSL_ISP_EEEEEENS9_INSA_ILl7EEENSC_INSE_INSF_10Value_implISO_EENSL_ISV_EEEEEENS9_INSA_ILl6EEESN_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSF_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS16_EEEENS1_9destroyerEPvNS_7variantISS_JSY_SN_bldS14_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1N_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x471ce0 _ZN18CMoneyUpdatedEventD0Ev
// MATCH 0x471ce4 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE14__assign_multiINS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEEEvT_SM_
// MATCH 0x471f8c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE19__node_insert_multiEPNS_11__tree_nodeIS8_PvEE
// MATCH 0x4720c4 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE18_DetachedTreeCacheD2Ev
// MATCH 0x47210c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE15__emplace_multiIJRKNS_4pairIKS7_iEEEEENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEDpOT_
// MATCH 0x47228c _ZNSt6__ndk110unique_ptrINS_11__tree_nodeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEEPvEENS_22__tree_node_destructorINS6_ISB_EEEEED2Ev
// MATCH 0x4722c8 _ZNSt6__ndk16__treeINS_12__value_typeImjEENS_19__map_value_compareImS2_NS_4lessImEELb1EEENS_9allocatorIS2_EEE14__assign_multiINS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEEEEvT_SH_
// MATCH 0x472678 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk16vectorIN11json_spirit9Pair_implINSF_13Config_vectorINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEEEEENSL_ISP_EEEEEENS9_INSA_ILl7EEENSC_INSE_INSF_10Value_implISO_EENSL_ISV_EEEEEENS9_INSA_ILl6EEESN_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSF_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS16_EEEENS1_9copy_intoEPKvNS_7variantISS_JSY_SN_bldS14_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1O_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x472770 _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEEC2ERKSD_
// MATCH 0x47283c _ZNSt6__ndk113__vector_baseIN11json_spirit10Value_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEED2Ev
// MATCH 0x4728ac _ZNSt6__ndk16vectorIN11json_spirit9Pair_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE21__push_back_slow_pathISB_EEvOT_
// MATCH 0x472b50 _ZNSt6__ndk114__split_bufferIN11json_spirit9Pair_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEERNS7_ISB_EEED2Ev
// MATCH 0x472bcc _ZNSt6__ndk113__vector_baseIN11json_spirit9Pair_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEED2Ev
// MATCH 0x472c64 _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE21__push_back_slow_pathISB_EEvOT_
// MATCH 0x472e2c _ZNSt6__ndk114__split_bufferIN11json_spirit10Value_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEERNS7_ISB_EEED2Ev
#define JSON_SPIRIT_VALUE_ENABLED
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "../tower/status_effect.h"
#include "tower_factory.h"
#include "game_profile.h"

class CPlayerProfile {
public:
  const float &GetTowerXP(const unsigned long &type) const;                       // 0x475828
};
class CMultipliers {
public:
  static CMultipliers *Get();                                                     // 0x435530
  float Find(int kind) const;                                                     // 0x43594c
};

// Name is in the binary.
class CMoneyUpdatedEvent : public IEvent {
public:
  explicit CMoneyUpdatedEvent(double c) : cash(c) {}
  double cash;
};
static CEventManager *Events(CGameSystemPointers *s) { return *(CEventManager **)((char *)s + 0xc8); }

double GetTime();                                                                 // 0x77c5a0, seconds
std::string GetDeviceName();                                                      // 0x77cae0
std::string GetLanguageCode();                                                    // 0x77d170
// What is sent to the maker.
class CAnalyticsEvent {
public:
  CAnalyticsEvent(const std::string &name);                                       // 0x7711e0
  static CAnalyticsEvent Create(const std::string &name) { return CAnalyticsEvent(name); }
  ~CAnalyticsEvent();                                                             // 0x7712a8
  CAnalyticsEvent &Add(const std::string &key, const std::string &value);         // 0x38ec48
  CAnalyticsEvent &Add(const std::string &key, int value);                        // 0x38eda0
  char pad0[0x78];
};
class CAnalytics {
public:
  static CAnalytics *Get();                                                       // 0x770200
  void Send(const CAnalyticsEvent &event, bool unknown, int unknown2, int unknown3);  // 0x770b28
  std::string GetDeviceID();                                                      // 0x770e68
};
class CWeaponWithTasks {
public:
  void GetTasks(int unknown, std::vector<class CRoundsProjectile *> &out) const;  // 0x531f8c
};
// A projectile that stays for rounds.
class CRoundsProjectile : public CWeaponTask {
public:
  char pad128[0x228 - sizeof(CWeaponTask)];
  int persists;                                                                   // +0x228
};

static const char *kDifficultyNames[] = {"Easy", "Medium", "Hard", "Impoppable"};
static const char *kTypeNames[] = {"Standard", "Random", "Special", "Challenge", "Odyssey", "Boss", "Bloonvasion", "TheCrucible",
                                   "MixNMatch"};
static const char *kModeNames[] = {"Standard", "Apopolypse", "Deflation", "Sandbox"};

std::string CGameProfile::GetDifficultyName(unsigned difficulty) { return kDifficultyNames[difficulty]; }

bool CGameProfile::ParseMode(const std::string &name, eGameMode &mode) {
  for (int i = 0; i < 4; ++i) {
    if (name == kModeNames[i]) {
      mode = (eGameMode)i;
      return true;
    }
  }
  return false;
}

bool CGameProfile::ParseDifficulty(const std::string &name, eGameDifficulty &difficulty) {
  for (int i = 0; i < 4; ++i) {
    if (name == kDifficultyNames[i]) {
      difficulty = (eGameDifficulty)i;
      return true;
    }
  }
  return false;
}

bool CGameProfile::ParseType(const std::string &name, eGameType &type) {
  for (int i = 0; i < 9; ++i) {
    if (name == kTypeNames[i]) {
      type = (eGameType)i;
      return true;
    }
  }
  return false;
}

CGameProfile::CGameProfile(CGameSystemPointers *s, int p)
    : unknown0(0), systems(s), loaded(false), timePlayed(0), clockRuns(true), version(s->app->version), missionID(""),
      missionLocID(""), map(""), type(kStandard), mapDifficulty(5), mode(kModeNone), difficulty(kDifficultyNone), allowedTowers(0), lives(0), cash(0),
      currentRound(0), unknownf0(false), fastTrack(false), reverse(false), classic(false), mastery(false), masteryLevel(0),
      collectibleEventID(""), collectibleReward(0), collectibleStartDay(0), usedBloonScrambler(false), preferredMonkey(new CPreferredMonkeyInfo), preferredMonkeyRewardMet(false),
      monkeyTeam(new CMonkeyTeamInfo), theCrucible(new CTheCrucibleInfo), mixNMatch(new CMixNMatchInfo), side(0),
      unknown1b0(""), player(p), mapOffset(0, 0), unknown27c(0) {}

CGameProfile::~CGameProfile() {
  if (preferredMonkey) {
    delete preferredMonkey;
    preferredMonkey = 0;
  }
  if (monkeyTeam) {
    delete monkeyTeam;
    monkeyTeam = 0;
  }
  if (theCrucible) {
    delete theCrucible;
    theCrucible = 0;
  }
  if (mixNMatch) {
    delete mixNMatch;
    mixNMatch = 0;
  }
  if (unknown0) {
    delete unknown0;
    unknown0 = 0;
  }
  side = 0;
}

int CGameProfile::CountInInventory(unsigned long tower) const {
  TowerInventory::const_iterator it = inventory.find(tower);
  if (it == inventory.end()) return 0;
  return it->second;
}

bool CGameProfile::HasPathTowerInInventory() const {
  for (TowerInventory::const_iterator it = inventory.begin(); it != inventory.end(); ++it) {
    if (it->second) {
      std::string file = systems->towerFactory->Name(0, it->first);
      file += ".tower";
      STowerInfo *info = systems->towerFactory->GetInfo(file);
      if (info && info->tower->noUpgrades) return true;
    }
  }
  return false;
}

void CGameProfile::Add(unsigned long tower) {
  if (inventory.count(tower) == 0)
    inventory[tower] = 1;
  else
    ++inventory[tower];
}

std::string CGameProfile::GetFileName(eGameType type) {
  std::string name = "Game.save";
  switch (type) {
    case kOdyssey:
      name = "Odyssey.save";
      break;
    case kBloonvasion:
      name = "Bloonvasion.save";
      break;
  }
  return name;
}

unsigned long CGameProfile::GetUsableTower(const std::string &name) const {
  unsigned long type = systems->towerFactory->Find(0, name);
  float all = CMultipliers::Get()->Find(0x70);
  bool pro = systems->towerFactory->IsPro(type);
  if (all > 0.5f) {
    if (!pro) {
      std::string proName = name + "Pro";
      unsigned long found = systems->towerFactory->Find(0, proName);
      type = found ? found : type;
    }
  } else if (pro) {
    unsigned long normal = systems->towerFactory->GetNonProVersion(type);
    STowerInfo *info = systems->towerFactory->GetInfo(normal);
    if (info) {
      type = ((CPlayerProfile *)systems->unlocks)->GetTowerXP(normal) < info->levels[0][0].xp ? normal : type;
    }
  }
  return type;
}

void CGameProfile::ReadMapDifficulty() {
  CJSONWrapper json(systems->files);
  json_spirit::mObject object = json.ReadObject("Assets/JSON/tracklist.json");
  JSON_PropertyReader reader;
  reader.SetObject(object);
  json_spirit::mArray tracks;
  reader.Read(tracks, "Tracks");
  for (size_t i = 0; i < tracks.size(); ++i) {
    reader.SetArray(tracks);
    json_spirit::mArray track;
    reader.ReadElement(track, i);
    reader.SetArray(track);
    std::string file, name;
    int difficulty;
    reader.ReadElement(difficulty, 0);
    reader.ReadElement(file, 1);
    reader.ReadElement(name, 2);
    if (file == std::string(map)) mapDifficulty = difficulty;
  }
}

void CGameProfile::AdvanceClock(const float &dt) {
  if (clockRuns) timePlayed += dt;
}

bool CGameProfile::Save() const {
  double start = GetTime();
  json_spirit::Object root;
  json_spirit::Object misc;
  misc.push_back(json_spirit::Pair("TimePlayed", timePlayed));
  json_spirit::Object v;
  v.push_back(json_spirit::Pair("Major", version.major));
  v.push_back(json_spirit::Pair("Minor", version.minor));
  v.push_back(json_spirit::Pair("Revision", version.patch));
  misc.push_back(json_spirit::Pair("Version", v));
  root.push_back(json_spirit::Pair("Misc", misc));

  json_spirit::Object level;
  level.push_back(json_spirit::Pair("MissionId", missionID));
  level.push_back(json_spirit::Pair("MissionLocId", missionLocID));
  level.push_back(json_spirit::Pair("Level", map));
  level.push_back(json_spirit::Pair("Mode", kModeNames[mode]));
  level.push_back(json_spirit::Pair("Difficulty", kDifficultyNames[difficulty]));
  level.push_back(json_spirit::Pair("GameType", kTypeNames[type]));
  level.push_back(json_spirit::Pair("AllowedTowers", (boost::uint64_t)allowedTowers));
  Vec2 origin = systems->map->GetOrigin();
  json_spirit::Array offset;
  offset.push_back(origin.x);
  offset.push_back(origin.y);
  level.push_back(json_spirit::Pair("MapOffset", offset));
  root.push_back(json_spirit::Pair("Level", level));

  json_spirit::Object player;
  player.push_back(json_spirit::Pair("Health", lives));
  player.push_back(json_spirit::Pair("Money", cash));
  player.push_back(json_spirit::Pair("CurrentRound", currentRound));
  player.push_back(json_spirit::Pair("FastTrackEnabled", fastTrack));
  player.push_back(json_spirit::Pair("ReverseEnabled", reverse));
  player.push_back(json_spirit::Pair("ClassicEnabled", classic));
  player.push_back(json_spirit::Pair("Mastery", mastery));
  player.push_back(json_spirit::Pair("MasteryLevel", masteryLevel));
  player.push_back(json_spirit::Pair("CollectibleEventID", collectibleEventID));
  player.push_back(json_spirit::Pair("CollectibleReward", collectibleReward));
  player.push_back(json_spirit::Pair("CollectibleStartDay", collectibleStartDay));
  player.push_back(json_spirit::Pair("BloonHuntEventID", huntEventID));
  player.push_back(json_spirit::Pair("BloonHuntType", huntType));
  player.push_back(json_spirit::Pair("BloonHuntRound", huntRound));
  player.push_back(json_spirit::Pair("BloonHuntIndex", huntIndex));
  player.push_back(json_spirit::Pair("BloonHuntMMAward", huntMoney));
  player.push_back(json_spirit::Pair("BloonHuntMMRangeX", huntMoneyRange.x));
  player.push_back(json_spirit::Pair("BloonHuntMMRangeY", huntMoneyRange.y));
  player.push_back(json_spirit::Pair("BloonHuntAgentAward", (boost::int64_t)huntAgents));
  player.push_back(json_spirit::Pair("BloonHuntRespawnTime", huntRespawnTime));
  std::string rules = json_spirit::write_string(json_spirit::mValue(huntRules));
  player.push_back(json_spirit::Pair("BloonHuntRulesStr", rules));
  player.push_back(json_spirit::Pair("PreferredMonkeyEventID", preferredMonkey->eventID));
  player.push_back(json_spirit::Pair("PreferredMonkeyEventCycle", preferredMonkey->cycle));
  player.push_back(json_spirit::Pair("PreferredMonkeyRewardConditionsMet", preferredMonkeyRewardMet));
  player.push_back(json_spirit::Pair("TheCrucibleEventID", theCrucible->eventID));
  player.push_back(json_spirit::Pair("TheCrucibleEventCycle", theCrucible->cycle));
  player.push_back(json_spirit::Pair("MonkeyTeamEventID", monkeyTeam->eventID));
  player.push_back(json_spirit::Pair("MonkeyTeamEventCycle", monkeyTeam->cycle));
  player.push_back(json_spirit::Pair("UsedBloonScrambler", usedBloonScrambler));

  json_spirit::Array items;
  for (TowerInventory::const_iterator it = inventory.begin(); it != inventory.end(); ++it) {
    if (it->second) {
      json_spirit::Object item;
      std::string name = systems->towerFactory->Name(0, it->first);
      item.push_back(json_spirit::Pair("Type", name));
      item.push_back(json_spirit::Pair("Amount", (boost::uint64_t)(unsigned)it->second));
      items.push_back(item);
    }
  }
  player.push_back(json_spirit::Pair("Inventory", items));

  json_spirit::Array towers;
  for (size_t i = 0; i < systems->towers->objects.size(); ++i) {
    const CBaseTower *t = systems->towers->objects[i];
    if (t->removed) continue;
    unsigned long towerType = t->type;
    json_spirit::Object o;
    std::string name = systems->towerFactory->Name(0, towerType);
    o.push_back(json_spirit::Pair("Type", name));
    json_spirit::Array position;
    position.push_back(t->GetX());
    position.push_back(t->GetY());
    o.push_back(json_spirit::Pair("Position", position));
    o.push_back(json_spirit::Pair("PopCount", (boost::uint64_t)(unsigned)t->GetPops()));
    o.push_back(json_spirit::Pair("Target", (boost::uint64_t)t->targetMode));
    unsigned pathA = t->upgrades[0], pathB = t->upgrades[1];
    o.push_back(json_spirit::Pair("UpgradePathA", (boost::uint64_t)pathA));
    o.push_back(json_spirit::Pair("UpgradePathB", (boost::uint64_t)pathB));
    o.push_back(json_spirit::Pair("MoneySpent", (boost::uint64_t)t->worth));
    if (systems->rules->unknown3a) o.push_back(json_spirit::Pair("IsInCrucible", t->needsWater));
    if (!t->unknown137) o.push_back(json_spirit::Pair("CanUpgradeInMenu", t->unknown137));
    if (t->hasDuration) {
      o.push_back(json_spirit::Pair("TowerHasLimitedTime", t->hasDuration));
      o.push_back(json_spirit::Pair("TowerLimitedTimeRemaining", t->duration));
    }
    o.push_back(json_spirit::Pair("Age", (boost::uint64_t)(unsigned)t->unknown18c));
    if (CColour(t->colour) != CColour(255, 255, 255, 255))
      o.push_back(json_spirit::Pair("TowerColour", (boost::uint64_t)(unsigned)CColour(t->colour)));
    if (t->targetMode == 0x80 || t->targetMode == 0x40) {
      json_spirit::Array at;
      at.push_back(t->aim.x);
      at.push_back(t->aim.y);
      o.push_back(json_spirit::Pair("TargetPosition", at));
    }
    for (size_t j = 0; j < t->made.size(); ++j) {
      const CAircraft *a = (const CAircraft *)t->made[j];
      switch (a->type) {
      case 0x40000000000000: {
        json_spirit::Array at;
        at.push_back(a->GetX());
        at.push_back(a->GetY());
        o.push_back(json_spirit::Pair("HeliPosition", at));
        unsigned mode = a->mode;
        if (mode == CAircraft::kCarries) mode = a->modeBefore;
        o.push_back(json_spirit::Pair("HeliFlightMode", (boost::uint64_t)mode));
        if (mode == CAircraft::kPatrol) {
          json_spirit::Array pointA;
          pointA.push_back(a->patrolA.x);
          pointA.push_back(a->patrolA.y);
          o.push_back(json_spirit::Pair("HeliPatrolPointA", pointA));
          json_spirit::Array pointB;
          pointB.push_back(a->patrolB.x);
          pointB.push_back(a->patrolB.y);
          o.push_back(json_spirit::Pair("HeliPatrolPointB", pointB));
          o.push_back(json_spirit::Pair("HeliTargetPatrolState", (boost::uint64_t)(unsigned)a->patrolTo));
        } else {
          json_spirit::Array home;
          home.push_back(a->home.x);
          home.push_back(a->home.y);
          o.push_back(json_spirit::Pair("HeliTargetPosition", home));
        }
        break;
      }
      case 0x2000000000000:
        o.push_back(json_spirit::Pair("AceFlightPath", a->kind));
        o.push_back(json_spirit::Pair("AceFlightPathDistanceTravelled", a->along));
        break;
      }
    }
    if (pathA == 4 && t->type == 0x800) {
      json_spirit::Array enabled;
      for (unsigned j = 0; j < t->weapons.size(); ++j) enabled.push_back(t->weapons[j]->IsEnabled());
      o.push_back(json_spirit::Pair("EnabledWeaponSlots", enabled));
      if (t->weapons[7]->IsEnabled()) {
        CWeapon *w = t->weapons[7]->GetWeapon();
        if (w) {
          boost::uint64_t bonus = w->tiers;
          o.push_back(json_spirit::Pair("TempleBonusDamage", bonus));
        }
      }
    }
    switch (towerType) {
      case 0x4000:
      for (unsigned j = 0; j < t->weapons.size(); ++j) {
        if (t->weapons[j]) {
          CWeapon *w = t->weapons[j]->GetWeapon();
          if (w && w->type == 0x6b) {
            o.push_back(json_spirit::Pair("BankedMoney", (boost::uint64_t)w->bank));
            break;
          }
        }
      }
      break;
      case 0x40000000000:
      case 0x80000000000: {
      int birds = 0;
      for (unsigned j = 0; j < t->weapons.size(); ++j) {
        if (t->weapons[j]) {
          CWeapon *w = t->weapons[j]->GetWeapon();
          if (w) birds += w->IsOutOfAmmo();
        }
      }
      o.push_back(json_spirit::Pair("BirdCount", birds));
      break;
      }
    }
    if (towerType == 0x20000000000 || towerType == 0x10000000000) {
      int bush = towerType == 0x10000000000 ? 0xa2 : 0xa3;
      for (unsigned j = 0; j < t->weapons.size(); ++j) {
        if (t->weapons[j]) {
          CWeapon *w = t->weapons[j]->GetWeapon();
          if (w && w->type == bush) {
            std::vector<CRoundsProjectile *> bushes;
            ((CWeaponWithTasks *)w)->GetTasks(0, bushes);
            if (bushes.empty())
              Logger::Get().Log("Game/Objects/Profile/GameProfile.cpp", __PRETTY_FUNCTION__, 0x58e,
                                 "****** ERROR: trying to save bloonberry bush that has no projectiles *********");
            size_t n = bushes.size();
            unsigned k = 0;
            for (unsigned next = 0; (k = next) < n;) {
              next = k + 1;
              CRoundsProjectile *p = bushes[k];
              if (p) {
                o.push_back(json_spirit::Pair("BushPersists", p->persists));
                break;
              }
            }
            if (k < n) break;
          }
        }
      }
      if (towerType == 0x20000000000) {
        json_spirit::Array creepers;
        for (unsigned j = 0; j < t->weapons.size(); ++j) {
          if (t->weapons[j]) {
            CWeapon *w = t->weapons[j]->GetWeapon();
            if (w && w->type == 0xa4) {
              o.push_back(json_spirit::Pair("RoundsSinceLastCreeperShot", (int)w->roundsWaited));
              for (std::list<CWeaponTask *>::const_iterator k = w->tasks.begin(); k != w->tasks.end(); ++k) {
                CWeaponTask *task = *k;
                if (!task) continue;
                switch (task->kind) {
                  case 0: {
                    Vec2 at = task->GetPosition();
                    int persists = ((CRoundsProjectile *)task)->persists;
                    json_spirit::Object creeper;
                    float angle = task->angle;
                    json_spirit::Array position;
                    position.push_back(at.x);
                    position.push_back(at.y);
                    creeper.push_back(json_spirit::Pair("Position", position));
                    creeper.push_back(json_spirit::Pair("Persists", persists));
                    creeper.push_back(json_spirit::Pair("Angle", angle));
                    creepers.push_back(creeper);
                    break;
                  }
                  case 8: {
                    Vec2 at = task->GetPosition();
                    int persists = -1;
                    json_spirit::Object creeper;
                    float angle = task->angle;
                    json_spirit::Array position;
                    position.push_back(at.x);
                    position.push_back(at.y);
                    creeper.push_back(json_spirit::Pair("Position", position));
                    creeper.push_back(json_spirit::Pair("Persists", persists));
                    creeper.push_back(json_spirit::Pair("Angle", angle));
                    creepers.push_back(creeper);
                    break;
                  }
                }
              }
            }
          }
        }
        o.push_back(json_spirit::Pair("Creepers", creepers));
      }
    }
    json_spirit::Array cooldowns;
    for (unsigned j = 0; j < t->weapons.size(); ++j) {
      if (t->weapons[j]) {
        CWeapon *w = t->weapons[j]->GetWeapon();
        if (w && w->manual) {
          json_spirit::Array cooldown;
          cooldown.push_back((boost::int64_t)j);
          if (w->state == CWeapon::kCooling)
            cooldown.push_back(w->GetCooldown() - w->activeTime);
          else
            cooldown.push_back(0.0);
          cooldowns.push_back(cooldown);
        }
      }
    }
    o.push_back(json_spirit::Pair("WeaponCooldowns", cooldowns));
    o.push_back(json_spirit::Pair("CanBeSold", t->unknown135));
    towers.push_back(o);
  }
  player.push_back(json_spirit::Pair("Towers", towers));
  root.push_back(json_spirit::Pair("Player", player));

  CJSONWrapper json(systems->files);
  std::string file = GetFileName(type);
  json.Write(root, file, 1, 0);
  if (GetTime() - start > 5.0) {
    CAnalytics::Get()->Send(
        CAnalyticsEvent("slowSave")
            .Add("client_version", StringHelper::Format("%s:%i", std::string(systems->app->versionName).c_str(), systems->app->version))
            .Add("device", GetDeviceName())
            .Add("device_id", CAnalytics::Get()->GetDeviceID())
            .Add("os_language", GetLanguageCode())
            .Add("save_time", (int)(GetTime() - start))
            .Add("save_type", "SaveGame"),
        true, 0, 2);
  }
  return true;
}

void CGameProfile::Setup(const std::string &m, const std::string &id, const std::string &locID, eGameType t, eGameDifficulty d,
                         eGameMode mo,
                         const SGameSetup &setup, const std::vector<std::string> &names, bool re, bool cl, bool ma, int level,
                         const std::string &eventID, int reward, int day, const std::string &huntID, int hType, int hRound,
                         int hIndex, int hMoney, Vec2 hRange, unsigned long hAgents, int hTime,
                         const json_spirit::mObject &hRules, unsigned long allowed) {
  map = m;
  missionID = id;
  missionLocID = locID;
  type = t;
  mode = mo;
  difficulty = d;
  allowedTowers = allowed;
  if (!loaded) {
    lives = setup.health;
    cash = setup.money;
    currentRound = setup.startRound + systems->rules->startRoundOffset;
  }
  unknownd8 = names;
  reverse = re;
  classic = cl;
  mastery = ma;
  masteryLevel = level;
  collectibleEventID = eventID;
  collectibleReward = reward;
  collectibleStartDay = day;
  huntEventID = huntID;
  if (huntEventID != "") {
    huntType = hType;
    huntRound = hRound;
    huntIndex = hIndex;
    huntMoney = hMoney;
    huntMoneyRange = hRange;
    huntAgents = hAgents;
    huntRespawnTime = hTime;
    huntRules = hRules;
  } else {
    ClearBloonHunt();
  }
  if (!loaded) {
    inventory.clear();
    for (size_t i = 0; i < setup.inventory.size(); ++i) {
      std::string name = systems->towerFactory->Name(0, setup.inventory[i].first);
      unsigned long tower = GetUsableTower(name);
      TowerInventory::iterator it = inventory.find(tower);
      if (it == inventory.end())
        inventory[tower] = setup.inventory[i].second;
      else
        it->second += setup.inventory[i].second;
    }
  }
  ReadMapDifficulty();
}

void CGameProfile::ClearBloonHunt() {
  huntEventID = "";
  huntType = 0;
  huntRound = 0;
  huntIndex = 0;
  huntMoney = 0;
  huntMoneyRange = Vec2(0, 0);
  huntAgents = 0;
  huntRespawnTime = 0;
}

void CGameProfile::AddCash(double amount) {
  cash += amount;
  Events(systems)->Send(new CMoneyUpdatedEvent(cash));
}

void CGameProfile::SpendCash(double amount) {
  cash = (cash < amount) ? 0.0 : cash - amount;
  Events(systems)->Send(new CMoneyUpdatedEvent(cash));
}

bool CGameProfile::Take(unsigned long tower) {
  TowerInventory::iterator it = inventory.find(tower);
  if (it == inventory.end() || it->second == 0) return false;
  --it->second;
  return true;
}

std::string CGameProfile::GetMapName() const {
  CJSONWrapper json(systems->files);
  json_spirit::mObject object = json.ReadObject("Assets/JSON/tracklist.json");
  JSON_PropertyReader reader;
  reader.SetObject(object);
  json_spirit::mArray tracks;
  reader.Read(tracks, "Tracks");
  for (size_t i = 0; i < tracks.size(); ++i) {
    reader.SetArray(tracks);
    json_spirit::mArray track;
    reader.ReadElement(track, i);
    reader.SetArray(track);
    std::string file, name;
    reader.ReadElement(name, 2);
    reader.ReadElement(file, 1);
    if (file == std::string(map)) return name;
  }
  return "Invalid";
}

void CGameProfile::SetPreferredMonkey(const CPreferredMonkeyInfo &o) { *preferredMonkey = o; }
const CPreferredMonkeyInfo *CGameProfile::GetPreferredMonkey() const { return preferredMonkey; }
void CGameProfile::SetMonkeyTeam(const CMonkeyTeamInfo &o) { *monkeyTeam = o; }
const CMonkeyTeamInfo *CGameProfile::GetMonkeyTeam() const { return monkeyTeam; }
void CGameProfile::SetTheCrucible(const CTheCrucibleInfo &o) { *theCrucible = o; }
const CTheCrucibleInfo *CGameProfile::GetTheCrucible() const { return theCrucible; }
std::string CGameProfile::GetTheCrucibleID() const { return theCrucible->eventID; }
long CGameProfile::GetTheCrucibleCycle() const { return theCrucible->cycle; }
void CGameProfile::SetMixNMatch(const CMixNMatchInfo &o) { *mixNMatch = o; }
const CMixNMatchInfo *CGameProfile::GetMixNMatch() const { return mixNMatch; }
std::string CGameProfile::GetMixNMatchID() const { return mixNMatch->eventID; }
long CGameProfile::GetMixNMatchCycle() const { return mixNMatch->cycle; }
