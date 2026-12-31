// The factories of bloons and of what the bosses can do. The class names are in the binary.
#pragma once
#include "base_factory.h"
#include "bloon.h"
#include "flag_string_convertor.h"

class CBloonAbilityFactory : public CBaseFactory<SBloonAbilityInfo, SBloonAbilityInfo>, public CFlagStringConvertor {
public:
  CBloonAbilityFactory();
  virtual SBloonAbilityInfo *Create(const json_spirit::mObject &object);
  virtual SBloonAbilityInfo *Instantiate(SBloonAbilityInfo *info, int id);
  const SBloonAbilityInfo *GetByType(unsigned type);
};

class CBloonFactory : public CBaseFactory<SBloonInfo, CBloon>, public CFlagStringConvertor {
public:
  CBloonFactory();
  virtual SBloonInfo *Create(const json_spirit::mObject &object);
  virtual CBloon *Instantiate(SBloonInfo *info, int id);

  const SBloonInfo *GetByType(unsigned type);  // by flag
  bool IsBoss(unsigned type);
  void AddAbilities(CBloon *bloon);
  void CreateChildren(const CBloon *bloon, std::vector<CBloon *> &out);
};
