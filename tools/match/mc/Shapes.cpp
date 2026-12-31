// Points, rectangles, lines and circles that touch.
// MATCH 0xb5bc34 _ZN15AABoundingBox2DC2ERK9PlaceRect
// MATCH 0xb5bebc _ZNK15AABoundingBox2D5MeetsERKS_
// MATCH 0xb72dd4 _ZN16BoundingCircle2DC2ERKfS1_S1_
// MATCH 0xb73250 _Z14BoxMeetsCircleRK15AABoundingBox2DRK16BoundingCircle2D
// MATCH 0xb73470 _Z15LineMeetsCircleRK5CVec2S1_bS1_RKfRNSt6__ndk16vectorIS_NS4_9allocatorIS_EEEE
// MATCH 0xb73640 _Z12CirclesTouchRK5CVec2RKfS1_S3_
// MATCH 0xb736a4 _Z10IsInCircleRK5CVec2RKfS1_
// MATCH 0xb736cc _Z8IsInRectRKfS0_RK9FloatRect
// MATCH 0xb73720 _Z8IsInRectRK5CVec2RK9FloatRect
// MATCH 0xb73774 _Z8IsInRectRK5CVec2RKfS3_S3_S3_
// MATCH 0xb737c0 _Z8IsInRectRK5CVec2S1_S1_
// MATCH 0xb73814 _Z8IsInRectRK5CVec2S1_S1_RKf
// MATCH 0xb5bdac _ZNK15AABoundingBox2D8MeetsRayERK4SRayRfR5CVec2
// MATCH 0xb5bd58 _ZNK15AABoundingBox2D8ContainsERK5CVec2
// MATCH 0xb5c09c _ZNK15AABoundingBox2D7GetKindEv
// MATCH 0xb5bc84 _ZN15AABoundingBox2D9GetScaledE5CVec2P21CBoundingGeometryBase
// MATCH 0xb5bf0c _ZNK15AABoundingBox2D10GetOutlineERNSt6__ndk16vectorI5CVec2NS0_9allocatorIS2_EEEE
// MATCH 0xb5c098 _ZN15AABoundingBox2DD0Ev
// MATCH 0xb5c094 _ZN21CBoundingGeometryBaseD2Ev
// MATCH 0xb73244 _ZN16BoundingCircle2DD0Ev
// MATCH 0xb72f08 _ZNK16BoundingCircle2D8MeetsRayERK4SRayRfR5CVec2
// MATCH 0xb72ee0 _ZNK16BoundingCircle2D8ContainsERK5CVec2
// MATCH 0xb73248 _ZNK16BoundingCircle2D7GetKindEv
// MATCH 0xb72e00 _ZN16BoundingCircle2D9GetScaledE5CVec2P21CBoundingGeometryBase
// MATCH 0xb73024 _ZNK16BoundingCircle2D10GetOutlineERNSt6__ndk16vectorI5CVec2NS0_9allocatorIS2_EEEE
// MATCH 0xb73120 _ZNSt6__ndk16vectorI5CVec2NS_9allocatorIS1_EEE7reserveEm
#include "map_mask.h"
#include "geometry.h"
#include "logger.h"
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

bool AABoundingBox2D::MeetsRay(const SRay &ray, float &along, CVec2 &normal) const {
  float perX = 1 / ray.direction.x, perY = 1 / ray.direction.y;
  float l = left, r = right, t = top, b = bottom;
  float farX = perX >= 0 ? r : l;
  float nearX = perX >= 0 ? l : r;
  float inX = perX * (nearX - ray.from.x);
  float outX = perX * (farX - ray.from.x);
  float nearY = perY >= 0 ? t : b;
  float farY = perY >= 0 ? b : t;
  float outY = perY * (farY - ray.from.y);
  float inY = perY * (nearY - ray.from.y);
  int sideIn = perX >= 0 ? 0 : 2, sideOut = perX >= 0 ? 2 : 0;
  int yIn = perY >= 0 ? 1 : 3, yOut = perY >= 0 ? 3 : 1;
  float in = inX > inY ? inX : inY;
  int hitSide = inX > inY ? sideIn : yIn;
  float out = outX < outY ? outX : outY;
  int backSide = outX < outY ? sideOut : yOut;
  if (in < out && out > 0.001) {
    if (in > 0.001) {
      along = in;
      normal.x = kNormalX[hitSide];
      normal.y = kNormalY[hitSide];
    } else {
      along = out;
      normal.x = kNormalX[backSide];
      normal.y = kNormalY[backSide];
    }
    return true;
  }
  return false;
}

bool AABoundingBox2D::Contains(const CVec2 &p) const { return p.x > left && p.x < right && p.y > top && p.y < bottom; }

// The original does the four products one by one, here they are one vector operation.
CBoundingGeometryBase *AABoundingBox2D::GetScaled(CVec2 scale, CBoundingGeometryBase *into) {
  if (!into) return new AABoundingBox2D(scale.x * left, scale.x * right, scale.y * top, scale.y * bottom);
  AABoundingBox2D *shape = dynamic_cast<AABoundingBox2D *>(into);
  if (shape) {
    shape->Set(scale.x * left, scale.x * right, scale.y * top, scale.y * bottom);
    return shape;
  }
  Logger::Get().Log("Math/CollisionDetection/BoundingGeometry/AABB/AABoundingBox.cpp",
                    "virtual CBoundingGeometryBase *AABoundingBox2D::GetScaled(CVec2, CBoundingGeometryBase *)", 94,
                    "You are passing the wrong geometry type.");
  return 0;
}

// Closed, so the first corner comes twice.
int AABoundingBox2D::GetOutline(std::vector<CVec2> &points) const {
  CVec2 a;
  a.x = left;
  a.y = top;
  points.push_back(std::move(a));
  CVec2 b;
  b.x = right;
  b.y = top;
  points.push_back(std::move(b));
  CVec2 c;
  c.x = right;
  c.y = bottom;
  points.push_back(std::move(c));
  CVec2 d;
  d.x = left;
  d.y = bottom;
  points.push_back(std::move(d));
  CVec2 e;
  e.x = left;
  e.y = top;
  points.push_back(std::move(e));
  return points.size();
}

bool AABoundingBox2D::Meets(const AABoundingBox2D &o) const {
  if (right > o.left && left < o.right && bottom > o.top && top < o.bottom) return true;
  return false;
}

BoundingCircle2D::BoundingCircle2D(const float &x_, const float &y_, const float &r) {
  x = x_;
  y = y_;
  radius = r;
}

int BoundingCircle2D::GetKind() const { return 2; }

bool BoundingCircle2D::MeetsRay(const SRay &ray, float &along, CVec2 &normal) const {
  CVec2 from(ray.from.x - x, ray.from.y - y);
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

bool BoundingCircle2D::Contains(const CVec2 &p) const { return (GetPosition() - p).LengthSquared() < radius * radius; }

// The mean of the two scales for the radius.
CBoundingGeometryBase *BoundingCircle2D::GetScaled(CVec2 scale, CBoundingGeometryBase *into) {
  if (!into) {
    return new BoundingCircle2D(0, x * scale.x, y * scale.y, radius * (scale.x + scale.y) * 0.5f);
  }
  BoundingCircle2D *shape = dynamic_cast<BoundingCircle2D *>(into);
  if (shape) {
    shape->Set(x * scale.x, y * scale.y, radius * (scale.x + scale.y) * 0.5f);
    return shape;
  }
  Logger::Get().Log("Math/CollisionDetection/BoundingGeometry/Circle/BoundingCircle.cpp",
                    "virtual CBoundingGeometryBase *BoundingCircle2D::GetScaled(CVec2, CBoundingGeometryBase *)", 67,
                    "You are passing the wrong geometry type.");
  return 0;
}

int BoundingCircle2D::GetOutline(std::vector<CVec2> &points) const {
  points.reserve(points.size() + 50);
  for (int i = 0; i < 50; ++i) {
    float angle = ToRadians(i / 49.0f * 360);
    points.push_back(GetPosition() + CVec2(cosf(angle), sinf(angle)) * radius);
  }
  return points.size();
}

bool BoxMeetsCircle(const AABoundingBox2D &box, const BoundingCircle2D &circle) {
  std::vector<CVec2> points;
  CVec2 at = circle.GetPosition();
  CVec2 a, b, c, d;
  a.x = box.GetLeft();
  a.y = box.GetTop();
  b.x = box.GetRight();
  b.y = box.GetTop();
  c.x = box.GetLeft();
  c.y = box.GetBottom();
  d.x = box.GetRight();
  d.y = box.GetBottom();
  float width = b.x - a.x, height = c.y - a.y;
  CVec2 centre(a.x + width * 0.5f, a.y + height * 0.5f);
  float least = width < height ? width : height;
  float most = width > height ? width : height;
  float away = (at - centre).Length();
  if (most * 0.5f + circle.radius < away) return false;
  if (least * 0.5f + circle.radius > away) return true;
  return LineMeetsCircle(a, b, true, at, circle.radius, points) || LineMeetsCircle(a, c, true, at, circle.radius, points) ||
         LineMeetsCircle(b, d, true, at, circle.radius, points) || LineMeetsCircle(c, d, true, at, circle.radius, points);
}

bool LineMeetsCircle(const CVec2 &a, const CVec2 &b, bool segment, const CVec2 &centre, const float &radius,
                     std::vector<CVec2> &points) {
  CVec2 step = b - a;
  CVec2 from = a - centre;
  float k = step.LengthSquared();
  float l = 2 * step.Dot(from);
  float m = from.LengthSquared() - radius * radius;
  float root = l * l - 4 * k * m;
  if (root < 0) return false;
  bool meets = false;
  float square = root;
  root = Sqrt(root);
  float t = (root - l) / (2 * k);
  if ((t >= 0 && t <= 1) || !segment) {
    points.push_back(step * t + a);
    meets = true;
  }
  if (square > 0) {
    t = (-l - root) / (2 * k);
    if ((t >= 0 && t <= 1) || !segment) {
      points.push_back(step * t + a);
      meets = true;
    }
  }
  return meets;
}

bool CirclesTouch(const CVec2 &a, const float &ra, const CVec2 &b, const float &rb) { return (b - a).Length() < ra + rb; }
bool IsInCircle(const CVec2 &p, const float &radius, const CVec2 &centre) {
  return (centre - p).LengthSquared() < radius * radius;
}

bool IsInRect(const float &x, const float &y, const FloatRect &r) {
  return x > r.left && x < r.right && y > r.top && y < r.bottom;
}
bool IsInRect(const CVec2 &p, const FloatRect &r) { return p.x > r.left && p.x < r.right && p.y > r.top && p.y < r.bottom; }
bool IsInRect(const CVec2 &p, const float &left, const float &right, const float &top, const float &bottom) {
  return p.x > left && p.x < right && p.y > top && p.y < bottom;
}
bool IsInRect(const CVec2 &p, const CVec2 &topLeft, const CVec2 &bottomRight) {
  return p.x > topLeft.x && p.x < bottomRight.x && p.y > topLeft.y && p.y < bottomRight.y;
}
bool IsInRect(const CVec2 &p, const CVec2 &centre, const CVec2 &size, const float &scale) {
  return p.x > centre.x - size.x * scale && p.x < centre.x + size.x * scale && p.y > centre.y - size.y * scale &&
         p.y < centre.y + size.y * scale;
}
