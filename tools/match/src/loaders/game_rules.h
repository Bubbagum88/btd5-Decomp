// The rules of a game mode: SGameRulesInfo is what its file holds, CGameRules is what a battle uses. The class names are in the
// binary, member names follow the names in the files.
#pragma once
#include <algorithm>
#include <map>
#include <string>
#include <vector>

struct CashRound {
  CashRound(int r, float m) : round(r), modifier(m) {}
  int round;
  float modifier;
};

struct SGameRulesInfo {
  // Leaves the first four, cashPerPopModifier and speedModifier as they are.
  SGameRulesInfo()
      : bonusTokenRound(-1), roundStep(1.f),
        priceModifier(1.f), sellPriceModifier(0.8f), towerLifespan(-1),
        consumeMostExpensiveTowerRounds(-1), moneyPerRound(0), bossDamageCash(0), startRoundOffset(0),
        towersAutoUpgraded(false), freeTowersSecondRound(false), waterTowerCrucible(false), crucibleLimit(1),
        crucibleRangeCheck(100.f), disableHints(false), disableEveryplay(false), loseLivesGracePeriod(-1), loseLivesTimer(-1),
        loseLivesAmount(-1), maxNumberOfEachTower(-1), maxNumberOfTotalTowers(-1), lockedTowers(0), bloonsForcedCamo(0),
        disableRegenBloons(false), xp(0), xpMultiplier(1.f), modeXPMultiplier(1.f), monkeyMoney(0),
        monkeyMoneyMultiplier(1.f), modeMonkeyMoneyMultiplier(1.f), tokensEasy(0), tokensMedium(0), tokensHard(0),
        tokensImpoppable(0), tokens(0), modeTokensMultiplier(1.f), allowContinueOnGameOver(true),
        allowRetryOnGameOver(true), bloonHuntBloonStartHealth(100.f), discountTowers(0), towerDiscount(0.f), upgradeDiscount(0.f),
        discountTowers2(0), towerDiscount2(0.f), upgradeDiscount2(0.f) {
    for (size_t i = 1 << 15; i > 0; i >>= 1) bloonLevelOffsets.push_back(0);
  }
  bool canEarnMoney;                                // +0x0
  bool canSave;
  bool pauseBetweenRounds;
  int targetRound;                                  // +0x4
  int bonusTokenRound;                              // +0x8
  float roundStep;                                  // +0xc
  float priceModifier;                              // +0x10
  float sellPriceModifier;                          // +0x14
  float cashPerPopModifier;                         // +0x18
  float speedModifier;                              // +0x1c
  int towerLifespan;                                // +0x20
  int consumeMostExpensiveTowerRounds;              // +0x24
  unsigned moneyPerRound;                           // +0x28
  unsigned bossDamageCash;                          // +0x2c
  int startRoundOffset;                             // +0x30
  bool towersAutoUpgraded;                          // +0x34
  bool freeTowersSecondRound;
  bool waterTowerCrucible;
  unsigned crucibleLimit;                           // +0x38
  float crucibleRangeCheck;                         // +0x3c
  bool disableHints;                                // +0x40
  bool disableEveryplay;
  int loseLivesGracePeriod;                         // +0x44
  int loseLivesTimer;                               // +0x48
  int loseLivesAmount;                              // +0x4c
  int maxNumberOfEachTower;                         // +0x50
  int maxNumberOfTotalTowers;                       // +0x54
  unsigned long lockedTowers;                       // +0x58, one bit per type
  unsigned bloonsForcedCamo;                        // +0x60, one bit per type
  bool disableRegenBloons;                          // +0x64
  unsigned xp;                                      // +0x68
  float xpMultiplier;                               // +0x6c
  float modeXPMultiplier;                           // +0x70
  unsigned monkeyMoney;                             // +0x74
  float monkeyMoneyMultiplier;                      // +0x78
  float modeMonkeyMoneyMultiplier;                  // +0x7c
  std::vector<std::string> blockedPremiumUpgrades;  // +0x80
  std::vector<std::string> blockedSpecialties;      // +0x98
  std::vector<std::string> blockedLabUpgrades;      // +0xb0
  std::vector<unsigned char> bloonLevelOffsets;     // +0xc8, by type, the first is type 0
  std::map<unsigned, float> bloonHealth;            // +0xe0, by type
  std::vector<CashRound> cashRounds;                // +0xf8
  std::map<std::string, std::vector<unsigned char> > lockedUpgrades;  // +0x110, highest level of both paths by tower
  unsigned tokensEasy, tokensMedium, tokensHard;    // +0x128
  unsigned tokensImpoppable;                        // +0x134
  unsigned tokens;                                  // +0x138
  float modeTokensMultiplier;                       // +0x13c
  bool allowContinueOnGameOver;                     // +0x140
  bool allowRetryOnGameOver;
  float bloonHuntBloonStartHealth;                  // +0x144
  // The factory doesn't set these. Towers of these types (one bit per type) cost less, by a share of the price.
  unsigned long discountTowers;                     // +0x148
  float towerDiscount, upgradeDiscount;
  unsigned long discountTowers2;                    // +0x158, a second discount on top
  float towerDiscount2, upgradeDiscount2;
};

struct TowerPriceModifier {
  virtual ~TowerPriceModifier();
  virtual void unknown2();
  virtual void unknown3();
  virtual float Apply(const float &price) const;    // vf4
};
class CBaseTower {
public:
  const TowerPriceModifier &Price() const { return price; }
  char pad0[0x108];
  unsigned long type;                               // +0x108, one bit
  char pad110[0x8c];
  unsigned worth;                                   // +0x19c, what has been paid for it
  TowerPriceModifier price;                         // +0x1a0
};
struct STowerInfo {
  char pad0[0x38];
  unsigned cost;                                    // +0x38, BaseCost
};

class CGameRules {
public:
  CGameRules(const SGameRulesInfo &info);           // 0x4b1174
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
