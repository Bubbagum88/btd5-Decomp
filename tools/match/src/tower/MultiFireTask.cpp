// Several shots: at once in an arc, one after the other, or from several muzzles.
// MATCH 0x57519c _GLOBAL__sub_I_MultiFireTask.cpp
// MATCH 0x5756e0 _ZN14CMultiFireTaskC2EP14CWeaponFactory
// MATCH 0x575750 _ZN14CMultiFireTaskD2Ev
// MATCH 0x5757fc _ZN14CMultiFireTaskD0Ev
// MATCH 0x575814 _ZNK14CMultiFireTask5CloneEv
// MATCH 0x575870 _ZN14CMultiFireTaskC2ERKS_
// MATCH 0x575ab8 _ZN14CMultiFireTask4FireEP6CBloon4Vec2S2_
// MATCH 0x575c30 _ZN14CMultiFireTask5ShootEP6CBloon4Vec2S2_j
// MATCH 0x5760bc _ZN14CMultiFireTask6UpdateERKf
// MATCH 0x576188 _ZN14CMultiFireTask10NextTargetEv
// MATCH 0x57632c _ZN11CProjectile11AddHitBloonEi
// MATCH 0x57643c _ZN14CMultiFireTask9GetTargetEv
// MATCH 0x576444 _ZNSt6__ndk13setIP6CBloonNS_4lessIS2_EENS_9allocatorIS2_EEE6insertINS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEEEEvT_SF_
// MATCH 0x576564 _ZNSt6__ndk16__treeIP6CBloonNS_4lessIS2_EENS_9allocatorIS2_EEE12__find_equalIS2_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_SA_EElEERPNS_15__tree_end_nodeISC_EESD_RKT_
// MATCH 0x576768 _ZNSt6__ndk16__treeIP6CBloonNS_4lessIS2_EENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "movement.h"

unsigned NextHitId();                        // 0xa3be8c
Vec2 FromAngle(float degrees, float length);  // 0xca6524

CMultiFireTask::CMultiFireTask(CWeaponFactory *f) : CWeaponTask(f), angle(0), step(0), count(0), interval(-1), aims(true), retargets(false), sharesHits(false), time(0),
      target(0), muzzlesAim(false) {}

CMultiFireTask::~CMultiFireTask() {
  for (unsigned i = 0, n = children.size(); i != n; ++i)
    if (children[i]) delete children[i];
}

CWeaponTask *CMultiFireTask::Clone() const {
  CMultiFireTask *t = new CMultiFireTask(*this);
  if (movement) t->movement = movement->Clone();
  return t;
}

void CMultiFireTask::Fire(CBloon *bloon, Vec2 at, Vec2 dir) {
  MoveTo(at);
  target = bloon;
  direction = dir;
  unsigned n = GetModifiers().GetFireCount(count);
  if (n != count) {
    if (n > 1) step = step * count / (n - 1);
    count = n;
  }
  if (movement) movement->Start(this, bloon, at, dir);
  factory->GetChildren(this, children, 0);
  if (sharesHits) {
    hitId = NextHitId();
    if (bloon && bloon->GetTypeFlag() < 0x2000) bloon->hitBy.Add(hitId);
  }
  if (target && target->popped) target = 0;
  bool all = interval <= 0;
  Shoot(target, at, dir, all ? count : 1);
}

void CMultiFireTask::Shoot(CBloon *bloon, Vec2 at, Vec2 dir, unsigned shots) {
  float base = 0;
  if (aims) base = dir.Angle();
  angle += ToDegrees(base);
  bool moab = sharesHits && target && target->GetTypeFlag() >= 0x2000;
  Vec2 from = at;
  for (unsigned i = 0; i < shots; ++i) {
    if (count == 0) return;
    if (muzzles.size()) {
      int m = i % muzzles.size();
      Vec2 muzzle = muzzles[m];
      {
        float a = muzzleAngles[m] + (base + 1.5707964f);
        float length = muzzle.Length();
        from = at + Vec2(length * Cos(a), length * Sin(a));
      }
      if (muzzlesAim && bloon) {
        Vec2 d = bloon->GetPosition() - from;
        d.Normalise();
        angle = ToDegrees(d.Angle());
      }
    }
    if (retargets) {
      bloon = NextTarget();
      if (!bloon) {
        count = 0;
        return;
      }
      targeted.insert(bloon);
      Vec2 d = bloon->GetPosition() - GetPosition();
      d.Normalise();
      angle = ToDegrees(d.Angle());
    }
    for (unsigned c = 0, n = children.size(); c != n; ++c) {
      CWeaponTask *t = children[c]->Clone();
      SetUp(t);
      systems->tasks->Add(t);
      if (sharesHits && t->kind == kProjectileTask) {
        CProjectile *p = static_cast<CProjectile *>(t);
        p->hitId = hitId;
        if (moab) p->AddHitBloon(target->id);
      }
      t->Fire(bloon, from, FromAngle(angle, 1));
      angle += step;
    }
    --count;
  }
}

void CMultiFireTask::Update(const float &dt) {
  if (target && target->popped) target = 0;
  if (count == 0) {
    Finish();
    return;
  }
  if (movement) movement->Update(dt);
  if (interval <= 0) return;
  time += dt;
  if (time >= interval) {
    Shoot(target, GetPosition(), direction, 1);
    time -= interval;
  }
}

CBloon *CMultiFireTask::NextTarget() {
  CBloonTargetingFilter filter = weapon->def->filter;
  for (std::set<CBloon *>::iterator i = targeted.begin(); i != targeted.end(); ++i)
    filter.Add(0, FilterRule(kFilterBloon, (unsigned long)*i, 1));
  systems->bloons->filter = &filter;
  CBloon *b = systems->bloons->FindClosest(
      GetPosition(), weapon->GetTargetRange());
  systems->bloons->filter = &systems->bloons->noFilter;
  return b;
}
