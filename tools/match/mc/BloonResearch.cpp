// The bloon research of the city: names and what each one needs.
// MATCH 0x297d78 _GLOBAL__sub_I_BloonResearch.cpp
// MATCH 0x77c17c _Z23BloonResearchFromStringRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x77c3f8 _Z17BloonResearchName18eBloonResearchType
// MATCH 0x77c504 _Z17BloonResearchIcon18eBloonResearchType
// MATCH 0x77b65c _ZN18CBloonResearchDataC1Ev
// MATCH 0x77bbc0 _ZN18CBloonResearchDataC1E18eBloonResearchTypeiiiiiiRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0x77c178 _ZN18CBloonResearchDataD1Ev
// MATCH 0x77c610 _Z17BloonResearchFlag18eBloonResearchType
#include <boost/system/error_code.hpp>
#include "constants/building_kinds.h"
#include "constants/log_channels.h"
#include "constants/attack_bonuses.h"
#include "constants/pixel_formats.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "bloon_research.h"

CBloonResearchData::CBloonResearchData() {}

CBloonResearchData::CBloonResearchData(eBloonResearchType t, int c, int b, int l, int m, int s, int x, const std::string &name)
    : type(t), cash(c), bloonstones(b), requiredLevel(l), mustHaveBy(m), time(s), xp(x), building(-1) {
  building = HashBuildingId(name);
}

CBloonResearchData::~CBloonResearchData() {}

eBloonResearchType BloonResearchFromString(const std::string &name) {
  for (int i = 0; i < kBloonResearchCount; ++i)
    if (name == kAttackBonuses[i]) return (eBloonResearchType)i;
  return kNoBloonResearch;
}

std::string BloonResearchName(eBloonResearchType type) {
  if (type >= 0 && type < kBloonResearchCount) return kAttackBonuses[type];
  return "INVALID";
}

std::string BloonResearchIcon(eBloonResearchType type) {
  if (type >= 0 && type < kBloonResearchCount) return kAttackBonusIcons[type];
  return "INVALID";
}

int BloonResearchFlag(eBloonResearchType type) {
  switch (type) {
    case kFastBloons: return 0x20;
    case kThermalBloons: return 0x100;
    case kHeavyBloonArmour:
    case kRubberRepair:
    case kCamoModTech: return 0x200;
    case kMultilayerTech: return 0x400;
    case kCeramicConstruction: return 0x800;
    case kResearchMOAB: return 0x1000;
    case kResearchBFB: return 0x2000;
    case kResearchZOMG: return 0x4000;
    default: return 8;
  }
}
