// Reads the special items: City/SpecialItems.json.
// MATCH 0x76a44c _ZN19CSpecialItemManagerD1Ev
// MATCH 0x76ba74 _ZNK19CSpecialItemManager7GetItemEj
// MATCH 0x76a4d0 _ZN19CSpecialItemManager18LoadDefinitionDataEv
// MATCH 0x76a05c _ZN19CSpecialItemManagerC1EP11GameSystems
// MATCH 0x76bfa0 _ZN10ItemEffectC2Ev
// MATCH 0x76c0d8 _ZNSt6__ndk16vectorIN19CSpecialItemManager9ChestItemENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x76c23c _ZN16CTargetingFilterC2ERKS_
// MATCH 0x76c44c _ZNSt6__ndk16vectorI12ItemModifierNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x76c6e0 _ZNSt6__ndk16vectorI12ItemModifierNS_9allocatorIS1_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS1_RS3_EE
// MATCH 0x76c868 _ZNSt6__ndk114__split_bufferI12ItemModifierRNS_9allocatorIS1_EEED2Ev
// MATCH 0x76c964 _ZNSt6__ndk16vectorIP11SpecialItemNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
#include "status_effect.h"
#include "sprite.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "json_reader.h"
#include "weapon_task.h"
#include "tower_manager.h"
#include "buildings.h"

void ReadTowerModifier(const json_spirit::mObject &object, const CFlagStringConvertor &bloons,
                       const CFlagStringConvertor &towers, const CFlagStringConvertor &weapons, CTextureManager *textures,
                       TowerModifier *out, CTowerTargetingFilter *filter);  // 0x6e9448

CSpecialItemManager::CSpecialItemManager(GameSystems *) {
  chestItems.push_back(ChestItem(3, 1));
  chestItems.push_back(ChestItem(4, 2));
  chestItems.push_back(ChestItem(5, 1));
  chestItems.push_back(ChestItem(6, 2));
  chestItems.push_back(ChestItem(7, 1));
  chestItems.push_back(ChestItem(8, 2));
  chestItems.push_back(ChestItem(9, 2));
  chestItems.push_back(ChestItem(10, 2));
  chestItems.push_back(ChestItem(11, 2));
  chestItems.push_back(ChestItem(13, 2));
  chestItems.push_back(ChestItem(15, 2));
  chestItems.push_back(ChestItem(17, 2));
  chestItems.push_back(ChestItem(19, 2));
  chestItems.push_back(ChestItem(21, 2));
}

CSpecialItemManager::~CSpecialItemManager() {}

void CSpecialItemManager::LoadDefinitionData() {
  BattleSystems *systems = (BattleSystems *)this->systems;
  CJSONWrapper json(systems->files);
  json_spirit::mObject all = json.ReadObject("Assets/JSON/City/SpecialItems.json");
  JSON_PropertyReader reader;
  reader.SetObject(all);
  json_spirit::mArray data;
  reader.Read(data, "Data");
  for (size_t i = 0; i < data.size(); ++i) {
    reader.SetArray(data);
    json_spirit::mObject object;
    reader.ReadElementValue(object, i);
    reader.SetObject(object);
    std::string id;
    int rarity;
    int lastCity;
    bool hide = false;
    reader.Read(id, "_ID");
    unsigned bit = SpecialItemFromName(id);
    if (bit == 0)
      Logger::Get().Log("Game/Managers/SpecialItemManager.cpp", __PRETTY_FUNCTION__, 0x45, "Special Item ID not found : %s", id.c_str());
    SpecialItem *item = new SpecialItem;
    reader.Read(rarity, "rarity");
    reader.Read(lastCity, "minCityIndex");
    reader.Read(hide, "hideUntilOwned");
    reader.Read(item->textType, "text_type");
    if (lastCity == -1) continue;
    std::string bonus = "";
    float amount = 0;
    std::string building;
    std::string effect;
    reader.TryRead(effect, "mob_effectJSON");
    json_spirit::mValue value;
    if (effect.length() != 0 && json_spirit::read_string(effect, value)) {
      json_spirit::mObject what = value.get_obj();
      reader.SetObject(what);
      reader.Read(bonus, "Type");
      reader.Read(amount, "Value");
      reader.TryRead(building, "Building");
      reader.SetObject(object);
    }
    reader.TryRead(item->setup, "mob_gameSetupModJSON");
    std::string rules;
    reader.TryRead(rules, "mob_gameRulesModJSON");
    std::string towers;
    reader.TryRead(towers, "mob_towerModifierJSON");
    json_spirit::mValue towerValue;
    if (towers.length() != 0 && json_spirit::read_string(towers, towerValue)) {
      json_spirit::mObject what = towerValue.get_obj();
      reader.SetObject(what);
      json_spirit::mArray modifiers;
      if (reader.TryRead(modifiers, "TowerModifiers")) {
        for (unsigned j = 0; j < modifiers.size(); ++j) {
          reader.SetArray(modifiers);
          json_spirit::mObject one;
          reader.ReadElementValue(one, j);
          TowerModifier modifier;
          CTowerTargetingFilter filter;
          BattleSystems *systems = (BattleSystems *)this->systems;
          ReadTowerModifier(one, *systems->bloonTypes, *systems->towerTypes, *systems->weapons, systems->textures, &modifier, &filter);
          item->towers.push_back(ItemModifier(modifier, filter));
        }
      }
      reader.SetObject(object);
    }
    item->bit = bit;
    item->name = id;
    item->lastCity = lastCity;
    item->weight = rarity;
    item->hideUntilOwned = hide;
    item->rules = rules;
    item->effect.bonus = bonus;
    item->effect.amount.Set(amount);
    item->effect.detail = building;
    items.push_back(item);
  }
}

SpecialItem *CSpecialItemManager::GetItem(unsigned bit) const { return Find(bit); }
