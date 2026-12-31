// Makes the path modifiers of a track from its JSON.
// MATCH 0x90cfcc _ZN20CPathModifierFactoryC2Ev
// MATCH 0x90d65c _ZN20CPathModifierFactoryD2Ev
// MATCH 0x90d0d8 _ZN20CPathModifierFactory27CreatePatternedPathModifierERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEb
// MATCH 0x90d664 _ZNK20CPathModifierFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEb
// MATCH 0x90d8f8 _ZN22CPatternedPathModifierD2Ev
// MATCH 0x90d994 _ZN22CPatternedPathModifierD0Ev
// MATCH 0x90da2c _ZN22CPatternedPathModifier14OnBloonSpawnedER12CPathManagerRKi
// MATCH 0x90dab0 _ZN22CPatternedPathModifier10OnRoundEndER12CPathManagerRKi
#include "logger.h"
#include "path_manager.h"

CPathModifierFactory::CPathModifierFactory() { creators["pattern"] = CreatePatternedPathModifier; }
CPathModifierFactory::~CPathModifierFactory() {}

IPathModifier *const CPathModifierFactory::Create(const json_spirit::mObject &object, bool reversed) const {
  json_spirit::mObject::const_iterator type = object.find("type");
  if (type == object.end()) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x27,
                      "Given object has no type for factory to use");
    return 0;
  }
  if (type->second.type() != json_spirit::str_type) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x2c,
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
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x57,
                      "Patterned path modifier JSON object has no element named \"pattern\"");
    return 0;
  }
  if (element->second.type() != json_spirit::array_type) {
    Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x5d,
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
          else Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x73,
                                 "Patterned path modifier pattern array element [%u, %u] contains invalid data type", i, j);
        }
        break;
      }
      case json_spirit::int_type:
        row.push_back(value.get_int());
        break;
      default:
        Logger::Get().Log("Game/Objects/Maps/Paths/PathModifierFactory.cpp", __PRETTY_FUNCTION__, 0x7d,
                          "Patterned path modifier pattern array element %u contains invalid data type", i);
    }
    pattern.push_back(row);
  }
  return new CPatternedPathModifier(pattern);
}
