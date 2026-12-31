// What each class of the saved profile keeps, for reading and for writing (one template for both).
#pragma once
#include "save_archive.h"
#include "profile.h"
#include "profile_parts.h"
#include "bloon_research.h"

template <class A> void Spending::Serialize(A &a, A &) {
  a.Field(NamedValue<unsigned>("a", amount));
  a.Field(NamedValue<std::string>("r", on));
  a.Field(NamedValue<unsigned long>("t", time));
}

template <class A> void CappedCounter::Serialize(A &a, A &) {
  a.Field(NamedValue<ObfuscatedDouble>("Xp", value));
  a.Field(NamedValue<ObfuscatedDouble>("Start", floor));
  a.Field(NamedValue<ObfuscatedDouble>("RequiredXP", limit));
}

template <class A> void QuestProgress::Serialize(A &a, A &) {
  a.Field(NamedValue<std::string>("QuestID", id));
  a.Field(NamedValue<std::map<std::string, float>>("Progress", goals));
}

template <class A> void BattleMatch::Serialize(A &a, A &) {
  a.Field(NamedValue<std::string>("MatchID", matchId));
  a.Field(NamedValue<std::string>("GameID", gameId));
}

template <class A> void OpenBattle::Serialize(A &a, A &) {
  a.Field(NamedValue<BattleMatch>("Match", match));
  a.Field(NamedValue<bool>("Pacifist", pacifist));
}

template <class A> void DefenseProgress::Serialize(A &a, A &) {
  a.Field(NamedValue<GridPoint>("TileIndex", tile));
  a.Field(NamedValue<unsigned>("RoundReached", roundReached));
  a.Field(NamedValue<unsigned>("TotalRounds", totalRounds));
}

template <class A> void FriendPresent::Serialize(A &a, A &) {
  a.Field(NamedValue<std::string>("FriendName", friendName));
  a.Field(NamedValue<std::string>("FriendID", friendId));
  a.Field(NamedValue<ObfuscatedInt>("Crates", crates));
  a.Field(NamedValue<ObfuscatedInt>("Bloonstones", bloonstones));
  a.Field(NamedValue<ObfuscatedInt>("Cash", cash));
  a.Field(NamedValue<ObfuscatedInt>("EventCurrency", eventCurrency));
  a.Field(NamedValue<bool>("Claimed", claimed));
  a.Field(NamedValue<int>("Type", type));
}

template <class A> void Gift::Serialize(A &a, A &) {
  a.Field(NamedValue<std::string>("msg", message));
  a.Field(NamedValue<Reward>("r", reward));
}

template <class A> void NoteData::Serialize(A &a, A &) {
  int kind;
  if (A::kReading)
    a.Field(NamedValue<int>("type", kind));
  else
    a.Field(NamedValue<int>("type", int(type)));
  a.Field(NamedValue<bool>("enabled", enabled));
  a.Field(NamedValue<bool>("init", init));
  a.Field(NamedValue<int>("popupsSeen", popupsSeen));
  a.Field(NamedValue<int>("nextPopupIn", nextPopupIn));
  if (A::kReading) type = kind;
}

template <class A> void TerritoryPlayer::Serialize(A &a, A &) {
  a.Field(NamedValue<std::string>("Id", id));
  a.Field(NamedValue<std::string>("Name", name));
  a.Field(NamedValue<int>("Level", level));
  a.Field(NamedValue<unsigned>("Avatar", avatar));
  a.Field(NamedValue<int>("HighestRound", highestRound));
  if (A::kReading) bestRound = highestRound;       // files without BestRound
  a.Field(NamedValue<int>("BestRound", bestRound));
  a.Field(NamedValue<unsigned long>("TimeCaptured", timeCaptured));
  a.Field(NamedValue<unsigned long>("PrevTimes", previousTimes));
}

template <class A> void TerritoryData::Serialize(A &a, A &) {
  a.Field(NamedValue<int>("tier", tier));
  a.Field(NamedValue<std::string>("mm_bucket", bucket));
  a.Field(NamedValue<std::string>("room", room));
  a.Field(NamedValue<std::string>("map", map));
  a.Field(NamedValue<int>("seed", seed));
  a.Field(NamedValue<std::string>("event", event));
  a.Field(NamedValue<int>("period", period));
  a.Field(NamedValue<unsigned long>("start_time", startTime));
  a.Field(NamedValue<unsigned long>("last_update", lastUpdate));
  a.Field(NamedValue<unsigned long>("last_collect", lastCollect));
  a.Field(NamedValue<std::vector<TerritoryPlayer>>("players", players));
  a.Field(NamedValue<int>("holdingindex", holding));
}

template <class A> void AdTracking::Serialize(A &a, A &) {
  a.Field(NamedValue<unsigned long>("GameStartTime", gameStart));
  a.Field(NamedValue<float>("GameSpend", spent));
  a.Field(NamedValue<unsigned long>("TNInterstitial", nextInterstitial));
  a.Field(NamedValue<int>("NInterstitial", interstitials));
  a.Field(NamedValue<unsigned long>("TNPrompt", nextPrompt));
  a.Field(NamedValue<int>("NRewardedPrompts", rewardedPrompts));
  a.Field(NamedValue<int>("NRewardedSeen", rewardedSeen));
  a.Field(NamedValue<unsigned long>("TNBoxPrompt", nextBoxPrompt));
  a.Field(NamedValue<int>("NBoxPrompts", boxPrompts));
  a.Field(NamedValue<unsigned long>("TNCrossPromo", nextCrossPromotion));
  a.Field(NamedValue<int>("NCrossPromo", crossPromotions));
  a.Field(NamedValue<unsigned long>("TNSalePrompt", nextSalePrompt));
  a.Field(NamedValue<int>("NSalePrompts", salePrompts));
}

template <class A> void UFO::Serialize(A &a, A &) {
  a.Field(NamedValue<int>("BuildingX", x));
  a.Field(NamedValue<int>("BuildingY", y));
  a.Field(NamedValue<bool>("Disabled", disabled));
}

template <class A> void AlienEvent::Serialize(A &a, A &) {
  a.Field(NamedValue<unsigned long>("LastAlienTapTimestamp", lastTap));
  a.Field(NamedValue<unsigned long>("LastVictoryTimestamp", lastVictory));
  a.Field(NamedValue<unsigned long>("LastIntroTimestamp", lastIntro));
  a.Field(NamedValue<unsigned>("NumAliensTapped", tapped));
  a.Field(NamedValue<std::vector<UFO>>("UFOs", ufos));
  a.Field(NamedValue<bool>("OptedIntoEvent", optedIn));
  a.Field(NamedValue<unsigned long>("LastOptInTimestamp", lastOptIn));
  a.Field(NamedValue<unsigned long>("LastVictoryOnboardingTimestamp", lastVictoryOnboarding));
  a.Field(NamedValue<unsigned long>("LastBattleOnboardingTimestamp", lastBattleOnboarding));
}

template <class A> void Reward::Serialize(A &a, A &) {
  a.Field(NamedValue<ObfuscatedInt>("Bloonstones", bloonstones));
  a.Field(NamedValue<ObfuscatedInt>("Crates", crates));
  a.Field(NamedValue<ObfuscatedInt>("EventCurrency", eventCurrency));
  a.Field(NamedValue<ObfuscatedInt>("Cash", cash));
  a.Field(NamedValue<ObfuscatedInt>("Spikes", spikes));
  a.Field(NamedValue<ObfuscatedInt>("Spins", spins));
  a.Field(NamedValue<ObfuscatedInt>("RemoveAds", removeAds));
  a.Field(NamedValue<std::string>("ID", id));
  a.Field(NamedValue<std::string>("Name", name));
  a.Field(NamedValue<int>("Type", type));
  a.Field(NamedValue<std::string>("IAP", purchase));
  std::string text;
  a.Field(NamedValue<std::string>("Item", text));
  item = SpecialItemIdFromString(text);
  building = -1;
  std::string buildingName;
  a.Field(NamedValue<std::string>("Building", buildingName));
  if (buildingName.size() != 0)
    building = HashBuildingId(buildingName);
  else
    a.Field(NamedValue<unsigned>("BuildingUnlock", building));
  a.Field(NamedValue<ObfuscatedInt>("MKNormalPacks", packs));
  a.Field(NamedValue<ObfuscatedInt>("MKSpecialPacks", ancientPacks));
  a.Field(NamedValue<ObfuscatedInt>("MKWildcardPacks", wildCardPacks));
  a.Field(NamedValue<ObfuscatedInt>("Boosts", boosts));
  a.Field(NamedValue<ObfuscatedInt>("BossBanes", bossBanes));
  a.Field(NamedValue<ObfuscatedInt>("BossChills", bossChills));
  a.Field(NamedValue<ObfuscatedInt>("BossBlasts", bossBlasts));
  a.Field(NamedValue<ObfuscatedInt>("BossWeakens", bossWeakens));
  a.Field(NamedValue<ObfuscatedInt>("BloonBeaconRecharges", beaconRecharges));
  a.Field(NamedValue<ObfuscatedInt>("AllBossPowers", bossPowers));
  a.Field(NamedValue<std::pair<unsigned, unsigned> >("TerrainMod", terrain));
  a.Field(NamedValue<ObfuscatedInt>("UnlockTutorial", unlockTutorial));
  a.Field(NamedValue<ObfuscatedInt>("CompleteTutorial", completeTutorial));
}

// Writing leaves out the special item, so a kept reward loses it. The building is written as its number.
template <> inline void Reward::Serialize(JSONOutArchive &a, JSONOutArchive &) {
  a.Field(NamedValue<ObfuscatedInt>("Bloonstones", bloonstones));
  a.Field(NamedValue<ObfuscatedInt>("EventCurrency", eventCurrency));
  a.Field(NamedValue<ObfuscatedInt>("Crates", crates));
  a.Field(NamedValue<ObfuscatedInt>("Cash", cash));
  a.Field(NamedValue<ObfuscatedInt>("Spikes", spikes));
  a.Field(NamedValue<ObfuscatedInt>("Spins", spins));
  a.Field(NamedValue<ObfuscatedInt>("RemoveAds", removeAds));
  a.Field(NamedValue<std::string>("ID", id));
  a.Field(NamedValue<std::string>("Name", name));
  a.Field(NamedValue<int>("Type", type));
  a.Field(NamedValue<unsigned>("BuildingUnlock", building));
  if (purchase.size() != 0) a.Field(NamedValue<std::string>("IAP", purchase));
  a.Field(NamedValue<ObfuscatedInt>("MKNormalPacks", packs));
  a.Field(NamedValue<ObfuscatedInt>("MKSpecialPacks", ancientPacks));
  a.Field(NamedValue<ObfuscatedInt>("MKWildcardPacks", wildCardPacks));
  a.Field(NamedValue<ObfuscatedInt>("Boosts", boosts));
  a.Field(NamedValue<ObfuscatedInt>("BossBanes", bossBanes));
  a.Field(NamedValue<ObfuscatedInt>("BossChills", bossChills));
  a.Field(NamedValue<ObfuscatedInt>("BossBlasts", bossBlasts));
  a.Field(NamedValue<ObfuscatedInt>("BossWeakens", bossWeakens));
  a.Field(NamedValue<ObfuscatedInt>("BloonBeaconRecharges", beaconRecharges));
  a.Field(NamedValue<ObfuscatedInt>("AllBossPowers", bossPowers));
  a.Field(NamedValue<std::pair<unsigned, unsigned> >("TerrainMod", terrain));
  a.Field(NamedValue<ObfuscatedInt>("UnlockTutorial", unlockTutorial));
  a.Field(NamedValue<ObfuscatedInt>("CompleteTutorial", completeTutorial));
}
