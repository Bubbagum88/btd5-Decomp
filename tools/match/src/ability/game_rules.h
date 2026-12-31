// The rules of a battle and what the JSON file of a tower holds. CGameRules and STowerInfo are in the binary, member names follow
// the names in the files.
#pragma once
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "mc_min.h"
#include "vec2.h"

typedef unsigned long TowerId;
class CBaseTower;
class CCompoundSprite;
struct SSpriteInfo;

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

struct CashRound {
  int round;
  float modifier;
};
class CGameRules {
public:
  ~CGameRules();                                    // 0x4b1740
  float GetBloonHealthMultiplier(unsigned bloon, unsigned round) const;
  float GetCashRoundModifier(int round) const;
  unsigned char GetBloonTypeShift(unsigned bloon) const;
  float RoundSpeedBonus(int round) const;
  unsigned char GetLockedUpgradeCap(const std::string &tower, unsigned char path) const;
  bool IsLabAllowed(const std::string &name) const;
  bool CanAddTower(int ofThatType, int all) const;
  int GetUpgradePrice(const CBaseTower &tower, unsigned base) const;
  int GetTowerPrice(const CBaseTower &tower, const STowerInfo &info) const;
  int GetSellPrice(const CBaseTower &tower) const;

  float rewardScale;                                // +0x0, 2 when the game starts with twice the Monkey Money
  bool canSave;
  bool canEarnMoney;
  bool pauseBetweenRounds;
  int targetRound;                                  // +0x8, with the offset added
  int bonusTokenRound;
  float roundStep;                                  // +0x10
  float priceModifier;
  float sellPriceModifier;
  float cashPerPopModifier;
  float speedModifier;                              // +0x20
  int towerLifespan;
  int consumeMostExpensiveTowerRounds;
  unsigned moneyPerRound;
  unsigned bossDamageCash;                          // +0x30
  int startRoundOffset;
  bool towersAutoUpgraded;
  bool freeTowersSecondRound;
  bool waterTowerCrucible;
  unsigned crucibleLimit;
  float crucibleRangeCheck;                         // +0x40
  bool disableHints;
  bool disableEveryplay;
  int loseLivesGracePeriod;
  int loseLivesTimer;
  int loseLivesAmount;                              // +0x50
  int maxNumberOfEachTower;                         // -1: any number
  int maxNumberOfTotalTowers;
  unsigned long lockedTowers;                       // +0x60
  unsigned bloonsForcedCamo;
  bool disableRegenBloons;
  unsigned xp;                                      // +0x70
  float xpMultiplier;
  float modeXPMultiplier;
  unsigned monkeyMoney;
  float monkeyMoneyMultiplier;                      // +0x80
  float modeMonkeyMoneyMultiplier;
  bool allowContinueOnGameOver;
  bool allowRetryOnGameOver;
  std::vector<std::string> blockedPremiumUpgrades;  // +0x90
  std::vector<std::string> blockedSpecialties;      // +0xa8
  std::vector<std::string> blockedLabUpgrades;      // +0xc0
  std::map<unsigned, float> bloonHealth;            // +0xd8
  std::vector<unsigned char> bloonLevelOffsets;     // +0xf0
  std::map<std::string, std::vector<unsigned char> > lockedUpgrades;  // +0x108
  std::vector<CashRound> cashRounds;                // +0x120
  unsigned tokensEasy, tokensMedium, tokensHard, tokensImpoppable;    // +0x138
  unsigned tokens;
  float modeTokensMultiplier;
  float bloonHuntBloonStartHealth;                  // +0x150
  unsigned long discountTowers;                     // +0x158
  float towerDiscount, upgradeDiscount;
  unsigned long discountTowers2;                    // +0x168
  float towerDiscount2, upgradeDiscount2;
};
