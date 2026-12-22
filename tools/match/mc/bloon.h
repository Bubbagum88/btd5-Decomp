// CBloon, a bloon in play. Offsets from the disassembly, member names ours.
#pragma once
#include "game_rules.h"
#include "mc_min.h"

struct Projectile;
struct BloonDefinition {
  char pad0[0x38];
  unsigned type;               // +0x38, one bit per type
  int rbe;                     // +0x3c
  char pad40[8];
  float speed;                 // +0x48
  float speedScale;            // +0x4c
};

class CRoundManager;
class CPath {
public:
  float Length() const;        // 0x90adf0
};

struct BattleSystems {
  char pad0[0xf8];
  CRoundManager *rounds;       // +0xf8
  char pad100[0xb8];
  const CGameRules *rules;     // +0x1b8
};

class CBloon {
public:
  unsigned GetTypeFlag() const;
  int GetRBE() const;
  float GetSpeed() const;
  bool WasHitBy(const Projectile &p) const;
  bool HasReachedEnd() const;

  char pad0[0x214];
  unsigned hitBy[20];          // +0x214, ids of the last projectiles
  unsigned hitCount;           // +0x264
  char pad268[8];
  const BloonDefinition *def;  // +0x270
  char pad278[0x90];
  const CPath *path;           // +0x308
  float distance;              // +0x310
  char pad314[0x3c];
  BattleSystems *systems;      // +0x350
};
