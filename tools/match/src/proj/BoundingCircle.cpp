// BTD5
// MATCH 0x746164 _ZN21CBoundingGeometryBaseD2Ev
// MATCH 0x75ff78 _GLOBAL__sub_I_BoundingCircle.cpp
// MATCH 0x7600b4 _ZN16BoundingCircle2DC2ERKfS1_S1_
// MATCH 0x7600dc _ZN16BoundingCircle2D9GetScaledE4Vec2P21CBoundingGeometryBase
// MATCH 0x7601a4 _ZNK16BoundingCircle2D8ContainsERK4Vec2
// MATCH 0x7601d4 _ZNK16BoundingCircle2D8MeetsRayERK4SRayRfR4Vec2
// MATCH 0x7602d8 _ZNK16BoundingCircle2D10GetOutlineERNSt6__ndk16vectorI4Vec2NS0_9allocatorIS2_EEEE
// MATCH 0x7604bc _ZN16BoundingCircle2DD0Ev
// MATCH 0x7604c0 _ZNK16BoundingCircle2D7GetKindEv
// The circle that others can hit.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "geometry.h"
#include "assert_reporter.h"
#include <math.h>

BoundingCircle2D::BoundingCircle2D(const float &x_, const float &y_, const float &r) {
  x = x_;
  y = y_;
  radius = r;
}

int BoundingCircle2D::GetKind() const { return 2; }

bool BoundingCircle2D::MeetsRay(const SRay &ray, float &along, Vec2 &normal) const {
  Vec2 from(ray.from.x - x, ray.from.y - y);
  float a = ray.direction.LengthSquared();
  float b = from.Dot(ray.direction);
  float c = from.LengthSquared() - radius * radius;
  float d = b * b - a * c;
  if (d < 0) return false;
  float root = d * InverseSqrt(d);
  float near = -b - root, far = root - b;
  if (near > 0.0001) {
    along = near;
    normal = (from + ray.direction * near) * (1 / radius);
    return true;
  }
  if (far > 0.0001) {
    along = far;
    normal = (from + ray.direction * far) * (1 / radius);
    return true;
  }
  return false;
}

bool BoundingCircle2D::Contains(const Vec2 &p) const { return (GetPosition() - p).LengthSquared() < radius * radius; }

// The mean of the two scales for the radius.
CBoundingGeometryBase *BoundingCircle2D::GetScaled(CVec2 scale, CBoundingGeometryBase *into) {
  if (!into) {
    BoundingCircle2D *shape = new BoundingCircle2D();
    shape->Set(x * scale.x, y * scale.y, radius * (scale.x + scale.y) * 0.5f);
    return shape;
  }
  BoundingCircle2D *shape = dynamic_cast<BoundingCircle2D *>(into);
  if (shape) {
    shape->Set(x * scale.x, y * scale.y, radius * (scale.x + scale.y) * 0.5f);
    return shape;
  }
  NKAssertReporter::Instance().Report("Math/CollisionDetection/BoundingGeometry/Circle/BoundingCircle.cpp",
                    "virtual CBoundingGeometryBase *BoundingCircle2D::GetScaled(CVec2, CBoundingGeometryBase *)", 67,
                    "You are passing the wrong geometry type.");
  return 0;
}

int BoundingCircle2D::GetOutline(std::vector<Vec2> &points) const {
  points.reserve(points.size() + 50);
  for (int i = 0; i < 50; ++i) {
    float angle = ToRadians(i / 49.0f * 360);
    points.push_back(GetPosition() + Vec2(cosf(angle), sinf(angle)) * radius);
  }
  return points.size();
}

