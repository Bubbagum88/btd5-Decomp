// BTD5
// MATCH 0x57cbdc __cxx_global_array_dtor
// MATCH 0x57cd00 __cxx_global_array_dtor.23
// MATCH 0x57ce24 __cxx_global_array_dtor.45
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
