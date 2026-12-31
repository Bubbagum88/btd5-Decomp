// Reads the rules of a battle from Assets/JSON/GameModeDefinitions. The class names are in the binary, the member names
// come from the keys of the files.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "base_factory.h"
#include "game_rules.h"
#include "round_bonus.h"

struct SGameRulesInfo {
  SGameRulesInfo();
  bool canEarnMoney, canSave, pauseBetweenRounds;
  int targetRound;                 // +0x4
  float priceModifier, sellPriceModifier, speedModifier, speedMultiplier;  // +0x8
  int towerLifespan;               // +0x18
  int consumeMostExpensiveTowerRounds;  // +0x1c
  unsigned moneyPerRound;          // +0x20
  float popRewardMultiplier;       // +0x24
  bool towersAutoUpgrade;          // +0x28
  int loseLivesGracePeriod, loseLivesTimer, loseLivesAmount;  // +0x2c
  int maxNumberOfEachTower, maxNumberOfTotalTowers;           // +0x38
  unsigned long lockedTowers;      // +0x40, flags
  unsigned camoBloons;             // +0x48, flags
  bool noRegen;                    // +0x4c
  float moabHealth;                // +0x50
  std::vector<std::string> blockedPremiumUpgrades, blockedSpecialties, blockedLabUpgrades;  // +0x58
  std::vector<signed char> bloonShifts;                            // +0xa0
  std::map<unsigned, float> bloonHealth;                           // +0xb8
  std::map<TowerId, float> priceMultipliers;                       // +0xd0
  std::map<std::string, std::vector<unsigned char> > upgradeCaps;  // +0xe8
  std::vector<std::string> unlockedUpgradeTowers;                  // +0x100
  std::vector<CRoundBonus *> startBonuses;                         // +0x118
  std::map<unsigned, CRoundBonus *> roundBonuses;                  // +0x130, by how many rounds lie between
};

class CGameRuleFactory : public CBaseFactory<SGameRulesInfo, CGameRules> {
public:
  CGameRuleFactory();                                                  // 0x6cab84
  virtual SGameRulesInfo *Create(const json_spirit::mObject &object);  // 0x6cac98
  virtual CGameRules *Instantiate(SGameRulesInfo *info);               // 0x6ce13c

  SGameRulesInfo *base;          // +0xa0, what the next file changes, or null
  bool copiesBase;               // +0xa8, false: changes it in place
  bool adjusts;                  // +0xa9, adds the numbers of the file
};
