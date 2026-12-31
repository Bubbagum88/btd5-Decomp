// MATCH 0xb1ce28 _Z12CirclesTouchRK5CVec2RKfS1_S3_
// MATCH 0xb1ce58 _Z10RayTouchesRK5CVec2S1_S1_RKf
#include "vec2.h"

bool CirclesTouch(const CVec2 &a, const float &radiusA, const CVec2 &b, const float &radiusB) {
  float distance = (a - b).LengthSquared();
  float r = radiusA + radiusB;
  return distance <= r * r;
}

// The line from `from` to `from + step` and a circle.
bool RayTouches(const CVec2 &from, const CVec2 &step, const CVec2 &at, const float &radius) {
  CVec2 d = from - at;
  float a = step.LengthSquared();
  float b = 2 * d.Dot(step);
  float c = d.LengthSquared() - radius * radius;
  float root = b * b - 4 * a * c;
  if (root < 0) return false;
  root = Sqrt(root);
  float t1 = (-b + root) / (2 * a);
  float t2 = (-b - root) / (2 * a);
  if (t1 >= 0 || t1 * t2 < 0) return (t1 <= 1 || t2 >= 0) && t2 <= 1;
  return false;
}
