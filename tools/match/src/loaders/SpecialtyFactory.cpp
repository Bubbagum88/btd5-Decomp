// CSpecialtyFactory: the specialty buildings, with what each of their tiers changes.
// MATCH 0x3ce738 _GLOBAL__sub_I_SpecialtyFactory.cpp
// NEAR  0x3cec7c _ZN17CSpecialtyFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x3d0c10 _ZNSt6__ndk14pairI14WeaponModifier21CTowerTargetingFilterED2Ev
// MATCH 0x3d0c50 _ZNSt6__ndk14pairI18CTowerStatModifier21CTowerTargetingFilterED2Ev
// MATCH 0x3d0c90 _ZN17CSpecialtyFactory11InstantiateEP14CSpecialtyInfoi
// MATCH 0x3d0cc4 _ZN17CSpecialtyFactory11FindByTowerERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x3d0d8c _ZN17CSpecialtyFactoryD0Ev
// MATCH 0x3d0e14 _ZNSt6__ndk16vectorINS_4pairIi11SubtaskPathEENS_9allocatorIS3_EEE6assignIPS3_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS3_NS_15iterator_traitsISA_E9referenceEEE5valueEvE4typeESA_SA_
// MATCH 0x3d118c _ZNSt6__ndk16vectorIjNS_9allocatorIjEEE6assignIPjEENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIjNS_15iterator_traitsIS7_E9referenceEEE5valueEvE4typeES7_S7_
// MATCH 0x3d12fc _ZN25CInventoryTowerRoundBonusD0Ev
// MATCH 0x3d1300 _ZN25CInventoryTowerRoundBonus4GiveEv
// MATCH 0x3d1340 _ZN11CRoundBonusD2Ev
// MATCH 0x3d1344 _ZN16CTargetingFilterC2ERKS_
// MATCH 0x3d14c8 _ZNSt6__ndk16vectorINS_4pairI14WeaponModifier21CTowerTargetingFilterEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// MATCH 0x3d1730 _ZNSt6__ndk114__split_bufferINS_4pairI14WeaponModifier21CTowerTargetingFilterEERNS_9allocatorIS4_EEED2Ev
// MATCH 0x3d17c4 _ZNSt6__ndk16vectorINS_4pairI18CTowerStatModifier21CTowerTargetingFilterEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// MATCH 0x3d1a30 _ZNSt6__ndk114__split_bufferINS_4pairI18CTowerStatModifier21CTowerTargetingFilterEERNS_9allocatorIS4_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "specialty.h"

CSpecialtyInfo *CSpecialtyFactory::Create(const json_spirit::mObject &object) {
  CSpecialtyInfo *info = new CSpecialtyInfo();
  try {
    reader.SetObject(object);
    reader.Read(info->fileName, "FileName");
    reader.Read(info->name, "Name");
    reader.Read(info->icon, "Icon");
    reader.Read(info->building, "Building");
    reader.Read(info->prices, "Prices");
    reader.TryRead(info->relatedTower, "RelatedTower", systems->towerFactory->names, 0);
    reader.TryRead(info->relatedTowerName, "RelatedTower");
    json_spirit::mObject effects;
    reader.Read(effects, "Effects");
    json_spirit::mObject effect;
    std::string names[] = {"I", "II", "III", "IV", "X"};
    for (size_t t = 0; t < 5; ++t) {
      reader.SetObject(effects);
      if (reader.TryRead(effect, names[t])) {
        reader.SetObject(effect);
        SpecialtyTier *tier = new SpecialtyTier();
        reader.Read(tier->text, "Text");
        reader.TryRead(tier->replacesPrevious, "ReplacesPreviousTier");
        json_spirit::mArray modifiers;
        if (reader.TryRead(modifiers, "TowerModifiers")) {
          for (unsigned i = 0; i < modifiers.size(); ++i) {
            reader.SetArray(modifiers);
            json_spirit::mObject entry;
            reader.ReadElement(entry, i);
            CTowerStatModifier modifier;
            CTowerTargetingFilter filter;
            systems->towerFactory->ReadModifier(entry, modifier, filter);
            reader.SetObject(entry);
            unsigned slot;
            if (!reader.TryRead(slot, "WeaponSlotIndex")) {
              systems->towerFactory->ReadModifier(entry, modifier, filter);
              tier->towerModifiers.push_back(std::pair<CTowerStatModifier, CTowerTargetingFilter>(modifier, filter));
            } else {
              WeaponModifier weapon;
              weapon.modifier = modifier;
              weapon.slot = slot;
              reader.Read(weapon.period, "Period");
              tier->weaponModifiers.push_back(std::pair<WeaponModifier, CTowerTargetingFilter>(weapon, filter));
            }
          }
          reader.SetObject(effect);
        }
        json_spirit::mArray bonuses;
        if (reader.TryRead(bonuses, "InventoryBonuses")) {
          unsigned count = bonuses.size();
          for (unsigned i = 0; i < count; ++i) {
            reader.SetArray(bonuses);
            json_spirit::mObject entry;
            reader.ReadElement(entry, i);
            reader.SetObject(entry);
            std::vector<std::string> when;
            reader.Read(when, "ApplyOn");
            bool atStart = false, everyNth = false;
            unsigned whens = when.size();
            for (unsigned w = 0; w < whens; ++w) {
              if (when[w] == "GameStart") atStart = true;
              else if (when[w] == "EveryNthRound") everyNth = true;
            }
            unsigned long tower;
            reader.Read(tower, "TowerType", systems->towerFactory->names, 0);
            unsigned towers;
            reader.Read(towers, "TowerCount");
            if (everyNth) {
              unsigned period;
              reader.Read(period, "RoundPeriod");
              tier->roundBonuses[period] = new CInventoryTowerRoundBonus(systems, tower, towers);
            }
            if (atStart) tier->startBonuses.push_back(new CInventoryTowerRoundBonus(systems, tower, towers));
          }
          reader.SetObject(effect);
        }
        info->tiers.push_back(tier);
      }
    }
  } catch (std::exception &) {
  }
  return info;
}

CSpecialtyInfo *CSpecialtyFactory::Instantiate(CSpecialtyInfo *, int32) {
  Logger::Get().Log("Game/Factories/SpecialtyFactory.cpp", __PRETTY_FUNCTION__, 0x97,
                    "Don't call CSpecialtyFactory::Instantiate() to get an SSpecialtyInfo! GetInfo() is better, as it doesn't "
                    "need to create a copy.");
  return 0;
}

CSpecialtyInfo *CSpecialtyFactory::FindByTower(const std::string &tower) {
  for (Data::Infos::iterator i = data->infos.begin(); i != data->infos.end(); ++i)
    if (i->second->relatedTowerName == tower) return i->second;
  return 0;
}
