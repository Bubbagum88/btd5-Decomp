// What a special mission changes in its battle.
#pragma once
#include <string>
#include <vector>
#include "definition_factory.h"
#include "mc_min.h"
#include "round_mods.h"
#include "special_terrain.h"

// The class name is in the binary.
struct SSpecialMissionDefinition {
  SSpecialMissionDefinition();
  ~SSpecialMissionDefinition() {}

  eSpecialTerrainType type;
  int difficulty;                       // +0x4
  unsigned strongestBloon;              // +0x8
  int theme;                            // +0xc, 0: that of the terrain
  ObfuscatedInt cashOverride, bonusCash;  // +0x10
  std::string rules;                    // +0x30
  SRoundMods rounds;                    // +0x48
};

class CSpecialMissionDefinitionFactory : public CDefinitionFactory<eSpecialTerrainType, SSpecialMissionDefinition> {
public:
  CSpecialMissionDefinitionFactory(BattleSystems *systems);  // 0x6dd884
  virtual void Load(const std::string &file);                // 0x6dd8b0
};
