// MATCH 0xca64ec _Z7ToAngle5CVec2
// MATCH 0xca6524 _Z9FromAngleff
// MATCH 0xca657c _Z12AngleBetween5CVec2S_
#include <math.h>
#include "vec2.h"

// In degrees.
float ToAngle(CVec2 v) { return atan2f(v.y, v.x) * 180.0f / 3.1415927f; }
CVec2 FromAngle(float angle, float length) {
  float r = angle / 180.0f * 3.1415927f;
  return CVec2(cosf(r) * length, sinf(r) * length);
}
float AngleBetween(CVec2 a, CVec2 b) {
  a.Normalise();
  b.Normalise();
  return acosf(Clamp(a.Dot(b), -1.0f, 1.0f)) * 180.0f / 3.1415927f;
}
