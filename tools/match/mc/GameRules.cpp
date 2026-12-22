// Battle prices, upgrade caps and the per-round speed bonus. Names are ours.
// MATCH 0x859ba8 _ZN10CGameRules20AddRoundEndCashBoostEf
// MATCH 0x859644 _ZNK10CGameRules15RoundSpeedBonusEi
// MATCH 0x859690 _ZNK10CGameRules13GetUpgradeCapERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEh
// MATCH 0x8596d8 _ZNK10CGameRules17IsUpgradeUnlockedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x85984c _ZNK10CGameRules15GetUpgradePriceERK5Towerjjj
// MATCH 0x859a08 _ZNK10CGameRules13GetTowerPriceERK5TowerRK15TowerDefinition
// MATCH 0x859bb8 _ZN10CGameRules22AddUpgradeCostModifierEm12CostModifier
// MATCH 0xb0a810 _Z19GetNextUpgradePriceRK10CGameRulesRK5TowerRK17UpgradeDefinitionj
#include "game_rules.h"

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

int CGameRules::GetTowerPrice(const Tower &tower, const TowerDefinition &def) const {
  float cost = tower.costBuffs.Apply(def.cost.Get() * costScale);
  cost = ApplyTowerModifiers(tower.id, cost * PriceMultiplier(tower.id));
  return Round<float>(cost / 5.f) * 5.f;
}

void CGameRules::AddUpgradeCostModifier(TowerId id, CostModifier m) { upgradeModifiers[id].push_back(m); }

int GetNextUpgradePrice(const CGameRules &rules, const Tower &tower, const UpgradeDefinition &def, unsigned path) {
  if (path < 2) {
    int level = tower.upgrades[path];
    if (level < (int)def.cost[path].size()) {
      unsigned base = def.cost[path][level].Get();
      return rules.GetUpgradePrice(tower, path == 0 ? level + 1 : 0, path == 1 ? level + 1 : 0, base);
    }
  }
  return 0;
}
