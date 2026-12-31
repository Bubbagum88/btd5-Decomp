// BTD5
// MATCH 0x70c120 __cxx_global_array_dtor
// MATCH 0x70c244 _GLOBAL__sub_I_Geometry.cpp
// MATCH 0x70c380 _Z12CirclesTouchRK4Vec2RKfS1_S3_
// MATCH 0x70c3b4 _Z10RayTouchesRK4Vec2S1_S1_RKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "vec2.h"

bool CirclesTouch(const Vec2 &a, const float &radiusA, const Vec2 &b, const float &radiusB) {
  float distance = (a - b).LengthSquared();
  float r = radiusA + radiusB;
  return distance <= r * r;
}

// The line from `from` to `from + step` and a circle.
bool RayTouches(const Vec2 &from, const Vec2 &step, const Vec2 &at, const float &radius) {
  Vec2 d = from - at;
  float a = step.LengthSquared();
  float b = 2 * step.Dot(d);
  float c = d.LengthSquared() - radius * radius;
  float root = b * b - 4 * a * c;
  if (root < 0) return false;
  root = Sqrt((double)root);
  float t1 = (-b + root) / (2 * a);
  float t2 = (-b - root) / (2 * a);
  if (t1 >= 0 || t1 * t2 < 0) return (t1 <= 1 || t2 >= 0) && t2 <= 1;
  return false;
}
