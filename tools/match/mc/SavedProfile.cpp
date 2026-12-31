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
  a.Field(NamedValue<long>("LastSave", lastSave));
  a.Field(NamedValue<long>("CreatedTime", createdTime));
  a.Field(NamedValue<bool>("PreventAutoSignIn", preventAutoSignIn));
  MovedNamedValue account("NKAPIId", accountId);
  a.Field<std::string>(account);
  hasAccountId = account.found;
  int controls;
  a.Field(NamedValue<int>("ControlScheme", controls));
  a.Field(NamedValue<bool>("Music", music));
  a.Field(NamedValue<bool>("SFX", sounds));
  a.Field(NamedValue<bool>("AutoRoundStart", autoRoundStart));
  a.Field(NamedValue<bool>("Everyplay", everyplay));
  a.Field(NamedValue<std::string>("LangCode", language));
  a.Field(NamedValue<SavedVersion>("Version", version));
  std::vector<std::string> pending;
  a.Field(NamedValue<std::vector<std::string> >("PendingIap", pending));
  purchases.insert(purchases.end(), pending.begin(), pending.begin());  // adds nothing, a bug of the game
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
  a.Field(NamedValue<std::vector<CCityProfile> >("Cities", cities));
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
  a.Field(NamedValue<std::vector<std::string> >("MatchIDs", matches.matchIds));
  a.Field(NamedValue<std::vector<std::string> >("PlayerIDs", matches.playerIds));
  a.Field(NamedValue<std::vector<std::string> >("PlayerNames", matches.playerNames));
  a.Field(NamedValue<std::vector<long> >("Times", matches.times));
  a.Field(NamedValue<std::map<std::string, bool> >("ExtraStrong", matches.extraStrong));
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
  a.Field(NamedValue<ObfuscatedInt>("NormalPacks", packs[0]));
  a.Field(NamedValue<ObfuscatedInt>("SpecialPacks", packs[1]));
  a.Field(NamedValue<ObfuscatedInt>("WildCardPacks", packs[2]));
  a.Field(NamedValue<unsigned>("NormalPackQualitySeed", packQualitySeed));
  a.Field(NamedValue<unsigned>("SpecialPackQualitySeed", ancientPackQualitySeed));
  a.Field(NamedValue<unsigned>("NormalPackTypeSeed", packTypeSeed));
  a.Field(NamedValue<unsigned>("SpecialPackTypeSeed", ancientPackTypeSeed));
  a.Field(NamedValue<unsigned>("WildCardPackQualitySeed", wildCardPackSeed));
  a.Field(NamedValue<unsigned>("BountySeed", bountySeed));
  a.Field(NamedValue<unsigned long>("NewsEventPromptTime", newsPrompt));
  a.Field(NamedValue<unsigned>("NewsContentHash", newsHash));
  a.Field(NamedValue<bool>("BloonBeaconValid", beaconValid));
  a.Field(NamedValue<int>("BloonBeaconX", beaconX));
  a.Field(NamedValue<int>("BloonBeaconY", beaconY));
  a.Field(NamedValue<ObfuscatedFloat>("BossHealth", bossHealth));
  a.Field(NamedValue<ObfuscatedInt>("BossLevel", bossRound));
  a.Field(NamedValue<std::string>("LastBossEventSeen", bossEvent));
  a.Field(NamedValue<ObfuscatedInt>("BossAttempt", bossAttempt));
  a.Field(NamedValue<int>("HackCheck", hackCheck));
  a.Field(NamedValue<AlienEvent>("MFSSaveData", alienEvent));
  unknownc1d = false;
  g_clock.offset = clockOffset;
  inputKind = controls;
}
