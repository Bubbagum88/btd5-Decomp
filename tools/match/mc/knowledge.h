// Monkey Knowledge: what each rank of a tree gives in a battle. The class names are in the binary, member names are ours.
#pragma once
#include "tower_manager.h"
#include "round_bonus.h"

// Things that a file defines, by a number for each. In the binary.
template <class Type, class Info> class CDefinitionFactory {
public:
  CDefinitionFactory() : systems(0) {}
  virtual ~CDefinitionFactory() {}
  virtual void Load(const std::string &file) = 0;

  BattleSystems *systems;
  boost::unordered_map<Type, Info> infos;  // +0x10
};

enum eMonkeyKnowledgeType { kKnowledgeNone };

struct SMonkeyKnowledgeInfo {
  enum { kRanks = 15 };
  // What a rank changes in the rules of the battle.
  struct RulesMod {
    struct TowerCost {
      TowerCost(unsigned long t, float s) : tower(t), scale(s) {}
      unsigned long tower;
      float scale;
    };
    struct UpgradeCost {
      UpgradeCost(unsigned long t, unsigned u, float s, float o) : tower(t), upgrade(u), scale(s), offset(o) {}
      unsigned long tower;
      unsigned upgrade;                 // +0x8, flags, or all
      float scale, offset;
    };
    RulesMod()
        : roundEndCashBoost(0), abilityBoostChance(0), abilityBoostTier(0), extraProjectilePierceDuration(0),
          towerCooldownModifier(1), sellPriceModifier(1), moabHealthScale(0), moabMovementScale(0), changesSellPrice(false) {}

    std::vector<TowerCost> towerCosts;
    std::vector<UpgradeCost> upgradeCosts;  // +0x18
    float roundEndCashBoost;            // +0x30
    float abilityBoostChance;           // +0x34
    int abilityBoostTier;               // +0x38
    float extraProjectilePierceDuration;  // +0x3c
    float towerCooldownModifier;        // +0x40
    float sellPriceModifier;            // +0x44
    float moabHealthScale;              // +0x48
    float moabMovementScale;            // +0x4c
    bool changesSellPrice;              // +0x50
  };
  struct Shot {
    TowerModifier *modifier;
    int every;
  };
  inline SMonkeyKnowledgeInfo() : displayOrder(-1), filters(), bonuses(), rules() {
    for (int i = 0; i < kRanks; ++i) {
      shots[i].every = 0;
      shots[i].modifier = 0;
    }
  }

  std::string name;
  std::string icon;                   // +0x18
  int displayOrder;              // +0x30, below 0: not shown
  eMonkeyKnowledgeType type;          // +0x34, for GetKnowledgeRank
  CTowerTargetingFilter filter;       // +0x38
  CTowerTargetingFilter *filters[kRanks];   // +0x70, null = all towers of the kind
  std::vector<TowerModifier> modifiers[kRanks];  // +0xe8, by rank
  Shot shots[kRanks];                 // +0x250, for the main weapon, every n-th shot
  CInventoryTowerRoundBonus *bonuses[kRanks];  // +0x340
  RulesMod *rules[kRanks];      // +0x3b8
};

class CMonkeyKnowledgeFactory : public CDefinitionFactory<eMonkeyKnowledgeType, SMonkeyKnowledgeInfo>, public CFlagStringConvertor {
public:
  CMonkeyKnowledgeFactory();                   // 0x6d5174
  virtual ~CMonkeyKnowledgeFactory() {}        // 0x6d7348
  virtual void Load(const std::string &file);  // 0x6d57b4

  std::vector<eMonkeyKnowledgeType> order;     // +0x60, as they are shown
};
