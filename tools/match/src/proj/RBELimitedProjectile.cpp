// BTD5
// MATCH 0x57a6e4 __cxx_global_array_dtor
// MATCH 0x57a808 __cxx_global_array_dtor.25
// MATCH 0x57a92c __cxx_global_array_dtor.45
// MATCH 0x57abb8 _GLOBAL__sub_I_RBELimitedProjectile.cpp
// MATCH 0x57b0fc _ZN21CRBELimitedProjectileC2ERK4Vec2P11SSpriteInfoP14CWeaponFactory
// MATCH 0x57b13c _ZN21CRBELimitedProjectileC2ERK4Vec2P15SCompoundSpriteP14CWeaponFactory
// MATCH 0x57b17c _ZN21CRBELimitedProjectileD2Ev
// MATCH 0x57b180 _ZThn416_N21CRBELimitedProjectileD1Ev
// MATCH 0x57b188 _ZThn432_N21CRBELimitedProjectileD1Ev
// MATCH 0x57b190 _ZN21CRBELimitedProjectileD0Ev
// MATCH 0x57b1a8 _ZThn416_N21CRBELimitedProjectileD0Ev
// MATCH 0x57b1c4 _ZThn432_N21CRBELimitedProjectileD0Ev
// MATCH 0x57b1e0 _ZNK21CRBELimitedProjectile5CloneEv
// MATCH 0x57b428 _ZN21CRBELimitedProjectile3HitEP6CBloon
// MATCH 0x57b69c _ZN21CRBELimitedProjectile6FinishEv
// Takes a limited amount of RBE (the Bloonchipper kind).
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "movement.h"

CRBELimitedProjectile::CRBELimitedProjectile(const Vec2 &at, SSpriteInfo *info, CWeaponFactory *w)
    : CProjectile(at, info, w), taken(0) {}
CRBELimitedProjectile::CRBELimitedProjectile(const Vec2 &at, SCompoundSprite *def, CWeaponFactory *w)
    : CProjectile(at, def, w), taken(0) {}

CRBELimitedProjectile::~CRBELimitedProjectile() {}

CWeaponTask *CRBELimitedProjectile::Clone() const {
  CRBELimitedProjectile *p;
  if (sprite->spriteKind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    p = new CRBELimitedProjectile(GetPosition(), s->def, weapons);
  } else {
    p = new CRBELimitedProjectile(GetPosition(), sprite->GetSprite(), weapons);
  }
  p->kind = kind;
  p->pierce = pierce;
  p->fixedPierce = fixedPierce;
  p->hitMode = hitMode;
  p->endsUsedUp = endsUsedUp;
  p->endsWithRound = endsWithRound;
  p->refills = refills;
  p->endsWithTower = endsWithTower;
  p->refill = refill;
  p->mostPierce = mostPierce;
  p->radius = radius;
  p->enabled = enabled;
  p->spreads = spreads;
  p->spread = spread;
  p->last = last;
  p->direction = direction;
  p->turn = turn;
  p->hasLifetime = hasLifetime;
  p->randomAngle = randomAngle;
  p->lifetime = lifetime;
  p->fixedAngle = fixedAngle;
  p->subtasks = subtasks;
  p->endSubtasks = endSubtasks;
  p->systems = systems;
  p->path = path;
  p->source = source;
  p->onlyTarget = onlyTarget;
  p->timesByPierce = timesByPierce;
  p->layer = layer;
  p->hitsAfterArrival = hitsAfterArrival;
  p->arrived = arrived;
  p->loops = loops;
  if (movement) p->movement = movement->Clone();
  p->most = most;
  p->taken = taken;
  return p;
}

void CRBELimitedProjectile::Hit(CBloon *bloon) {
  if (taken == most || bloon->GetTypeFlag() >= 0x2000 || bloon->GetTypeFlag() == 0x1000) return;
  if (taken <= most) {
    taken += bloon->GetRBE();
    bool canPop = true, notFrozen = true;
    for (unsigned i = 0, n = children.size(); i < n; ++i) {
      CWeaponTask *t = children[i]->Clone();
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(bloon, GetPosition(), direction);
      CheckImmunity(t, bloon, canPop, notFrozen);
    }
    if (taken >= most) {
      Finish();
      return;
    }
  }
  if (hitMode == kHitsMOABsOnce && bloon->GetTypeFlag() >= 0x2000) hitBloons.push_back(int(bloon->id));
  if (movement) movement->OnHit(bloon);
}

void CRBELimitedProjectile::Finish() {
  if (!endSubtasks.empty()) {
    std::vector<CWeaponTask *> tasks;
    GetSubtasks(endSubtasks, tasks);
    for (size_t i = 0; i < tasks.size(); ++i) {
      CWeaponTask *t = tasks[i];
      if (CCollectableTask *c = dynamic_cast<CCollectableTask *>(t)) c->moneyRange = CCollectableTask::Range(taken, taken);
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(0, GetPosition(), direction);
    }
  }
  done = true;
}
