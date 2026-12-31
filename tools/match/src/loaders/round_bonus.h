// What a player gets at the start of a game or every few rounds. Class names are in the binary.
#pragma once
#include "game_systems.h"

class CTowerInventory {
public:
  void Add(unsigned long tower);  // 0x45faa0
};

class CRoundBonus {
public:
  CRoundBonus(CGameSystemPointers *s) : systems(s) {}
  virtual ~CRoundBonus() {}
  virtual void Give() = 0;
  CGameSystemPointers *systems;
};

// Free towers.
class CInventoryTowerRoundBonus : public CRoundBonus {
public:
  CInventoryTowerRoundBonus(CGameSystemPointers *s, unsigned long t, unsigned n) : CRoundBonus(s), tower(t), count(n) {}
  virtual void Give() {
    for (unsigned i = 0; i < count; ++i) systems->inventory->Add(tower);
  }
  unsigned long tower;  // +0x10
  unsigned count;       // +0x18
};
