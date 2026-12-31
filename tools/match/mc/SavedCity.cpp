// The saved city, read from JSON.
// MATCH 0x81407c _ZN13JSONInArchive5FieldINSt6__ndk16vectorI5CCityNS1_9allocatorIS3_EEEEEERS_RK10NamedValueIT_E
// MATCH 0x83a9e8 _ZN13JSONInArchive4LoadI5CCityEERS_RNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x824bd8 _ZN13JSONInArchive4LoadI5CCityEEvRT_
// MATCH 0x824d6c _ZN5CCity9SerializeI13JSONInArchiveEEvRT_S3_
// MATCH 0x81f5b0 _ZN5CCityC2ERKS_
// MATCH 0x8202b8 _ZNSt6__ndk16vectorI13QuestProgressNS_9allocatorIS1_EEEC2ERKS4_
// MATCH 0x820498 _ZN10ObfuscatedIdEC2ERKS0_
// MATCH 0x82d458 _ZNSt6__ndk16vectorI5CCityNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "save_archive.h"
#include "profile.h"

template <class A> void CCity::Serialize(A &a, A &) {
  a.Field(NamedValue<unsigned>("TerrainSeed", terrainSeed));  // +0x10
  a.Field(NamedValue<unsigned>("TerrainVersion", terrainVersion));  // +0x14
  a.Field(NamedValue<std::vector<std::pair<unsigned, unsigned> > >("TerrainMods", terrainChanges));  // +0x18
  if (terrainVersion == 0) terrainVersion = 1;
  a.Field(NamedValue<ObfuscatedUInt>("Rank", level));  // +0x30
  a.Field(NamedValue<CappedCounter>("R.Progress", xp));  // +0x40
  a.Field(NamedValue<ObfuscatedInt>("XPDebt", xpDebt));  // +0xa0
  a.Field(NamedValue<std::map<unsigned long, float> >("TowerXP", towerXP));  // +0xb0
  a.Field(NamedValue<std::vector<std::string> >("CompleteQuests", completedQuests));  // +0xc8
  a.Field(NamedValue<std::vector<std::string> >("ViewedQuests", viewedQuests));  // +0xe0
  a.Field(NamedValue<std::vector<QuestProgress> >("ActiveQuests", quests));  // +0xf8
  a.Field(NamedValue<std::map<unsigned long, std::vector<int> > >("TowerLevelUps", ownedUpgrades));  // +0x158
  a.Field(NamedValue<std::map<unsigned long, std::vector<int> > >("TowerLevelSeen", seenUpgrades));  // +0x170
  a.Field(NamedValue<std::vector<unsigned> >("BuildingUnlocks", unlockedBuildings));  // +0x188
  a.Field(NamedValue<std::vector<std::string> >("NewItemsSeen", seenItems));  // +0x1a0
  a.Field(NamedValue<std::vector<std::string> >("CompSpecialMissions", completedMissions));  // +0x1b8
  a.Field(NamedValue<ObfuscatedU64>("Cash", cash));  // +0x1d0
  a.Field(NamedValue<ObfuscatedU64>("Bloontonium", bloontonium));  // +0x1f0
  a.Field(NamedValue<ObfuscatedU64>("Honour", honor));  // +0x210
  a.Field(NamedValue<ObfuscatedInt>("BloonResearch", bloonResearch));  // +0x230
  a.Field(NamedValue<unsigned>("SpecialItems", items));  // +0x240
  a.Field(NamedValue<std::string>("ActiveWall", wallType));  // +0x248
  a.Field(NamedValue<bool>("IsInMVM", mvmStarted));  // +0x260
  a.Field(NamedValue<DefenseProgress>("DefenseProgress", defense));  // +0x264
  a.Field(NamedValue<OpenBattle>("Registration", openBattle));  // +0x278
  a.Field(NamedValue<long>("PacifistPrompt", pacifistPrompt));  // +0x2b0
  a.Field(NamedValue<long>("CTReminderSeen", territoryReminder));  // +0x2b8
  a.Field(NamedValue<std::string>("CTMilestoneId", territoryMilestone.first));  // +0x2c0
  a.Field(NamedValue<unsigned long>("CTMilestoneReached", territoryMilestone.second));  // +0x2d8
  a.Field(NamedValue<int>("LastCTRewardClaimed", territoryReward));  // +0x2e0
}

template JSONInArchive &JSONInArchive::Field(const NamedValue<std::vector<CCity> > &);
