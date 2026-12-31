// The income of one farm or factory. The class name is in the binary.
#pragma once
#include "buildings.h"

class CCollectionTimer {
public:
  void Reset();
  bool Collect();
  int GetPending(const unsigned long &now) const;
  bool CollectCash(int amount);
  void SetRemainder(int amount);

  char pad0[0xc8];
  GameSystems *systems;              // +0xc8
  int sound;                         // +0xd0
  char padd4[0x2c];
  Building *building;                // +0x100
  ObfuscatedInt factoryLimit;        // +0x108
  ObfuscatedInt farmLimit;           // +0x118
  char pad128[4];
  int kind;                          // +0x12c, IncomeKind
};
