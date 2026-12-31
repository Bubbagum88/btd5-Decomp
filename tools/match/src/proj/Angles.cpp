// BTD5
// MATCH 0x879b9c __cxx_global_array_dtor
// MATCH 0x879cc0 _GLOBAL__sub_I_Angles.cpp
// MATCH 0x879dfc _Z7ToAngle4Vec2
// MATCH 0x879e34 _Z9FromAngleff
// MATCH 0x879e88 _Z12AngleBetween4Vec2S_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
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
