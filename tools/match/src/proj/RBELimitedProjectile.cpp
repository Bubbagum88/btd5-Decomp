// BTD5
// MATCH 0x3610bc _ZN23CBasePositionableObject7HitTestE4Vec2f
// MATCH 0x3610f0 _ZN23CBasePositionableObject6MoveToE4Vec3
// MATCH 0x361100 _ZN23CBasePositionableObject6MoveToE4Vec2
// MATCH 0x36110c _ZN23CBasePositionableObject6MoveToEff
// MATCH 0x361118 _ZN23CBasePositionableObject4SetXEf
// MATCH 0x361120 _ZN23CBasePositionableObject4SetYEf
// MATCH 0x361128 _ZN23CBasePositionableObject4SetZEf
// MATCH 0x361130 _ZN23CBasePositionableObject6MoveByE4Vec3
// MATCH 0x361150 _ZN23CBasePositionableObject6MoveByE4Vec2
// MATCH 0x361164 _ZN23CBasePositionableObject7MoveXByEf
// MATCH 0x361174 _ZN23CBasePositionableObject7MoveYByEf
// MATCH 0x361184 _ZN23CBasePositionableObject7MoveZByEf
// MATCH 0x361194 _ZN23CBasePositionableObject8SetScaleEff
// MATCH 0x3611a0 _ZN23CBasePositionableObject8SetScaleE4Vec2
// MATCH 0x3611ac _ZN23CBasePositionableObject9SetScaleXEf
// MATCH 0x3611b4 _ZN23CBasePositionableObject9SetScaleYEf
// MATCH 0x3611bc _ZN23CBasePositionableObject8SetAngleEf
// MATCH 0x3611c4 _ZN23CBasePositionableObject7SetSizeE4Vec2
// MATCH 0x3611e4 _ZN23CBasePositionableObject8SetWidthEf
// MATCH 0x361200 _ZN23CBasePositionableObject9SetHeightEf
// MATCH 0x36121c _ZN23CBasePositionableObject9SetAnchorEi
// MATCH 0x361224 _ZN23CBasePositionableObject10SetAnchorYEi
// MATCH 0x36122c _ZN23CBasePositionableObject10SetAnchorsEii
// MATCH 0x361234 _ZNK23CBasePositionableObject12GetPosition3Ev
// MATCH 0x361240 _ZNK23CBasePositionableObject11GetPositionEv
// MATCH 0x361248 _ZNK23CBasePositionableObject4GetXEv
// MATCH 0x361250 _ZNK23CBasePositionableObject4GetYEv
// MATCH 0x361258 _ZNK23CBasePositionableObject4GetZEv
// MATCH 0x361260 _ZNK23CBasePositionableObject13GetScaledSizeEv
// MATCH 0x361274 _ZNK23CBasePositionableObject14GetScaledWidthEv
// MATCH 0x361284 _ZNK23CBasePositionableObject15GetScaledHeightEv
// MATCH 0x361294 _ZN23CBasePositionableObject14UpdateVerticesEv
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// MATCH 0x36c170 _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x3bb038 _ZNSt6__ndk16__treeINS_12__value_typeIifEENS_19__map_value_compareIiS2_NS_4lessIiEELb1EEENS_9allocatorIS2_EEE14__assign_multiINS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEEEEvT_SH_
// MATCH 0x3fab20 _ZNSt6__ndk16vectorI10FilterRuleNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x4b4c58 _ZN9CObserverI18CTowerRemovedEventE7ReceiveEP6IEventPb
// MATCH 0x4b4c98 _ZN9CObserverI18CTowerRemovedEventE11ManagerGoneEv
// MATCH 0x4b4ca0 _ZN9CObserverI18CTowerRemovedEventE2OnEPS0_
// MATCH 0x52e8f8 _ZN9CObserverI16CRoundEndedEventE7ReceiveEP6IEventPb
// MATCH 0x52e938 _ZN9CObserverI16CRoundEndedEventE11ManagerGoneEv
// MATCH 0x52e940 _ZN9CObserverI16CRoundEndedEventE2OnEPS0_
// MATCH 0x5600dc _ZN11CWeaponTask7SetTimeEf
// MATCH 0x573634 _ZN11CProjectile12SetDirectionE4Vec2
// MATCH 0x573688 _ZNK11CProjectile12GetDirectionEv
// MATCH 0x573694 _ZN11CProjectile9GetTargetEv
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
