// Loads the definitions of the city. Names of functions are ours, class names are in the binary.
// MATCH 0x722b58 _ZN5boost6detail18sp_counted_impl_pdIP16NKMassUserLookupNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x722c00 _ZN5boost6detail18sp_counted_impl_pdIP16NKMassUserLookupNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x722ca8 _ZN5boost6detail18sp_counted_impl_pdIP16NKMassUserLookupNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x722e14 _ZN10NKUserInfoD2Ev
// MATCH 0x7163e8 _ZN12CCityManager8LoadDataEv
// MATCH 0x7166bc _ZN5boost11make_sharedI9CAssetBagJRP11GameSystemsRA12_KcEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x7168e4 _ZN5boost11make_sharedI14CAvatarLibraryJP15CTextureManagerP11CFileSystemEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x716a44 _ZN12CCityManager23LoadBuildingDefinitionsEv
// MATCH 0x716e48 _ZN12CCityManager20LoadResourceUpgradesEv
// MATCH 0x717050 _ZN12CCityManager17LoadTowerUpgradesEv
// MATCH 0x717350 _ZN12CCityManager17LoadBloonResearchEv
// MATCH 0x71755c _ZN12CCityManager19LoadSpecialMissionsEv
// MATCH 0x71775c _ZN5boost11make_sharedI16NKMassUserLookupJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x7178a4 _ZN12CCityManager22CreateBuildingGraphicsEv
// MATCH 0x7179ac _ZN5boost11make_sharedI21CBuildingGraphicStoreJRP11GameSystemsRNS_10shared_ptrI26CBuildingDefinitionFactoryEERNS5_I41CResourceBuildingUpgradeDefinitionFactoryEERNS5_I38CTowerBuildingUpgradeDefinitionFactoryEEEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x717dcc _ZN12CCityManager22ReloadBuildingGraphicsEv
// MATCH 0x722ed4 _ZN5boost6detail20sp_pointer_constructI26CBuildingDefinitionFactoryS2_EEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x7230c4 _ZN5boost6detail20sp_pointer_constructI41CResourceBuildingUpgradeDefinitionFactoryS2_EEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x7231c8 _ZN5boost6detail20sp_pointer_constructI38CTowerBuildingUpgradeDefinitionFactoryS2_EEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x7232cc _ZN5boost6detail20sp_pointer_constructI25CBloonResearchDataFactoryS2_EEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x7233d0 _ZN5boost6detail20sp_pointer_constructI32CSpecialMissionDefinitionFactoryS2_EEvPNS_10shared_ptrIT_EEPT0_RNS0_12shared_countE
// MATCH 0x722980 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x7229c8 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x722a10 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x722a48 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x722a64 _ZN5boost6detail18sp_counted_impl_pdIP9CAssetBagNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x722a6c _ZN5boost6detail18sp_counted_impl_pdIP14CAvatarLibraryNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x722ab4 _ZN5boost6detail18sp_counted_impl_pdIP14CAvatarLibraryNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x722afc _ZN5boost6detail18sp_counted_impl_pdIP14CAvatarLibraryNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x722b34 _ZN5boost6detail18sp_counted_impl_pdIP14CAvatarLibraryNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x722b50 _ZN5boost6detail18sp_counted_impl_pdIP14CAvatarLibraryNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x722d40 _ZN5boost6detail18sp_counted_impl_pdIP16NKMassUserLookupNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x722d5c _ZN5boost6detail18sp_counted_impl_pdIP16NKMassUserLookupNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x722fac _ZN5boost6detail17sp_counted_impl_pI26CBuildingDefinitionFactoryED0Ev
// MATCH 0x722fb0 _ZN5boost6detail17sp_counted_impl_pI26CBuildingDefinitionFactoryE7disposeEv
// MATCH 0x722fc8 _ZN5boost6detail17sp_counted_impl_pI26CBuildingDefinitionFactoryE11get_deleterERKSt9type_info
// MATCH 0x722fd0 _ZN5boost6detail17sp_counted_impl_pI26CBuildingDefinitionFactoryE19get_untyped_deleterEv
// MATCH 0x722fd8 _ZN5boost6detail18sp_counted_impl_pdIP21CBuildingGraphicStoreNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x723020 _ZN5boost6detail18sp_counted_impl_pdIP21CBuildingGraphicStoreNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x723068 _ZN5boost6detail18sp_counted_impl_pdIP21CBuildingGraphicStoreNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x7230a0 _ZN5boost6detail18sp_counted_impl_pdIP21CBuildingGraphicStoreNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x7230bc _ZN5boost6detail18sp_counted_impl_pdIP21CBuildingGraphicStoreNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x72319c _ZN5boost6detail17sp_counted_impl_pI41CResourceBuildingUpgradeDefinitionFactoryED0Ev
// MATCH 0x7231a0 _ZN5boost6detail17sp_counted_impl_pI41CResourceBuildingUpgradeDefinitionFactoryE7disposeEv
// MATCH 0x7231b8 _ZN5boost6detail17sp_counted_impl_pI41CResourceBuildingUpgradeDefinitionFactoryE11get_deleterERKSt9type_info
// MATCH 0x7231c0 _ZN5boost6detail17sp_counted_impl_pI41CResourceBuildingUpgradeDefinitionFactoryE19get_untyped_deleterEv
// MATCH 0x7232a0 _ZN5boost6detail17sp_counted_impl_pI38CTowerBuildingUpgradeDefinitionFactoryED0Ev
// MATCH 0x7232a4 _ZN5boost6detail17sp_counted_impl_pI38CTowerBuildingUpgradeDefinitionFactoryE7disposeEv
// MATCH 0x7232bc _ZN5boost6detail17sp_counted_impl_pI38CTowerBuildingUpgradeDefinitionFactoryE11get_deleterERKSt9type_info
// MATCH 0x7232c4 _ZN5boost6detail17sp_counted_impl_pI38CTowerBuildingUpgradeDefinitionFactoryE19get_untyped_deleterEv
// MATCH 0x7233a4 _ZN5boost6detail17sp_counted_impl_pI25CBloonResearchDataFactoryED0Ev
// MATCH 0x7233a8 _ZN5boost6detail17sp_counted_impl_pI25CBloonResearchDataFactoryE7disposeEv
// MATCH 0x7233c0 _ZN5boost6detail17sp_counted_impl_pI25CBloonResearchDataFactoryE11get_deleterERKSt9type_info
// MATCH 0x7233c8 _ZN5boost6detail17sp_counted_impl_pI25CBloonResearchDataFactoryE19get_untyped_deleterEv
// MATCH 0x7234a8 _ZN5boost6detail17sp_counted_impl_pI32CSpecialMissionDefinitionFactoryED0Ev
// MATCH 0x7234ac _ZN5boost6detail17sp_counted_impl_pI32CSpecialMissionDefinitionFactoryE7disposeEv
// MATCH 0x7234c4 _ZN5boost6detail17sp_counted_impl_pI32CSpecialMissionDefinitionFactoryE11get_deleterERKSt9type_info
// MATCH 0x7234cc _ZN5boost6detail17sp_counted_impl_pI32CSpecialMissionDefinitionFactoryE19get_untyped_deleterEv
// MATCH 0x713338 _ZN5boost6detail15sp_counted_baseD2Ev
// MATCH 0x722d64 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE11NKUserEntryEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE7destroyEPNS_11__tree_nodeIS9_PvEE
#include <map>
#include <set>
#include <boost/make_shared.hpp>
#include "bloon_research.h"
#include "buildings.h"
#include "resource_upgrades.h"
#include "special_missions.h"
#include "tower_research.h"

class CAssetBag {
public:
  CAssetBag(AssetSystems *systems, const std::string &name);
  virtual ~CAssetBag();
  char pad8[0xb8];
};
class CAvatarLibrary {
public:
  CAvatarLibrary(CTextureManager *textures, CFileSystem *files);
  virtual ~CAvatarLibrary();
  char pad8[0xa0];
};
// Meanings not traced.
struct NKUserInfo {
  std::string a, b, c;
  long unknown48;
  std::string d, e;                // +0x50
  char pad80[0x18];
  std::vector<std::string> f;      // +0x98
  char padb0[0x10];
};
struct NKUserEntry {
  NKUserInfo info;
  std::vector<std::string> names;  // +0xc0
};
class NKMassUserLookup {
public:
  NKMassUserLookup();              // 0xc0b814
  std::vector<std::string> ids;
  std::set<std::string> pending;     // +0x18
  void *unknown30;
  std::map<std::string, NKUserEntry> found, cached;  // +0x38
};
class CBuildingGraphicStore {
public:
  typedef boost::shared_ptr<CBuildingDefinitionFactory> Buildings;
  typedef boost::shared_ptr<CResourceBuildingUpgradeDefinitionFactory> Resources;
  typedef boost::shared_ptr<CTowerBuildingUpgradeDefinitionFactory> Towers;
  CBuildingGraphicStore(GameSystems *systems, Buildings buildings, Resources resources, Towers towers);
  virtual ~CBuildingGraphicStore();
  void Reload(Buildings buildings, Resources resources, Towers towers);  // 0x78a6d4
  char pad8[0x108];
};

// The factories know the same object under another type here.
static BattleSystems *AsBattle(GameSystems *systems) { return reinterpret_cast<BattleSystems *>(systems); }

void CCityManager::LoadData() {
  assets = boost::make_shared<CAssetBag>(systems, "CityManager");
  avatars = boost::make_shared<CAvatarLibrary>(systems->Textures(), systems->Files());
  LoadBuildingDefinitions();
  LoadResourceUpgrades();
  LoadTowerUpgrades();
  LoadBloonResearch();
  LoadSpecialMissions();
  users = boost::make_shared<NKMassUserLookup>();
}

void CCityManager::LoadBuildingDefinitions() {
  definitions = boost::shared_ptr<CBuildingDefinitionFactory>(new CBuildingDefinitionFactory(AsBattle(systems)));
  definitions->Load("Assets/JSON/BuildingDefinitions/BuildingData.json");
  definitions->Load("Assets/JSON/BuildingDefinitions/BuildingDataUpgrades.json");
  definitions->Load("Assets/JSON/BuildingDefinitions/BuildingDataSpecials.json");
  definitions->Load("Assets/JSON/BuildingDefinitions/BuildingDataPVP.json");
  definitions->Load("Assets/JSON/BuildingDefinitions/BuildingDataDecorations.json");
}

void CCityManager::LoadResourceUpgrades() {
  resourceUpgrades = boost::shared_ptr<CResourceBuildingUpgradeDefinitionFactory>(
      new CResourceBuildingUpgradeDefinitionFactory(AsBattle(systems)));
  resourceUpgrades->Load("Assets/JSON/BuildingDefinitions/ResourceUpgrades.json");
}

void CCityManager::LoadTowerUpgrades() {
  towerUpgrades = boost::shared_ptr<CTowerBuildingUpgradeDefinitionFactory>(
      new CTowerBuildingUpgradeDefinitionFactory(AsBattle(systems)));
  towerUpgrades->Load("Assets/JSON/BuildingDefinitions/TowerUpgrades.json");
  systems->knowledge->Load("Assets/JSON/City/MonkeyKnowledge.json");
  systems->bounties->Load("Assets/JSON/City/MonkeyKnowledgeBounties.json");
}

void CCityManager::LoadBloonResearch() {
  bloonResearch = boost::shared_ptr<CBloonResearchDataFactory>(new CBloonResearchDataFactory(AsBattle(systems)));
  bloonResearch->Load("Assets/JSON/City/BloonResearch.json");
}

void CCityManager::LoadSpecialMissions() {
  missions = boost::shared_ptr<CSpecialMissionDefinitionFactory>(new CSpecialMissionDefinitionFactory(AsBattle(systems)));
  missions->Load("Assets/JSON/City/SpecialMissions.json");
}

void CCityManager::CreateBuildingGraphics() {
  if (!graphics) graphics = boost::make_shared<CBuildingGraphicStore>(systems, definitions, resourceUpgrades, towerUpgrades);
}

void CCityManager::ReloadBuildingGraphics() { graphics->Reload(definitions, resourceUpgrades, towerUpgrades); }
