// Battle prices, upgrade caps and the per-round speed bonus. Names are ours.
// MATCH 0x859ba8 _ZN10CGameRules20AddRoundEndCashBoostEf
// MATCH 0x859644 _ZNK10CGameRules15RoundSpeedBonusEi
// MATCH 0x859690 _ZNK10CGameRules13GetUpgradeCapERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEh
// MATCH 0x8596d8 _ZNK10CGameRules17IsUpgradeUnlockedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x85984c _ZNK10CGameRules15GetUpgradePriceERK5Towerjjj
// MATCH 0x859a08 _ZNK10CGameRules13GetTowerPriceERK5TowerRK10STowerInfo
// MATCH 0x859bb8 _ZN10CGameRules22AddUpgradeCostModifierEm12CostModifier
// MATCH 0xb0a810 _Z19GetNextUpgradePriceRK10CGameRulesRK5TowerRK10STowerInfoj
// MATCH 0x859680 _ZNK10CGameRules18GetSpeedMultiplierEv
// MATCH 0x859cdc _ZN10CGameRules20AddTowerCostModifierEmf
// MATCH 0x8594e8 _ZNK10CGameRules21BloonHealthMultiplierEji
// MATCH 0x6c05a0 _ZNSt6__ndk16vectorIfNS_9allocatorIfEEE21__push_back_slow_pathIRKfEEvOT_
// MATCH 0x859f04 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_6vectorIhNS5_IhEEEEEENS_19__map_value_compareIS7_SB_NS_4lessIS7_EELb1EEENS5_ISB_EEE4findIS7_EENS_21__tree_const_iteratorISB_PNS_11__tree_nodeISB_PvEElEERKT_
// MATCH 0x85a04c _ZNSt6__ndk16vectorI12CostModifierNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "game_rules.h"

float CGameRules::GetSpeedMultiplier() const { return speedMultiplier; }

void CGameRules::AddTowerCostModifier(TowerId id, float scale) { towerModifiers[id].push_back(scale); }

// MOABs and bigger get more health from round 86 on.
float CGameRules::BloonHealthMultiplier(unsigned bloon, int round) const {
  float m = 1;
  if (bloon >= 0x1000 && round > 85) {
    if (round - 85 > 30)
      m = (round - 115) * 0.05f + 1.5f + 30 * 0.02f;
    else
      m = (round - 85) * 0.02f + 1.5f;
  }
  std::map<unsigned, float>::const_iterator it = bloonHealth.find(bloon);
  if (it != bloonHealth.end()) m *= it->second;
  return m;
}

void CGameRules::AddRoundEndCashBoost(float v) { roundEndCashBoost += v; }

float CGameRules::RoundSpeedBonus(int round) const {
  float f = (round - 85.f) / 115.f * 6.6f;
  if (f <= 1.f) f = 1.f;
  return f * speedBonusScale;
}

unsigned char CGameRules::GetUpgradeCap(const std::string &tower, unsigned char path) const {
  std::map<std::string, std::vector<unsigned char> >::const_iterator it = upgradeCaps.find(tower);
  if (it != upgradeCaps.end()) return it->second[path];
  return 255;
}

bool CGameRules::IsUpgradeUnlocked(const std::string &name) const {
  for (size_t i = 0; i < unlockedUpgrades.size(); ++i)
    if (unlockedUpgrades[i] == name) return true;
  return false;
}

// Prices are rounded to the nearest 5.
int CGameRules::GetUpgradePrice(const Tower &tower, unsigned pathA, unsigned pathB, unsigned base) const {
  unsigned scaled = Round<float>(base * costScale);
  float cost = tower.costBuffs.Apply(scaled);
  cost = ApplyUpgradeModifiers(tower.id, pathA, pathB, cost * PriceMultiplier(tower.id));
  return Round<float>(cost / 5.f) * 5.f;
}

int CGameRules::GetTowerPrice(const Tower &tower, const STowerInfo &def) const {
  float cost = tower.costBuffs.Apply(def.cost.Get() * costScale);
  cost = ApplyTowerModifiers(tower.id, cost * PriceMultiplier(tower.id));
  return Round<float>(cost / 5.f) * 5.f;
}

void CGameRules::AddUpgradeCostModifier(TowerId id, CostModifier m) { upgradeModifiers[id].push_back(m); }

int GetNextUpgradePrice(const CGameRules &rules, const Tower &tower, const STowerInfo &def, unsigned path) {
  if (path < 2) {
    int level = tower.upgrades[path];
    if (level < (int)def.upgradeCost[path].size()) {
      unsigned base = def.upgradeCost[path][level].Get();
      return rules.GetUpgradePrice(tower, path == 0 ? level + 1 : 0, path == 1 ? level + 1 : 0, base);
    }
  }
  return 0;
}
