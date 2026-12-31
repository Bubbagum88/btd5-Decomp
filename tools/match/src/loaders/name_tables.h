// The factories that own name tables, as far as the other loaders use them.
#pragma once
#include "base_factory.h"
#include "flag_string_convertor.h"

class CTowerStatModifier;
class CTowerTargetingFilter;
struct STowerInfo;
class CBaseTower;

class CTowerFactory : public CBaseFactory<STowerInfo, CBaseTower> {
public:
  virtual STowerInfo *Create(const json_spirit::mObject &object);
  virtual CBaseTower *Instantiate(STowerInfo *info, int id);
  // Reads "Modifier" and its "TargetingFilter". 0x3dbe94
  void ReadModifier(const json_spirit::mObject &object, CTowerStatModifier &modifier, CTowerTargetingFilter &filter);
  CBaseTower *Make(std::string file, int id);  // 0x3e2730
  unsigned long GetProVersion(unsigned long type) const;
  CFlagStringConvertor names;  // +0x80, tower types
};
class CBloonFactory {
public:
  char pad0[0x80];
  CFlagStringConvertor names;  // +0x80, bloon types
};
