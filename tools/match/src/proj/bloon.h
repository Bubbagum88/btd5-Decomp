// CBloon, a bloon in play. Offsets from the disassembly, member names ours.
#pragma once
#include "positionable.h"

class CStatusEffect {
public:
  virtual ~CStatusEffect();
  char pad8[0x28];
};
class CBeeTarget : public CStatusEffect {          // 0x38 bytes
public:
  CBeeTarget();                                    // 0x53e9e0
  char pad30[8];
};
enum { kIce = 1, kCamo = 0x400, kBeeTarget = 0x10000, kBeeSting = 0x20000 };
class CProjectile;
struct BloonState {
  bool frozen;                 // no movement and no effects
  bool canBeHit;
};

class CBloon : public CBasePositionableObject {
public:
  void ApplyStatus(CStatusEffect *effect, const bool &force);  // 0x448c9c
  bool Has(unsigned flag) const { return statusFlags & flag; }
  unsigned GetTypeFlag() const;                    // 0x448c34
  int GetRBE() const;                              // 0x448c40
  bool IsHidden() const;                           // 0x4496e8
  bool IsUndergroundNonMOAB() const;               // 0x4496c8
  bool WasHitBy(const CProjectile &p) const;       // 0x449af4
  bool CanBeHit() const { return !state.frozen && state.canBeHit; }
  bool IsInPlay() const { return !popped && CanBeHit(); }
  void SetLayer(int s) { layer = s; }

  char padc8[0x100];
  int id;                      // +0x1c8
  struct Ancestors {
    int ids[16];
    unsigned used;             // +0x20c
  } ancestors;                 // +0x1cc
  char pad210[0x6c];
  unsigned statusFlags;        // +0x27c
  unsigned statusImmunity;     // +0x280
  unsigned damageImmunity;     // +0x284
  char pad288[4];
  unsigned layer;              // +0x28c
  char pad290[4];
  BloonState state;            // +0x294
  char pad296[2];
  bool popped;                 // +0x298
  char pad299[0x87];
  float distance;              // +0x320
};
