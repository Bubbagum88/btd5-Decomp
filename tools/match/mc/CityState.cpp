// CCity: a new city, its quests, tower XP and the table of the levels. CCity is in the binary, member names are ours.
// MATCH 0x7eaa7c _ZN19CBloontoniumUpdatedD0Ev
// MATCH 0x7eaa84 _ZN22CActiveWallTypeUpdatedD0Ev
// MATCH 0x7e6218 _ZN5CCityC1Ev
// MATCH 0x7e6ac8 _ZN5CCity5ResetEv
// MATCH 0x7e7088 _ZN5CCity10SetProfileEPvP14CPlayerProfile
// MATCH 0x7e7104 _ZN5CCity15LoadRankGatewayEPv
// MATCH 0x7e7f98 _ZN5CCity10AddTowerXPEmf
// MATCH 0x7e88cc _ZN5CCity8AddQuestERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e8ec0 _ZN5CCity13CompleteQuestERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e9464 _ZNK5CCity9LevelCashEm
// MATCH 0x7e9490 _ZNK5CCity16LevelBloonstonesEm
// MATCH 0x7e96d0 _ZN5CCity15SetTowerUpgradeERKmji
// MATCH 0x7e9c2c _ZNK5CCity13HasUnknown1a0ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ea004 _ZN5CCity16SpendBloontoniumEj
// MATCH 0x7e6934 _ZN10ObfuscatedImEC2ERKmPKc
// MATCH 0x7e77b4 _ZNK5CCity7TowerXPERKm
// MATCH 0x7e81a4 _ZNK5CCity8HasQuestERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e83a0 _ZNK5CCity16GetQuestProgressERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x7e86f4 _ZNK5CCity16IsQuestCompletedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e87e0 _ZNK5CCity15IsQuestRewardedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e8b34 _ZN5CCity16SetQuestProgressERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_f
// MATCH 0x7e9368 _ZN5CCity16SetQuestRewardedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e99d0 _ZNK5CCity13HasUnknown188Ei
// MATCH 0x7e9a00 _ZN5CCity13AddUnknown188Ei
// MATCH 0x7e9a74 _ZN5CCity13AddUnknown1a0ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ea18c _ZN5CCity11SetWallTypeERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ea21c _ZN5CCity7AddTileEii
// MATCH 0x7ea5c8 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEERKT_
// MATCH 0x7ea710 _ZNKSt6__ndk13mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfNS_4lessIS6_EENS4_INS_4pairIKS6_fEEEEE16__find_equal_keyERPNS_16__tree_node_baseIPvEERSA_
// MATCH 0x7ea834 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEESK_RKT_
// MATCH 0x7ea958 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE16__construct_nodeIJRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSJ_IJEEEEEENS_10unique_ptrINS_11__tree_nodeIS8_PvEENS_22__tree_node_destructorINS5_ISR_EEEEEEDpOT_
// MATCH 0x7eace0 _ZNSt6__ndk16vectorI13QuestProgressNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x7eaf50 _ZNSt6__ndk16vectorI9GridPointNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x7eaa88 _ZN10MaskedCopyImE7PrepareEv
// MATCH 0x7eb0b4 _ZNSt6__ndk16vectorI10ObfuscatedImENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x7eb260 _ZN10ObfuscatedImEC2ERKS0_
#include "json_wrapper.h"
#include "json_reader.h"
#include "buildings.h"
#include "profile.h"

CCity::CCity()
    : systems(0), profile(0), unknown10(0), unknown14(0), level(1), xpDebt(0), cash(1000, "City Cash"), bloontonium(0, "Bloontonium"),
      honor(0, "Honour"), bloonResearch(-1), items(0), mvmTile(0, 0), unknown2d8(0), unknown2e0(-1) {
  Reset();
}

void CCity::Reset() {
  unknown10 = 0;
  unknown14 = 0;
  tiles.clear();
  level = ObfuscatedUInt(1);
  xp.floor = 0;
  xp.value = 0;
  double target = XPForLevel(level.Get());
  xp.limit = target;
  towerXP.clear();
  completedQuests.clear();
  rewardedQuests.clear();
  quests.clear();
  ownedUpgrades.clear();
  unknown170.clear();
  cash = ObfuscatedU64(1000, "default");
  bloontonium = ObfuscatedU64(0, "default");
  honor = ObfuscatedU64(0, "default");
  items = 0;
  bloonResearch = -1;
  wallType = "WallMudBrick";
  mvmStarted = false;
  openBattle = OpenBattle();
  unknown2a8 = false;
  unknown2b0.v.a = 0;
  unknown2b0.v.b = 0;
}

void CCity::SetProfile(void *files, CPlayerProfile *owner) {
  if (files) {
    profile = owner;
    LoadRankGateway(files);
    double target = XPForLevel(level.Get());
    xp.limit = target;
  }
}

void CCity::LoadRankGateway(void *files) {
  CJSONWrapper json(files);
  json_spirit::mObject all = json.ReadObject("Assets/JSON/ProfileDefinitions/RankGateway.json");
  JSON_PropertyReader reader;
  reader.SetObject(all);
  try {
    levelXP.clear();
    levelCash.clear();
    levelBloonstones.clear();
    {
      json_spirit::mArray values;
      reader.Read(values, "RankXP");
      reader.SetArray(values);
      for (unsigned i = 0; i < values.size(); ++i) levelXP.push_back(ObfuscatedU64(values[i].get_uint64(), "RankXP"));
    }
    reader.SetObject(all);
    {
      json_spirit::mArray values;
      reader.Read(values, "RewardCash");
      reader.SetArray(values);
      for (unsigned i = 0; i < values.size(); ++i) levelCash.push_back(ObfuscatedU64(values[i].get_uint64(), "RewardCash"));
    }
    reader.SetObject(all);
    {
      json_spirit::mArray values;
      reader.Read(values, "RewardBloonstones");
      reader.SetArray(values);
      for (unsigned i = 0; i < values.size(); ++i)
        levelBloonstones.push_back(ObfuscatedU64(values[i].get_uint64(), "RewardBloonstones"));
    }
  } catch (std::runtime_error &e) {
    throw JSON_IncompatibleTypeException(e.what(), "");
  }
}

float CCity::TowerXP(const unsigned long &tower) const {
  std::map<unsigned long, float>::const_iterator it = towerXP.find(tower);
  return it != towerXP.end() ? it->second : 0;
}

void CCity::AddTowerXP(unsigned long tower, float amount) {
  if (!profile->xpEnabled) return;
  float have = 0;
  if (towerXP.count(tower)) have = towerXP[tower];
  float now = have + amount;
  if (have > now) now = have;
  towerXP[tower] = now;
}

bool CCity::HasQuest(const std::string &id) const {
  for (std::vector<QuestProgress>::const_iterator it = quests.begin(); it != quests.end(); ++it)
    if (it->Id() == id) return true;
  return false;
}

float CCity::GetQuestProgress(const std::string &id, const std::string &goal) const {
  for (std::vector<QuestProgress>::const_iterator it = quests.begin(); it != quests.end(); ++it)
    if (it->Id() == id) return it->Get(goal);
  return 0;
}

bool CCity::IsQuestCompleted(const std::string &id) const {
  return std::find(completedQuests.begin(), completedQuests.end(), id) != completedQuests.end();
}

bool CCity::IsQuestRewarded(const std::string &id) const {
  return std::find(rewardedQuests.begin(), rewardedQuests.end(), id) != rewardedQuests.end();
}

void CCity::AddQuest(const std::string &id) {
  if (!HasQuest(id)) quests.push_back(QuestProgress(id));
}

void CCity::SetQuestProgress(const std::string &id, const std::string &goal, float value) {
  for (size_t i = 0; i < quests.size(); ++i)
    if (quests[i].Id() == id) {
      quests[i].Set(goal, value);
      return;
    }
}

void CCity::CompleteQuest(const std::string &id) {
  for (size_t i = 0; i < quests.size(); ++i)
    if (quests[i].Id() == id) {
      quests.erase(quests.begin() + i);
      break;
    }
  if (std::find(completedQuests.begin(), completedQuests.end(), id) == completedQuests.end()) completedQuests.push_back(id);
}

void CCity::SetQuestRewarded(const std::string &id) {
  if (!IsQuestRewarded(id)) rewardedQuests.push_back(id);
}

// What reaching the next level pays. Level 0 pays nothing.
unsigned long CCity::LevelCash(unsigned long level) const {
  if (level && __builtin_expect(level <= levelCash.size(), 1)) return levelCash[level - 1].Get();
  return 0;
}

unsigned long CCity::LevelBloonstones(unsigned long level) const {
  if (level && __builtin_expect(level <= levelBloonstones.size(), 1)) return levelBloonstones[level - 1].Get();
  return 0;
}

// Never lowers a level.
void CCity::SetTowerUpgrade(const unsigned long &tower, unsigned path, int level) {
  while (ownedUpgrades[tower].size() <= path) ownedUpgrades[tower].push_back(-1);
  ownedUpgrades[tower][path] = std::max(ownedUpgrades[tower][path], level);
}

bool CCity::HasUnknown188(int id) const { return std::find(unknown188.begin(), unknown188.end(), id) != unknown188.end(); }

void CCity::AddUnknown188(int id) {
  if (!HasUnknown188(id)) unknown188.push_back(id);
}

void CCity::AddUnknown1a0(const std::string &id) {
  if (!HasUnknown1a0(id)) unknown1a0.push_back(id);
}

bool CCity::HasUnknown1a0(std::string id) const {
  for (size_t i = 0; i < unknown1a0.size(); ++i)
    if (id == unknown1a0[i]) return true;
  return false;
}

bool CCity::SpendBloontonium(unsigned amount) {
  if (bloontonium.Get() < amount) return false;
  bloontonium.Set(bloontonium.Get() - amount);
  systems->bus->Post(new CBloontoniumUpdated(bloontonium.Get(), systems->cityManager->bloontoniumCapacity.Get()));
  return true;
}

void CCity::SetWallType(const std::string &type) {
  wallType = type;
  systems->bus->Post(new CActiveWallTypeUpdated());
}

void CCity::AddTile(int x, int y) { tiles.push_back(GridPoint(x, y)); }
