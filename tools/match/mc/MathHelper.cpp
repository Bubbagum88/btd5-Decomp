// Small math functions.
// MATCH 0xc4c340 _Z3AbsRKf
// MATCH 0xc4c34c _Z4SqrtRKf
// MATCH 0xc4c368 _Z3SinRKf
// MATCH 0xc4c370 _Z3CosRKf
// MATCH 0xc4c378 _Z4AtanRKf
// MATCH 0xc4c380 _Z4CeilRKf
// MATCH 0xc4c38c _Z5FloorRKf
// MATCH 0xc4c398 _Z5ClampRKfS0_S0_
// MATCH 0xc4c3b8 _Z14RoundToIntegerRKf
// MATCH 0xc4c3d8 _Z3MaxRKfS0_
// MATCH 0xc4c3ec _Z3AbsRKd
// MATCH 0xc4c3f8 _Z11InverseSqrtf
// MATCH 0xc4c42c _Z5Atan2RKdS0_
// MATCH 0xc4c438 _Z4CeilRKd
// MATCH 0xc4c444 _Z5FloorRKd
// MATCH 0xc4c450 _Z5ClampRKdS0_S0_
// MATCH 0xc4c470 _Z14RoundToIntegerRKd
// MATCH 0xc4c49c _Z9ToRadiansRKf
// MATCH 0xc4c4bc _Z9ToDegreesRKf
// MATCH 0xc4c4dc _Z3ModRKfS0_
// MATCH 0xc4c4e8 _Z4LerpRKfS0_S0_
// MATCH 0xc4c504 _Z14NextPowerOfTwoj
// MATCH 0xc4c530 _Z5ClampRKiS0_S0_
#include <math.h>
#include "math_helper.h"

const float kPi = 3.1415927f;

float Abs(const float &v) { return fabsf(v); }
float Sqrt(const float &v) { return sqrtf(v); }
float Sin(const float &radians) { return sinf(radians); }
float Cos(const float &radians) { return cosf(radians); }
float Atan(const float &v) { return atanf(v); }
float Ceil(const float &v) { return ceilf(v); }
float Floor(const float &v) { return floorf(v); }
float Clamp(const float &v, const float &low, const float &high) {
  float t = v > low ? v : low;
  return t < high ? t : high;
}
float RoundToInteger(const float &v) {
  float down = floorf(v);
  if (v - down < 0.5f) return down;
  return ceilf(v);
}
float Max(const float &a, const float &b) { return a < b ? b : a; }
double Abs(const double &v) { return fabs(v); }
// One Newton step.
float InverseSqrt(float v) {
  float half = v * -0.5f;
  union {
    float f;
    int i;
  } u;
  u.f = v;
  u.i = 0x5f3759df - (u.i >> 1);
  return u.f * (u.f * (half * u.f) + 1.5f);
}
double Atan2(const double &y, const double &x) { return atan2(y, x); }
double Ceil(const double &v) { return ceil(v); }
double Floor(const double &v) { return floor(v); }
double Clamp(const double &v, const double &low, const double &high) {
  double t = v > low ? v : low;
  return t < high ? t : high;
}
double RoundToInteger(const double &v) { return v - (unsigned)v <= 0.5 ? floor(v) : ceil(v); }
float ToRadians(const float &degrees) { return degrees * kPi / 180; }
float ToDegrees(const float &radians) { return radians * 180 / kPi; }
float Mod(const float &v, const float &by) { return fmodf(v, by); }
float Lerp(const float &from, const float &to, const float &t) { return from + (to - from) * t; }
unsigned NextPowerOfTwo(unsigned v) {
  if (v == 0) return 1;
  --v;
  v |= v >> 1;
  v |= v >> 2;
  v |= v >> 4;
  v |= v >> 8;
  v |= v >> 16;
  return v + 1;
}
int Clamp(const int &v, const int &low, const int &high) {
  int t = v > low ? v : low;
  return t < high ? t : high;
}
