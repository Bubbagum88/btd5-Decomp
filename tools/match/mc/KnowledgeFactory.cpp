// Reads what Monkey Knowledge gives: City/MonkeyKnowledge.json.
// MATCH 0x6d745c _ZThn64_N23CMonkeyKnowledgeFactoryD1Ev
// MATCH 0x6d7464 _ZThn64_N23CMonkeyKnowledgeFactoryD0Ev
// NEAR  0x6d7c70 _ZN5boost9unordered6detail4func19construct_node_pairINSt6__ndk19allocatorINS1_8ptr_nodeINS4_4pairIK20eMonkeyKnowledgeType20SMonkeyKnowledgeInfoEEEEEERS9_EENS1_16allocator_traitsIT_E7pointerERSG_OT0_
// MATCH 0x6d7b24 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIK20eMonkeyKnowledgeType20SMonkeyKnowledgeInfoEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEEixERS8_
// MATCH 0x6d8790 _ZNSt6__ndk16__sortIRPFbRKNS_4pairIi20eMonkeyKnowledgeTypeEES5_EPS3_EEvT0_SA_T_
// MATCH 0x6d8d24 _ZNSt6__ndk17__sort3IRPFbRKNS_4pairIi20eMonkeyKnowledgeTypeEES5_EPS3_EEjT0_SA_SA_T_
// MATCH 0x6d8e7c _ZNSt6__ndk17__sort5IRPFbRKNS_4pairIi20eMonkeyKnowledgeTypeEES5_EPS3_EEjT0_SA_SA_SA_SA_T_
// MATCH 0x6d9070 _ZNSt6__ndk127__insertion_sort_incompleteIRPFbRKNS_4pairIi20eMonkeyKnowledgeTypeEES5_EPS3_EEbT0_SA_T_
// NEAR  0x6d57b4 _ZN23CMonkeyKnowledgeFactory4LoadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6d5174 _ZN23CMonkeyKnowledgeFactoryC1Ev
// MATCH 0x6d7210 _ZNSt6__ndk16vectorINS_4pairIi20eMonkeyKnowledgeTypeEENS_9allocatorIS3_EEE7reserveEm
// MATCH 0x6d7334 _ZL11ComesBeforeRKNSt6__ndk14pairIi20eMonkeyKnowledgeTypeEES4_
// MATCH 0x6d7348 _ZN23CMonkeyKnowledgeFactoryD2Ev
// MATCH 0x6d7438 _ZN23CMonkeyKnowledgeFactoryD0Ev
// MATCH 0x6d748c _ZNSt6__ndk16vectorIN20SMonkeyKnowledgeInfo8RulesMod9TowerCostENS_9allocatorIS3_EEE7reserveEm
// MATCH 0x6d75b0 _ZNSt6__ndk16vectorIN20SMonkeyKnowledgeInfo8RulesMod11UpgradeCostENS_9allocatorIS3_EEE7reserveEm
// MATCH 0x6d7710 _ZNSt6__ndk16vectorIN20SMonkeyKnowledgeInfo8RulesMod9TowerCostENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
// MATCH 0x6d786c _ZNSt6__ndk16vectorIN20SMonkeyKnowledgeInfo8RulesMod11UpgradeCostENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
// MATCH 0x6d7a0c _ZN18CDefinitionFactoryI20eMonkeyKnowledgeType20SMonkeyKnowledgeInfoED2Ev
// MATCH 0x6d7a98 _ZN18CDefinitionFactoryI20eMonkeyKnowledgeType20SMonkeyKnowledgeInfoED0Ev
// MATCH 0x6d7dc8 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK20eMonkeyKnowledgeType20SMonkeyKnowledgeInfoEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE18reserve_for_insertEm
// MATCH 0x6d7f60 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIK20eMonkeyKnowledgeType20SMonkeyKnowledgeInfoEEEES7_S9_NS_4hashIS7_EENS4_8equal_toIS7_EEEEE14create_bucketsEm
// MATCH 0x6d8078 _ZNSt6__ndk16vectorINS_4pairIi20eMonkeyKnowledgeTypeEENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
// MATCH 0x6d81dc _ZNSt6__ndk16vectorI13TowerModifierNS_9allocatorIS1_EEE8__appendEm
// MATCH 0x6d8428 _ZNSt6__ndk16vectorI13TowerModifierNS_9allocatorIS1_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS1_RS3_EE
// MATCH 0x6d8570 _ZNSt6__ndk16vectorI13SubtaskChangeNS_9allocatorIS1_EEEC2ERKS4_
// MATCH 0x6d8674 _ZNSt6__ndk16vectorI13SubtaskChangeNS_9allocatorIS1_EEE18__construct_at_endIPS1_EENS_9enable_ifIXsr21__is_forward_iteratorIT_EE5valueEvE4typeES8_S8_m
// MATCH 0x6d92f4 _ZNSt6__ndk16vectorI20eMonkeyKnowledgeTypeNS_9allocatorIS1_EEE8__appendEm
#include <algorithm>
#include "status_effect.h"
#include "sprite.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "weapon_task.h"
#include "knowledge.h"

unsigned UpgradeId(unsigned char path, unsigned char level);  // 0x87d350
void ReadTowerModifier(const json_spirit::mObject &object, const CFlagStringConvertor &bloons,
                       const CFlagStringConvertor &towers, const CFlagStringConvertor &weapons, CTextureManager *textures,
                       TowerModifier *out, CTowerTargetingFilter *filter);  // 0x6e9448

CMonkeyKnowledgeFactory::CMonkeyKnowledgeFactory() {
  const std::string types[] = {"NULL", "DartMonkey", "TackTower", "SniperMonkey", "BoomerangThrower", "NinjaMonkey",
      "BombTower", "IceTower", "GlueGunner", "MonkeyBuccaneer", "MonkeyAce", "SuperMonkey", "MonkeyApprentice", "MonkeyVillage",
      "BananaFarm", "MortarTower", "DartlingGun", "SpikeFactory", "Engineer", "BigBloonSabotage", "MonkeyTycoon",
      "ActiveAbility", "WildCard", "Bloonchipper", "MonkeySub", "HeliPilot"};
  RegisterCategory(0, types, 26, kNumbers);
}

namespace {
bool ReadRuleMod(const json_spirit::mObject &object, CFlagStringConvertor &towers, SMonkeyKnowledgeInfo::RulesMod *const mod) {
  try {
    JSON_PropertyReader reader;
    reader.SetObject(object);
    reader.TryRead(mod->roundEndCashBoost, "RoundEndCashBoost");
    mod->changesSellPrice = reader.TryRead(mod->sellPriceModifier, "SellPriceModifier");
    reader.TryRead(mod->abilityBoostChance, "AbilityBoostChance");
    reader.TryRead(mod->abilityBoostTier, "AbilityBoostTier");
    reader.TryRead(mod->extraProjectilePierceDuration, "ExtraProjectilePierceDuration");
    reader.TryRead(mod->towerCooldownModifier, "TowerCooldownModifier");
    reader.TryRead(mod->moabHealthScale, "MOABHealthScale");
    reader.TryRead(mod->moabMovementScale, "MOABMovementScale");
    {
      json_spirit::mObject costs;
      if (reader.TryRead(costs, "TowerCost")) {
        mod->towerCosts.reserve(costs.size());
        for (json_spirit::mObject::iterator i = costs.begin(); i != costs.end(); ++i)
          mod->towerCosts.push_back(SMonkeyKnowledgeInfo::RulesMod::TowerCost(towers.Find(0, i->first), i->second.get_real()));
      }
    }
    {
      json_spirit::mObject costs;
      if (reader.TryRead(costs, "UpgradeCost")) {
        mod->upgradeCosts.reserve(costs.size());
        for (json_spirit::mObject::iterator i = costs.begin(); i != costs.end(); ++i)
          mod->upgradeCosts.push_back(SMonkeyKnowledgeInfo::RulesMod::UpgradeCost(towers.Find(0, i->first), ~0u, i->second.get_real(), 0));
      }
    }
    {
      json_spirit::mObject costs;
      if (reader.TryRead(costs, "SpecificUpgradeCost")) {
        mod->upgradeCosts.reserve(mod->upgradeCosts.size() + costs.size());
        for (json_spirit::mObject::iterator i = costs.begin(); i != costs.end(); ++i) {
          unsigned long tower = towers.Find(0, i->first);
          json_spirit::mArray &all = i->second.get_array();
          for (size_t j = 0; j < all.size(); ++j) {
            reader.SetArray(all);
            json_spirit::mObject one;
            reader.ReadElementValue(one, j);
            reader.SetObject(one);
            std::vector<int> upgrade;
            reader.Read(upgrade, "Upgrade");
            std::vector<double> value;
            reader.Read(value, "value");
            mod->upgradeCosts.push_back(SMonkeyKnowledgeInfo::RulesMod::UpgradeCost(tower, UpgradeId(upgrade[0], upgrade[1]), value[0], value[1]));
          }
        }
      }
    }
    return true;
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/MonkeyKnowledgeFactory.cpp", __PRETTY_FUNCTION__, 0x6e, "%s", e.what());
  }
  return false;
}
}  // namespace

typedef std::pair<int, eMonkeyKnowledgeType> OrderedType;
static bool ComesBefore(const OrderedType &a, const OrderedType &b) { return a.first < b.first; }  // 0x6d7334

void CMonkeyKnowledgeFactory::Load(const std::string &file) {
  CJSONWrapper json(systems->files);
  JSON_PropertyReader reader;
  std::vector<OrderedType> shown;
  try {
    json_spirit::mObject all = json.ReadObject(file);
    reader.SetObject(all);
    CTowerFactory *towers = systems->towerTypes;
    CBloonFactory *bloons = systems->bloonTypes;
    CWeaponFactory *weapons = systems->weapons;
    CTextureManager *textures = systems->textures;
    shown.reserve(all.size());
    for (json_spirit::mObject::iterator i = all.begin(); i != all.end(); ++i) {
      reader.SetObject(i->second.get_obj());
      eMonkeyKnowledgeType type = (eMonkeyKnowledgeType)CFlagStringConvertor::Find(0, i->first);
      SMonkeyKnowledgeInfo &info = infos[type];
      info.name = i->first;
      info.type = type;
      reader.Read(info.displayOrder, "displayOrder");
      reader.Read(info.icon, "icon");
      if (info.displayOrder >= 0) shown.push_back(OrderedType(info.displayOrder, type));
      ReadTowerModifier(i->second.get_obj(), *bloons, *towers, *weapons, textures, 0, &info.filter);
      json_spirit::mArray effects;
      reader.Read(effects, "Effect");
      size_t n = std::min((size_t)SMonkeyKnowledgeInfo::kRanks, effects.size());
      for (size_t j = 0; j < n; ++j) {
        reader.SetArray(effects);
        json_spirit::mObject effect;
        reader.ReadElementValue(effect, j);
        reader.SetObject(effect);
        info.filters[j] = CTowerFactory::ReadTowerTargetingFilter(effect, *bloons, *towers, *weapons);
        json_spirit::mObject rules;
        if (reader.TryRead(rules, "RulesMod")) {
          SMonkeyKnowledgeInfo::RulesMod *mod = new SMonkeyKnowledgeInfo::RulesMod;
          if (ReadRuleMod(rules, *towers, mod)) info.rules[j] = mod;
          else delete mod;
          reader.SetObject(effect);
        }
        json_spirit::mArray modifiers;
        if (reader.TryRead(modifiers, "TowerModifiers")) {
          info.modifiers[j].resize(modifiers.size());
          for (unsigned k = 0; k < modifiers.size(); ++k) {
            reader.SetArray(modifiers);
            json_spirit::mObject object;
            reader.ReadElementValue(object, k);
            reader.SetObject(object);
            int period = 0;
            if (reader.TryRead(period, "Period")) {
              TowerModifier *modifier = new TowerModifier;
              ReadTowerModifier(object, *bloons, *towers, *weapons, textures, modifier, 0);
              info.shots[j].modifier = modifier;
              info.shots[j].every = period;
            } else {
              ReadTowerModifier(object, *bloons, *towers, *weapons, textures, &info.modifiers[j][k], 0);
            }
          }
          reader.SetObject(effect);
        }
        json_spirit::mObject single;
        if (reader.TryRead(single, "TowerModifier")) {
          reader.SetObject(single);
          int period = 0;
          if (reader.TryRead(period, "Period")) {
            TowerModifier *modifier = new TowerModifier;
            ReadTowerModifier(single, *bloons, *towers, *weapons, textures, modifier, 0);
            info.shots[j].modifier = modifier;
            info.shots[j].every = period;
          } else {
            info.modifiers[j].resize(1);
            ReadTowerModifier(single, *bloons, *towers, *weapons, textures, &info.modifiers[j][0], 0);
          }
          reader.SetObject(effect);
        }
        json_spirit::mObject bonus;
        if (reader.TryRead(bonus, "InventoryBonus")) {
          reader.SetObject(bonus);
          try {
            unsigned long tower = 0;
            unsigned count = 0;
            reader.Read(count, "TowerCount");
            reader.Read(tower, "TowerType", *towers, 0);
            if (tower != 1) info.bonuses[j] = new CInventoryTowerRoundBonus(systems, tower, count);
          } catch (JSON_PropertyException &e) {
            Logger::Get().Log("Game/Factories/MonkeyKnowledgeFactory.cpp", __PRETTY_FUNCTION__, 0x163, "%s", e.what());
          }
          reader.SetObject(effect);
        }
      }
    }
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/MonkeyKnowledgeFactory.cpp", __PRETTY_FUNCTION__, 0x16d, "Error parsing monkey knowledge json data: %s", e.what());
  }
  std::sort(shown.begin(), shown.end(), ComesBefore);
  order.resize(shown.size());
  for (size_t i = 0; i < shown.size(); ++i) order[i] = shown[i].second;
}
