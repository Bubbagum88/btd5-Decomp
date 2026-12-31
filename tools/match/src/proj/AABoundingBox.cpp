// BTD5
// MATCH 0x74586c __cxx_global_array_dtor
// MATCH 0x745990 _GLOBAL__sub_I_AABoundingBox.cpp
// MATCH 0x745ae0 _ZN15AABoundingBox2DC2ERK9PlaceRect
// MATCH 0x745b2c _ZN15AABoundingBox2D9GetScaledE4Vec2P21CBoundingGeometryBase
// MATCH 0x745bf4 _ZNK15AABoundingBox2D8ContainsERK4Vec2
// NEAR  0x745c30 _ZNK15AABoundingBox2D8MeetsRayERK4SRayRfR4Vec2
// MATCH 0x745d38 _ZNK15AABoundingBox2D5MeetsERKS_
// MATCH 0x745d88 _ZNK15AABoundingBox2D10GetOutlineERNSt6__ndk16vectorI4Vec2NS0_9allocatorIS2_EEEE
// MATCH 0x746164 _ZN21CBoundingGeometryBaseD2Ev
// MATCH 0x746168 _ZN15AABoundingBox2DD0Ev
// MATCH 0x74616c _ZNK15AABoundingBox2D7GetKindEv
// MATCH 0x745b18 _ZN15AABoundingBox2D3SetEffff
// The rectangle that others can hit.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "geometry.h"
#include "assert_reporter.h"
#include <math.h>

AABoundingBox2D::AABoundingBox2D(const PlaceRect &r) {
  left = r.x;
  top = r.y;
  right = left + r.width;
  bottom = top + r.height;
}

int AABoundingBox2D::GetKind() const { return 0; }

// The sides: left, top, right, bottom.
static const float kNormalX[4] = {-1, 0, 1, 0};
static const float kNormalY[4] = {0, -1, 0, 1};

bool AABoundingBox2D::MeetsRay(const SRay &ray, float &along, Vec2 &normal) const {
  float perX = 1 / ray.direction.x;
  float inX, outX;
  int sideIn, sideOut;
  if (perX >= 0) {
    inX = perX * (left - ray.from.x);
    outX = perX * (right - ray.from.x);
    sideIn = 0;
    sideOut = 2;
  } else {
    inX = perX * (right - ray.from.x);
    outX = perX * (left - ray.from.x);
    sideIn = 2;
    sideOut = 0;
  }
  float perY = 1 / ray.direction.y;
  float inY, outY;
  int yIn, yOut;
  if (perY >= 0) {
    inY = perY * (top - ray.from.y);
    outY = perY * (bottom - ray.from.y);
    yIn = 1;
    yOut = 3;
  } else {
    inY = perY * (bottom - ray.from.y);
    outY = perY * (top - ray.from.y);
    yIn = 3;
    yOut = 1;
  }
  float in = inX > inY ? inX : inY;
  int hitSide = inX > inY ? sideIn : yIn;
  float out = outX < outY ? outX : outY;
  int backSide = outX < outY ? sideOut : yOut;
  if (in < out && out > 0.001) {
    if (in > 0.001) {
      along = in;
      normal = Vec2(kNormalX[hitSide], kNormalY[hitSide]);
    } else {
      along = out;
      normal = Vec2(kNormalX[backSide], kNormalY[backSide]);
    }
    return true;
  }
  return false;
}

bool AABoundingBox2D::Contains(const Vec2 &p) const { return p.x > left && p.x < right && p.y > top && p.y < bottom; }

// The original does the four products one by one, here they are one vector operation.
void AABoundingBox2D::Set(float l, float r, float t, float b) {
  left = l;
  right = r;
  top = t;
  bottom = b;
}

CBoundingGeometryBase *AABoundingBox2D::GetScaled(CVec2 scale, CBoundingGeometryBase *into) {
  if (!into) return new AABoundingBox2D(scale.x * left, scale.x * right, scale.y * top, scale.y * bottom);
  AABoundingBox2D *shape = dynamic_cast<AABoundingBox2D *>(into);
  if (shape) {
    shape->Set(scale.x * left, scale.x * right, scale.y * top, scale.y * bottom);
    return shape;
  }
  NKAssertReporter::Instance().Report("Math/CollisionDetection/BoundingGeometry/AABB/AABoundingBox.cpp",
                    "virtual CBoundingGeometryBase *AABoundingBox2D::GetScaled(CVec2, CBoundingGeometryBase *)", 94,
                    "You are passing the wrong geometry type.");
  return 0;
}

// Closed, so the first corner comes twice.
int AABoundingBox2D::GetOutline(std::vector<Vec2> &points) const {
  Vec2 a;
  a.x = left;
  a.y = top;
  points.push_back(std::move(a));
  Vec2 b;
  b.x = right;
  b.y = top;
  points.push_back(std::move(b));
  Vec2 c;
  c.x = right;
  c.y = bottom;
  points.push_back(std::move(c));
  Vec2 d;
  d.x = left;
  d.y = bottom;
  points.push_back(std::move(d));
  Vec2 e;
  e.x = left;
  e.y = top;
  points.push_back(std::move(e));
  return points.size();
}

bool AABoundingBox2D::Meets(const AABoundingBox2D &o) const {
  if (right > o.left && left < o.right && bottom > o.top && top < o.bottom) return true;
  return false;
}

