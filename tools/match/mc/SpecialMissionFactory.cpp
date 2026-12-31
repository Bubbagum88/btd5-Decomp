// Reads the special missions: the battles on special terrain.
// MATCH 0x6dd8b0 _ZN32CSpecialMissionDefinitionFactory4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6dd884 _ZN32CSpecialMissionDefinitionFactoryC1EP13BattleSystems
// MATCH 0x6df0c8 _ZN25SSpecialMissionDefinitionC1Ev
// MATCH 0x6df304 _ZN25SSpecialMissionDefinitionaSERKS_
// MATCH 0x6df594 _ZN18CDefinitionFactoryI19eSpecialTerrainType25SSpecialMissionDefinitionED0Ev
// MATCH 0x6df604 _ZNSt6__ndk16vectorIjNS_9allocatorIjEEE6assignIPjEENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIjNS_15iterator_traitsIS7_E9referenceEEE5valueEvE4typeES7_S7_
// MATCH 0x6df79c _ZN18CDefinitionFactoryI19eSpecialTerrainType25SSpecialMissionDefinitionED2Ev
// MATCH 0x6df80c _ZN32CSpecialMissionDefinitionFactoryD0Ev
// MATCH 0x6df87c _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK19eSpecialTerrainType25SSpecialMissionDefinitionEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE11delete_nodeEPNS1_10ptr_bucketE
// MATCH 0x6df91c _ZNSt6__ndk16vectorIjNS_9allocatorIjEEE21__push_back_slow_pathIRKjEEvOT_
// MATCH 0x6dfa80 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIK19eSpecialTerrainType25SSpecialMissionDefinitionEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEEixERS8_
// MATCH 0x6dfc14 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK19eSpecialTerrainType25SSpecialMissionDefinitionEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE18reserve_for_insertEm
// MATCH 0x6dfdac _ZN5boost9unordered6detail8node_tmpINSt6__ndk19allocatorINS1_8ptr_nodeINS3_4pairIK19eSpecialTerrainType25SSpecialMissionDefinitionEEEEEEED2Ev
// MATCH 0x6dfe40 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK19eSpecialTerrainType25SSpecialMissionDefinitionEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE14create_bucketsEm
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "json_reader.h"
#include "definition_factory.h"

enum eSpecialTerrainType { kNoSpecialTerrain = -1 };
eSpecialTerrainType SpecialTerrainFromName(const std::string &name);  // 0x861ac4
int ThemeFromName(const std::string &name);                           // 0x846e84

// The class name is in the binary.
struct SSpecialMissionDefinition {
  enum Override { kNone, kDefault, kAll };
  struct RoundMods {
    RoundMods() : startingRound(0), numberOfRounds(0), budgetMultiplier(1), bloonTypeUpgrade(0), customWaves("[]"), customRounds("[]"),
                  camo(kDefault), regen(kDefault) {}
    ~RoundMods() {}
    int startingRound, numberOfRounds;
    float budgetMultiplier;             // +0x8
    int bloonTypeUpgrade;               // +0xc
    std::string customWaves;            // +0x10, JSON text
    std::string customRounds;           // +0x28
    std::vector<unsigned> bannedBloons;  // +0x40
    Override camo, regen;               // +0x58
  };
  SSpecialMissionDefinition();
  ~SSpecialMissionDefinition() {}

  eSpecialTerrainType type;
  int difficulty;                       // +0x4
  unsigned strongestBloon;              // +0x8
  int theme;                            // +0xc, 0: that of the terrain
  ObfuscatedInt cashOverride, bonusCash;  // +0x10
  std::string rules;                    // +0x30
  RoundMods rounds;                     // +0x48
};

SSpecialMissionDefinition::SSpecialMissionDefinition() : theme(0) {}  // 0x6df0c8

class CSpecialMissionDefinitionFactory : public CDefinitionFactory<eSpecialTerrainType, SSpecialMissionDefinition> {
public:
  CSpecialMissionDefinitionFactory(BattleSystems *systems);  // 0x6dd884
  virtual void Load(const std::string &file);                // 0x6dd8b0
};

CSpecialMissionDefinitionFactory::CSpecialMissionDefinitionFactory(BattleSystems *systems)
    : CDefinitionFactory<eSpecialTerrainType, SSpecialMissionDefinition>(systems) {}

void CSpecialMissionDefinitionFactory::Load(const std::string &file) {
  CJSONWrapper json(systems->files);
  JSON_PropertyReader reader;
  try {
    json_spirit::mObject all = json.ReadObject(file);
    reader.SetObject(all);
    json_spirit::mArray data;
    reader.Read(data, "Data");
    for (unsigned i = 0; i < data.size(); ++i) {
      reader.SetArray(data);
      json_spirit::mObject object;
      reader.ReadElementValue(object, i);
      reader.SetObject(object);
      eSpecialTerrainType type = kNoSpecialTerrain;
      std::string id;
      int difficulty = 0;
      std::string strongest;
      std::string themeName;
      int cash = -1;
      int bonus = 0;
      std::string rules;
      SSpecialMissionDefinition::RoundMods mods;
      reader.Read(id, "_ID");
      type = SpecialTerrainFromName(id);
      if (type != kNoSpecialTerrain) {
        reader.Read(difficulty, "mob_difficulty");
        reader.Read(strongest, "mob_strongestBloon");
        unsigned bloon = systems->bloonTypes->Find(0, strongest);
        reader.Read(cash, "mob_cashOverride");
        reader.Read(bonus, "mob_bonusCash");
        reader.TryRead(rules, "mob_rulesModifications");
        reader.TryRead(themeName, "themeOverride");
        int theme = 0;
        if (themeName.length() != 0) theme = ThemeFromName(themeName);
        json_spirit::mObject unused;
        std::string text;
        reader.TryRead(text, "mob_roundModifications");
        json_spirit::mValue value;
        if (text.length() != 0 && json_spirit::read_string(text, value)) {
          json_spirit::mObject rounds = value.get_obj();
          reader.SetObject(rounds);
          json_spirit::mArray banned;
          reader.TryRead(banned, "BannedBloons");
          for (unsigned j = 0; j < banned.size(); ++j) {
            reader.SetArray(banned);
            unsigned kind;
            std::string name;
            reader.ReadElementValue(name, j);
            kind = systems->bloonTypes->Find(0, name);
            mods.bannedBloons.push_back(kind);
            reader.SetObject(rounds);
          }
          std::string camo;
          std::string regen;
          reader.TryRead(mods.bloonTypeUpgrade, "BloonTypeUpgrade");
          reader.TryRead(camo, "CamoOverride");
          reader.TryRead(regen, "RegenOverride");
          reader.TryRead(mods.startingRound, "StartingRound");
          reader.TryRead(mods.numberOfRounds, "NumberOfRounds");
          reader.TryRead(mods.budgetMultiplier, "BudgetMultiplier");
          if (camo == "ALL") mods.camo = SSpecialMissionDefinition::kAll;
          else if (camo == "NONE") mods.camo = SSpecialMissionDefinition::kNone;
          else mods.camo = SSpecialMissionDefinition::kDefault;
          if (regen == "ALL") mods.regen = SSpecialMissionDefinition::kAll;
          else if (regen == "NONE") mods.regen = SSpecialMissionDefinition::kNone;
          else mods.regen = SSpecialMissionDefinition::kDefault;
          json_spirit::mArray waves;
          reader.TryRead(waves, "CustomWaves");
          mods.customWaves = json_spirit::write_string(waves);
          json_spirit::mArray customRounds;
          reader.TryRead(customRounds, "CustomRounds");
          mods.customRounds = json_spirit::write_string(customRounds);
        }
        SSpecialMissionDefinition mission;
        mission.type = type;
        mission.difficulty = difficulty;
        mission.strongestBloon = bloon;
        mission.theme = theme;
        mission.cashOverride = cash;
        mission.bonusCash = bonus;
        mission.rules = rules;
        mission.rounds = mods;
        infos[type] = mission;
      }
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/SpecialMissionDefinitionFactory.cpp", __PRETTY_FUNCTION__, 0x94, e.what());
  }
}
