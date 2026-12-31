// Places, removes and upgrades the buildings of the city. Event class names are in the binary, other names are ours.
// MATCH 0x71a2d4 _ZN12CCityManager13PlaceBuildingERK6CVec2iS2_jbiP13CBuildingData
// NEAR  0x7180b0 _ZN12CCityManager16SetBuildingLevelEji
// NEAR  0x7194d0 _ZN12CCityManager21FinishResourceUpgradeEP13CBuildingData
// MATCH 0x719ee0 _ZN12CCityManager20LoadBuildingForLevelEji
// MATCH 0x71b444 _ZN12CCityManager14RemoveBuildingEP13CBuildingDatabb
// MATCH 0x71ba30 _ZN12CCityManager14ForgetBuildingEP13CBuildingData
// MATCH 0x719cd8 _ZNK12CCityManager19FindResourceUpgradeEj
// MATCH 0x719d48 _ZN14CResourceEventC1ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x71b6d8 _ZN15MonkeyCityWorld14RemoveBuildingEPK13CBuildingData
// MATCH 0x722038 _ZN22RefreshBuildingGraphicD0Ev
// MATCH 0x72203c _ZN14CResourceEventD2Ev
// MATCH 0x722090 _ZN14CResourceEventD0Ev
// MATCH 0x7220e0 _ZN25CBuildingDemolishCompleteD0Ev
// MATCH 0x665680 _ZNSt6__ndk1plIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_12basic_stringIT_T0_T1_EEPKS6_RKS9_
// MATCH 0x666024 _ZNSt6__ndk113basic_ostreamIcNS_11char_traitsIcEEElsEi
// MATCH 0x697650 _ZN12StringHelper6FormatIiEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x697a4c _ZN5boost12basic_formatIcNSt6__ndk111char_traitsIcEENS1_9allocatorIcEEE5clearEv
// MATCH 0x697b38 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEiEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x697b3c _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEiEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x6a2c88 _ZN12StringHelper6FormatIPKcS2_EENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEES9_T_T0_
// MATCH 0x6a4674 _ZN12StringHelper10FormatNextIPKcJS2_EEENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEERN5boost12basic_formatIcS6_S8_EET_DpT0_
#include <algorithm>
#include "buildings.h"
#include "collection_timer.h"
#include "file_system.h"
#include "logger.h"
#include "profile.h"
#include "report.h"
#include "resource_upgrades.h"
#include "sprite.h"
#include "string_helper.h"

class RefreshBuildingGraphic : public IEvent {
public:
  RefreshBuildingGraphic(const CBuildingDefinition *d, int l) : def(d), level(l) {}
  virtual ~RefreshBuildingGraphic() {}
  const CBuildingDefinition *def;
  int level;
};
class CBuildingDemolishComplete : public IEvent {
public:
  CBuildingDemolishComplete(BuildingId i, CBuildingData *b) : id(i), building(b) {}
  virtual ~CBuildingDemolishComplete() {}
  BuildingId id;
  CBuildingData *building;
};
class CResourceEvent : public IEvent {
public:
  CResourceEvent(const std::string &action, const std::string &building);  // 0x719d48
  virtual ~CResourceEvent() {}
  std::string action, building;
};
CResourceEvent::CResourceEvent(const std::string &a, const std::string &b) : action(a), building(b) {}

class CBaseScreen {
public:
  virtual ~CBaseScreen();
};
class CCityScreenBase : public CBaseScreen {
public:
  virtual ~CCityScreenBase();
  char pad8[0x248];
  void *world;                     // +0x250
};
class CScreenManager {
public:
  CBaseScreen *FindAny(const std::string &name);   // 0xb711cc, itself or a screen under it
};

// Takes the building off the map of the city.
void RemoveFromMap(CCityManager *manager, MonkeyCityWorld *city, CBuildingData *b, bool unknown, void *world);  // 0x8ee5bc

// All buildings of one type get the level, for the bloon research lab.
void CCityManager::SetBuildingLevel(BuildingId id, int level) {
  const CBuildingDefinition *def = definitions->Find(id);
  if (!def) return;
  systems->bus->Send(new RefreshBuildingGraphic(def, level));
  std::string category = BuildingCategoryName(def->displayCategory);
  std::string file = StringHelper::Format(def->graphic.c_str(), level);
  if (!systems->files->Exists(StringHelper::Format("Assets/JSON/BuildingSprites/%s/%s.json", category.c_str(), file.c_str()), systems->files->policy)) return;
  MonkeyCityWorld *city = State();
  for (size_t i = 0; i < city->buildings.size(); ++i) {
    if (city->buildings[i]->id != id) continue;
    RemoveBuildingEffects(city->buildings[i].get());
    city->buildings[i]->level = level;
    state.lock()->UpdateGraphic(this, city->buildings[i].get());
    powerUsed += city->buildings[i]->def->power.Get();
    AddBuildingEffects(city->buildings[i].get());
  }
  for (size_t i = 0; i < city->resources.size(); ++i) {
    if (city->resources[i]->id != id) continue;
    RemoveBuildingEffects(city->resources[i].get());
    city->resources[i]->level = level;
    state.lock()->UpdateGraphic(this, city->resources[i].get());
    powerUsed += city->resources[i]->def->power.Get();
    AddBuildingEffects(city->resources[i].get());
  }
}

// The used power that RemoveBuildingEffects takes off isn't added again.
void CCityManager::FinishResourceUpgrade(CBuildingData *b) {
  const CResourceBuildingUpgradeDefinition *def = resourceUpgrades->Find(b->id);
  RemoveBuildingEffects(b);
  int level = b->level;
  if (level < (int)def->tiers.size()) {
    b->level = level + 1;
    state.lock()->UpdateGraphic(this, b);
  }
  systems->bus->Send(new RefreshBuildingGraphic(b->def, b->level));
  if (b->def->id == GetSpecialBuildingId(kMonkeyBank)) {
    systems->bus->Send(new CResourceEvent("Upgrade", "Bank"));
  } else if (b->def->id == GetSpecialBuildingId(kBananaFarm)) {
    const CResourceBuildingUpgradeDefinition *farm = resourceUpgrades->Find(b->id);
    boost::shared_ptr<CCollectionTimer> timer = state.lock()->FindCollectionTimer(b);
    timer->Reset();
    timer->factoryLimit.Set(farm->FindTier(b->level)->value.Get());
    systems->bus->Send(new CResourceEvent("Upgrade", "BananaFarm"));
  } else if (b->def->id == GetSpecialBuildingId(kWindmill) || b->def->id == GetSpecialBuildingId(kWatermill)) {
    systems->bus->Send(new CResourceEvent("Upgrade", "Power"));
  }
  AddBuildingEffects(b);
}

const CResourceBuildingUpgradeDefinition *CCityManager::FindResourceUpgrade(BuildingId id) const { return resourceUpgrades->Find(id); }

SCompoundSpriteDef *CCityManager::LoadBuildingForLevel(BuildingId type, int level) {
  const CBuildingDefinition *def = definitions->Find(type);
  if (!def) {
    Logger::Get().Log("Game/Managers/CityManager.cpp", "SCompoundSprite *CCityManager::LoadBuildingForLevel(tBuildingType, int)", 0x29d,
                      "Building definition is invalid for building type : %d", type);
    return 0;
  }
  std::string graphic = def->graphic + ".json";
  std::string category = BuildingCategoryName(def->displayCategory);
  std::string file = StringHelper::Format(graphic, level);
  if (!systems->files->Exists(StringHelper::Format("Assets/JSON/BuildingSprites/%s/%s", category.c_str(), file.c_str()), systems->files->policy)) return 0;
  std::string folder = "Assets/JSON/BuildingSprites/" + category + "/";
  return systems->textures->GetCompoundSprite(folder, file, true);
}

void CCityManager::PlaceBuilding(const CVec2i &cell, const CVec2i &size, BuildingId id, bool started, int level, CBuildingData *existing) {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return;
  CBuildingData *b = create_building(this, *city, id, cell, size, started, !started, false, false, CBuildingData::kNoResearch, 0, 0, level, existing, false);
  if (started) {
    if (b->built) {
      if (b->def->category == kBuildingDecorations) {
      std::string type = DecorationCategoryName(b->def->decorationCategory);
      Reporter::Get()->Send(ReportEvent("builtOrnament") << "ornament_type" << type << "ornament_name" << b->def->name << "city_level"
                                                         << systems->profile->CityLevel() << "city_index" << systems->profile->currentCity, 1, 0, 2);
      }
    } else {
      Reporter::Get()->Send(ReportEvent("buildingStarted") << "building_name" << b->def->name << "city_level" << systems->profile->CityLevel()
                                                           << "city_index" << systems->profile->currentCity << "building_type"
                                                           << BuildingCategoryName(b->def->category), 1, 0, 2);
    }
  }
  systems->cityManager->CountBananaBarns();
}

struct IsBuilding {
  IsBuilding(const CBuildingData *b) : building(b) {}
  bool operator()(boost::shared_ptr<CBuildingData> b) const { return b.get() == building; }
  const CBuildingData *building;
};

void MonkeyCityWorld::RemoveBuilding(const CBuildingData *b) {
  std::vector<boost::shared_ptr<CBuildingData> >::iterator it = std::find_if(buildings.begin(), buildings.end(), IsBuilding(b));
  if (it != buildings.end()) {
    buildings.erase(it);
    return;
  }
  it = std::find_if(resources.begin(), resources.end(), IsBuilding(b));
  if (it != resources.end()) resources.erase(it);
}

void CCityManager::ForgetBuilding(CBuildingData *b) {
  CBuildingDemolishComplete *event = new CBuildingDemolishComplete(b->def->id, b);
  systems->bus->Send(event);
  RemoveBuildingEffects(b);
  state.lock()->RemoveBuilding(b);
  CountBananaBarns();
}

void CCityManager::RemoveBuilding(CBuildingData *b, bool onlyFromMap, bool unknown) {
  boost::shared_ptr<MonkeyCityWorld> city = state.lock();
  if (!city) return;
  CCityScreenBase *screen = dynamic_cast<CCityScreenBase *>(systems->screens->FindAny("CityScreen"));
  if (systems->online130->GetFlags().offline) {
    RemoveFromMap(this, city.get(), b, unknown, screen ? screen->world : 0);
    return;
  }
  RemoveFromMap(this, city.get(), b, false, screen ? screen->world : 0);
  if (onlyFromMap) return;
  CBuildingDemolishComplete *event = new CBuildingDemolishComplete(b->def->id, b);
  systems->bus->Send(event);
  RemoveBuildingEffects(b);
  city->RemoveBuilding(b);
  CountBananaBarns();
}
