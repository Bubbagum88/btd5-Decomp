// The player's profile, written as JSON.
// MATCH 0x804aa0 _ZN14CPlayerProfile9WriteJSONER14JSONOutArchiveS1_
// MATCH 0x724dd4 _ZN14JSONOutArchive11BeginObjectEv
// MATCH 0x724e84 _ZNSt6__ndk15dequeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE9push_backERKS6_
// MATCH 0x724fc4 _ZNSt6__ndk15dequeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE19__add_back_capacityEv
// MATCH 0x72543c _ZNSt6__ndk114__split_bufferIPNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS7_EEE9push_backEOS7_
// MATCH 0x7255cc _ZNSt6__ndk114__split_bufferIPNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS7_EEE10push_frontEOS7_
// MATCH 0x72575c _ZNSt6__ndk114__split_bufferIPNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS4_IS7_EEE9push_backEOS7_
// MATCH 0x7258ec _ZNSt6__ndk114__split_bufferIPNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS4_IS7_EEE10push_frontERKS7_
// MATCH 0x7260c4 _ZN14JSONOutArchive3PutINSt6__ndk16vectorIN11json_spirit10Value_implINS3_13Config_vectorINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEEENS9_ISD_EEEEEEvRKT_b
// MATCH 0x726584 _ZN14JSONOutArchive3PutINSt6__ndk16vectorIN11json_spirit9Pair_implINS3_13Config_vectorINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEEENS9_ISD_EEEEEEvRKT_b
// MATCH 0x726b40 _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE21__push_back_slow_pathIRKSB_EEvOT_
// MATCH 0x726dbc _ZN11json_spirit9Pair_implINS_13Config_vectorINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEEC2ERKS8_RKNS_10Value_implIS9_EE
// MATCH 0x726ed0 _ZNSt6__ndk16vectorIN11json_spirit9Pair_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE21__push_back_slow_pathISB_EEvOT_
// MATCH 0x7271dc _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_13Config_vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE21__push_back_slow_pathISB_EEvOT_
// MATCH 0x73cc58 _ZN14JSONOutArchive10BeginArrayEv
// MATCH 0x82f9e0 _ZN14JSONOutArchive4SaveI12SavedVersionEEvRKT_
// MATCH 0x82fe94 _ZN14JSONOutArchive4SaveINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEERS_RKN5boost9unordered13unordered_setIT_NS9_4hashISC_EENS1_8equal_toISC_EENS5_ISC_EEEE
// MATCH 0x82ffe0 _ZN14JSONOutArchive4SaveINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEElEERS_RKNS1_3mapIT_T0_NS1_4lessISA_EENS5_INS1_4pairIKSA_SB_EEEEEE
// MATCH 0x83023c _ZN14JSONOutArchive4SaveIj10ObfuscatedIjEEERS_RKNSt6__ndk13mapIT_T0_NS4_4lessIS6_EENS4_9allocatorINS4_4pairIKS6_S7_EEEEEE
// MATCH 0x8304a4 _ZN14JSONOutArchive4SaveINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEERS_RKNS1_6vectorIT_NS5_ISA_EEEE
// MATCH 0x8305e8 _ZN14JSONOutArchive4SaveI8SpendingEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x83072c _ZN14JSONOutArchive4SaveI8SpendingEEvRKT_
// MATCH 0x8309f8 _ZN14JSONOutArchive4SaveINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEjEERS_RKNS1_3mapIT_T0_NS1_4lessISA_EENS5_INS1_4pairIKSA_SB_EEEEEE
// MATCH 0x830c54 _ZN14JSONOutArchive4SaveI5CCityEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x830d98 _ZN14JSONOutArchive4SaveI5CCityEEvRKT_
// MATCH 0x8331d4 _ZN14JSONOutArchive4SaveIiEERS_RKNSt6__ndk16vectorIT_NS2_9allocatorIS4_EEEE
// MATCH 0x8342f4 _ZN14JSONOutArchive4SaveIjEERS_RKNSt6__ndk16vectorIT_NS2_9allocatorIS4_EEEE
// MATCH 0x834438 _ZN14JSONOutArchive4SaveINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEfEERS_RKNS1_3mapIT_T0_NS1_4lessISA_EENS5_INS1_4pairIKSA_SB_EEEEEE
// MATCH 0x834694 _ZN14JSONOutArchive4SaveINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEmEERS_RKNS1_3mapIT_T0_NS1_4lessISA_EENS5_INS1_4pairIKSA_SB_EEEEEE
// MATCH 0x8348f0 _ZN14JSONOutArchive4SaveIjEERS_RKN5boost9unordered13unordered_setIT_NS2_4hashIS5_EENSt6__ndk18equal_toIS5_EENS8_9allocatorIS5_EEEE
// MATCH 0x834a3c _ZN14JSONOutArchive4SaveIlEERS_RKNSt6__ndk16vectorIT_NS2_9allocatorIS4_EEEE
// MATCH 0x834b80 _ZN14JSONOutArchive4SaveINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEbEERS_RKNS1_3mapIT_T0_NS1_4lessISA_EENS5_INS1_4pairIKSA_SB_EEEEEE
// MATCH 0x834ddc _ZN14JSONOutArchive4SaveI13TerritoryDataEEvRKT_
// MATCH 0x836058 _ZN14JSONOutArchive4SaveI13FriendPresentEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x83619c _ZN14JSONOutArchive4SaveI13FriendPresentEEvRKT_
// MATCH 0x836934 _ZN14JSONOutArchive4SaveI4GiftEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x836a78 _ZN14JSONOutArchive4SaveI4GiftEEvRKT_
// MATCH 0x836e7c _ZN14JSONOutArchive4SaveI10AdTrackingEEvRKT_
// MATCH 0x837908 _ZN14JSONOutArchive4SaveI8NoteDataEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x837a4c _ZN14JSONOutArchive4SaveI8NoteDataEEvRKT_
// MATCH 0x838018 _ZN14JSONOutArchive4SaveI10ObfuscatedIiEEERS_RKNSt6__ndk16vectorIT_NS4_9allocatorIS6_EEEE
// MATCH 0x838168 _ZN14JSONOutArchive4SaveI10AlienEventEEvRKT_
#include "save_archive.h"
#include "game_event.h"
#include "profile.h"
#include "string_helper.h"

template <class T> std::string Format(const std::string &format, T value);  // 0x697650
extern int analyticsThrottle;     // 0x15b65f8

class CBloonBeaconManager {
public:
  bool IsActive() const { return active; }
  GridPoint GetTile() const { return tile; }
  char pad0[0x1c];
  bool active;                          // +0x1c
  char pad20[0x18];
  GridPoint tile;                       // +0x38
};

// The account at Ninja Kiwi.
class Account {
public:
  static Account &Get();                // 0xc3cea8
  const std::string &Id() const;        // 0xc3d080
};

void CPlayerProfile::WriteJSON(JSONOutArchive &a, JSONOutArchive &) {
  a.Field(NamedValue<long>("LastSave", lastSave));
  a.Field(NamedValue<long>("CreatedTime", createdTime));
  a.Field(NamedValue<bool>("PreventAutoSignIn", preventAutoSignIn));
  std::string account = Account::Get().Id();
  if (account.size() != 0) a.Field(NamedValue<std::string>("NKAPIId", account));
  a.Field(NamedValue<int>("ControlScheme", int(inputKind)));
  a.Field(NamedValue<bool>("Music", music));
  a.Field(NamedValue<bool>("SFX", sounds));
  a.Field(NamedValue<bool>("AutoRoundStart", autoRoundStart));
  a.Field(NamedValue<bool>("Everyplay", everyplay));
  a.Field(NamedValue<std::string>("LangCode", language));
  a.Field(NamedValue<SavedVersion>("Version", version));
  a.Field(NamedValue<boost::unordered_set<std::string> >("OwnedIap", unlocks));
  a.Field(NamedValue<std::map<std::string, long> >("OfferTimers", offerTimers));
  a.Field(NamedValue<std::map<unsigned, ObfuscatedUInt> >("StoredBuildings", storedBuildings));
  a.Field(NamedValue<std::vector<std::string> >("ActivePrems", activePremiums));
  a.Field(NamedValue<std::vector<std::string> >("PurchasedPrems", ownedPremiums));
  a.Field(NamedValue<std::vector<Spending> >("BSHistory", spendings));
  a.Field(NamedValue<std::map<std::string, unsigned> >("AdViews", adViews));
  a.Field(NamedValue<unsigned>("PlaysSinceAd", playsSinceAd));
  a.Field(NamedValue<bool>("SeenAgeGate", seenAgeGate));
  a.Field(NamedValue<long>("SyncClock", syncClock));
  a.Field(NamedValue<bool>("AcceptedTOS", acceptedTerms));
  a.Field(NamedValue<std::vector<CCity> >("Cities", cities));
  a.Field(NamedValue<int>("CurrentCity", currentCity));
  a.Field(NamedValue<boost::unordered_set<std::string> >("UnlockedTracks", unlockedTracks));
  a.Field(NamedValue<ObfuscatedU64>("Bloonstones", bloonstones));
  a.Field(NamedValue<ObfuscatedUInt>("FreeSpins", bonusSpins));
  a.Field(NamedValue<ObfuscatedUInt>("FreeSpikes", redHotSpikes));
  a.Field(NamedValue<ObfuscatedUInt>("FreeBoosts", towerBoosts));
  a.Field(NamedValue<ObfuscatedUInt>("BossBanes", bossBanes));
  a.Field(NamedValue<ObfuscatedUInt>("BossChills", bossChills));
  a.Field(NamedValue<ObfuscatedUInt>("BossBlasts", bossBlasts));
  a.Field(NamedValue<ObfuscatedUInt>("BossWeakens", bossWeakens));
  a.Field(NamedValue<ObfuscatedUInt>("EventCurrency", eventCurrency));
  a.Field(NamedValue<unsigned>("easter_idx", easterIndex));
  a.Field(NamedValue<unsigned long>("lastFireworkLaunched", lastFirework));
  a.Field(NamedValue<std::string>("lastFireworkEventSeen", fireworkEvent));
  a.Field(NamedValue<bool>("seenFirstFireworkTutorial", seenFireworkTutorial1));
  a.Field(NamedValue<bool>("seenSecondFireworkTutorial", seenFireworkTutorial2));
  a.Field(NamedValue<bool>("seenFirstMKTutorial", seenKnowledgeTutorial1));
  a.Field(NamedValue<bool>("seenSecondMKTutorial", seenKnowledgeTutorial2));
  a.Field(NamedValue<ObfuscatedU64>("eventBloonstoneSpend_Normal", festivalSpent));
  a.Field(NamedValue<ObfuscatedU64>("eventBloonstoneSpend_Ancient", festivalSpentAncient));
  a.Field(NamedValue<std::string>("lastBloonstoneEventSeen", festivalEvent));
  a.Field(NamedValue<ObfuscatedU64>("eventLandGrab", landGrab));
  a.Field(NamedValue<std::string>("lastLandGrabSeen", landGrabEvent));
  a.Field(NamedValue<ObfuscatedUInt>("BloonBeaconRecharges", beaconRecharges));
  a.Field(NamedValue<std::string>("lastCollectibleSeen", collectibleEvent));
  a.Field(NamedValue<ObfuscatedU64>("CratesAvailable", crates));
  a.Field(NamedValue<ObfuscatedU64>("CratesWaiting", cratesWaiting));
  a.Field(NamedValue<int>("FriendsDone", friendsDone));
  a.Field(NamedValue<std::vector<unsigned> >("RequestCrateDays", crateRequests.days));
  a.Field(NamedValue<std::vector<std::string> >("RequestCrateIds", crateRequests.names));
  a.Field(NamedValue<std::vector<unsigned> >("SentCrateDays", cratesSent.days));
  a.Field(NamedValue<std::vector<std::string> >("SentCrateIds", cratesSent.names));
  a.Field(NamedValue<std::vector<unsigned> >("SentSeasonalGiftDays", giftsSent.days));
  a.Field(NamedValue<std::vector<std::string> >("SentSeasonalGiftIds", giftsSent.names));
  a.Field(NamedValue<std::vector<std::string> >("ViewedHelp", viewedHelp));
  a.Field(NamedValue<std::vector<std::string> >("ViewedAchievements", viewedAchievements));
  a.Field(NamedValue<std::vector<std::string> >("ViewedTowers", viewedTowers));
  a.Field(NamedValue<unsigned long>("CompletedTutorials", completedTutorials));
  a.Field(NamedValue<unsigned>("SeenTips", seenTips));
  a.Field(NamedValue<unsigned long>("BloonsPopped", pops));
  a.Field(NamedValue<unsigned long>("MOABsPopped", popsMOAB));
  a.Field(NamedValue<unsigned long>("BFBsPopped", popsBFB));
  a.Field(NamedValue<unsigned long>("ZOMGsPopped", popsZOMG));
  a.Field(NamedValue<unsigned long>("DDTsPopped", popsDDT));
  a.Field(NamedValue<unsigned long>("LeadPopped", popsLead));
  a.Field(NamedValue<unsigned long>("CeramicPopped", popsCeramic));
  a.Field(NamedValue<unsigned long>("CamoPopped", popsCamo));
  a.Field(NamedValue<unsigned long>("Honor", honorEarned));
  a.Field(NamedValue<unsigned long>("Chests", chests));
  a.Field(NamedValue<unsigned long>("SentAttacks", sentAttacks));
  a.Field(NamedValue<unsigned long>("WonAttacks", wonAttacks));
  a.Field(NamedValue<unsigned long>("SentRevenge", sentRevenge));
  a.Field(NamedValue<unsigned long>("WonRevenge", wonRevenge));
  a.Field(NamedValue<unsigned long>("AttemptedDef", defenses));
  a.Field(NamedValue<unsigned long>("WonDef", defensesWon));
  a.Field(NamedValue<unsigned long>("CurrentAStreak", attackStreak));
  a.Field(NamedValue<unsigned long>("BestAStreak", bestAttackStreak));
  a.Field(NamedValue<unsigned long>("CurrentDStreak", defenseStreak));
  a.Field(NamedValue<unsigned long>("BestDStreak", bestDefenseStreak));
  a.Field(NamedValue<unsigned long>("TotalPillaged", honorPillaged));
  a.Field(NamedValue<unsigned long>("SpiesPopped", spies));
  a.Field(NamedValue<unsigned long>("CTPlays", territoryPlays));
  a.Field(NamedValue<unsigned long>("CTWins", territoryWins));
  a.Field(NamedValue<unsigned long>("BattlesAttempted", battles));
  a.Field(NamedValue<unsigned long>("BattlesWon", battlesWon));
  a.Field(NamedValue<bool>("HasSeenMOAB", seenMOAB));
  a.Field(NamedValue<bool>("HasSeenBFB", seenBFB));
  a.Field(NamedValue<bool>("HasSeenZOMG", seenZOMG));
  a.Field(NamedValue<bool>("HasSeenDDT", seenDDT));
  a.Field(NamedValue<std::map<std::string, float> >("AchievementProg", achievements));
  a.Field(NamedValue<std::map<std::string, unsigned long> >("PubSubStamps", messageTimes));
  a.Field(NamedValue<boost::unordered_set<unsigned> >("ProviderLinkAttempts", linkAttempts));
  a.Field(NamedValue<long>("LastAttack", lastAttack));
  a.Field(NamedValue<std::vector<std::string> >("MatchIDs", matchIds));
  a.Field(NamedValue<std::vector<std::string> >("PlayerIDs", playerIds));
  a.Field(NamedValue<std::vector<std::string> >("PlayerNames", playerNames));
  a.Field(NamedValue<std::vector<long> >("Times", matchTimes));
  a.Field(NamedValue<std::map<std::string, bool> >("ExtraStrong", extraStrong));
  a.Field(NamedValue<TerritoryData>("CTData", territory));
  a.Field(NamedValue<std::string>("LastEventMissionCompleted", lastMission));
  a.Field(NamedValue<int>("NumEventActors", actors));
  a.Field(NamedValue<unsigned long>("LastEventActorSpawned", lastActor));
  a.Field(NamedValue<std::string>("LastEventId", actorEvent));
  a.Field(NamedValue<std::vector<FriendPresent> >("FriendPresents", presents));
  a.Field(NamedValue<std::vector<std::string> >("FriendsVisitedToday", friendsVisited));
  a.Field(NamedValue<std::vector<std::string> >("FriendBunnyIds", friendBunnies));
  a.Field(NamedValue<std::vector<unsigned> >("FriendBunnyVals", friendBunnyCounts));
  a.Field(NamedValue<long>("LastReset", lastReset));
  a.Field(NamedValue<std::vector<Gift> >("NKGifts", gifts));
  a.Field(NamedValue<AdTracking>("AdTrackingData", ads));
  a.Field(NamedValue<int>("AnalyticsThrottle", analyticsThrottle));
  a.Field(NamedValue<std::vector<NoteData> >("NoteData", notes));
  a.Field(NamedValue<bool>("SeenServerTime", seenServerTime));
  a.Field(NamedValue<unsigned long>("FirstServerTime", firstServerTime));
  a.Field(NamedValue<unsigned long>("OfflineTimer", offlineTimer));
  a.Field(NamedValue<float>("MK_GrowthRate", packChance.growthRate));
  a.Field(NamedValue<float>("MK_Curve", packChance.curve));
  a.Field(NamedValue<int>("MK_Charges", packChance.charges));
  a.Field(NamedValue<float>("MK_BonusProbability", packChance.bonusProbability));
  a.Field(NamedValue<int>("MK_GenerationsSinceHit", packChance.generationsSinceHit));
  a.Field(NamedValue<float>("MKB_GrowthRate", beaconPackChance.growthRate));
  a.Field(NamedValue<float>("MKB_Curve", beaconPackChance.curve));
  a.Field(NamedValue<int>("MKB_Charges", beaconPackChance.charges));
  a.Field(NamedValue<float>("MKB_BonusProbability", beaconPackChance.bonusProbability));
  a.Field(NamedValue<int>("MKB_GenerationsSinceHit", beaconPackChance.generationsSinceHit));
  for (int i = 1; i < 26; ++i) a.Field(NamedValue<ObfuscatedInt>(Format("MK_XP_%d", i), knowledgePoints[i]));
  a.Field(NamedValue<std::vector<int> >("MK_LastSeenXP", seenKnowledge));
  for (int i = 0; i < 26; ++i)
    for (int j = 0; j < 4; ++j)
      a.Field(NamedValue<bool>(StringHelper::Format("MK_Card_Unlocked_%d%d", i, j), knowledgeCards[i][j]));
  a.Field(NamedValue<std::vector<ObfuscatedInt> >("WildCards", wildCards));
  a.Field(NamedValue<ObfuscatedInt>("NormalPacks", packs));
  a.Field(NamedValue<ObfuscatedInt>("SpecialPacks", ancientPacks));
  a.Field(NamedValue<ObfuscatedInt>("WildCardPacks", wildCardPacks));
  a.Field(NamedValue<unsigned>("NormalPackQualitySeed", packQualitySeed));
  a.Field(NamedValue<unsigned>("SpecialPackQualitySeed", ancientPackQualitySeed));
  a.Field(NamedValue<unsigned>("NormalPackTypeSeed", packTypeSeed));
  a.Field(NamedValue<unsigned>("SpecialPackTypeSeed", ancientPackTypeSeed));
  a.Field(NamedValue<unsigned>("WildCardPackQualitySeed", wildCardPackSeed));
  a.Field(NamedValue<unsigned>("BountySeed", bountySeed));
  a.Field(NamedValue<unsigned long>("NewsEventPromptTime", newsPrompt));
  a.Field(NamedValue<unsigned>("NewsContentHash", newsHash));
  a.Field(NamedValue<bool>("BloonBeaconValid", systems->beacons->IsActive()));
  a.Field(NamedValue<int>("BloonBeaconX", systems->beacons->GetTile().x));
  a.Field(NamedValue<int>("BloonBeaconY", systems->beacons->GetTile().y));
  a.Field(NamedValue<ObfuscatedFloat>("BossHealth", bossHealth));
  a.Field(NamedValue<ObfuscatedInt>("BossLevel", bossRound));
  a.Field(NamedValue<std::string>("LastBossEventSeen", bossEvent));
  a.Field(NamedValue<ObfuscatedInt>("BossAttempt", bossAttempt));
  a.Field(NamedValue<AlienEvent>("MFSSaveData", alienEvent));
  a.Field(NamedValue<int>("HackCheck", hackCheck));
}
