// What the player gets at the start of rounds. Class names are in the binary, member names are ours.
#pragma once
struct BattleSystems;

class CRoundBonus {
public:
  CRoundBonus(BattleSystems *s) : systems(s) {}
  virtual ~CRoundBonus() {}
  virtual void Apply() = 0;
  BattleSystems *systems;  // +0x8
};
#pragma GCC visibility push(default)
// Gives the player towers for the battle.
class CInventoryTowerRoundBonus : public CRoundBonus {
public:
  CInventoryTowerRoundBonus(BattleSystems *s, unsigned long t, unsigned n) : CRoundBonus(s), towers(t), count(n) {}
  virtual ~CInventoryTowerRoundBonus();
  virtual void Apply();    // 0x843c30
  unsigned long towers;    // +0x10
  unsigned count;          // +0x18
};
#pragma GCC visibility pop
