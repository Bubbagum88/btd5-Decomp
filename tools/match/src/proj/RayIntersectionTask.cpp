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
// MATCH 0x5600cc _ZN11CWeaponTask12SetDirectionE4Vec2
// MATCH 0x5600d0 _ZNK11CWeaponTask12GetDirectionEv
// MATCH 0x5600dc _ZN11CWeaponTask7SetTimeEf
// MATCH 0x5600e0 _ZN11CWeaponTask6FinishEv
// MATCH 0x5600ec _ZN11CWeaponTask6ArriveEv
// MATCH 0x5600f0 _ZN11CWeaponTask9GetTargetEv
// MATCH 0x57d0b0 _GLOBAL__sub_I_RayIntersectionTask.cpp
// MATCH 0x57d5f4 _ZN20CRayIntersectionTaskC2EP14CWeaponFactory
// MATCH 0x57d614 _ZN20CRayIntersectionTask4FireEP6CBloon4Vec2S2_
// MATCH 0x57db28 _ZN20CRayIntersectionTask6UpdateERKf
// MATCH 0x57db2c _ZN20CRayIntersectionTask4DrawEv
// MATCH 0x57db30 _ZN20CRayIntersectionTaskD0Ev
// MATCH 0x57db48 _ZNK20CRayIntersectionTask5CloneEv
// Hits what is on a line from the tower.
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "math_helper.h"
#include "task.h"

class CRayIntersectionTask : public CWeaponTask {
public:
  CRayIntersectionTask(CWeaponFactory *w);
  virtual ~CRayIntersectionTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Draw();
};

CRayIntersectionTask::CRayIntersectionTask(CWeaponFactory *w) : CWeaponTask(w) {}

// Does the line from `from` to `to` cross the circle, or is it inside?
static inline bool Crosses(const Vec2 &from, const Vec2 &to, const Vec2 &centre, float radius) {
  Vec2 f = from - centre;
  Vec2 d = to - from;
  float a = d.Dot(d);
  float b = 2 * f.Dot(d);
  float c = f.Dot(f) - radius * radius;
  float root = b * b - 4 * a * c;
  if (root < 0) return false;
  root = Sqrt((double)root);
  float t1 = (-b + root) / (2 * a);
  float t2 = (-b - root) / (2 * a);
  if (t1 * t2 < 0) return true;
  if (t1 >= 0 && t1 <= 1) return true;
  if (t2 >= 0 && t2 <= 1) return true;
  return false;
}

void CRayIntersectionTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CBloonManager *manager = systems->bloons;
  std::vector<CBloon *> bloons;
  manager->GetBloonsInRange(at, weapon->GetTargetRange(), bloons);
  std::vector<CBloon *> hit;
  for (size_t i = 0; i < bloons.size(); ++i) {
    CBloon *b = bloons[i];
    float size;
    if (b->GetTypeFlag() >= 0x2000)
      size = b->GetBottomRight().y - b->GetTopLeft().y - 20;
    else
      size = b->GetBottomRight().y - b->GetTopLeft().y - 3;
    if (!b->IsHidden()) {
      if (Crosses(at, at + direction * weapon->GetTargetRange(), b->GetPosition(), size)) hit.push_back(b);
    }
  }

  CWeaponFactory *factory = weapons;
  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    CWeaponTask *child = *i;
    for (size_t j = 0; hit.size() > j; ++j) {
      CWeaponTask *t = child->Clone();
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(hit[j], at, direction);
    }
    delete child;
  }
  Finish();
}

void CRayIntersectionTask::Update(const float &dt) {}
void CRayIntersectionTask::Draw() {}

CWeaponTask *CRayIntersectionTask::Clone() const { return new CRayIntersectionTask(*this); }
