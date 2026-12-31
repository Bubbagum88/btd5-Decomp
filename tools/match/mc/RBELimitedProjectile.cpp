// The projectile of the Bloonchipper kind: takes a limited amount of bloons.
// MATCH 0xa3e030 _ZN21CRBELimitedProjectileC2ERK4Vec2P11SSpriteInfo
// MATCH 0xa3e080 _ZN21CRBELimitedProjectileC2ERK4Vec2P18SCompoundSpriteDef
// MATCH 0xa3e0d0 _ZN21CRBELimitedProjectileD2Ev
// MATCH 0xa3e0d4 _ZThn400_N21CRBELimitedProjectileD1Ev
// MATCH 0xa3e0dc _ZThn416_N21CRBELimitedProjectileD1Ev
// MATCH 0xa3e0e4 _ZN21CRBELimitedProjectileD0Ev
// MATCH 0xa3e108 _ZThn400_N21CRBELimitedProjectileD0Ev
// MATCH 0xa3e130 _ZThn416_N21CRBELimitedProjectileD0Ev
// NEAR  0xa3e158 _ZNK21CRBELimitedProjectile5CloneEv
// MATCH 0xa3e3c8 _ZN21CRBELimitedProjectile3HitEP6CBloon
// MATCH 0xa3e5e4 _ZN21CRBELimitedProjectile6FinishEv
// MATCH 0xa3e768 _Z11CountBloonsP13CBloonFactoryPK10SBloonInfo
// MATCH 0x504454 _GLOBAL__sub_I_RBELimitedProjectile.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "constants/easing_names.h"
#include "constants/terrain_names.h"
#include "constants/building_kinds.h"
#include "constants/territory_colours.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "weapon_task.h"
#include "game_rules.h"
#include "movement.h"

CRBELimitedProjectile::CRBELimitedProjectile(const Vec2 &at, SSpriteInfo *info)
    : CProjectile(at, info), taken(0), cash(0) {}
CRBELimitedProjectile::CRBELimitedProjectile(const Vec2 &at, SCompoundSpriteDef *def)
    : CProjectile(at, def), taken(0), cash(0) {}

CRBELimitedProjectile::~CRBELimitedProjectile() {}

CWeaponTask *CRBELimitedProjectile::Clone() const {
  CRBELimitedProjectile *p;
  if (sprite->kind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    p = new CRBELimitedProjectile(GetPosition(), s->def);
  } else {
    p = new CRBELimitedProjectile(GetPosition(), sprite->GetSprite());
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
  p->unknown138 = unknown138;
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
  p->cash = cash;
  return p;
}

// A bloon and everything in it.
float CountBloons(CBloonFactory *types, const SBloonInfo *info) {
  float n = 1;
  if (!info->children.empty()) {
    for (size_t i = 0; i < info->children.size(); ++i) {
      const SBloonInfo *child = types->GetInfo(info->children[i]);
      n += CountBloons(types, child);
    }
  }
  return n;
}

void CRBELimitedProjectile::Hit(CBloon *bloon) {
  if (taken == most || bloon->GetTypeFlag() >= 0x1000) return;
  if (taken <= most) {
    taken += bloon->GetRBE();
    const CGameRules *rules = systems->rules;
    cash = modifiers.CashPerPop(CountBloons(systems->bloonTypes, bloon->def)) * rules->GetCashMultiplier() + cash;
    bool canPop = true, notFrozen = true;
    for (unsigned i = 0; i < children.size(); ++i) {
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
  if (hitMode == kHitsMOABsOnce && bloon->GetTypeFlag() >= 0x1000) hitBloons.push_back(int(bloon->id));
  if (movement) movement->OnHit(bloon);
}

void CRBELimitedProjectile::Finish() {
  if (!endSubtasks.empty()) {
    std::vector<CWeaponTask *> tasks;
    GetSubtasks(endSubtasks, tasks);
    for (size_t i = 0; i < tasks.size(); ++i) {
      CWeaponTask *t = tasks[i];
      if (CCollectableTask *c = dynamic_cast<CCollectableTask *>(t)) c->moneyRange = CCollectableTask::Range(cash, cash);
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(0, GetPosition(), direction);
    }
  }
  done = true;
}
