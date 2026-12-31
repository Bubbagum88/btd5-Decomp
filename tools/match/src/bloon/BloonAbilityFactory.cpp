// Reads what the bosses' abilities do. The lists have one value for each boss level.
// MATCH 0x3b586c _GLOBAL__sub_I_BloonAbilityFactory.cpp
// MATCH 0x3b5db0 _ZN20CBloonAbilityFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x3b6da0 _ZN20CBloonAbilityFactory11InstantiateEP17SBloonAbilityInfoi
// MATCH 0x3b6dd4 _ZN20CBloonAbilityFactoryD2Ev
// MATCH 0x3b6e64 _ZN20CBloonAbilityFactoryD0Ev
// MATCH 0x3b6f04 _ZThn128_N20CBloonAbilityFactoryD1Ev
// MATCH 0x3b6f94 _ZThn128_N20CBloonAbilityFactoryD0Ev
// MATCH 0x3b7034 _ZNSt6__ndk16vectorINS0_IjNS_9allocatorIjEEEENS1_IS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
// MATCH 0x3b729c _ZNSt6__ndk114__split_bufferINS_6vectorIjNS_9allocatorIjEEEERNS2_IS4_EEED2Ev
// MATCH 0x3b7308 _ZN19JSON_PropertyReader16ReadElementValueIiEEvRT_i
// MATCH 0x3b743c _Z17GetValueFromArrayIiEbPKNSt6__ndk16vectorIN11json_spirit10Value_implINS2_10Config_mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEEEENS8_ISC_EEEERT_i
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#define FLAG_FIND_BODY
#include "bloon_factory.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "json_read.h"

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

    reader.SetObject(object);
    json_spirit::mArray radii;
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
  } catch (std::exception &) {
  }
  return info;
}

SBloonAbilityInfo *CBloonAbilityFactory::Instantiate(SBloonAbilityInfo *, int32) {
  Logger::Get().Log("Game/Factories/BloonAbilityFactory.cpp", __PRETTY_FUNCTION__, 0x9b,
                    "Don't call CBloonAbilityFactory::Instantiate() to get an SBloonAbilityInfo! GetInfo() is better, as it doesn't "
                    "need to create a copy.");
  return 0;
}
