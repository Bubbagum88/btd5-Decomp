// The specialty buildings, as far as the rounds use them. The class names are in the binary.
#pragma once
#include "base_factory.h"
#include "round_manager.h"

class CSpecialtyInfo {
public:
  const std::vector<SpecialtyEffect *> &GetActiveEffects(int level);  // 0x3dbbd0, of this level and the ones below
};
class CSpecialtyFactory : public CBaseFactory<CSpecialtyInfo, CSpecialtyInfo> {
public:
  virtual CSpecialtyInfo *Create(const json_spirit::mObject &object);
  virtual CSpecialtyInfo *Instantiate(CSpecialtyInfo *info, int id);
};

class CGameProfile {
public:
  const std::vector<std::string> &GetSpecialtyList() const;     // 0x4a7864, the names of all of them
  int GetSpecialtyLevel(const std::string &name) const;         // 0x4a762c, 0 if there is none
};
