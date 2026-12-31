// CGameRules: prices, blocked upgrades and what the rules add to bloons. Names of methods are ours, but for the class.
// MATCH 0x4b0c30 _GLOBAL__sub_I_GameRules.cpp
// MATCH 0x4b1174 _ZN10CGameRulesC2ERK14SGameRulesInfo
// MATCH 0x4b1740 _ZN10CGameRulesD2Ev
// MATCH 0x4b1894 _ZNK10CGameRules24GetBloonHealthMultiplierEjj
// MATCH 0x4b1948 _ZNK10CGameRules20GetCashRoundModifierEi
// MATCH 0x4b198c _ZNK10CGameRules17GetBloonTypeShiftEj
// MATCH 0x4b19cc _ZNK10CGameRules15RoundSpeedBonusEi
// MATCH 0x4b1a0c _ZNK10CGameRules19GetLockedUpgradeCapERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEh
// MATCH 0x4b1a58 _ZNK10CGameRules12IsLabAllowedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x4b1b50 _ZNK10CGameRules11CanAddTowerEii
// MATCH 0x4b1b84 _ZNK10CGameRules15GetUpgradePriceERK10CBaseTowerj
// MATCH 0x4b1c30 _ZNK10CGameRules13GetTowerPriceERK10CBaseTowerRK10STowerInfo
// MATCH 0x4b1cc8 _ZNK10CGameRules12GetSellPriceERK10CBaseTower
// MATCH 0x4b1ce0 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS5_IhEEEEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE4findIS7_EENS_21__tree_const_iteratorISB_PNS_11__tree_nodeISB_PvEElEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "game_rules.h"
#include "math_helper.h"

CGameRules::CGameRules(const SGameRulesInfo &info)
    : rewardScale(1.f), canSave(info.canSave), canEarnMoney(info.canEarnMoney), pauseBetweenRounds(info.pauseBetweenRounds),
      targetRound(info.targetRound + info.startRoundOffset), bonusTokenRound(info.bonusTokenRound), roundStep(info.roundStep),
      priceModifier(info.priceModifier), sellPriceModifier(info.sellPriceModifier),
      cashPerPopModifier(info.cashPerPopModifier), speedModifier(info.speedModifier), towerLifespan(info.towerLifespan),
      consumeMostExpensiveTowerRounds(info.consumeMostExpensiveTowerRounds), moneyPerRound(info.moneyPerRound),
      bossDamageCash(info.bossDamageCash), startRoundOffset(info.startRoundOffset),
      towersAutoUpgraded(info.towersAutoUpgraded), freeTowersSecondRound(info.freeTowersSecondRound),
      waterTowerCrucible(info.waterTowerCrucible), crucibleLimit(info.crucibleLimit),
      crucibleRangeCheck(info.crucibleRangeCheck), disableHints(info.disableHints), disableEveryplay(info.disableEveryplay),
      loseLivesGracePeriod(info.loseLivesGracePeriod), loseLivesTimer(info.loseLivesTimer),
      loseLivesAmount(info.loseLivesAmount), maxNumberOfEachTower(info.maxNumberOfEachTower),
      maxNumberOfTotalTowers(info.maxNumberOfTotalTowers), lockedTowers(info.lockedTowers),
      bloonsForcedCamo(info.bloonsForcedCamo), disableRegenBloons(info.disableRegenBloons), xp(info.xp),
      xpMultiplier(info.xpMultiplier), modeXPMultiplier(info.modeXPMultiplier), monkeyMoney(info.monkeyMoney),
      monkeyMoneyMultiplier(info.monkeyMoneyMultiplier), modeMonkeyMoneyMultiplier(info.modeMonkeyMoneyMultiplier),
      allowContinueOnGameOver(info.allowContinueOnGameOver), allowRetryOnGameOver(info.allowRetryOnGameOver),
      blockedPremiumUpgrades(info.blockedPremiumUpgrades), blockedSpecialties(info.blockedSpecialties),
      blockedLabUpgrades(info.blockedLabUpgrades), bloonHealth(info.bloonHealth), bloonLevelOffsets(info.bloonLevelOffsets),
      lockedUpgrades(info.lockedUpgrades), cashRounds(info.cashRounds), tokensEasy(info.tokensEasy),
      tokensMedium(info.tokensMedium), tokensHard(info.tokensHard), tokensImpoppable(info.tokensImpoppable),
      tokens(info.tokens), modeTokensMultiplier(info.modeTokensMultiplier),
      bloonHuntBloonStartHealth(info.bloonHuntBloonStartHealth), discountTowers(info.discountTowers),
      towerDiscount(info.towerDiscount), upgradeDiscount(info.upgradeDiscount), discountTowers2(info.discountTowers2),
      towerDiscount2(info.towerDiscount2), upgradeDiscount2(info.upgradeDiscount2) {}

CGameRules::~CGameRules() {}

// MOABs and bigger get more health from round 86 on.
float CGameRules::GetBloonHealthMultiplier(unsigned bloon, unsigned round) const {
  float m = 1;
  if (bloon >= 0x2000 && (int)round > 85) {
    if (round > 115)
      m = (int)(round - 115) * 0.05f + 1.5f + 30 * 0.02f;
    else
      m = (int)(round - 85) * 0.02f + 1.5f;
  }
  std::map<unsigned, float>::const_iterator i = bloonHealth.find(bloon);
  if (i != bloonHealth.end()) m *= i->second;
  return m;
}

// The last entry that has started counts.
float CGameRules::GetCashRoundModifier(int round) const {
  float modifier = 1.f;
  for (std::vector<CashRound>::const_iterator i = cashRounds.begin(); i != cashRounds.end(); ++i) {
    if (i->round > round) break;
    modifier = i->modifier;
  }
  return modifier;
}

unsigned char CGameRules::GetBloonTypeShift(unsigned bloon) const {
  signed char i = -1;
  unsigned long b = bloon;
  while (b > 0) {
    b >>= 1;
    ++i;
  }
  return bloonLevelOffsets[i];
}

float CGameRules::RoundSpeedBonus(int round) const {
  float f = (round - 85.f) / 115.f * 6.6f;
  if (f <= 1.f) f = 1.f;
  return f * speedModifier;
}

unsigned char CGameRules::GetLockedUpgradeCap(const std::string &tower, unsigned char path) const {
  std::map<std::string, std::vector<unsigned char> >::const_iterator i = lockedUpgrades.find(tower);
  if (i != lockedUpgrades.end()) return i->second[path];
  return 255;
}

bool CGameRules::IsLabAllowed(const std::string &name) const {
  return std::find(blockedLabUpgrades.begin(), blockedLabUpgrades.end(), name) == blockedLabUpgrades.end();
}

bool CGameRules::CanAddTower(int ofThatType, int all) const {
  if (maxNumberOfEachTower != -1 && ofThatType >= maxNumberOfEachTower) return false;
  if (maxNumberOfTotalTowers != -1 && all >= maxNumberOfTotalTowers) return false;
  return true;
}

// Prices are rounded to the nearest 5.
int CGameRules::GetUpgradePrice(const CBaseTower &tower, unsigned base) const {
  float scale = priceModifier;
  if (tower.type & discountTowers) scale *= 1.f - upgradeDiscount;
  if (tower.type & discountTowers2) scale *= 1.f - upgradeDiscount2;
  unsigned scaled = Round<float>(scale * base);
  float price = tower.Price().Apply(scaled);
  return Round<float>(price / 5.f) * 5.f;
}

int CGameRules::GetTowerPrice(const CBaseTower &tower, const STowerInfo &info) const {
  float scale = priceModifier;
  if (tower.type & discountTowers) scale *= 1.f - towerDiscount;
  if (tower.type & discountTowers2) scale *= 1.f - towerDiscount2;
  float price = tower.Price().Apply(scale * info.cost);
  return Round<float>(price / 5.f) * 5.f;
}

int CGameRules::GetSellPrice(const CBaseTower &tower) const { return sellPriceModifier * tower.worth; }
