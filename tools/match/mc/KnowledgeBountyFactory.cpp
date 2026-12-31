// Reads what a player gets for Monkey Knowledge: each kind of reward and the level that it needs.
// MATCH 0x6d3e10 _ZN29CMonkeyKnowledgeBountyFactoryC1Ev
// MATCH 0x6d41e0 _ZN29CMonkeyKnowledgeBountyFactory4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6d47cc _ZThn64_N29CMonkeyKnowledgeBountyFactoryD1Ev
// MATCH 0x6d4114 _ZNK29CMonkeyKnowledgeBountyFactory8GetTypesEi
// MATCH 0x6d474c _ZN29CMonkeyKnowledgeBountyFactoryD2Ev
// MATCH 0x6d4788 _ZN29CMonkeyKnowledgeBountyFactoryD0Ev
// MATCH 0x6d4804 _ZThn64_N29CMonkeyKnowledgeBountyFactoryD0Ev
// MATCH 0x6d4844 _ZN18CDefinitionFactoryI26eMonkeyKnowledgeBountyType26SMonkeyKnowledgeBountyInfoED2Ev
// MATCH 0x6d48f4 _ZN18CDefinitionFactoryI26eMonkeyKnowledgeBountyType26SMonkeyKnowledgeBountyInfoED0Ev
// MATCH 0x6d4918 _ZNSt6__ndk16vectorI26eMonkeyKnowledgeBountyTypeNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x6d4a7c _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIK26eMonkeyKnowledgeBountyType26SMonkeyKnowledgeBountyInfoEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEEixERS8_
// MATCH 0x6d4b84 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIK26eMonkeyKnowledgeBountyType26SMonkeyKnowledgeBountyInfoEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE19resize_and_add_nodeEPNS1_8ptr_nodeISA_EEm
// MATCH 0x6d4c6c _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK26eMonkeyKnowledgeBountyType26SMonkeyKnowledgeBountyInfoEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE18reserve_for_insertEm
// MATCH 0x6d4e04 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK26eMonkeyKnowledgeBountyType26SMonkeyKnowledgeBountyInfoEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE14create_bucketsEm
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "json_archive.h"
#include "bloon.h"
#include "definition_factory.h"

enum eMonkeyKnowledgeBountyType { kBountyNone };

// 0x190 bytes, numbers that are stored scrambled and three strings.
struct Rewards {
  Rewards();                            // 0x7b8788
  char numbers[0x138];
  std::string text138;
  long unused150;
  std::string text158, text170;
  long unused188;
};
void operator>>(JsonInputArchive &archive, Rewards &rewards);  // 0x67657c

struct SMonkeyKnowledgeBountyInfo {
  eMonkeyKnowledgeBountyType type;
  int requiredLevel;                    // +0x4
  Rewards rewards;                      // +0x8
};

class CMonkeyKnowledgeBountyFactory : public CDefinitionFactory<eMonkeyKnowledgeBountyType, SMonkeyKnowledgeBountyInfo>,
                                      public CFlagStringConvertor {
public:
  CMonkeyKnowledgeBountyFactory();             // 0x6d3e10
  virtual ~CMonkeyKnowledgeBountyFactory() {}  // 0x6d474c
  virtual void Load(const std::string &file);  // 0x6d41e0
  std::vector<eMonkeyKnowledgeBountyType> GetTypes(int level) const;  // 0x6d4114, that this level can give
};

CMonkeyKnowledgeBountyFactory::CMonkeyKnowledgeBountyFactory() {
  const std::string types[] = {"", "mkp", "wkp", "amkp", "rhs", "boosts", "crates", "boss_abilities", "cash", "bloonstones", "secret"};
  RegisterCategory(0, types, 11, kNumbers);
}

std::vector<eMonkeyKnowledgeBountyType> CMonkeyKnowledgeBountyFactory::GetTypes(int level) const {
  std::vector<eMonkeyKnowledgeBountyType> types;
  for (boost::unordered_map<eMonkeyKnowledgeBountyType, SMonkeyKnowledgeBountyInfo>::const_iterator i = infos.begin(); i != infos.end(); ++i)
    if (i->second.requiredLevel <= level) types.push_back(i->first);
  return types;
}

void CMonkeyKnowledgeBountyFactory::Load(const std::string &file) {
  CJSONWrapper json(systems->files);
  JSON_PropertyReader reader;
  try {
    json_spirit::mObject all = json.ReadObject(file);
    reader.SetObject(all);
    json_spirit::mArray data;
    reader.Read(data, "Data");
    for (size_t i = 0; i < data.size(); ++i) {
      reader.SetArray(data);
      json_spirit::mObject object;
      reader.ReadElementValue(object, i);
      reader.SetObject(object);
      std::string id;
      reader.Read(id, "_ID");
      eMonkeyKnowledgeBountyType type = (eMonkeyKnowledgeBountyType)CFlagStringConvertor::Find(0, id);
      SMonkeyKnowledgeBountyInfo &info = infos[type];
      info.type = type;
      reader.Read(info.requiredLevel, "requiredLevel");
      std::string rewards;
      reader.Read(rewards, "rewards");
      JsonInputArchive archive;
      try {
        archive.Open(rewards);
        archive >> info.rewards;
      } catch (JsonArchiveException &) {
      }
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/MonkeyKnowledgeBountyFactory.cpp", __PRETTY_FUNCTION__, 0x56, "%s", e.what());
  }
}
