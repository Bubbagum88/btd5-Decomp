// Reads the terrain definitions, their towers and the difficulty of the tracks (Assets/JSON/Terrain).
// MATCH 0x85de34 _ZN25CTerrainDefinitionManagerC1Ev
// MATCH 0x85de54 _ZN25CTerrainDefinitionManagerD1Ev
// MATCH 0x85e0e0 _ZN25CTerrainDefinitionManager4LoadEv
// MATCH 0x85e114 _ZN25CTerrainDefinitionManager18LoadDefinitionDataEv
// MATCH 0x85ecf8 _ZN25CTerrainDefinitionManager25LoadSpecialDefinitionDataEv
// MATCH 0x85ff20 _ZN25CTerrainDefinitionManager10LoadTowersEv
// MATCH 0x860948 _ZN25CTerrainDefinitionManager19LoadTrackDifficultyEv
// MATCH 0x8611a0 _ZNK25CTerrainDefinitionManager11FindByTrackERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x86139c _ZNK25CTerrainDefinitionManager11GetSpecialsEv
// MATCH 0x861464 _ZNSt6__ndk16vectorIPK25CSpecialTerrainDefinitionNS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
#include "status_effect.h"
#include "sprite.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "json_reader.h"
#include "weapon_task.h"
#include "tower_manager.h"
#include "terrain_definitions.h"

CTerrainDefinitionManager::CTerrainDefinitionManager() : terrains(), specials(), unknown100(0) {}

CTerrainDefinitionManager::~CTerrainDefinitionManager() {
  for (int i = 0; i < 13; ++i)
    if (terrains[i]) {
      delete terrains[i];
      terrains[i] = 0;
    }
  for (int i = 0; i < 15; ++i)
    if (specials[i]) {
      delete specials[i];
      specials[i] = 0;
    }
}

void CTerrainDefinitionManager::Load() {
  LoadDefinitionData();
  LoadSpecialDefinitionData();
  LoadTowers();
  LoadTrackDifficulty();
}

void CTerrainDefinitionManager::LoadDefinitionData() {
  CJSONWrapper json(systems->files);
  json_spirit::mObject all = json.ReadObject("Assets/JSON/Terrain/TerrainDefinitions.json");
  JSON_PropertyReader reader;
  reader.SetObject(all);
  json_spirit::mArray data;
  reader.Read(data, "Terrains");
  for (size_t i = 0; i < data.size(); ++i) {
    reader.SetArray(data);
    json_spirit::mObject object;
    reader.ReadElementValue(object, i);
    reader.SetObject(object);
    std::string id;
    int level;
    std::string ground;
    int minimum;
    int maximum;
    json_spirit::mArray variations;
    int cashFixed;
    int cashDiff;
    int cashLives;
    int bloonstonesFixed;
    float bloonstonesDiff;
    int bloontonium;
    int xpFixed;
    int xpDiff;
    std::string itemName;
    unsigned item;
    reader.Read(id, "_ID");
    reader.Read(level, "levelModifier");
    reader.Read(ground, "groundType");
    reader.Read(minimum, "minimumOnMap");
    reader.Read(maximum, "maximumOnMap");
    reader.Read(variations, "mob_variations");
    reader.Read(itemName, "mob_specialItem");
    reader.Read(cashFixed, "mob_cashFixed");
    reader.Read(cashDiff, "mob_cashDiff");
    reader.Read(cashLives, "mob_cashLives");
    reader.Read(bloonstonesFixed, "mob_bloonstonesFixed");
    reader.Read(bloonstonesDiff, "mob_bloonstonesDiff");
    reader.Read(bloontonium, "mob_bloontoniumFixed");
    reader.Read(xpFixed, "mob_xpFixed");
    reader.Read(xpDiff, "mob_xpDiff");
    item = SpecialItemFromName(itemName);
    int terrain = TerrainTypeFromString(id);
    std::vector<std::string> pictures;
    for (size_t j = 0; j < variations.size(); ++j) {
      reader.SetArray(variations);
      std::string picture;
      reader.ReadElementValue(picture, j);
      pictures.push_back(picture);
    }
    if (terrain == -1)
      Logger::Get().Log("Game/Objects/Terrain/TerrainDefinitionManager.cpp", __PRETTY_FUNCTION__, 0xd0,
                        "Terrain ID not found : %s", id.c_str());
    else if (terrain < 13)
      terrains[terrain] = new CTerrainDefinition(terrain, ground, level, minimum, maximum, pictures, item, cashFixed, cashDiff,
                                                 cashLives, bloonstonesFixed, bloonstonesDiff, bloontonium, xpFixed, xpDiff);
  }
}

void CTerrainDefinitionManager::LoadSpecialDefinitionData() {
  CJSONWrapper json(systems->files);
  json_spirit::mObject all = json.ReadObject("Assets/JSON/Terrain/TerrainDefinitionsSpecial.json");
  JSON_PropertyReader reader;
  reader.SetObject(all);
  json_spirit::mArray data;
  reader.SetObject(all);
  reader.Read(data, "Terrains");
  for (size_t i = 0; i < data.size(); ++i) {
    reader.SetArray(data);
    json_spirit::mObject object;
    reader.ReadElementValue(object, i);
    reader.SetObject(object);
    std::string id;
    int level;
    std::string description;
    int perMap;
    std::string terrainName;
    json_spirit::mArray variations;
    json_spirit::mArray completed;
    int cashFixed;
    int cashDiff;
    int cashLives;
    int bloonstonesFixed;
    float bloonstonesDiff;
    int bloontonium;
    int xpFixed;
    int xpDiff;
    std::string itemName;
    unsigned item;
    reader.Read(id, "_ID");
    reader.Read(level, "levelModifier");
    reader.Read(terrainName, "terrainType");
    reader.Read(perMap, "quantityPerMap");
    reader.Read(description, "description");
    reader.Read(variations, "mob_variations");
    reader.Read(completed, "mob_completed_variations");
    reader.Read(itemName, "mob_specialItem");
    reader.Read(cashFixed, "mob_cashFixed");
    reader.Read(cashDiff, "mob_cashDiff");
    reader.Read(cashLives, "mob_cashLives");
    reader.Read(bloonstonesFixed, "mob_bloonstonesFixed");
    reader.Read(bloonstonesDiff, "mob_bloonstonesDiff");
    reader.Read(bloontonium, "mob_bloontoniumFixed");
    reader.Read(xpFixed, "mob_xpFixed");
    reader.Read(xpDiff, "mob_xpDiff");
    bool replayable = false;
    reader.Read(replayable, "replayable");
    int listOrder = 0;
    reader.TryRead(listOrder, "trackListOrder");
    item = SpecialItemFromName(itemName);
    std::vector<std::string> pictures;
    for (size_t j = 0; j < variations.size(); ++j) {
      reader.SetArray(variations);
      std::string picture;
      reader.ReadElementValue(picture, j);
      pictures.push_back(picture);
    }
    std::vector<std::string> completedPictures;
    for (size_t j = 0; j < completed.size(); ++j) {
      reader.SetArray(completed);
      std::string picture;
      reader.ReadElementValue(picture, j);
      completedPictures.push_back(picture);
    }
    int special = SpecialTerrainFromName(id.c_str());
    int terrain = TerrainTypeFromString(terrainName.c_str());
    if (special == -1)
      Logger::Get().Log("Game/Objects/Terrain/TerrainDefinitionManager.cpp", __PRETTY_FUNCTION__, 0x14e,
                        "Special Terrain ID not found : %s", id.c_str());
    else if (terrain == -1)
      Logger::Get().Log("Game/Objects/Terrain/TerrainDefinitionManager.cpp", __PRETTY_FUNCTION__, 0x153,
                        "Terrain ID not found : %s", terrainName.c_str());
    else if (special < 15)
      specials[special] = new CSpecialTerrainDefinition(special, terrain, description, level, perMap, pictures, completedPictures,
                                                        item, cashFixed, cashDiff, cashLives, bloonstonesFixed, bloonstonesDiff,
                                                        bloontonium, xpFixed, xpDiff, replayable, listOrder);
  }
}

void CTerrainDefinitionManager::LoadTowers() {
  CJSONWrapper json(systems->files);
  json_spirit::mObject all = json.ReadObject("Assets/JSON/Terrain/TerrainTowers.json");
  JSON_PropertyReader reader;
  reader.SetObject(all);
  json_spirit::mArray data;
  reader.Read(data, "Terrain");
  for (size_t i = 0; i < data.size(); ++i) {
    reader.SetArray(data);
    json_spirit::mObject object;
    reader.ReadElementValue(object, i);
    reader.SetObject(object);
    std::string id;
    json_spirit::mArray disallowedNames;
    json_spirit::mArray favouredNames;
    reader.Read(id, "_ID");
    reader.Read(disallowedNames, "disallowed");
    reader.Read(favouredNames, "favoured");
    std::vector<std::string> disallowed;
    for (size_t j = 0; j < disallowedNames.size(); ++j) {
      reader.SetArray(disallowedNames);
      std::string name;
      reader.ReadElementValue(name, j);
      disallowed.push_back(name);
    }
    reader.SetObject(object);
    std::vector<NamedValue> favoured;
    for (size_t j = 0; j < favouredNames.size(); ++j) {
      reader.SetArray(favouredNames);
      json_spirit::mObject tower;
      reader.ReadElementValue(tower, j);
      reader.SetObject(tower);
      std::string name;
      float modifier;
      reader.Read(name, "name");
      reader.Read(modifier, "modifier");
      favoured.push_back(NamedValue(name, modifier));
    }
    reader.SetObject(object);
    int terrain = TerrainTypeFromString(id);
    if (terrain != -1) terrains[terrain]->SetTowers(disallowed, favoured);
  }
}

void CTerrainDefinitionManager::LoadTrackDifficulty() {
  {
    CJSONWrapper json(systems->files);
    json_spirit::mObject all = json.ReadObject("Assets/JSON/Terrain/TrackDifficulty.json");
    JSON_PropertyReader reader;
    reader.SetObject(all);
    json_spirit::mArray data;
    reader.SetObject(all);
    reader.Read(data, "Data");
    for (size_t i = 0; i < data.size(); ++i) {
      reader.SetArray(data);
      json_spirit::mObject object;
      reader.ReadElementValue(object, i);
      reader.SetObject(object);
      std::string id;
      float value = 1;
      reader.Read(id, "_ID");
      reader.Read(value, "difficulty");
      CTerrainDefinitionBase *definition;
      std::string terrainName;
      reader.Read(terrainName, "mob_terrainType");
      if (terrainName.length() != 0) {
        int terrain = TerrainTypeFromString(terrainName);
        definition = terrain != -1 ? terrains[terrain] : 0;
      } else {
        std::string specialName;
        reader.Read(specialName, "mob_terrainSpecial");
        if (specialName.length() != 0) {
          int special = SpecialTerrainFromName(specialName);
          definition = special != -1 ? specials[special] : 0;
        } else {
          definition = 0;
        }
      }
      if (definition) definition->SetTrackDifficulty(id, value);
    }
  }
  {
    CJSONWrapper json(systems->files);
    json_spirit::mObject all = json.ReadObject("Assets/JSON/Terrain/TerrainDifficulty.json");
    JSON_PropertyReader reader;
    reader.SetObject(all);
    json_spirit::mArray data;
    reader.Read(data, "Difficulties");
    for (size_t i = 0; i < data.size(); ++i) {
      reader.SetArray(data);
      json_spirit::mObject object;
      reader.ReadElementValue(object, i);
      reader.SetObject(object);
      unsigned distance;
      unsigned value;
      reader.Read(distance, "distanceFromVillage");
      reader.Read(value, "difficulty");
      difficulty.push_back(value);
    }
  }
}

const CTerrainDefinitionBase *CTerrainDefinitionManager::FindByTrack(const std::string &track) const {
  for (size_t i = 0; i < 13; ++i) {
    const CTerrainDefinition *definition = terrains[i];
    if (!definition) continue;
    for (unsigned j = 0; j < definition->tracks.size(); ++j)
      if (definition->tracks[j].first == track) return definition;
  }
  for (size_t i = 0; i < 15; ++i) {
    const CSpecialTerrainDefinition *definition = specials[i];
    if (!definition) continue;
    for (unsigned j = 0; j < definition->tracks.size(); ++j)
      if (definition->tracks[j].first == track) return definition;
  }
  return 0;
}

std::vector<const CSpecialTerrainDefinition *> CTerrainDefinitionManager::GetSpecials() const {
  std::vector<const CSpecialTerrainDefinition *> all;
  for (int i = 0; i < 15; ++i) all.push_back(specials[i]);
  return all;
}
