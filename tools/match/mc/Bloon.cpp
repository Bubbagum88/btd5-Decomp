// Bloon queries. The class name is in the binary, method names are ours.
// MATCH 0x779c60 _ZNK6CBloon11GetTypeFlagEv
// MATCH 0x779c6c _ZNK6CBloon6GetRBEEv
// MATCH 0x779c90 _ZNK6CBloon8GetSpeedEv
// MATCH 0x77ab10 _ZNK6CBloon8WasHitByERK10Projectile
// MATCH 0x77ab94 _ZNK6CBloon13HasReachedEndEv
#include "bloon.h"

const unsigned kMOAB = 0x1000;

struct Projectile {
  bool HasHit(const CBloon &bloon) const;  // 0xa3dcf8
  char pad0[0x1b0];
  unsigned id;                 // +0x1b0
};

class CRoundManager {
public:
  char pad0[0x50];
  ObfuscatedInt round;         // +0x50
};

unsigned CBloon::GetTypeFlag() const { return def->type; }

int CBloon::GetRBE() const { return def->rbe; }

float CBloon::GetSpeed() const {
  const CGameRules &rules = *systems->rules;
  float speed = def->speed * (def->speedScale + rules.RoundSpeedBonus(systems->rounds->round.Get()));
  speed *= rules.GetSpeedMultiplier();
  if (GetTypeFlag() >= kMOAB) speed *= rules.moabSpeed;
  return speed;
}

bool CBloon::WasHitBy(const Projectile &p) const {
  for (unsigned i = 0; i < hitCount; ++i)
    if (hitBy[i] == p.id) return true;
  return p.HasHit(*this);
}

bool CBloon::HasReachedEnd() const { return distance >= path->Length(); }
