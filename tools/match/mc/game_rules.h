// CGameRules: battle prices and bonuses. The class name is in the binary;
// offsets from the disassembly, member names ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "mc_min.h"

typedef unsigned long TowerId;

bool HasUpgrade(unsigned mask, unsigned char pathA, unsigned char pathB);  // 0x87d480
template <class T> T Round(const T &v);                          // 0xc4c3b8 float
extern template float Round<float>(const float &);

struct CostModifier {
  unsigned upgradeMask;
  float multiply, add;
};

struct TowerCostBuffs {
  float Apply(const float &cost) const;  // 0x87e5ac
};

struct Tower {
  TowerId Id() const { return id; }
  char pad0[0xe9];
  bool noUpgrades;             // +0xe9
  char padea[0xe];
  TowerId id;                  // +0xf8
  char pad100[0x78];
  int upgrades[2];             // +0x178
  char pad180[0x18];
  TowerCostBuffs costBuffs;    // +0x198
};

struct TowerDefinition {
  char pad0[0x38];
  ObfuscatedUInt cost;         // +0x38
  char pad48[8];
  std::vector<ObfuscatedInt> upgradeCost[2];  // +0x50, one list per path
};

struct UpgradeLevel {
  char pad0[0x20];
};

struct UpgradeDefinition {
  char pad0[0x50];
  std::vector<ObfuscatedInt> cost[2];  // +0x50, one list per path
  std::vector<UpgradeLevel> levels[2];  // +0x80
};

class CGameRules {
public:
  float RoundSpeedBonus(int round) const;
  unsigned char GetUpgradeCap(const std::string &tower, unsigned char path) const;
  bool IsUpgradeUnlocked(const std::string &name) const;
  int GetUpgradePrice(const Tower &tower, unsigned pathA, unsigned pathB, unsigned base) const;
  int GetTowerPrice(const Tower &tower, const TowerDefinition &def) const;
  float GetSpeedMultiplier() const;
  float GetCashMultiplier() const;                                 // 0x859688
  float BloonHealthMultiplier(unsigned bloon, int round) const;
  void AddTowerCostModifier(TowerId id, float scale);
  void AddRoundEndCashBoost(float v);
  void AddUpgradeCostModifier(TowerId id, CostModifier m);

  float PriceMultiplier(TowerId id) const {
    std::map<TowerId, float>::const_iterator it = priceMultipliers.find(id);
    return it != priceMultipliers.end() ? it->second : 1.f;
  }

  float ApplyUpgradeModifiers(TowerId id, unsigned pathA, unsigned pathB, float cost) const {
    std::map<TowerId, std::vector<CostModifier> >::const_iterator it = upgradeModifiers.find(id);
    if (it != upgradeModifiers.end())
      for (size_t i = 0; i < it->second.size(); ++i)
        if (HasUpgrade(it->second[i].upgradeMask, pathA, pathB))
          cost = cost * it->second[i].multiply + it->second[i].add;
    return cost;
  }
  float ApplyTowerModifiers(TowerId id, float cost) const {
    std::map<TowerId, std::vector<float> >::const_iterator it = towerModifiers.find(id);
    if (it != towerModifiers.end())
      for (size_t i = 0; i < it->second.size(); ++i) cost *= it->second[i];
    return cost;
  }

  char pad0[0xc];
  float costScale;             // +0xc
  char pad10[4];
  float speedBonusScale;       // +0x14
  float speedMultiplier;       // +0x18
  char pad1c[0x3c];
  float moabHealth, moabHealthBonus;  // +0x58, multipliers for MOAB-class bloons, not for bosses
  float moabSpeed;             // +0x60, for MOAB-class bloons
  float roundEndCashBoost;     // +0x64
  char pad68[8];
  float extraPierce;           // +0x70
  char pad74[4];
  float cooldownScale;         // +0x78
  char pad7c[0x4c];
  std::map<unsigned, float> bloonHealth;                            // +0xc8
  std::map<TowerId, float> priceMultipliers;                        // +0xe0
  std::vector<std::string> unlockedUpgrades;                        // +0xf8
  char pad110[0x48];
  std::map<std::string, std::vector<unsigned char> > upgradeCaps;   // +0x158
  std::map<TowerId, std::vector<CostModifier> > upgradeModifiers;   // +0x170
  std::map<TowerId, std::vector<float> > towerModifiers;            // +0x188
};
