// The specialty buildings. CSpecialtyInfo is in the binary, member names follow the JSON files.
#pragma once
#include <map>
#include "name_tables.h"
#include "round_bonus.h"
#include "tower_modifier.h"

// A change to one weapon of a tower.
struct WeaponModifier {
  unsigned slot;
  unsigned period;             // applies to every n-th shot
  CTowerStatModifier modifier; // +0x8
};
struct SpecialtyTier {
  SpecialtyTier() : replacesPrevious(false) {}
  std::string text;
  bool replacesPrevious;                                                              // +0x18
  std::vector<std::pair<CTowerStatModifier, CTowerTargetingFilter> > towerModifiers;  // +0x20
  std::vector<std::pair<WeaponModifier, CTowerTargetingFilter> > weaponModifiers;     // +0x38
  std::vector<CRoundBonus *> startBonuses;                                            // +0x50
  std::map<unsigned, CRoundBonus *> roundBonuses;                                     // +0x68, by period
};
class CSpecialtyInfo {
public:
  std::string fileName;
  std::string name;                     // +0x18
  std::string icon;                     // +0x30
  std::string building;                 // +0x48
  unsigned long relatedTower;           // +0x60
  std::string relatedTowerName;         // +0x68
  std::vector<int> prices;              // +0x80
  std::vector<SpecialtyTier *> tiers;   // +0x98, I to IV and X
  std::vector<int> unknownb0;
};

class CSpecialtyFactory : public CBaseFactory<CSpecialtyInfo, CSpecialtyInfo> {
public:
  virtual CSpecialtyInfo *Create(const json_spirit::mObject &object);
  virtual CSpecialtyInfo *Instantiate(CSpecialtyInfo *info, int id);
  CSpecialtyInfo *FindByTower(const std::string &tower);
};
