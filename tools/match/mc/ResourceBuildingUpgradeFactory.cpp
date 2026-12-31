// Reads what each level of a resource building costs and gives.
// MATCH 0x6d9518 _ZN41CResourceBuildingUpgradeDefinitionFactory4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6da8c4 _ZNSt6__ndk16vectorIP19ResourceUpgradeTierNS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x6d9484 _ZN41CResourceBuildingUpgradeDefinitionFactoryC1EP13BattleSystems
// MATCH 0x6da658 _ZN34CResourceBuildingUpgradeDefinitionC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEjNS0_6vectorIP19ResourceUpgradeTierNS4_IS9_EEEE
// MATCH 0x6da7e0 _ZN18CDefinitionFactoryIj34CResourceBuildingUpgradeDefinitionED2Ev
// MATCH 0x6da8a0 _ZN18CDefinitionFactoryIj34CResourceBuildingUpgradeDefinitionED0Ev
// MATCH 0x6daa5c _ZN41CResourceBuildingUpgradeDefinitionFactoryD0Ev
// MATCH 0x6daa80 _ZNSt6__ndk16vectorIP19ResourceUpgradeTierNS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x6dabe4 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKj34CResourceBuildingUpgradeDefinitionEEEEjS8_NS_4hashIjEENS4_8equal_toIjEEEEE19resize_and_add_nodeEPNS1_8ptr_nodeIS9_EEm
// MATCH 0x6dace0 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKj34CResourceBuildingUpgradeDefinitionEEEEjS8_NS_4hashIjEENS4_8equal_toIjEEEEE18reserve_for_insertEm
// MATCH 0x6daed8 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKj34CResourceBuildingUpgradeDefinitionEEEEjS8_NS_4hashIjEENS4_8equal_toIjEEEEE14create_bucketsEm
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "definition_factory.h"

typedef unsigned BuildingId;
BuildingId HashBuildingId(const std::string &name);                         // 0x788180
template <class T> std::string Format(const std::string &format, T value);  // 0x697650

struct ResourceUpgradeTier {
  ResourceUpgradeTier(int t, int c, int l, int v, int s, int x) : tier(t), cost(c), requiredLevel(l), value(v), seconds(s), xp(x) {}
  ObfuscatedInt tier, cost, requiredLevel, value, seconds, xp;
};

// The class name is in the binary.
class CResourceBuildingUpgradeDefinition {
public:
  CResourceBuildingUpgradeDefinition() : building(-1) {}
  CResourceBuildingUpgradeDefinition(std::string i, BuildingId b, std::vector<ResourceUpgradeTier *> t) : id(i), building(b), tiers(t) {}  // 0x6da658
  ~CResourceBuildingUpgradeDefinition() {}
  std::string id;
  BuildingId building;                        // +0x18
  std::vector<ResourceUpgradeTier *> tiers;   // +0x20
};

class CResourceBuildingUpgradeDefinitionFactory : public CDefinitionFactory<unsigned, CResourceBuildingUpgradeDefinition> {
public:
  CResourceBuildingUpgradeDefinitionFactory(BattleSystems *systems);  // 0x6d9484
  virtual void Load(const std::string &file);                         // 0x6d9518
};

CResourceBuildingUpgradeDefinitionFactory::CResourceBuildingUpgradeDefinitionFactory(BattleSystems *systems)
    : CDefinitionFactory<unsigned, CResourceBuildingUpgradeDefinition>(systems) {}

void CResourceBuildingUpgradeDefinitionFactory::Load(const std::string &file) {
  CJSONWrapper json(systems->files);
  try {
    json_spirit::mObject all = json.ReadObject(file);
    JSON_PropertyReader reader;
    reader.SetObject(all);
    json_spirit::mArray upgrades;
    reader.Read(upgrades, "ResourceUpgrades");
    for (size_t i = 0; i < upgrades.size(); ++i) {
      reader.SetArray(upgrades);
      json_spirit::mObject object;
      reader.ReadElementValue(object, i);
      reader.SetObject(object);
      std::string id;
      std::vector<ResourceUpgradeTier *> tiers;
      int cost = 0, level = 0, value = 0, minutes = 0, xp = 0, count = 0;
      reader.Read(id, "_ID");
      std::string name;
      reader.Read(name, "building");
      BuildingId building = HashBuildingId(name);
      reader.Read(count, "_tierCount");
      for (int j = 1; j <= count; ++j) {
        std::string tier = Format("tier%d_", j);
        reader.Read(cost, tier + "Cost");
        reader.Read(level, tier + "RequiredLevel");
        reader.Read(value, tier + "Value");
        reader.Read(minutes, tier + "TimeToUpgrade");
        reader.Read(xp, tier + "XP");
        tiers.push_back(new ResourceUpgradeTier(j, cost, level, value, minutes * 60, xp));
      }
      infos[building] = CResourceBuildingUpgradeDefinition(id, building, tiers);
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/ResourceBuildingUpgradeDefinitionFactory.cpp", __PRETTY_FUNCTION__, 0x51, e.what());
  }
}
