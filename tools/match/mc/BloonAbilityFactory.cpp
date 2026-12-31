// Reads what the bosses' abilities do. The lists have one value for each boss level.
// NEAR  0x6bf674 _ZN20CBloonAbilityFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x6c0188 _ZN20CBloonAbilityFactory11InstantiateEP17SBloonAbilityInfo
#include "bloon.h"

SBloonAbilityInfo *CBloonAbilityFactory::Create(const json_spirit::mObject &object) {
  SBloonAbilityInfo *info = 0;
  try {
    reader.SetObject(object);
    info = new SBloonAbilityInfo;
    reader.TryRead(info->count, "NumSections");

    json_spirit::mArray spawns;
    if (reader.TryRead(spawns, "BloonSpawns")) {
      for (unsigned i = 0; i < spawns.size(); ++i) {
        reader.SetArray(spawns);
        std::vector<unsigned> types;
        json_spirit::mArray names;
        reader.ReadElement(names, i);
        reader.SetArray(names);
        for (unsigned j = 0; j < names.size(); ++j) {
          unsigned type;
          std::string name;
          reader.ReadElement(name, j);
          type = Find(0, name);
          types.push_back(type);
        }
        info->bloons.push_back(types);
      }
    }

    reader.SetObject(object);
    json_spirit::mArray slows;
    if (reader.TryRead(slows, "SlowModifer")) {
      reader.SetArray(slows);
      for (unsigned i = 0; i < slows.size(); ++i) {
        float v;
        reader.ReadElement(v, i);
        info->slowScales.push_back(v);
      }
    }

    json_spirit::mArray radii;
    reader.SetObject(object);
    if (reader.TryRead(radii, "RadiusIncrease")) {
      reader.SetArray(radii);
      for (unsigned i = 0; i < radii.size(); ++i) {
        int v;
        reader.ReadElement(v, i);
        info->slowRadii.push_back(v);
      }
    }

    reader.SetObject(object);
    json_spirit::mArray cooldowns;
    if (reader.TryRead(cooldowns, "Cooldown")) {
      reader.SetArray(cooldowns);
      for (unsigned i = 0; i < cooldowns.size(); ++i) {
        float v;
        reader.ReadElement(v, i);
        info->stunDelays.push_back(v);
      }
    }

    reader.SetObject(object);
    json_spirit::mArray regens;
    if (reader.TryRead(regens, "RegenPercentages")) {
      reader.SetArray(regens);
      for (unsigned i = 0; i < regens.size(); ++i) {
        float v;
        reader.ReadElement(v, i);
        info->shields.push_back(v);
      }
    }
  } catch (JSON_PropertyException &) {
  }
  return info;
}

SBloonAbilityInfo *CBloonAbilityFactory::Instantiate(SBloonAbilityInfo *) {
  Logger::Get().Log("Game/Factories/BloonAbilityFactory.cpp", __PRETTY_FUNCTION__, 0x9b,
                    "Don't call CBloonAbilityFactory::Instantiate() to get an SBloonAbilityInfo! GetInfo() is better, as it doesn't "
                    "need to create a copy.");
  return 0;
}
