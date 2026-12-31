// Reads what each upgrade of a tower costs to research, and what it needs.
// MATCH 0x6dff84 _ZN38CTowerBuildingUpgradeDefinitionFactory4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6dff58 _ZN38CTowerBuildingUpgradeDefinitionFactoryC1EP13BattleSystems
// MATCH 0x6e147c _ZN12StringHelper6FormatIiiEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_T0_
// MATCH 0x6e1700 _ZN20TowerUpgradeResearchC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiiiiiRKNS0_6vectorIS6_NS4_IS6_EEEESD_SD_SD_
// MATCH 0x6e1de4 _ZN18CDefinitionFactoryINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE31CTowerBuildingUpgradeDefinitionED2Ev
// MATCH 0x6e1e84 _ZN18CDefinitionFactoryINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE31CTowerBuildingUpgradeDefinitionED0Ev
// MATCH 0x6e1ea8 _ZN38CTowerBuildingUpgradeDefinitionFactoryD0Ev
// MATCH 0x6e1ecc _ZN12StringHelper10FormatNextIiJiEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEERN5boost12basic_formatIcS4_S6_EET_DpT0_
// MATCH 0x6e2050 _ZNSt6__ndk16vectorIP20TowerUpgradeResearchNS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x6e21b4 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE31CTowerBuildingUpgradeDefinitionEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEEixERSC_
// MATCH 0x6e2370 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE31CTowerBuildingUpgradeDefinitionEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE19resize_and_add_nodeEPNS1_8ptr_nodeISE_EEm
// MATCH 0x6e2448 _ZNK5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE31CTowerBuildingUpgradeDefinitionEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE14find_node_implISB_SJ_EEPNS1_8ptr_nodeISE_EEmRKT_RKT0_
// MATCH 0x6e2628 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE31CTowerBuildingUpgradeDefinitionEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE18reserve_for_insertEm
// MATCH 0x6e27c0 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE31CTowerBuildingUpgradeDefinitionEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE14create_bucketsEm
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "string_helper.h"
#include "definition_factory.h"
#include "status_effect.h"
#include "sprite.h"
#include "weapon_task.h"
#include "tower_manager.h"


struct TowerUpgradeResearch {
  TowerUpgradeResearch(const std::string &i, int c, int b, int s, int x, int l, const std::vector<std::string> &rb,
                       const std::vector<std::string> &ru, const std::vector<std::string> &rt, const std::vector<std::string> &rp)  // 0x6e1700
      : id(i), cost(c), bloonstoneCost(b), time(s), xpGiven(x), minTownLevel(l), requiresBuilding(rb), requiresUpgrade(ru),
        requiresTerrain(rt), requiresTerrainProperty(rp) {}
  std::string id;
  ObfuscatedInt cost, bloonstoneCost, time, xpGiven, minTownLevel;  // +0x18
  std::vector<std::string> requiresBuilding, requiresUpgrade, requiresTerrain, requiresTerrainProperty;  // +0x68
};

// The class name is a guess.
class CTowerBuildingUpgradeDefinition {
public:
  CTowerBuildingUpgradeDefinition();                                                     // 0x7a38fc
  CTowerBuildingUpgradeDefinition(const std::string &id, const std::vector<TowerUpgradeResearch *> &tiers, unsigned long tower);  // 0x7a3908
  unsigned long tower;
  std::string id;                       // +0x8
  TowerUpgradeResearch *tiers[2][4];    // +0x20, by path
};

class CTowerBuildingUpgradeDefinitionFactory : public CDefinitionFactory<std::string, CTowerBuildingUpgradeDefinition> {
public:
  CTowerBuildingUpgradeDefinitionFactory(BattleSystems *systems);  // 0x6dff58
  virtual void Load(const std::string &file);                      // 0x6dff84
};

CTowerBuildingUpgradeDefinitionFactory::CTowerBuildingUpgradeDefinitionFactory(BattleSystems *systems)
    : CDefinitionFactory<std::string, CTowerBuildingUpgradeDefinition>(systems) {}

void CTowerBuildingUpgradeDefinitionFactory::Load(const std::string &file) {
  CJSONWrapper json(systems->files);
  try {
    json_spirit::mObject all = json.ReadObject(file);
    JSON_PropertyReader reader;
    reader.SetObject(all);
    json_spirit::mArray upgrades;
    reader.SetObject(all);
    reader.Read(upgrades, "Upgrades");
    for (size_t i = 0; i < upgrades.size(); ++i) {
      reader.SetArray(upgrades);
      json_spirit::mObject object;
      reader.ReadElementValue(object, i);
      reader.SetObject(object);
      std::string name;
      std::vector<TowerUpgradeResearch *> tiers;
      reader.Read(name, "_ID");
      unsigned long tower;
      reader.Read(tower, "mob_TowerType", *systems->towerTypes, 0);
      std::string id;
      int cost = 0, bloonstones = 0, time = 0, xp = 0, level = 0;
      json_spirit::mArray buildings, needed, terrains, properties;
      for (int path = 1; path <= 2; ++path) {
        for (int tier = 1; tier <= 4; ++tier) {
          std::string prefix = StringHelper::Format("path%dTier%d_", path, tier);
          reader.Read(id, prefix + "id");
          reader.Read(cost, prefix + "cost");
          reader.Read(bloonstones, prefix + "bloonstoneCost");
          reader.Read(time, prefix + "time");
          reader.Read(xp, prefix + "xpGiven");
          reader.Read(level, prefix + "minTownLevel");
          std::vector<std::string> requiresBuilding, requiresUpgrade, requiresTerrain, requiresTerrainProperty;
          reader.Read(buildings, prefix + "requiresBuilding");
          for (size_t j = 0; j < buildings.size(); ++j) {
            reader.SetArray(buildings);
            std::string value;
            reader.ReadElementValue(value, j);
            requiresBuilding.push_back(value);
          }
          reader.SetObject(object);
          reader.Read(needed, prefix + "requiresUpgrade");
          for (size_t j = 0; j < needed.size(); ++j) {
            reader.SetArray(needed);
            std::string value;
            reader.ReadElementValue(value, j);
            requiresUpgrade.push_back(value);
          }
          reader.SetObject(object);
          reader.Read(terrains, prefix + "requiresTerrain");
          for (size_t j = 0; j < terrains.size(); ++j) {
            reader.SetArray(terrains);
            std::string value;
            reader.ReadElementValue(value, j);
            requiresTerrain.push_back(value);
          }
          reader.SetObject(object);
          reader.Read(properties, prefix + "requiresTerrainProperty");
          for (size_t j = 0; j < properties.size(); ++j) {
            reader.SetArray(properties);
            std::string value;
            reader.ReadElementValue(value, j);
            requiresTerrainProperty.push_back(value);
          }
          reader.SetObject(object);
          tiers.push_back(new TowerUpgradeResearch(id, cost, bloonstones, time, xp, level, requiresBuilding, requiresUpgrade,
                                                   requiresTerrain, requiresTerrainProperty));
        }
      }
      infos[name] = CTowerBuildingUpgradeDefinition(name, tiers, tower);
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/TowerBuildingUpgradeDefinitionFactory.cpp", __PRETTY_FUNCTION__, 0x85, e.what());
  }
}
