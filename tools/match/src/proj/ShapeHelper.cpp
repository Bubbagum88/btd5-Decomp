// BTD5
// MATCH 0x760b48 __cxx_global_array_dtor
// MATCH 0x760c6c _GLOBAL__sub_I_ShapeHelper.cpp
// NEAR  0x760da8 _Z14BoxMeetsCircleRK15AABoundingBox2DRK16BoundingCircle2D
// NEAR  0x760f40 _Z15LineMeetsCircleRK4Vec2S1_bS1_RKfRNSt6__ndk16vectorIS_NS4_9allocatorIS_EEEE
// MATCH 0x76122c _Z14CirclesOverlapRK4Vec2RKfS1_S3_
// MATCH 0x761284 _Z10IsInCircleRK4Vec2RKfS1_
// MATCH 0x7612b4 _Z8IsInRectRKfS0_RK9FloatRect
// MATCH 0x7612f0 _Z8IsInRectRK4Vec2RK9FloatRect
// MATCH 0x76132c _Z8IsInRectRK4Vec2RKfS3_S3_S3_
// MATCH 0x76136c _Z8IsInRectRK4Vec2S1_S1_
// MATCH 0x7613ac _Z8IsInRectRK4Vec2S1_S1_RKf
// MATCH 0x761400 _Z13ClosestOnLineRK4Vec2S1_S1_b
// Points, rectangles, lines and circles that touch.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "geometry.h"
#include "assert_reporter.h"
#include <math.h>

bool BoxMeetsCircle(const AABoundingBox2D &box, const BoundingCircle2D &circle) {
  std::vector<Vec2> points;
  Vec2 at = circle.GetPosition();
  Vec2 a, b, c, d;
  a.x = box.GetLeft();
  a.y = box.GetTop();
  b.x = box.GetRight();
  b.y = box.GetTop();
  c.x = box.GetLeft();
  c.y = box.GetBottom();
  d.x = box.GetRight();
  d.y = box.GetBottom();
  float width = b.x - a.x, height = c.y - a.y;
  float halfWidth = width * 0.5f, halfHeight = height * 0.5f;
  Vec2 centre(a.x + halfWidth, a.y + halfHeight);
  float least = width < height ? width : height;
  float away = (at - centre).Length();
  float most = width > height ? width : height;
  most = most * 0.5f;
  if (most + circle.radius < away) return false;
  least = least * 0.5f;
  if (least + circle.radius > away) return true;
  return LineMeetsCircle(a, b, true, at, circle.radius, points) || LineMeetsCircle(a, c, true, at, circle.radius, points) ||
         LineMeetsCircle(b, d, true, at, circle.radius, points) || LineMeetsCircle(c, d, true, at, circle.radius, points);
}

bool LineMeetsCircle(const Vec2 &a, const Vec2 &b, bool segment, const Vec2 &centre, const float &radius,
                     std::vector<Vec2> &points) {
  Vec2 step = b - a;
  Vec2 from = a - centre;
  float k = step.LengthSquared();
  float l = 2 * from.Dot(step);
  float m = from.LengthSquared() - radius * radius;
  float root = l * l - 4 * k * m;
  if (root < 0) return false;
  bool meets = false;
  float square = root;
  root = Sqrt(root);
  float t = (root - l) / (2 * k);
  if ((t >= 0 && t <= 1) || !segment) {
    Vec2 p = step * t + a;
    points.push_back(p);
    meets = true;
  }
  if (square > 0) {
    t = (-l - root) / (2 * k);
    if ((t >= 0 && t <= 1) || !segment) {
      Vec2 p = step * t + a;
      points.push_back(p);
      meets = true;
    }
  }
  return meets;
}

bool CirclesOverlap(const Vec2 &a, const float &ra, const Vec2 &b, const float &rb) { return (b - a).Length() < ra + rb; }
bool IsInCircle(const Vec2 &p, const float &radius, const Vec2 &centre) {
  return (centre - p).LengthSquared() < radius * radius;
}

bool IsInRect(const float &x, const float &y, const FloatRect &r) {
  return x > r.left && x < r.right && y > r.top && y < r.bottom;
}
bool IsInRect(const Vec2 &p, const FloatRect &r) { return p.x > r.left && p.x < r.right && p.y > r.top && p.y < r.bottom; }
bool IsInRect(const Vec2 &p, const float &left, const float &right, const float &top, const float &bottom) {
  return p.x > left && p.x < right && p.y > top && p.y < bottom;
}
bool IsInRect(const Vec2 &p, const Vec2 &topLeft, const Vec2 &bottomRight) {
  return p.x > topLeft.x && p.x < bottomRight.x && p.y > topLeft.y && p.y < bottomRight.y;
}
bool IsInRect(const Vec2 &p, const Vec2 &centre, const Vec2 &size, const float &scale) {
  return p.x > centre.x - size.x * scale && p.x < centre.x + size.x * scale && p.y > centre.y - size.y * scale &&
         p.y < centre.y + size.y * scale;
}
Vec2 ClosestOnLine(const Vec2 &a, const Vec2 &b, const Vec2 &p, bool clamp) {
  Vec2 from = a;
  Vec2 off = p - from;
  Vec2 d = b - from;
  d.Normalise();
  float length = (b - a).Length();
  float t = d.Dot(off);
  if (clamp) {
    if (t < 0) return a;
    if (t > length) return b;
  }
  return from + d * t;
}
