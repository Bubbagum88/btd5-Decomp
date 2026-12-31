// Makes the path modifiers of a track from its JSON.
// MATCH 0x55b030 _GLOBAL__sub_I_PathModifierFactory.cpp
// MATCH 0x55b2b8 _ZN20CPathModifierFactoryC2Ev
// MATCH 0x55b4bc _ZN20CPathModifierFactory27CreatePatternedPathModifierERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEb
// MATCH 0x55bb54 _ZN20CPathModifierFactory28CreateRandomisedPathModifierERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEb
// MATCH 0x55be68 _ZN20CPathModifierFactoryD2Ev
// MATCH 0x55be70 _ZNK20CPathModifierFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEb
// MATCH 0x55bfcc _ZNSt6__ndk16vectorINS0_IiNS_9allocatorIiEEEENS1_IS3_EEEC2ERKS5_
// MATCH 0x55c10c _ZN22CPatternedPathModifierD2Ev
// MATCH 0x55c194 _ZN22CPatternedPathModifierD0Ev
// MATCH 0x55c20c _ZN22CPatternedPathModifier14OnBloonSpawnedER12CPathManagerRKi
// MATCH 0x55c284 _ZN22CPatternedPathModifier10OnRoundEndER12CPathManagerRKi
// MATCH 0x55c314 _ZNSt6__ndk113__vector_baseINS_6vectorIiNS_9allocatorIiEEEENS2_IS4_EEED2Ev
// MATCH 0x55c390 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPFKP13IPathModifierRKNS_3mapIS7_N11json_spirit10Value_implINSC_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SG_EEEEEEbEEENS_19__map_value_compareIS7_SS_SI_Lb1EEENS5_ISS_EEE7destroyEPNS_11__tree_nodeISS_PvEE
// MATCH 0x55c3dc _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPFKP13IPathModifierRKNS_3mapIS7_N11json_spirit10Value_implINSC_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SG_EEEEEEbEEENS_19__map_value_compareIS7_SS_SI_Lb1EEENS5_ISS_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeIS11_EERKT_
// MATCH 0x55c4f0 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPFKP13IPathModifierRKNS_3mapIS7_N11json_spirit10Value_implINSC_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SG_EEEEEEbEEENS_19__map_value_compareIS7_SS_SI_Lb1EEENS5_ISS_EEE4findIS7_EENS_21__tree_const_iteratorISS_PNS_11__tree_nodeISS_PvEElEERKT_
// MATCH 0x360f94 _ZNSt6__ndk16vectorINS0_IiNS_9allocatorIiEEEENS1_IS3_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "logger.h"
#include "path_manager.h"

CPathModifierFactory::CPathModifierFactory() {
  creators["pattern"] = CreatePatternedPathModifier;
  creators["random"] = CreateRandomisedPathModifier;
}
CPathModifierFactory::~CPathModifierFactory() {}

IPathModifier *const CPathModifierFactory::Create(const json_spirit::mObject &object, bool reversed) const {
  json_spirit::mObject::const_iterator type = object.find("type");
  if (type == object.end()) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x29,
                      "Given object has no type for factory to use");
    return 0;
  }
  if (type->second.type() != json_spirit::str_type) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x2e,
                      "Object type element is not a string");
    return 0;
  }
  std::map<std::string, Creator>::const_iterator i = creators.find(type->second.get_str());
  if (i == creators.end()) return 0;
  return i->second(object, reversed);
}

// An element of the pattern is a row of indices or one index.
IPathModifier *const CPathModifierFactory::CreatePatternedPathModifier(const json_spirit::mObject &object, bool reversed) {
  json_spirit::mObject::const_iterator element = object.end();
  if (reversed) element = object.find("reversePattern");
  if (element == object.end()) element = object.find("pattern");
  if (element == object.end()) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x59,
                      "Patterned path modifier JSON object has no element named \"pattern\"");
    return 0;
  }
  if (element->second.type() != json_spirit::array_type) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x5f,
                      "Patterned path modifier pattern element is not of type array");
    return 0;
  }
  std::vector<std::vector<int> > pattern;
  const json_spirit::mArray &rows = element->second.get_array();
  for (size_t i = 0; i < rows.size(); ++i) {
    std::vector<int> row;
    const json_spirit::mValue &value = rows[i];
    switch (value.type()) {
      case json_spirit::array_type: {
        const json_spirit::mArray &entries = value.get_array();
        for (size_t j = 0; j < entries.size(); ++j) {
          if (entries[j].type() == json_spirit::int_type) row.push_back(entries[j].get_int());
          else Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x75,
                                 "Patterned path modifier pattern array element [%d, %d] contains invalid data type", (int)i, (int)j);
        }
        break;
      }
      case json_spirit::int_type:
        row.push_back(value.get_int());
        break;
      default:
        Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x7f,
                          "Patterned path modifier pattern array element %d contains invalid data type", (int)i);
    }
    pattern.push_back(row);
  }
  // Nothing uses what this finds.
  if (reversed) object.find("reversePattern");
  return new CPatternedPathModifier(pattern);
}

// Every bloon enters at a random entrance of the list.
IPathModifier *const CPathModifierFactory::CreateRandomisedPathModifier(const json_spirit::mObject &object, bool) {
  json_spirit::mObject::const_iterator element = object.find("pattern");
  if (element == object.end()) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0xa4,
                      "Randomised path modifier JSON object has no element named \"pattern\"");
    return 0;
  }
  if (element->second.type() != json_spirit::array_type) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0xaa,
                      "Randomised path modifier pattern element is not of type array");
    return 0;
  }
  std::vector<int> pattern;
  const json_spirit::mArray &entries = element->second.get_array();
  for (size_t i = 0; i < entries.size(); ++i) {
    switch (entries[i].type()) {
      case json_spirit::int_type:
        pattern.push_back(entries[i].get_int());
        break;
      default:
        Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0xbb,
                          "Randomised path modifier pattern array element %d contains invalid data type", (int)i);
    }
  }
  return new CRandomisedPathModifier(pattern, time(0));
}
