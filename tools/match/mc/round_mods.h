// Changes to the rounds of a battle. The class name is in the binary.
#pragma once
#include <string>
#include <vector>

struct SRoundMods {
  enum Override { kNever, kDefault, kAlways };
  SRoundMods() : startingRound(0), numberOfRounds(0), budgetMultiplier(1), bloonTypeUpgrade(0), customWaves("[]"), customRounds("[]"),
                 camo(kDefault), regen(kDefault) {}
  int startingRound, numberOfRounds;
  float budgetMultiplier;             // +0x8
  int bloonTypeUpgrade;               // +0xc
  std::string customWaves;            // +0x10, JSON, "[]" for none: waves put on top of the made ones
  std::string customRounds;           // +0x28, JSON, "[]" for none: used in place of made rounds
  std::vector<unsigned> bannedBloons;  // +0x40
  Override camo, regen;               // +0x58
};
