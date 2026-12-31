// The battle's rounds. CRoundManager, CRoundFactory, SRoundInfo and the event and bonus class names are in the binary, the rest
// is ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "battle_state.h"
#include "bloon.h"

class CRound;

// Something that happens every so many rounds.
class CRoundBonus {
public:
  CRoundBonus(CGameSystemPointers *s) : systems(s) {}
  virtual ~CRoundBonus() {}
  virtual void Apply() = 0;
  CGameSystemPointers *systems;  // +0x8
};
// Towers that the player can place for free.
class CInventoryTowerRoundBonus : public CRoundBonus {
public:
  CInventoryTowerRoundBonus(CGameSystemPointers *s, unsigned long t, unsigned c) : CRoundBonus(s), tower(t), count(c) {}
  virtual void Apply() {       // 0x3d1300
    for (unsigned i = 0; i < count; ++i) systems->state->AddFreeTower(tower);
  }
  unsigned long tower;         // +0x10, one bit per type
  unsigned count;              // +0x18
};

class CRoundManager {
public:
  CRoundManager();                    // leaves `systems` as it is
  ~CRoundManager();
  void Clear();
  bool IsDone() const;
  void AddFile(const std::string &name);
  void Update(const float &dt);
  void Begin(bool newGame);
  void SetBonuses(bool newGame);
  void ApplyFreeTower(unsigned round);
  void ApplyBonuses(unsigned round);
  void NextRound();
  void StartRound(const int &round);
  float GetDuration() const;
  int GetBloonCount() const;

  CGameSystemPointers *systems;
  CRound *current;                    // +0x8
  std::vector<std::string> files;     // +0x10, the first that has the round is used
  int GetRound() const { return round; }
  int round;                          // +0x28
  int bloonCount;                     // +0x2c
  float duration;                     // +0x30
  bool started;                       // +0x34
  std::map<unsigned, CRoundBonus *> bonuses;     // +0x38, by how many rounds apart
  std::map<unsigned, CRoundBonus *> freeTowers;  // +0x50, by round
};

// A level of a specialty building: what it gives.
struct SpecialtyEffect {
  char pad0[0x50];
  std::vector<CRoundBonus *> atStart;                       // +0x50
  std::map<unsigned, CInventoryTowerRoundBonus *> bonuses;  // +0x68, by how many rounds apart
};
