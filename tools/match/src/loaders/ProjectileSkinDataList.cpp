// CProjectileSkinDataList: the skins of towers and projectiles, and the sprites that each of them puts in place of others.
// MATCH 0x3c7ad0 _GLOBAL__sub_I_ProjectileSkinDataList.cpp
// MATCH 0x3c8014 _ZN23CProjectileSkinDataList21BuildCombinedSkinDataEP19SProjectileSkinInfoNSt6__ndk16vectorINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEENS7_IS9_EEEE
// MATCH 0x3c8828 _ZN19SProjectileSkinInfoC2ERKS_
// MATCH 0x3c8bf8 _ZN23CProjectileSkinDataList6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEi
// MATCH 0x3c99ec _ZN10SpriteNameD2Ev
// MATCH 0x3c9a40 _ZN23CProjectileSkinDataList15GetSkinForTowerERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3c9b30 _ZN23CProjectileSkinDataListD0Ev
// MATCH 0x3c9b48 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE10SpriteNameEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE30__emplace_hint_unique_key_argsIS7_JRKNS_4pairIKS7_S8_EEEEENS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEENS_21__tree_const_iteratorIS9_SQ_lEERKT_DpOT0_
// MATCH 0x3c9c18 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE10SpriteNameEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS9_PNS_11__tree_nodeIS9_SI_EElEERPNS_15__tree_end_nodeISK_EESL_RKT_
// MATCH 0x3c9f0c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE10SpriteNameEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISK_EERKT_
// MATCH 0x3ca020 _ZNSt6__ndk14pairIKNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE10SpriteNameEC2ERKS9_
// MATCH 0x3ca0e8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE10SpriteNameEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSK_IJEEEEEENS_4pairINS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEEbEERKT_DpOT0_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "projectile_skin_list.h"
#include "string_helper.h"

#define SKIN_FILE "Game/Factories/ProjectileSkinDataList.cpp"

// Puts skins together. Where two have a sprite for the same thing, the later one only gives the name: folder and sheet stay.
SProjectileSkinInfo *CProjectileSkinDataList::BuildCombinedSkinData(SProjectileSkinInfo *first,
                                                                    std::vector<std::string> names) {
  SProjectileSkinInfo *result = first ? new SProjectileSkinInfo(*first) : new SProjectileSkinInfo();
  for (std::vector<std::string>::iterator n = names.begin(); n != names.end(); ++n) {
    if (n->empty()) continue;
    bool ok = HasInfo(*n);
    if (!ok) ok = Problem(false, StringHelper::Format("Missing skin info for %s", n->c_str()).c_str(), SKIN_FILE, __PRETTY_FUNCTION__, 0x26);
    if (!ok) continue;
    SProjectileSkinInfo *info = GetInfo(*n, true);
    for (SkinSprites::iterator i = info->sprites.begin(); i != info->sprites.end(); ++i) {
      SkinSprites::iterator old = result->sprites.find(i->first);
      if (old != result->sprites.end())
        old->second.name = i->second.name;
      else
        result->sprites.insert(*i);
    }
    for (SkinSprites::iterator i = info->towerSprites.begin(); i != info->towerSprites.end(); ++i) {
      SkinSprites::iterator old = result->towerSprites.find(i->first);
      if (old != result->towerSprites.end())
        old->second.name = i->second.name;
      else
        result->towerSprites.insert(*i);
    }
  }
  return result;
}

SProjectileSkinInfo *CProjectileSkinDataList::Create(const json_spirit::mObject &object, int32 index) {
  try {
    SProjectileSkinInfo info;
    JSON_PropertyReader reader;
    reader.SetObject(object);
    reader.TryRead(info.id, "ID");
    reader.TryRead(info.displayIcon, "DisplayIcon");
    reader.TryRead(info.smallIcon, "SmallIcon");
    reader.TryRead(info.type, "Type");
    reader.TryRead(info.group, "Group");
    reader.TryRead(info.requiresSkin, "RequiresSkin");
    reader.TryRead(info.requiresTower, "RequiresTower");
    reader.TryRead(info.medallionCost, "MedallionCost");
    reader.TryRead(info.cost, "Cost");
    json_spirit::mArray tags;
    if (reader.TryRead(tags, "Tags")) {
      for (unsigned i = 0; i < tags.size(); ++i) {
        reader.SetArray(tags);
        std::string tag;
        reader.ReadElement(tag, i);
        info.tags.push_back(tag);
      }
    }
    reader.SetObject(object);
    json_spirit::mObject projectiles;
    if (reader.TryRead(projectiles, "ProjectileMap")) {
      reader.SetObject(projectiles);
      for (json_spirit::mObject::iterator i = projectiles.begin(); i != projectiles.end(); ++i) {
        std::string name = i->first;
        json_spirit::mObject entry;
        if (reader.TryRead(entry, i->first)) {
          reader.SetObject(entry);
          SpriteName sprite;
          reader.TryRead(sprite.folder, "Prefix");
          reader.TryRead(sprite.name, "Name");
          reader.TryRead(sprite.sheet, "Location");
          info.sprites[name] = sprite;
          reader.SetObject(projectiles);
        }
      }
      reader.SetObject(object);
    }
    json_spirit::mObject towers;
    if (reader.TryRead(towers, "TowerMap")) {
      reader.SetObject(towers);
      for (json_spirit::mObject::iterator i = towers.begin(); i != towers.end(); ++i) {
        std::string name = i->first;
        json_spirit::mObject entry;
        if (reader.TryRead(entry, i->first)) {
          reader.SetObject(entry);
          SpriteName sprite;
          reader.TryRead(sprite.folder, "Prefix");
          reader.TryRead(sprite.name, "Name");
          reader.TryRead(sprite.sheet, "Location");
          info.towerSprites[name] = sprite;
          reader.SetObject(towers);
        }
      }
      reader.SetObject(object);
    }
    return new SProjectileSkinInfo(info);
  } catch (std::exception &e) {
    Logger::Get().Log(SKIN_FILE, __PRETTY_FUNCTION__, 0x9e, e.what());
  }
  return 0;
}

SProjectileSkinInfo *CProjectileSkinDataList::GetSkinForTower(const std::string &tower) {
  if (tower.empty()) {
    Problem(false, "CBaseDataList::GetSkinForTower() called with empty item name", SKIN_FILE, __PRETTY_FUNCTION__, 0xa9);
    return 0;
  }
  for (Infos::iterator i = infos.begin(); i != infos.end(); ++i)
    if (i->second->requiresTower == tower) return i->second;
  return 0;
}
