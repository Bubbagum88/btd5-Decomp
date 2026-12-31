// What the file of a game mode holds. Member names from its keys.
#pragma once
#include <string>
#include <utility>
#include <vector>

// A tower that stands on the track from the start.
struct STowerSetup {
  std::string type;
  std::vector<double> position;  // +0x18
  std::vector<int> upgrades;     // +0x30, levels of both paths
};
struct SGameSetup {
  SGameSetup() : health(0), money(0), bonusMoney(0), startRound(0), cratesUsed(0), extraTowers(1) {}
  int health;
  float money, bonusMoney;       // +0x4
  int startRound;                // +0xc
  int cratesUsed;                // +0x10
  unsigned long extraTowers;     // +0x18, flags of tower types
  std::vector<std::string> roundFiles;  // +0x20
  std::vector<std::pair<unsigned long, long> > inventory;  // +0x38, tower types and how many
  std::vector<STowerSetup> towers;  // +0x50
};
