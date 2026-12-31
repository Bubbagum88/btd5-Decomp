// Smaller things in the saved profile. Class names are ours.
#pragma once
#include <string>
#include <vector>
#include "reward.h"

struct SavedVersion {
  int major, minor, revision;
  template <class A> void Serialize(A &a, A &);
};

// A present from a friend.
struct FriendPresent {
  FriendPresent();                // 0x801eb8
  template <class A> void Serialize(A &a, A &);
  std::string friendName, friendId;
  ObfuscatedInt crates, bloonstones, cash, eventCurrency;  // +0x30
  bool claimed;                   // +0x70
  int type;
};

// A present from Ninja Kiwi.
struct Gift {
  template <class A> void Serialize(A &a, A &);
  std::string message;
  Reward reward;                  // +0x18
};

// When the pop-up for a kind of notification comes next.
struct NoteData {
  NoteData() : enabled(false), init(false), popupsSeen(0), nextPopupIn(0) {}
  template <class A> void Serialize(A &a, A &);
  int type;
  bool enabled, init;
  int popupsSeen, nextPopupIn;
};

// Contested territory: a player in the room, and the room.
struct TerritoryPlayer {
  TerritoryPlayer()
      : name(""), level(0), avatar(0), highestRound(0), bestRound(0), timeCaptured(0), previousTimes(0) {}
  template <class A> void Serialize(A &a, A &);
  std::string id, name;
  int level;                      // +0x30
  unsigned avatar;
  int highestRound, bestRound;
  unsigned long timeCaptured, previousTimes;  // +0x40
};
struct TerritoryData {
  template <class A> void Serialize(A &a, A &);
  int tier;
  std::string bucket, room, map;  // +0x8
  int seed;                       // +0x50
  std::string event;              // +0x58
  int period;                     // +0x70
  unsigned long startTime, lastUpdate, lastCollect;  // +0x78
  std::vector<TerritoryPlayer> players;  // +0x90
  int holding;                    // +0xa8
};

// How often adverts and offers were shown; TN = the time of the next one.
struct AdTracking {
  template <class A> void Serialize(A &a, A &);
  unsigned long gameStart;
  float spent;                    // +0x8
  unsigned long nextInterstitial; // +0x10
  int interstitials;
  unsigned long nextPrompt;       // +0x20
  int rewardedPrompts, rewardedSeen;
  unsigned long nextBoxPrompt;    // +0x30
  int boxPrompts;
  unsigned long nextCrossPromotion;  // +0x40
  int crossPromotions;
  unsigned long nextSalePrompt;   // +0x50
  int salePrompts;
};

// The event with the aliens.
struct UFO {
  UFO() : x(0), y(0), disabled(false) {}
  template <class A> void Serialize(A &a, A &);
  int x, y;
  bool disabled;
};
struct AlienEvent {
  template <class A> void Serialize(A &a, A &);
  unsigned long lastTap, lastVictory, lastIntro, lastOptIn;
  unsigned long lastVictoryOnboarding, lastBattleOnboarding;  // +0x20
  unsigned tapped;                // +0x30
  std::vector<UFO> ufos;          // +0x38
  bool optedIn;                   // +0x50
};
