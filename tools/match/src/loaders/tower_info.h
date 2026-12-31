// STowerInfo: what the JSON file of a tower holds. The class name is in the binary, member names follow the keys.
#pragma once
#include <string>
#include <utility>
#include <vector>

class CBaseTower;
class CCompoundSprite;
struct SSpriteInfo;
struct Vec2;

struct UpgradeChoice {
  UpgradeChoice(unsigned p, unsigned l) : path(p), level(l) {}
  unsigned path, level;
};
// What a player has to have to buy an upgrade.
struct UpgradeLevel {
  UpgradeLevel(unsigned r, float x) : rank(r), xp(x) {}
  unsigned rank;
  float xp;                                    // of the tower
};
// An array of two has one part per upgrade path, `sprites` and `sprite` one per player.
struct STowerInfo {
  STowerInfo()
      : tower(0), cost(0), rankToUnlock(0), popsToUnlock(0), confirmsUpgrade(false), isNew(false),
        hideWhenLocked(false), unlocksInGame(true) {
    memset(sprites, 0, sizeof(sprites));
  }
  ~STowerInfo();
  // Counts the lists after `upgrades` too: goes by the number of upgrades on the first path.
  UpgradeChoice CountUpgrades() const {
    unsigned a = upgrades[0].size(), b = upgrades[1].size();
    return UpgradeChoice(2, std::max(a, b));
  }
  bool Has(const UpgradeChoice &u) const {
    UpgradeChoice n = CountUpgrades();
    return u.path < n.path && u.level < n.level;
  }
  CBaseTower *tower;                           // towers are copies of it
  std::string icon;                            // +0x8, Icon
  std::string avatar;                          // +0x20, FE_Avatar
  unsigned cost;                               // +0x38, BaseCost
  unsigned rankToUnlock;                       // +0x3c, RankToUnlock
  unsigned popsToUnlock;                       // +0x40, PopsToUnlock
  std::vector<int> upgradeCost[2];             // +0x48, UpgradePrices
  std::vector<UpgradeLevel> levels[2];         // +0x78, UpgradeGateway
  std::vector<std::string> weapons;            // +0xa8, DefaultWeapons
  std::vector<bool> activeWeapons;             // +0xc0, ActiveWeaponSlots, all if there is no list
  std::vector<Vec2> weaponOffsets;             // +0xd8, WeaponOffsets
  std::vector<std::string> upgrades[2];        // +0xf0, Upgrades, names
  std::vector<std::string> aircraft;           // +0x120, AircraftList
  std::vector<unsigned> targetModes;           // +0x138, that the player can choose
  bool confirmsUpgrade;                        // +0x150, ConfirmLevel4FirstUpgrade
  std::string unknown158;
  std::vector<SSpriteInfo *> icons[2];         // +0x170, UpgradeIcons
  std::vector<SSpriteInfo *> avatars[2];       // +0x1a0, UpgradeAvatars
  CCompoundSprite *sprites[2][5][5];           // +0x1d0, by player and upgrades of the left and the right path
  std::string sprite[2];                       // +0x360, DefaultSprite, if it always looks the same
  bool isNew;                                  // +0x390, NewTower
  bool hideWhenLocked;                         // +0x391, HideWhenLocked
  bool unlocksInGame;                          // +0x392, UnlocksInGame
};
