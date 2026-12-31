#pragma once
#include "base_data_list.h"
#include "projectile_skin.h"

class CProjectileSkinDataList : public CBaseDataList<SProjectileSkinInfo> {
public:
  CProjectileSkinDataList();
  virtual ~CProjectileSkinDataList() {}
  virtual SProjectileSkinInfo *Create(const json_spirit::mObject &object, int32 index);  // 0x3c8bf8
  SProjectileSkinInfo *BuildCombinedSkinData(SProjectileSkinInfo *first, std::vector<std::string> names);  // 0x3c8014
  SProjectileSkinInfo *GetSkinForTower(const std::string &tower);                // 0x3c9a40
};
