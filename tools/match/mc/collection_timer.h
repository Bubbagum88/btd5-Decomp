// The income of one farm or factory. The class name is in the binary.
#pragma once
#include "buildings.h"

class CCollectionTimer : public CBasePositionableObject {
public:
  CCollectionTimer(CBuildingData *building, int limit, GameSystems *systems);   // 0x8a6bfc
  virtual ~CCollectionTimer();       // 0x8a7708
  virtual void Draw(int pass);       // 0x8a8ab8
  void Update(const float &dt, bool collect);   // 0x8a856c
  void Reset();
  bool Collect();
  int GetPending(const unsigned long &now) const;
  bool CollectCash(int amount);
  void SetRemainder(int amount);

  GameSystems *systems;              // +0xc8
  int sound;                         // +0xd0
  CBasePositionableObject *working, *full;      // +0xd8, the sign over the building, one shown at a time
  class CTextObject *amount;                    // +0xe8
  char padf0[0x10];
  CBuildingData *building;                // +0x100
  ObfuscatedInt factoryLimit;        // +0x108
  ObfuscatedInt farmLimit;           // +0x118
  bool automatic;                    // +0x128, collects as soon as the caller allows
  int kind;                          // +0x12c, IncomeKind
};
