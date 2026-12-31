// The player's profile, read from JSON.
// NEAR  0x80b03c _ZN14CPlayerProfile8ReadJSONER13JSONInArchiveS1_
#include "save_archive.h"
#include "profile.h"
#include "string_helper.h"

template <class T> std::string Format(const std::string &format, T value);  // 0x697650
extern int analyticsThrottle;     // 0x15b65f8

// This one value takes its name by move; what it is in the source isn't known.
struct MovedNamedValue {
  MovedNamedValue(std::string n, std::string &v) : name(std::move(n)), value(&v), found(true) {}
  operator const NamedValue<std::string> &() const { return reinterpret_cast<const NamedValue<std::string> &>(*this); }
  std::string name;
  std::string *value;
  bool found;
};

void CPlayerProfile::ReadJSON(JSONInArchive &a, JSONInArchive &) {
  a.Read(NamedValue<long>("LastSave", lastSave));
  a.Read(NamedValue<long>("CreatedTime", createdTime));
  a.Read(NamedValue<bool>("PreventAutoSignIn", preventAutoSignIn));
  MovedNamedValue account("NKAPIId", accountId);
  a.Read<std::string>(account);
  hasAccountId = account.found;
  int controls;
  a.Read(NamedValue<int>("ControlScheme", controls));
  a.Read(NamedValue<bool>("Music", music));
  a.Read(NamedValue<bool>("SFX", sounds));
  a.Read(NamedValue<bool>("AutoRoundStart", autoRoundStart));
  a.Read(NamedValue<bool>("Everyplay", everyplay));
  a.Read(NamedValue<std::string>("LangCode", language));
  a.Read(NamedValue<SavedVersion>("Version", version));
  std::vector<std::string> pending;
  a.Read(NamedValue<std::vector<std::string> >("PendingIap", pending));
  purchases.insert(purchases.end(), pending.begin(), pending.begin());  // adds nothing, a bug of the game
  a.Read(NamedValue<boost::unordered_set<std::string> >("OwnedIap", unlocks));
  a.Read(NamedValue<std::map<std::string, long> >("OfferTimers", offerTimers));
  a.Read(NamedValue<std::map<unsigned, ObfuscatedUInt> >("StoredBuildings", storedBuildings));
  a.Read(NamedValue<std::vector<std::string> >("ActivePrems", activePremiums));
  a.Read(NamedValue<std::vector<std::string> >("PurchasedPrems", ownedPremiums));
  a.Read(NamedValue<std::vector<Spending> >("BSHistory", spendings));
  a.Read(NamedValue<std::map<std::string, unsigned> >("AdViews", adViews));
  a.Read(NamedValue<unsigned>("PlaysSinceAd", playsSinceAd));
  a.Read(NamedValue<bool>("SeenAgeGate", seenAgeGate));
  a.Read(NamedValue<long>("SyncClock", syncClock));
  a.Read(NamedValue<bool>("AcceptedTOS", acceptedTerms));
  a.Read(NamedValue<std::vector<CCity> >("Cities", cities));
  a.Read(NamedValue<int>("CurrentCity", currentCity));
  a.Read(NamedValue<boost::unordered_set<std::string> >("UnlockedTracks", unlockedTracks));
  a.Read(NamedValue<ObfuscatedU64>("Bloonstones", bloonstones));
  a.Read(NamedValue<ObfuscatedUInt>("FreeSpins", bonusSpins));
  a.Read(NamedValue<ObfuscatedUInt>("FreeSpikes", redHotSpikes));
  a.Read(NamedValue<ObfuscatedUInt>("FreeBoosts", towerBoosts));
  a.Read(NamedValue<ObfuscatedUInt>("BossBanes", bossBanes));
  a.Read(NamedValue<ObfuscatedUInt>("BossChills", bossChills));
  a.Read(NamedValue<ObfuscatedUInt>("BossBlasts", bossBlasts));
  a.Read(NamedValue<ObfuscatedUInt>("BossWeakens", bossWeakens));
  a.Read(NamedValue<ObfuscatedUInt>("EventCurrency", eventCurrency));
  a.Read(NamedValue<unsigned>("easter_idx", easterIndex));
  a.Read(NamedValue<unsigned long>("lastFireworkLaunched", lastFirework));
  a.Read(NamedValue<std::string>("lastFireworkEventSeen", fireworkEvent));
  a.Read(NamedValue<bool>("seenFirstFireworkTutorial", seenFireworkTutorial1));
  a.Read(NamedValue<bool>("seenSecondFireworkTutorial", seenFireworkTutorial2));
  a.Read(NamedValue<bool>("seenFirstMKTutorial", seenKnowledgeTutorial1));
  a.Read(NamedValue<bool>("seenSecondMKTutorial", seenKnowledgeTutorial2));
  a.Read(NamedValue<ObfuscatedU64>("eventBloonstoneSpend_Normal", festivalSpent));
  a.Read(NamedValue<ObfuscatedU64>("eventBloonstoneSpend_Ancient", festivalSpentAncient));
  a.Read(NamedValue<std::string>("lastBloonstoneEventSeen", festivalEvent));
  a.Read(NamedValue<ObfuscatedU64>("eventLandGrab", landGrab));
  a.Read(NamedValue<std::string>("lastLandGrabSeen", landGrabEvent));
  a.Read(NamedValue<ObfuscatedUInt>("BloonBeaconRecharges", beaconRecharges));
  a.Read(NamedValue<std::string>("lastCollectibleSeen", collectibleEvent));
  a.Read(NamedValue<ObfuscatedU64>("CratesAvailable", crates));
  a.Read(NamedValue<ObfuscatedU64>("CratesWaiting", cratesWaiting));
  a.Read(NamedValue<int>("FriendsDone", friendsDone));
  a.Read(NamedValue<std::vector<unsigned> >("RequestCrateDays", crateRequests.days));
  a.Read(NamedValue<std::vector<std::string> >("RequestCrateIds", crateRequests.names));
  a.Read(NamedValue<std::vector<unsigned> >("SentCrateDays", cratesSent.days));
  a.Read(NamedValue<std::vector<std::string> >("SentCrateIds", cratesSent.names));
  a.Read(NamedValue<std::vector<unsigned> >("SentSeasonalGiftDays", giftsSent.days));
  a.Read(NamedValue<std::vector<std::string> >("SentSeasonalGiftIds", giftsSent.names));
  a.Read(NamedValue<std::vector<std::string> >("ViewedHelp", viewedHelp));
  a.Read(NamedValue<std::vector<std::string> >("ViewedAchievements", viewedAchievements));
  a.Read(NamedValue<std::vector<std::string> >("ViewedTowers", viewedTowers));
  a.Read(NamedValue<unsigned long>("CompletedTutorials", completedTutorials));
  a.Read(NamedValue<unsigned>("SeenTips", seenTips));
  a.Read(NamedValue<unsigned long>("BloonsPopped", pops));
  a.Read(NamedValue<unsigned long>("MOABsPopped", popsMOAB));
  a.Read(NamedValue<unsigned long>("BFBsPopped", popsBFB));
  a.Read(NamedValue<unsigned long>("ZOMGsPopped", popsZOMG));
  a.Read(NamedValue<unsigned long>("DDTsPopped", popsDDT));
  a.Read(NamedValue<unsigned long>("LeadPopped", popsLead));
  a.Read(NamedValue<unsigned long>("CeramicPopped", popsCeramic));
  a.Read(NamedValue<unsigned long>("CamoPopped", popsCamo));
  a.Read(NamedValue<unsigned long>("Honor", honorEarned));
  a.Read(NamedValue<unsigned long>("Chests", chests));
  a.Read(NamedValue<unsigned long>("SentAttacks", sentAttacks));
  a.Read(NamedValue<unsigned long>("WonAttacks", wonAttacks));
  a.Read(NamedValue<unsigned long>("SentRevenge", sentRevenge));
  a.Read(NamedValue<unsigned long>("WonRevenge", wonRevenge));
  a.Read(NamedValue<unsigned long>("AttemptedDef", defenses));
  a.Read(NamedValue<unsigned long>("WonDef", defensesWon));
  a.Read(NamedValue<unsigned long>("CurrentAStreak", attackStreak));
  a.Read(NamedValue<unsigned long>("BestAStreak", bestAttackStreak));
  a.Read(NamedValue<unsigned long>("CurrentDStreak", defenseStreak));
  a.Read(NamedValue<unsigned long>("BestDStreak", bestDefenseStreak));
  a.Read(NamedValue<unsigned long>("TotalPillaged", honorPillaged));
  a.Read(NamedValue<unsigned long>("SpiesPopped", spies));
  a.Read(NamedValue<unsigned long>("CTPlays", territoryPlays));
  a.Read(NamedValue<unsigned long>("CTWins", territoryWins));
  a.Read(NamedValue<unsigned long>("BattlesAttempted", battles));
  a.Read(NamedValue<unsigned long>("BattlesWon", battlesWon));
  a.Read(NamedValue<bool>("HasSeenMOAB", seenMOAB));
  a.Read(NamedValue<bool>("HasSeenBFB", seenBFB));
  a.Read(NamedValue<bool>("HasSeenZOMG", seenZOMG));
  a.Read(NamedValue<bool>("HasSeenDDT", seenDDT));
  a.Read(NamedValue<std::map<std::string, float> >("AchievementProg", achievements));
  a.Read(NamedValue<std::map<std::string, unsigned long> >("PubSubStamps", messageTimes));
  a.Read(NamedValue<boost::unordered_set<unsigned> >("ProviderLinkAttempts", linkAttempts));
  a.Read(NamedValue<long>("LastAttack", lastAttack));
  a.Read(NamedValue<std::vector<std::string> >("MatchIDs", matchIds));
  a.Read(NamedValue<std::vector<std::string> >("PlayerIDs", playerIds));
  a.Read(NamedValue<std::vector<std::string> >("PlayerNames", playerNames));
  a.Read(NamedValue<std::vector<long> >("Times", matchTimes));
  a.Read(NamedValue<std::map<std::string, bool> >("ExtraStrong", extraStrong));
  a.Read(NamedValue<TerritoryData>("CTData", territory));
  a.Read(NamedValue<std::string>("LastEventMissionCompleted", lastMission));
  a.Read(NamedValue<int>("NumEventActors", actors));
  a.Read(NamedValue<unsigned long>("LastEventActorSpawned", lastActor));
  a.Read(NamedValue<std::string>("LastEventId", actorEvent));
  a.Read(NamedValue<std::vector<FriendPresent> >("FriendPresents", presents));
  a.Read(NamedValue<std::vector<std::string> >("FriendsVisitedToday", friendsVisited));
  a.Read(NamedValue<std::vector<std::string> >("FriendBunnyIds", friendBunnies));
  a.Read(NamedValue<std::vector<unsigned> >("FriendBunnyVals", friendBunnyCounts));
  a.Read(NamedValue<long>("LastReset", lastReset));
  a.Read(NamedValue<std::vector<Gift> >("NKGifts", gifts));
  a.Read(NamedValue<AdTracking>("AdTrackingData", ads));
  a.Read(NamedValue<int>("AnalyticsThrottle", analyticsThrottle));
  a.Read(NamedValue<std::vector<NoteData> >("NoteData", notes));
  a.Read(NamedValue<bool>("SeenServerTime", seenServerTime));
  a.Read(NamedValue<unsigned long>("FirstServerTime", firstServerTime));
  a.Read(NamedValue<unsigned long>("OfflineTimer", offlineTimer));
  a.Read(NamedValue<float>("MK_GrowthRate", packChance.growthRate));
  a.Read(NamedValue<float>("MK_Curve", packChance.curve));
  a.Read(NamedValue<int>("MK_Charges", packChance.charges));
  a.Read(NamedValue<float>("MK_BonusProbability", packChance.bonusProbability));
  a.Read(NamedValue<int>("MK_GenerationsSinceHit", packChance.generationsSinceHit));
  a.Read(NamedValue<float>("MKB_GrowthRate", beaconPackChance.growthRate));
  a.Read(NamedValue<float>("MKB_Curve", beaconPackChance.curve));
  a.Read(NamedValue<int>("MKB_Charges", beaconPackChance.charges));
  a.Read(NamedValue<float>("MKB_BonusProbability", beaconPackChance.bonusProbability));
  a.Read(NamedValue<int>("MKB_GenerationsSinceHit", beaconPackChance.generationsSinceHit));
  for (int i = 1; i < 26; ++i) a.Read(NamedValue<ObfuscatedInt>(Format("MK_XP_%d", i), knowledgePoints[i]));
  a.Read(NamedValue<std::vector<int> >("MK_LastSeenXP", seenKnowledge));
  for (int i = 0; i < 26; ++i)
    for (int j = 0; j < 4; ++j)
      a.Read(NamedValue<bool>(StringHelper::Format("MK_Card_Unlocked_%d%d", i, j), knowledgeCards[i][j]));
  a.Read(NamedValue<std::vector<ObfuscatedInt> >("WildCards", wildCards));
  a.Read(NamedValue<ObfuscatedInt>("NormalPacks", packs));
  a.Read(NamedValue<ObfuscatedInt>("SpecialPacks", ancientPacks));
  a.Read(NamedValue<ObfuscatedInt>("WildCardPacks", wildCardPacks));
  a.Read(NamedValue<unsigned>("NormalPackQualitySeed", packQualitySeed));
  a.Read(NamedValue<unsigned>("SpecialPackQualitySeed", ancientPackQualitySeed));
  a.Read(NamedValue<unsigned>("NormalPackTypeSeed", packTypeSeed));
  a.Read(NamedValue<unsigned>("SpecialPackTypeSeed", ancientPackTypeSeed));
  a.Read(NamedValue<unsigned>("WildCardPackQualitySeed", wildCardPackSeed));
  a.Read(NamedValue<unsigned>("BountySeed", bountySeed));
  a.Read(NamedValue<unsigned long>("NewsEventPromptTime", newsPrompt));
  a.Read(NamedValue<unsigned>("NewsContentHash", newsHash));
  a.Read(NamedValue<bool>("BloonBeaconValid", beaconValid));
  a.Read(NamedValue<int>("BloonBeaconX", beaconX));
  a.Read(NamedValue<int>("BloonBeaconY", beaconY));
  a.Read(NamedValue<ObfuscatedFloat>("BossHealth", bossHealth));
  a.Read(NamedValue<ObfuscatedInt>("BossLevel", bossRound));
  a.Read(NamedValue<std::string>("LastBossEventSeen", bossEvent));
  a.Read(NamedValue<ObfuscatedInt>("BossAttempt", bossAttempt));
  a.Read(NamedValue<int>("HackCheck", hackCheck));
  a.Read(NamedValue<AlienEvent>("MFSSaveData", alienEvent));
  unknownc1d = false;
  g_clock.offset = clockOffset;
  inputKind = controls;
}
