// CGameRules: battle prices and bonuses. The class name is in the binary;
// offsets from the disassembly, member names ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "mc_min.h"
#include "vec2.h"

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

class CBaseTower;
class CCompoundSprite;
struct SSpriteInfo;

// What a player has to have to buy an upgrade.
typedef std::pair<ObfuscatedUInt, ObfuscatedFloat> UpgradeLevel;  // Rank, and XP of the tower

struct UpgradeChoice {
  UpgradeChoice(unsigned p, unsigned l) : path(p), level(l) {}
  unsigned path, level;
};
// What the JSON file of a tower holds. An array of two has one part per upgrade path.
struct STowerInfo {
  STowerInfo() : tower(0), cost(0), rankToUnlock(0), confirmsUpgrade(false), sprites(), isNew(false) {}
  ~STowerInfo();                               // 0x6986d0
  // Counts the lists after `upgrades` too: goes by the number of upgrades on the first path.
  UpgradeChoice CountUpgrades() const {
    size_t paths = upgrades[0].size(), most = 0;
    for (unsigned i = 0; i < paths; ++i)
      if (upgrades[i].size() > most) most = upgrades[i].size();
    return UpgradeChoice(paths, most);
  }
  bool Has(const UpgradeChoice &u) const {
    UpgradeChoice n = CountUpgrades();
    return u.path < n.path && u.level < n.level;
  }
  CBaseTower *tower;                           // towers are copies of it
  std::string icon;                            // +0x8, Icon
  std::string menuIcon;                        // +0x20, UI_Icon
  ObfuscatedUInt cost;                         // +0x38, BaseCost
  unsigned rankToUnlock;                       // +0x48, RankToUnlock
  std::vector<ObfuscatedInt> upgradeCost[2];   // +0x50, UpgradePrices
  std::vector<UpgradeLevel> levels[2];         // +0x80, UpgradeGateway
  std::vector<std::string> weapons;            // +0xb0, DefaultWeapons
  std::vector<bool> activeWeapons;             // +0xc8, ActiveWeaponSlots, all if there is no list
  std::vector<CVec2> weaponOffsets;             // +0xe0, WeaponOffsets
  std::vector<std::string> upgrades[2];        // +0xf8, Upgrades, names
  std::vector<std::string> aircraft;           // +0x128, AircraftList
  std::vector<unsigned> targetModes;           // +0x140, that the player can choose
  bool confirmsUpgrade;                        // +0x158, ConfirmLevel4FirstUpgrade
  std::string unknown160;
  std::vector<SSpriteInfo *> icons[2];         // +0x178, UpgradeIcons
  std::vector<SSpriteInfo *> avatars[2];       // +0x1a8, UpgradeAvatars
  CCompoundSprite *sprites[5][5];              // +0x1d8, by upgrades of the left and the right path
  std::string sprite;                          // +0x2a0, DefaultSprite, if it always looks the same
  bool isNew;                                  // +0x2b8, NewTower
};

class CGameRules {
public:
  float RoundSpeedBonus(int round) const;
  unsigned char GetUpgradeCap(const std::string &tower, unsigned char path) const;
  bool IsUpgradeUnlocked(const std::string &name) const;
  int GetUpgradePrice(const Tower &tower, unsigned pathA, unsigned pathB, unsigned base) const;
  int GetTowerPrice(const Tower &tower, const STowerInfo &def) const;
  float GetSpeedMultiplier() const;
  float GetCashMultiplier() const;                                 // 0x859688
  signed char GetBloonShift(unsigned bloon) const;                 // 0x859614, by flag
  float BloonHealthMultiplier(unsigned bloon, int round) const;
  void AddTowerCostModifier(TowerId id, float scale);
  void AddRoundEndCashBoost(float v);
  double GetRoundEndCash(double money) const;                       // 0x859b98, parameter guessed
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

  CGameRules(struct SGameRulesInfo *info);                         // 0x8589e4

  float scale0;                // +0x0, 1, or 2 when systems +0x58 has its flag +0x2c off
  bool pauseBetweenRounds, canEarnMoney, canSave;  // +0x4, the order of the first and last is a guess
  int targetRound;             // +0x8
  float costScale;             // +0xc
  float sellPriceScale;        // +0x10
  float speedBonusScale;       // +0x14
  float speedMultiplier;       // +0x18
  char pad1c[4];
  int towerLifespan;           // +0x20, rounds, -1 = no limit
  int consumeMostExpensiveTowerRounds;  // +0x24, -1 = never
  int moneyPerRound;           // +0x28
  bool towersAutoUpgrade;      // +0x2c
  int loseLivesGracePeriod, loseLivesTimer;  // +0x30
  char pad38[0x18];
  unsigned camoBloons;         // +0x50, these bloons are always camo
  bool noRegen;                // +0x54
  float moabHealth, moabHealthBonus;  // +0x58, multipliers for MOAB-class bloons, not for bosses
  float moabSpeed;             // +0x60, for MOAB-class bloons
  float roundEndCashBoost;     // +0x64
  float abilityBoostChance;    // +0x68
  int abilityBoostTier;        // +0x6c
  float extraPierce;           // +0x70
  float extraPierceDuration;   // +0x74
  float cooldownScale;         // +0x78
  char pad7c[0x4c];
  std::map<unsigned, float> bloonHealth;                            // +0xc8
  std::map<TowerId, float> priceMultipliers;                        // +0xe0
  std::vector<std::string> unlockedUpgrades;                        // +0xf8
  char pad110[0x30];
  std::vector<signed char> bloonShifts;                             // +0x140, by bloon: how many kinds stronger or weaker
  std::map<std::string, std::vector<unsigned char> > upgradeCaps;   // +0x158
  std::map<TowerId, std::vector<CostModifier> > upgradeModifiers;   // +0x170
  std::map<TowerId, std::vector<float> > towerModifiers;            // +0x188
};
