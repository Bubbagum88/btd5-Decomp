// Several shots: at once in an arc, one after the other, or from several muzzles.
// MATCH 0xa3a644 _ZN14CMultiFireTaskC2Ev
// MATCH 0xa3a6cc _ZN14CMultiFireTaskD2Ev
// MATCH 0xa3a7dc _ZN14CMultiFireTaskD0Ev
// MATCH 0xa3a800 _ZNK14CMultiFireTask5CloneEv
// MATCH 0xa3a860 _ZN14CMultiFireTaskC2ERKS_
// MATCH 0xa3ac44 _ZN14CMultiFireTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3ae3c _ZN14CMultiFireTask5ShootEP6CBloon5CVec2S2_j
// MATCH 0xa3b3e4 _ZN14CMultiFireTask6UpdateERKf
// MATCH 0xa3b4b8 _ZN14CMultiFireTask10NextTargetEv
// MATCH 0xa3b8a4 _ZN14CMultiFireTask9GetTargetEv
// MATCH 0x4fa7b4 _GLOBAL__sub_I_MultiFireTask.cpp
// MATCH 0xa3b8ac _ZNSt6__ndk16__treeIP6CBloonNS_4lessIS2_EENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0xa3b8f8 _ZNSt6__ndk16__treeIP6CBloonNS_4lessIS2_EENS_9allocatorIS2_EEE12__find_equalIS2_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_SA_EElEESD_RKT_
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "movement.h"

unsigned NextHitId();                        // 0xa3be8c
CVec2 FromAngle(float degrees, float length);  // 0xca6524

CMultiFireTask::CMultiFireTask()
    : arc(-1), angle(0), step(0), count(0), interval(-1), aims(true), retargets(false), sharesHits(false), time(0),
      target(0), muzzlesAim(false) {}

CMultiFireTask::~CMultiFireTask() {
  for (unsigned long i = 0, n = children.size(); i != n; ++i)
    if (children[i]) delete children[i];
}

CWeaponTask *CMultiFireTask::Clone() const {
  CMultiFireTask *t = new CMultiFireTask(*this);
  if (movement) t->movement = movement->Clone();
  return t;
}

void CMultiFireTask::Fire(CBloon *bloon, CVec2 at, CVec2 dir) {
  MoveTo(at);
  target = bloon;
  direction = dir;
  CWeapon *w = weapon;
  int slot = w ? w->slot : 0;
  float shots = modifiers.FireCount((w ? w->left.shots : 0) + count, slot);
  unsigned n = shots;
  if (w) w->left.shots = shots - n;
  if (n != count) {
    if (n > 1) step = count * step / (n - 1);
    count = n;
  }
  if (arc >= 0) {
    angle = arc * -0.5f;
    step = n ? arc / (n - 1) : 0;
  }
  if (movement) movement->Start(this, bloon, at, dir);
  systems->weapons->GetChildren(this, children, 0);
  if (sharesHits) {
    hitId = NextHitId();
    if (bloon && bloon->GetTypeFlag() < 0x1000) bloon->hitBy.Add(hitId);
  }
  if (target && target->popped) target = 0;
  bool all = interval <= 0;
  Shoot(bloon, at, dir, all ? count : 1);
}

void CMultiFireTask::Shoot(CBloon *bloon, CVec2 at, CVec2 dir, unsigned shots) {
  float base = 0;
  if (aims) base = dir.Angle();
  angle += ToDegrees(base);
  bool moab = sharesHits && target && target->GetTypeFlag() >= 0x1000;
  CWeapon *w = weapon;
  float keep = w ? w->left.pierce : 0;
  CVec2 from = at;
  for (unsigned i = 0; i < shots; ++i) {
    if (count == 0) return;
    if (w) weapon->left.pierce = keep;
    if (muzzles.size()) {
      int m = i % muzzles.size();
      CVec2 muzzle = muzzles[m];
      float a = muzzleAngles[m] + (base + 1.5707964f);
      float length = muzzle.Length();
      from = at + CVec2(length * Cos(a), length * Sin(a));
      if (bloon && muzzlesAim) {
        CVec2 d = bloon->GetPosition() - from;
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
      CVec2 d = bloon->GetPosition() - GetPosition();
      d.Normalise();
      angle = ToDegrees(d.Angle());
    }
    for (unsigned long c = 0, n = children.size(); c != n; ++c) {
      CWeaponTask *t = children[c]->Clone();
      SetUp(t);
      systems->tasks->Add(t);
      if (sharesHits && t->kind == kProjectileTask) {
        CProjectile *p = static_cast<CProjectile *>(t);
        p->hitId = hitId;
        if (moab) {
          int id = target->id;
          p->hitBloons.push_back(id);
        }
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

CBloon **CMultiFireTask::GetTarget() { return &target; }

CBloon *CMultiFireTask::NextTarget() {
  CBloonTargetingFilter filter = weapon->def->filter;
  for (std::set<CBloon *>::iterator i = targeted.begin(); i != targeted.end(); ++i)
    filter.Add(0, FilterRule(kFilterBloon, (unsigned long)*i, 1));
  systems->bloons->filter = &filter;
  CBloon *b = systems->bloons->FindClosest(
      GetPosition(), weapon->tower->modifiers.TargetRange(weapon->targetRange, weapon->slot));
  systems->bloons->filter = &systems->bloons->noFilter;
  return b;
}
