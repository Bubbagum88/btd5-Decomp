// What a game starts with. SGameSetup is in the binary, member names follow the JSON files.
#pragma once
#include <string>
#include <utility>
#include <vector>

// A type of tower (one bit) and how many there are.
typedef std::pair<unsigned long, unsigned long> InventoryItem;
struct PlacedTower {
  std::string type;
  std::vector<double> position;         // +0x18
  std::vector<int> upgrades;            // +0x30
};
struct SGameSetup {
  SGameSetup() : health(0), money(0.f), startRound(0) {}
  int health;
  float money;
  int startRound;
  std::vector<std::string> roundFiles;  // +0x10
  std::vector<InventoryItem> inventory; // +0x28
  std::vector<PlacedTower> towers;      // +0x40
};
