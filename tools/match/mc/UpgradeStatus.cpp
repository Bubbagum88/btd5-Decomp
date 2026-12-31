// Whether a tower's next upgrade can be bought in a battle. CTowerUpgradeScreen_Tablet and CDebugXml
// are in the binary, other names are ours.
// MATCH 0xb57e28 _ZNK26CTowerUpgradeScreen_Tablet9GetStatusEPK5TowerPK10STowerInfoj
#include <set>
#include <string>
#include <vector>
#include "game_rules.h"

enum UpgradeStatus {
  kUpgradeAvailable = 0,
  kUpgradeTooExpensive = 1,
  kUpgradePathLocked = 3,
  kUpgradeInvalid = 4,
  kUpgradeNotResearched = 6,
  kUpgradeTowerBlocked = 7,
  kUpgradeMaxed = 8
};

class CDebugXml {
public:
  bool GetValue(const std::string &name) const;  // 0xb86ac4
};
class CCityProfile {
public:
  bool IsTowerUpgradeOwned(const unsigned long &tower, unsigned path, int level) const;
  char size[0x2e8];
};
struct CPlayerProfile {
  const CCityProfile &CurrentCity() const { return cities[currentCity]; }
  char pad0[0x1f8];
  CCityProfile *cities;                  // +0x1f8
  char pad200[0x10];
  int currentCity;                // +0x210
};
class TypeNames {
public:
  std::string Name(int group, unsigned long type) const;  // 0x69d620
};
struct TowerFactory {
  char pad0[0xa0];
  TypeNames names;
};
struct TowerBlocks {
  char pad0[0xc0];
  std::set<TowerId> blocked;      // +0xc0
};
struct BattleSystems {
  char pad0[0x68];
  CDebugXml *debug;               // +0x68
  char pad70[0xa8];
  TowerBlocks *blocks;            // +0x118
  char pad120[0x38];
  TowerFactory *towers;           // +0x158
  char pad160[0x48];
  CPlayerProfile *profile;               // +0x1a8
  char pad1b0[8];
  CGameRules *rules;              // +0x1b8
};
struct BattleWallet {
  char pad0[0xa0];
  ObfuscatedDouble cash;          // +0xa0
};
struct BattleScreen {
  char pad0[0x4e4];
  int mode;                       // +0x4e4, 3 = everything is free
  char pad4e8[0x1b8];
  BattleWallet *wallet;           // +0x6a0
};
int GetNextUpgradePrice(const CGameRules &rules, const Tower &tower, const STowerInfo &def, unsigned path);

class CTowerUpgradeScreen_Tablet {
public:
  UpgradeStatus GetStatus(const Tower *tower, const STowerInfo *def, unsigned path) const;
  char pad0[0x158];
  BattleSystems *systems;         // +0x158
  char pad160[0x408];
  BattleScreen *battle;           // +0x568
};

// The same value as tower->upgrades[path]. The original does not merge the address with the
// later one, so it got there through another type.
static inline int LevelOf(const Tower *tower, unsigned path) {
  return ((const int *)((const char *)tower + offsetof(Tower, upgrades)))[path];
}

// Two paths; one of them stops at the second upgrade.
UpgradeStatus CTowerUpgradeScreen_Tablet::GetStatus(const Tower *tower, const STowerInfo *def, unsigned path) const {
  if (!tower || !def || path > 1) return kUpgradeInvalid;
  if (systems->blocks->blocked.count(tower->Id())) return kUpgradeTowerBlocked;
  if (tower->noUpgrades) return kUpgradeMaxed;
  int level = LevelOf(tower, path);
  if (path < 2 && level >= (int)def->levels[path].size()) return kUpgradeMaxed;
  if (level == 2 && tower->upgrades[path == 0] > 2) return kUpgradePathLocked;

  std::string name = systems->towers->names.Name(0, tower->Id());
  signed char cap = systems->rules->GetUpgradeCap(name, path);
  const int &have = tower->upgrades[path];
  if (cap != -1 && have >= cap) return kUpgradePathLocked;
  if (!systems->profile->CurrentCity().IsTowerUpgradeOwned(tower->Id(), path, have) &&
      !systems->rules->IsUpgradeUnlocked(name))
    return kUpgradeNotResearched;
  bool free = systems->debug->GetValue("towerUpgradesIgnoreMoney") || battle->mode == 3;
  if (!free && battle->wallet->cash.Get() < (unsigned)GetNextUpgradePrice(*systems->rules, *tower, *def, path))
    return kUpgradeTooExpensive;
  return kUpgradeAvailable;
}
