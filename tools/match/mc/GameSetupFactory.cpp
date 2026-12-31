// Reads how a battle starts: the "Setup" part of a game mode's file.
// MATCH 0x6d0894 _ZN17CGameSetupFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x6d0894 
// MATCH 0x6d0780 _ZN17CGameSetupFactoryC2Ev
// MATCH 0x6d1630 _ZN10SGameSetupC2ERKS_
// MATCH 0x6d2538 _ZN17CGameSetupFactory11InstantiateEP10SGameSetup
// MATCH 0x6d25b0 _ZN12CBaseFactoryI10SGameSetupS0_ED0Ev
// MATCH 0x6d2c24 _ZN11STowerSetupC2ERKS_
// MATCH 0x6d3124 _ZNSt6__ndk16vectorINS_4pairImlEENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x6d3280 _ZNSt6__ndk16vectorIdNS_9allocatorIdEEE21__push_back_slow_pathIdEEvOT_
// MATCH 0x6d33e4 _ZNSt6__ndk16vectorI11STowerSetupNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x6d367c _ZNSt6__ndk114__split_bufferI11STowerSetupRNS_9allocatorIS1_EEED2Ev
// MATCH 0x6d374c _ZNK5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEP10SGameSetupEEEESB_SE_NS_4hashISB_EENS4_8equal_toISB_EEEEE14find_node_implISB_SK_EEPNS1_8ptr_nodeISF_EEmRKT_RKT0_
// MATCH 0x6d392c _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEP10SGameSetupEEEESB_SE_NS_4hashISB_EENS4_8equal_toISB_EEEEEixERSC_
// MATCH 0x6d3b60 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEP10SGameSetupEEEESB_SE_NS_4hashISB_EENS4_8equal_toISB_EEEEE18reserve_for_insertEm
// MATCH 0x6d3cf8 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEP10SGameSetupEEEESB_SE_NS_4hashISB_EENS4_8equal_toISB_EEEEE14create_bucketsEm
// MATCH 0x6d1848 _ZNSt6__ndk16vectorINS_4pairImlEENS_9allocatorIS2_EEE6insertINS_11__wrap_iterIPS2_EEEENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsISB_E9referenceEEE5valueES9_E4typeENS7_IPKS2_EESB_SB_
// MATCH 0x6d1f3c _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE6insertINS_11__wrap_iterIPS6_EEEENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS6_NS_15iterator_traitsISE_E9referenceEEE5valueESC_E4typeENSA_IPKS6_EESE_SE_
#include "status_effect.h"
#include "sprite.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "tower_manager.h"

// A tower that stands on the track from the start.
struct STowerSetup {
  std::string type;
  std::vector<double> position;  // +0x18
  std::vector<int> upgrades;     // +0x30, levels of both paths
};
struct SGameSetup {
  SGameSetup() : health(0), money(0), bonusMoney(0), startRound(0), cratesUsed(0), extraTowers(1) {}
  int health;
  float money, bonusMoney;       // +0x4
  int startRound;                // +0xc
  int cratesUsed;                // +0x10
  unsigned long extraTowers;     // +0x18, flags of tower types
  std::vector<std::string> roundFiles;  // +0x20
  std::vector<std::pair<unsigned long, long> > inventory;  // +0x38, tower types and how many
  std::vector<STowerSetup> towers;  // +0x50
};

class CGameSetupFactory : public CBaseFactory<SGameSetup, SGameSetup> {
public:
  CGameSetupFactory();                                                // 0x6d0780
  virtual SGameSetup *Create(const json_spirit::mObject &object);     // 0x6d0894
  virtual SGameSetup *Instantiate(SGameSetup *info);                  // 0x6d2538

  SGameSetup *base;              // +0xa0, what the next file changes, or null
  bool copiesBase;               // +0xa8, false: changes it in place
  bool adjusts;                  // +0xa9, adds the numbers of the file
};

CGameSetupFactory::CGameSetupFactory() : base(0), copiesBase(true), adjusts(false) {
  SetFolder("Assets/JSON/GameModeDefinitions/");
}

SGameSetup *CGameSetupFactory::Create(const json_spirit::mObject &object) {
  SGameSetup *info;
  if (!base) info = new SGameSetup;
  else if (copiesBase) info = new SGameSetup(*base);
  else info = base;
  reader.Reset();
  try {
    if (adjusts) reader.adjustments = const_cast<json_spirit::mObject *>(&object);
    else reader.SetObject(object);
    json_spirit::mObject setup;
    if (!reader.TryRead(setup, "Setup")) return info;
    if (adjusts) reader.adjustments = &setup;
    else reader.SetObject(setup);
    reader.TryRead(info->health, "Health");
    reader.TryRead(info->money, "Money");
    reader.TryRead(info->bonusMoney, "BonusMoney");
    reader.TryRead(info->startRound, "StartRound");
    reader.TryRead(info->cratesUsed, "CratesUsed");
    reader.TryRead(info->extraTowers, "ExtraTower");
    json_spirit::mArray inventory;
    if (reader.TryRead(inventory, "Inventory")) {
      std::vector<std::pair<unsigned long, long> > all;
      for (size_t i = 0; i < inventory.size(); ++i) {
        reader.SetArray(inventory);
        json_spirit::mObject item;
        reader.ReadElementValue(item, i);
        reader.SetObject(item);
        std::string type;
        int amount = 0;
        if (!reader.TryRead(type, "Type")) continue;
        if (!reader.TryRead(amount, "Amount")) continue;
        amount = amount < 0 ? 0 : amount;
        all.push_back(std::make_pair(systems->towerTypes->Find(0, type), (long)amount));
      }
      info->inventory.insert(info->inventory.begin(), all.begin(), all.end());
      reader.SetObject(setup);
    }
    json_spirit::mArray towers;
    if (reader.TryRead(towers, "Towers")) {
      for (unsigned i = 0; i < towers.size(); ++i) {
        reader.SetArray(towers);
        json_spirit::mObject object;
        reader.ReadElementValue(object, i);
        reader.SetObject(object);
        STowerSetup tower;
        reader.Read(tower.type, "Type");
        reader.Read(tower.position, "Position");
        reader.Read(tower.upgrades, "Upgrades");
        info->towers.push_back(tower);
      }
      reader.SetObject(setup);
    }
    json_spirit::mArray files;
    if (reader.TryRead(files, "RoundFiles")) {
      reader.SetArray(files);
      std::vector<std::string> names;
      for (size_t i = 0; i < files.size(); ++i) {
        std::string name;
        reader.ReadElementValue(name, i);
        names.push_back(name);
      }
      info->roundFiles.insert(info->roundFiles.begin(), names.begin(), names.end());
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/GameSetupFactory.cpp", __PRETTY_FUNCTION__, 0xbb, e.what());
  }
  return info;
}

SGameSetup *CGameSetupFactory::Instantiate(SGameSetup *info) {
  if (!info) {
    Logger::Get().Log("Game/Factories/GameSetupFactory.cpp", __PRETTY_FUNCTION__, 0xda, "Instantiate given NULL pointer");
    return 0;
  }
  return new SGameSetup(*info);
}
