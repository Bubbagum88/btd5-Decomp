// MATCH 0xca64ec _Z7ToAngle4Vec2
// MATCH 0xca6524 _Z9FromAngleff
// MATCH 0xca657c _Z12AngleBetween4Vec2S_
#include <math.h>
#include "vec2.h"

// In degrees.
float ToAngle(Vec2 v) { return atan2f(v.y, v.x) * 180.0f / 3.1415927f; }
Vec2 FromAngle(float angle, float length) {
  float r = angle / 180.0f * 3.1415927f;
  return Vec2(cosf(r) * length, sinf(r) * length);
}
float AngleBetween(Vec2 a, Vec2 b) {
  a.Normalise();
  b.Normalise();
  return acosf(Clamp(a.Dot(b), -1.0f, 1.0f)) * 180.0f / 3.1415927f;
}
