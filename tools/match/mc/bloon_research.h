// What the city can research for its attacks and defences. The class names are in the binary.
#pragma once
#include "definition_factory.h"
#include "mc_min.h"

typedef unsigned BuildingId;
BuildingId HashBuildingId(const std::string &name);  // 0x788180

// In the order of the names in constants/attack_bonuses.h.
enum eBloonResearchType {
  kNoBloonResearch = -1,
  kFastBloons, kThermalBloons, kHeavyBloonArmour, kRubberRepair, kCamoModTech, kMultilayerTech, kCeramicConstruction,
  kResearchMOAB, kResearchBFB, kResearchZOMG,
  kBloonResearchCount
};
eBloonResearchType BloonResearchFromString(const std::string &name);  // 0x77c17c
std::string BloonResearchName(eBloonResearchType type);               // 0x77c3f8
std::string BloonResearchIcon(eBloonResearchType type);               // 0x77c504
int BloonResearchFlag(eBloonResearchType type);                       // 0x77c610

class CBloonResearchData {
public:
  CBloonResearchData();                                               // 0x77b65c
  CBloonResearchData(eBloonResearchType type, int cash, int bloonstones, int level, int mustHaveBy, int time, int xp,
                     const std::string &building);                    // 0x77bbc0
  ~CBloonResearchData();                                              // 0x77c178
  eBloonResearchType type;
  ObfuscatedInt cash, bloonstones, requiredLevel, mustHaveBy, time, xp;  // +0x4
  BuildingId building;                                                // +0x64
};

class CBloonResearchDataFactory : public CDefinitionFactory<eBloonResearchType, CBloonResearchData> {
public:
  CBloonResearchDataFactory(BattleSystems *systems);  // 0x6c3b88
  virtual void Load(const std::string &file);         // 0x6c3bb4
};
