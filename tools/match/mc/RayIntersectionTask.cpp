// Hits what is on a line from the tower.
// MATCH 0xa3f1e8 _ZN20CRayIntersectionTaskC2Ev
// MATCH 0xa3f218 _ZN20CRayIntersectionTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3f6d4 _ZN20CRayIntersectionTask6UpdateERKf
// MATCH 0xa3f6dc _ZN20CRayIntersectionTaskD0Ev
// MATCH 0xa3f700 _ZNK20CRayIntersectionTask5CloneEv
// MATCH 0xa3f6d8 _ZN20CRayIntersectionTask4DrawEv
// MATCH 0x50c084 _GLOBAL__sub_I_RayIntersectionTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"

CRayIntersectionTask::CRayIntersectionTask() {}

// Does the line from `from` to `to` cross the circle, or is it inside?
static inline bool Crosses(const CVec2 &from, const CVec2 &to, const CVec2 &centre, float radius) {
  CVec2 f = from - centre;
  CVec2 d = to - from;
  float a = d.Dot(d);
  float b = 2 * d.Dot(f);
  float c = f.Dot(f) - radius * radius;
  float root = b * b - 4 * a * c;
  if (root < 0) return false;
  root = Sqrt(root);
  float t1 = (-b + root) / (2 * a);
  float t2 = (-b - root) / (2 * a);
  if (t1 * t2 < 0) return true;
  if (t1 >= 0 && t1 <= 1) return true;
  if (t2 >= 0 && t2 <= 1) return true;
  return false;
}

void CRayIntersectionTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  CBloonManager *manager = systems->bloons;
  std::vector<CBloon *> bloons;
  manager->GetBloonsInRange(at, weapon->GetTargetRange(), bloons);
  std::vector<CBloon *> hit;
  for (size_t i = 0; i < bloons.size(); ++i) {
    CBloon *b = bloons[i];
    float size;
    if (b->GetTypeFlag() >= 0x1000)
      size = b->GetBottomRight().y - b->GetTopLeft().y - 20;
    else
      size = b->GetBottomRight().y - b->GetTopLeft().y - 3;
    if (!b->IsHidden() && !b->IsUnderBridge()) {
      float r = weapon->GetTargetRange();
      CVec2 end(at.x + direction.x * r, at.y + direction.y * r);
      if (Crosses(at, end, b->GetPosition(), size)) hit.push_back(b);
    }
  }

  CWeaponFactory *factory = systems->weapons;
  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    CWeaponTask *child = *i;
    for (size_t j = 0; j < hit.size(); ++j) {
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
