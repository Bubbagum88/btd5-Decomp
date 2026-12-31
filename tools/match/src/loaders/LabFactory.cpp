// CLabFactory: the upgrades of the Monkey Lab, with what each level changes.
// MATCH 0x3c55f4 _GLOBAL__sub_I_LabFactory.cpp
// MATCH 0x3c5b38 _ZN11CLabFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x3c639c _ZN16CTargetingFilterD2Ev
// MATCH 0x3c63dc _ZN8LabLevelD2Ev
// MATCH 0x3c640c _ZN11CLabFactory11InstantiateEP8SLabInfoi
// MATCH 0x3c6414 _ZN11CLabFactoryD0Ev
// MATCH 0x3c649c _ZNSt6__ndk16vectorI8LabLevelNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x3c668c _ZN18CTowerStatModifierC2ERKS_
// MATCH 0x3c67e8 _ZNSt6__ndk16vectorINS_4pairIi11SubtaskPathEENS_9allocatorIS3_EEEC2ERKS6_
// MATCH 0x3c695c _ZNSt6__ndk16vectorINS_4pairIi11SubtaskPathEENS_9allocatorIS3_EEED2Ev
// MATCH 0x3c69d4 _ZNSt6__ndk113__vector_baseINS_4pairIi11SubtaskPathEENS_9allocatorIS3_EEED2Ev
// MATCH 0x3c6a4c _ZNSt6__ndk16vectorI8LabLevelNS_9allocatorIS1_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS1_RS3_EE
// MATCH 0x3c6b64 _ZNSt6__ndk114__split_bufferI8LabLevelRNS_9allocatorIS1_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "name_tables.h"
#include "tower_modifier.h"

// SLabInfo is in the binary, member names follow the JSON files.
struct LabLevel {
  json_spirit::mObject factoryData;             // added to the files that factories read
  CTowerStatModifier modifier;                  // +0x18
  bool changesTowers;                           // +0x128
  std::string displayValue;                     // +0x130
};
struct SLabInfo {
  std::string name;
  std::string description;                      // +0x18
  std::string levelDescription;                 // +0x30
  std::string icon;                             // +0x48
  std::vector<int> levelGateway;                // +0x60
  std::vector<LabLevel> levels;                 // +0x78
};

class CLabFactory : public CBaseFactory<SLabInfo, SLabInfo> {
public:
  virtual SLabInfo *Create(const json_spirit::mObject &object);
  virtual SLabInfo *Instantiate(SLabInfo *info, int id);
};

SLabInfo *CLabFactory::Create(const json_spirit::mObject &object) {
  SLabInfo *info = new SLabInfo();
  try {
    reader.SetObject(object);
    reader.Read(info->name, "Name");
    reader.Read(info->description, "Description");
    reader.TryRead(info->levelDescription, "LevelDescription");
    reader.Read(info->icon, "Icon");
    reader.Read(info->levelGateway, "LevelGateway");
    json_spirit::mArray upgrades;
    reader.Read(upgrades, "Upgrades");
    for (unsigned i = 0; i < upgrades.size(); ++i) {
      reader.SetArray(upgrades);
      json_spirit::mObject entry;
      reader.ReadElement(entry, i);
      reader.SetObject(entry);
      LabLevel level;
      reader.TryRead(level.displayValue, "DisplayValueString");
      reader.TryRead(level.factoryData, "FactoryData");
      json_spirit::mObject modifier;
      if (reader.TryRead(modifier, "TowerModifier")) {
        level.changesTowers = true;
        CTowerTargetingFilter filter;
        systems->towerFactory->ReadModifier(modifier, level.modifier, filter);
      } else {
        level.changesTowers = false;
      }
      info->levels.push_back(level);
    }
  } catch (std::exception &e) {
    Logger::Get().Log("Game/Factories/LabFactory.cpp", __PRETTY_FUNCTION__, 0x3a, e.what());
  }
  return info;
}

SLabInfo *CLabFactory::Instantiate(SLabInfo *, int) { return 0; }
