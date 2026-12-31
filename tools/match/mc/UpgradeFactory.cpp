// Reads the files of tower upgrades.
// MATCH 0x6f506c _ZN12SUpgradeInfoC2ERKS_
// MATCH 0x6f44a4 _ZN15CUpgradeFactory11InstantiateEPNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE12SUpgradeInfoNS0_4lessIS7_EENS5_INS0_4pairIKS7_S8_EEEEEE
// MATCH 0x6f3ee4 _ZN15CUpgradeFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x6f45cc _ZN12CBaseFactoryINSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE12SUpgradeInfoNS0_4lessIS7_EENS5_INS0_4pairIKS7_S8_EEEEEESF_ED0Ev
// MATCH 0x6f45f0 _ZNSt6__ndk16vectorINS_3mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SC_EEEEEENS5_ISJ_EEE6assignIPSJ_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleISJ_NS_15iterator_traitsISP_E9referenceEEE5valueEvE4typeESP_SP_
// MATCH 0x6f47d0 _ZNSt6__ndk16vectorINS_3mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SC_EEEEEENS5_ISJ_EEE18__construct_at_endIPSJ_EENS_9enable_ifIXsr21__is_forward_iteratorIT_EE5valueEvE4typeESP_SP_m
// MATCH 0x6f4920 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SUpgradeInfoEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEESL_RKT_
// MATCH 0x6f4c08 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SUpgradeInfoEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS9_PNS_11__tree_nodeIS9_SI_EElEESL_RKT_
// MATCH 0x6f4eb8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SUpgradeInfoEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE16__construct_nodeIJRKNS_4pairIKS7_S8_EEEEENS_10unique_ptrINS_11__tree_nodeIS9_PvEENS_22__tree_node_destructorINS5_ISP_EEEEEEDpOT_
// MATCH 0x6f53bc _ZNSt6__ndk16vectorINS_3mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS_4lessIS7_EENS5_INS_4pairIKS7_SC_EEEEEENS5_ISJ_EEEC2ERKSL_
// MATCH 0x6f4a44 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SUpgradeInfoEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE16__construct_nodeIJRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSK_IJEEEEEENS_10unique_ptrINS_11__tree_nodeIS9_PvEENS_22__tree_node_destructorINS5_ISS_EEEEEEDpOT_
#include "status_effect.h"
#include "sprite.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "tower_manager.h"

std::map<std::string, SUpgradeInfo> *CUpgradeFactory::Create(const json_spirit::mObject &object) {
  std::map<std::string, SUpgradeInfo> *info = new std::map<std::string, SUpgradeInfo>;
  json_spirit::mArray upgrades;
  reader.SetObject(object);
  reader.Read(upgrades, "Upgrades");
  for (unsigned i = 0; i < upgrades.size(); ++i) {
    reader.SetArray(upgrades);
    json_spirit::mObject upgrade;
    reader.ReadElement(upgrade, i);
    reader.SetObject(upgrade);
    std::string name;
    reader.Read(name, "Name");
    SUpgradeInfo u;
    u.changesTower = reader.TryRead(u.tower, "TowerUpgrade");
    u.changesWeapon = reader.TryRead(u.weapon, "WeaponUpgrade");
    reader.TryRead(u.forAircraft, "IsAircraftUpgrade");
    u.changesWeapons = reader.TryRead(u.weapons, "WeaponUpgrades");
    (*info)[name] = u;
  }
  return info;
}
std::map<std::string, SUpgradeInfo> *CUpgradeFactory::Instantiate(std::map<std::string, SUpgradeInfo> *info) {
  return new std::map<std::string, SUpgradeInfo>(*info);
}
