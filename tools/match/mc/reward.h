// What a gift, a shop item or an event gives. Field names are ours, the names in
// the JSON are from the binary.
#pragma once
#include <string>
#include <utility>
#include "buildings.h"
#include "mc_min.h"

int SpecialItemIdFromString(const std::string &name);  // 0x861cd4

struct Reward {
  Reward();                       // 0x7b8788
  Reward(const Reward &o);        // 0x67504c
  template <class A> void Serialize(A &a, A &);
  ObfuscatedInt bloonstones, crates, eventCurrency, cash, spikes, spins, removeAds;
  ObfuscatedInt unlockTutorial, completeTutorial;  // +0x70
  ObfuscatedInt packs, ancientPacks, wildCardPacks;  // +0x90
  ObfuscatedInt boosts, bossBanes, bossChills, bossBlasts, bossWeakens;  // +0xc0
  ObfuscatedInt beaconRecharges, bossPowers;  // +0x110
  int item;                       // +0x130, a special item
  unsigned building;              // +0x134
  std::string purchase;           // +0x138
  std::pair<unsigned, unsigned> terrain;  // +0x150
  std::string id, name;           // +0x158
  int type;                       // +0x188
};
