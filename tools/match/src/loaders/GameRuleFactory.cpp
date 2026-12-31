// CGameRuleFactory: reads Assets/JSON/GameModeDefinitions. A mode can also change the rules of another one.
// MATCH 0x3bb8b4 _GLOBAL__sub_I_GameRuleFactory.cpp
// MATCH 0x3bbf40 _ZN16CGameRuleFactoryC2Ev
// MATCH 0x3bc040 _ZN12CBaseFactoryI14SGameRulesInfo10CGameRulesEC2ENSt6__ndk110shared_ptrI12SFactoryDataIS0_EEE
// MATCH 0x3bc14c _ZNSt6__ndk110shared_ptrI12SFactoryDataI14SGameRulesInfoEED2Ev
// MATCH 0x3bc18c _ZN16CGameRuleFactory15ApplyAdjustmentERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// NEAR  0x3bc1d4 _ZN16CGameRuleFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x3be7d4 _ZN14SGameRulesInfoC2Ev
// MATCH 0x3bea34 _ZN14SGameRulesInfoC2ERKS_
// MATCH 0x3bee84 _ZN12StringHelper6FormatImEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x3bf074 _ZN16CGameRuleFactory11InstantiateEP14SGameRulesInfoi
// MATCH 0x3bf120 _ZN16CGameRuleFactory14GetMonkeyMoneyEP19CGameSystemPointersRK9GameSetup
// MATCH 0x3bf360 _ZN12CBaseFactoryI14SGameRulesInfo10CGameRulesE7GetInfoENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x3bf4c8 _ZN16CGameRuleFactoryD0Ev
// MATCH 0x3bf550 _ZN12CBaseFactoryI14SGameRulesInfo10CGameRulesE7GetInfoENSt6__ndk13mapINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEN11json_spirit10Value_implINSB_10Config_mapISA_EEEENS3_4lessISA_EENS8_INS3_4pairIKSA_SF_EEEEEESA_
// MATCH 0x3bf64c _ZN12CBaseFactoryI14SGameRulesInfo10CGameRulesE7ReadAllEv
// MATCH 0x3bf930 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS5_IhEEEEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE7destroyEPNS_11__tree_nodeISB_PvEE
// MATCH 0x3bf98c _ZNSt6__ndk16__treeINS_12__value_typeIjfEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x3bf9c8 _ZNSt6__ndk13mapIjfNS_4lessIjEENS_9allocatorINS_4pairIKjfEEEEE6insertINS_20__map_const_iteratorINS_21__tree_const_iteratorINS_12__value_typeIjfEEPNS_11__tree_nodeISD_PvEElEEEEEEvT_SK_
// MATCH 0x3bfae8 _ZNSt6__ndk16__treeINS_12__value_typeIjfEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE12__find_equalIjEERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_SC_EElEERPNS_15__tree_end_nodeISE_EESF_RKT_
// MATCH 0x3bfcec _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS5_IhEEEEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE30__emplace_hint_unique_key_argsIS7_JRKNS_4pairIKS7_SA_EEEEENS_15__tree_iteratorISB_PNS_11__tree_nodeISB_PvEElEENS_21__tree_const_iteratorISB_SS_lEERKT_DpOT0_
// MATCH 0x3bfdbc _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS5_IhEEEEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorISB_PNS_11__tree_nodeISB_SK_EElEERPNS_15__tree_end_nodeISM_EESN_RKT_
// MATCH 0x3c00b0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS5_IhEEEEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISM_EERKT_
// MATCH 0x3c01c4 _ZNSt6__ndk14pairIKNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS4_IhEEEEEC2ERKSB_
// MATCH 0x3c028c _ZNSt6__ndk13mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS7_10Config_mapIS6_EEEENS_4lessIS6_EENS4_INS_4pairIKS6_SB_EEEEE6insertINS_20__map_const_iteratorINS_21__tree_const_iteratorINS_12__value_typeIS6_SB_EEPNS_11__tree_nodeISN_PvEElEEEEEEvT_SU_
// MATCH 0x3c03a8 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEmEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x3c03ac _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEmEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x3c03b4 _ZN12CBaseFactoryI14SGameRulesInfo10CGameRulesED2Ev
// MATCH 0x3c042c _ZN12CBaseFactoryI14SGameRulesInfo10CGameRulesED0Ev
// MATCH 0x3c0430 _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI14SGameRulesInfoENS_9allocatorIS3_EEED2Ev
// MATCH 0x3c0454 _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI14SGameRulesInfoENS_9allocatorIS3_EEED0Ev
// MATCH 0x3c0480 _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI14SGameRulesInfoENS_9allocatorIS3_EEE16__on_zero_sharedEv
// MATCH 0x3c0488 _ZNSt6__ndk120__shared_ptr_emplaceI12SFactoryDataI14SGameRulesInfoENS_9allocatorIS3_EEE21__on_zero_shared_weakEv
// MATCH 0x3c048c _ZN12SFactoryDataI14SGameRulesInfoED2Ev
// MATCH 0x3c057c _ZN14SGameRulesInfoD2Ev
// MATCH 0x3c06d0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS5_IhEEEEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSM_IJEEEEEENS_4pairINS_15__tree_iteratorISB_PNS_11__tree_nodeISB_PvEElEEbEERKT_DpOT0_
// MATCH 0x3c07a0 _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP14SGameRulesInfoEENS_22__unordered_map_hasherIS7_SA_NS_4hashIS7_EELb1EEENS_21__unordered_map_equalIS7_SA_NS_8equal_toIS7_EELb1EEENS5_ISA_EEE4findIS7_EENS_15__hash_iteratorIPNS_11__hash_nodeISA_PvEEEERKT_
// MATCH 0x3c09d0 _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP14SGameRulesInfoEENS_22__unordered_map_hasherIS7_SA_NS_4hashIS7_EELb1EEENS_21__unordered_map_equalIS7_SA_NS_8equal_toIS7_EELb1EEENS5_ISA_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSP_IJEEEEEENS_4pairINS_15__hash_iteratorIPNS_11__hash_nodeISA_PvEEEEbEERKT_DpOT0_
// MATCH 0x3c0e14 _ZNSt6__ndk110unique_ptrINS_11__hash_nodeINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP14SGameRulesInfoEEPvEENS_22__hash_node_destructorINS6_ISD_EEEEED2Ev
// MATCH 0x3c0e50 _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP14SGameRulesInfoEENS_22__unordered_map_hasherIS7_SA_NS_4hashIS7_EELb1EEENS_21__unordered_map_equalIS7_SA_NS_8equal_toIS7_EELb1EEENS5_ISA_EEE8__rehashEm
// MATCH 0x36c790 _ZNSt6__ndk113__vector_baseINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "base_factory.h"
#include "game_rules.h"
#include "game_systems.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "name_tables.h"

struct GameSetup {
  char pad0[0x70];
  std::vector<std::string> modes;   // +0x70, files of rules
};
class BTD5SpecialEvents {
public:
  enum Kind { kMonkeyMoney = 0x65 };
  static BTD5SpecialEvents *Get();        // 0x435530
  float GetMultiplier(int kind);          // 0x43594c
};

class CGameRuleFactory : public CBaseFactory<SGameRulesInfo, CGameRules> {
public:
  CGameRuleFactory();
  SGameRulesInfo *ApplyAdjustment(const json_spirit::mObject &object);
  virtual SGameRulesInfo *Create(const json_spirit::mObject &object);
  virtual CGameRules *Instantiate(SGameRulesInfo *info, int32 id);

  static int GetMonkeyMoney(CGameSystemPointers *systems, const GameSetup &setup);

  void Use(const json_spirit::mObject &o) {
    if (adjusting) reader.adjustments = const_cast<json_spirit::mObject *>(&o);
    else reader.SetObject(o);
  }
  void Use(json_spirit::mArray &a) {
    if (adjusting) reader.arrayAdjustments = &a;
    else reader.SetArray(a);
  }
  SGameRulesInfo *base;   // +0x80, rules to change instead of new ones
  bool copiesBase;        // +0x88
  bool adjusting;         // +0x89
};

CGameRuleFactory::CGameRuleFactory() : CBaseFactory<SGameRulesInfo, CGameRules>(DataPtr()), base(0), copiesBase(true), adjusting(false) {
  SetFolder("Assets/JSON/GameModeDefinitions/");
}

SGameRulesInfo *CGameRuleFactory::ApplyAdjustment(const json_spirit::mObject &object) {
  if (base) {
    reader.optional = true;
    adjusting = true;
    Create(object);
    adjusting = false;
    reader.optional = false;
    return base;
  }
  return 0;
}

SGameRulesInfo *CGameRuleFactory::Create(const json_spirit::mObject &object) {
  SGameRulesInfo *info;
  if (!base) info = new SGameRulesInfo();
  else if (copiesBase) info = new SGameRulesInfo(*base);
  else info = base;
  reader.Reset();
  if (object.empty()) return info;
  try {
    Use(object);
    json_spirit::mObject rules;
    reader.Read(rules, "Rules");
    Use(rules);
    reader.TryRead(info->canEarnMoney, "CanEarnMoney");
    reader.TryRead(info->canSave, "CanSave");
    reader.TryRead(info->pauseBetweenRounds, "PauseBetweenRounds");
    reader.TryRead(info->targetRound, "TargetRound");
    reader.TryRead(info->bonusTokenRound, "BonusTokenRound");
    reader.TryRead(info->roundStep, "RoundStep");
    reader.TryRead(info->priceModifier, "PriceModifier");
    reader.TryRead(info->sellPriceModifier, "SellPriceModifier");
    reader.TryRead(info->cashPerPopModifier, "CashPerPopModifier");
    reader.TryRead(info->speedModifier, "SpeedModifier");
    reader.TryRead(info->towerLifespan, "TowerLifespan");
    reader.TryRead(info->consumeMostExpensiveTowerRounds, "ConsumeMostExpensiveTowerRounds");
    reader.TryRead(info->towersAutoUpgraded, "TowersAutoUpgrade");
    reader.TryRead(info->freeTowersSecondRound, "FreeTowersSecondRound");
    reader.TryRead(info->waterTowerCrucible, "WaterToCrucible");
    reader.TryRead(info->crucibleLimit, "CrucibleLimit");
    reader.TryRead(info->crucibleRangeCheck, "CrucibleRangeCheck");
    reader.TryRead(info->startRoundOffset, "StartRoundOffset");
    reader.TryRead(info->moneyPerRound, "MoneyPerRound");
    reader.TryRead(info->bossDamageCash, "BossDamageCash");
    reader.TryRead(info->maxNumberOfEachTower, "MaxNumberOfEachTower");
    reader.TryRead(info->maxNumberOfTotalTowers, "MaxNumberOfTotalTowers");
    reader.TryRead(info->loseLivesGracePeriod, "LoseLivesGracePeriod");
    reader.TryRead(info->loseLivesTimer, "LoseLivesTimer");
    reader.TryRead(info->loseLivesAmount, "LoseLivesAmount");
    reader.TryRead(info->disableRegenBloons, "DisableRegenBloons");
    reader.TryRead(info->blockedPremiumUpgrades, "BlockedPremiumUpgrades");
    reader.TryRead(info->blockedSpecialties, "BlockedSpecialties");
    reader.TryRead(info->blockedLabUpgrades, "BlockedLabUpgrades");
    reader.TryRead(info->disableHints, "DisableHints");
    reader.TryRead(info->disableEveryplay, "DisableEveryplay");
    reader.TryRead(info->allowContinueOnGameOver, "AllowContinueOnGameOver");
    reader.TryRead(info->allowRetryOnGameOver, "AllowRetryOnGameOver");
    reader.TryRead(info->bloonHuntBloonStartHealth, "BloonHuntBloonStartHealth");

    json_spirit::mObject reward;
    if (reader.TryRead(reward, "Reward")) {
      Use(reward);
      reader.TryRead(info->xp, "XP");
      reader.TryRead(info->xpMultiplier, "XPMultiplier");
      reader.TryRead(info->modeXPMultiplier, "ModeXPMultiplier");
      reader.TryRead(info->monkeyMoney, "MonkeyMoney");
      reader.TryRead(info->monkeyMoneyMultiplier, "MonkeyMoneyMultiplier");
      reader.TryRead(info->modeMonkeyMoneyMultiplier, "ModeMonkeyMoneyMultiplier");
      reader.TryRead(info->tokensEasy, "TokensEasy");
      reader.TryRead(info->tokensMedium, "TokensMedium");
      reader.TryRead(info->tokensHard, "TokensHard");
      reader.TryRead(info->tokensImpoppable, "TokensImpoppable");
      reader.TryRead(info->modeTokensMultiplier, "ModeTokensMultiplier");
      reader.TryRead(info->tokens, "Tokens");
      Use(rules);
    }

    json_spirit::mArray camo;
    if (reader.TryRead(camo, "BloonsForcedCamo")) {
      Use(camo);
      for (size_t i = 0; i < camo.size(); ++i) {
        std::string type;
        reader.ReadElement(type, i);
        info->bloonsForcedCamo |= systems->bloonFactory->names.Find(0, type);
      }
      Use(rules);
    }

    json_spirit::mArray offsets;
    if (reader.TryRead(offsets, "BloonLevelOffsets")) {
      Use(offsets);
      if (offsets.size() != 15)
        Problem(0,
                StringHelper::Format<unsigned long>(
                    "Invalid 'BloonLevelOffsets'... have the bloon types changed before ZOMG!(%d)", offsets.size())
                    .c_str(),
                "Game/Factories/GameRuleFactory.cpp", __PRETTY_FUNCTION__, 0xb4);
      for (size_t i = 0; i < offsets.size(); ++i) {
        int offset;
        reader.ReadElement(offset, i);
        info->bloonLevelOffsets[i + 1] = offset;
      }
      Use(rules);
    }

    json_spirit::mArray locked;
    if (reader.TryRead(locked, "LockedUpgrades")) {
      Use(locked);
      for (size_t i = 0; i < locked.size(); ++i) {
        json_spirit::mObject tower;
        reader.ReadElement(tower, i);
        Use(tower);
        std::string type;
        json_spirit::mArray upgrades;
        reader.Read(type, "Type");
        reader.Read(upgrades, "Upgrades");
        Use(upgrades);
        unsigned highest[2];
        reader.ReadElement(highest[0], 0);
        reader.ReadElement(highest[1], 1);
        info->lockedUpgrades[type] = std::vector<unsigned char>();
        info->lockedUpgrades[type].resize(2);
        info->lockedUpgrades[type][0] = highest[0];
        info->lockedUpgrades[type][1] = highest[1];
        Use(locked);
      }
      Use(rules);
    }

    json_spirit::mArray towers;
    if (reader.TryRead(towers, "LockedTowers")) {
      Use(towers);
      for (size_t i = 0; i < towers.size(); ++i) {
        std::string type;
        reader.ReadElement(type, i);
        info->lockedTowers |= systems->towerFactory->names.Find(0, type);
      }
      Use(rules);
    }

    json_spirit::mObject health;
    if (reader.TryRead(health, "BloonInitialHealthModifier")) {
      reader.SetObject(health);
      for (json_spirit::mObject::iterator i = health.begin(); i != health.end(); ++i) {
        unsigned type = systems->bloonFactory->names.Find(0, i->first);
        float modifier = 1.f;
        reader.Read(modifier, i->first);
        info->bloonHealth[type] = modifier;
      }
      Use(rules);
    }

    json_spirit::mArray cash;
    if (reader.TryRead(cash, "CashRoundModifiers")) {
      reader.SetArray(cash);
      info->cashRounds.clear();
      for (unsigned i = 0; i < cash.size(); ++i) {
        json_spirit::mObject entry;
        reader.ReadElement(entry, i);
        reader.SetObject(entry);
        int round = 0;
        float modifier = 1.f;
        reader.Read(round, "Round");
        reader.Read(modifier, "Mod");
        info->cashRounds.push_back(CashRound(round, modifier));
        reader.SetArray(cash);
      }
      Use(rules);
    }
  } catch (std::exception &e) {
    Logger::Get().Log("Game/Factories/GameRuleFactory.cpp", __PRETTY_FUNCTION__, 0x158, e.what());
  }
  return info;
}

CGameRules *CGameRuleFactory::Instantiate(SGameRulesInfo *info, int32) {
  if (!info) {
    Logger::Get().Log("Game/Factories/GameRuleFactory.cpp", __PRETTY_FUNCTION__, 0x165, "Instantiate received NULL pointer");
    return 0;
  }
  CGameRules *rules = new CGameRules(*info);
  if (!systems->settings->normalRewards) rules->rewardScale = 2.f;
  return rules;
}

// The Monkey Money that a won game pays: from the last mode of the setup, which changes the modes before it.
int CGameRuleFactory::GetMonkeyMoney(CGameSystemPointers *systems, const GameSetup &setup) {
  CGameRuleFactory factory;
  factory.SetSystems(systems);
  for (size_t i = 0; setup.modes.size() > i; ++i) factory.base = factory.GetInfo(setup.modes[i]);
  CGameRules *rules = factory.Make(setup.modes.back(), 0);
  unsigned money = rules->monkeyMoney;
  money = rules->monkeyMoneyMultiplier * rules->rewardScale * rules->modeMonkeyMoneyMultiplier * money;
  delete rules;
  return BTD5SpecialEvents::Get()->GetMultiplier(BTD5SpecialEvents::kMonkeyMoney) * money;
}
