// MATCH 0x6c49b0 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIK18eBloonResearchType18CBloonResearchDataEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEEixERS8_
// MATCH 0x6c3bb4 _ZN25CBloonResearchDataFactory4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// Reads the bloon research of the city.
// MATCH 0x6c3b88 _ZN25CBloonResearchDataFactoryC1EP13BattleSystems
// MATCH 0x6c480c _ZN18CDefinitionFactoryI18eBloonResearchType18CBloonResearchDataED2Ev
// MATCH 0x6c4898 _ZN18CDefinitionFactoryI18eBloonResearchType18CBloonResearchDataED0Ev
// MATCH 0x6c4924 _ZN25CBloonResearchDataFactoryD0Ev
// MATCH 0x6c4b28 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK18eBloonResearchType18CBloonResearchDataEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE18reserve_for_insertEm
// MATCH 0x6c4cc0 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK18eBloonResearchType18CBloonResearchDataEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE14create_bucketsEm
// MATCH 0x673900 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED1Ev
// MATCH 0x673950 _ZN5boost16exception_detail19error_info_injectorINS_7bad_getEED2Ev
// MATCH 0x673a9c _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED0Ev
// MATCH 0x673af4 _ZNK5boost7bad_get4whatEv
// MATCH 0x673b00 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE5cloneEv
// MATCH 0x673b50 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE7rethrowEv
// MATCH 0x673c20 _ZThn8_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED1Ev
// MATCH 0x673c74 _ZThn8_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED0Ev
// MATCH 0x673cd0 _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE5cloneEv
// MATCH 0x673d28 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEE7rethrowEv
// MATCH 0x673d40 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED1Ev
// MATCH 0x673d98 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_7bad_getEEEED0Ev
// MATCH 0x673df8 _ZN5boost16exception_detail19error_info_injectorINS_7bad_getEED0Ev
// MATCH 0x673e50 _ZThn8_N5boost16exception_detail19error_info_injectorINS_7bad_getEED1Ev
// MATCH 0x673ea4 _ZThn8_N5boost16exception_detail19error_info_injectorINS_7bad_getEED0Ev
// MATCH 0x673f00 _ZN5boost7bad_getD0Ev
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "bloon.h"
#include "definition_factory.h"
#include "bloon_research.h"

CBloonResearchDataFactory::CBloonResearchDataFactory(BattleSystems *systems)
    : CDefinitionFactory<eBloonResearchType, CBloonResearchData>(systems) {}

void CBloonResearchDataFactory::Load(const std::string &file) {
  CJSONWrapper json(systems->files);
  try {
    json_spirit::mObject all = json.ReadObject(file);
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
      eBloonResearchType type = kBloonResearchCount;
      int cash = 0, bloonstones = 0, level = 0, mustHaveBy = 0, time = 0, xp = 0;
      std::string building;
      reader.Read(id, "_ID");
      type = BloonResearchFromString(id);
      reader.Read(cash, "cashCost");
      reader.Read(bloonstones, "bloonstoneCost");
      reader.Read(level, "requiresMTL");
      reader.Read(mustHaveBy, "mustHaveBy");
      reader.Read(time, "time");
      reader.Read(xp, "xpGiven");
      reader.Read(building, "requiresBuilding");
      infos[type] = CBloonResearchData(type, cash, bloonstones, level, mustHaveBy, time, xp, building);
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/BloonResearchDataFactory.cpp", __PRETTY_FUNCTION__, 0x4d, e.what());
  }
}
