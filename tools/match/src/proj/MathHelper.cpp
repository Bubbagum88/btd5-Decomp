// BTD5
// MATCH 0x8215f8 _GLOBAL__sub_I_MathHelper.cpp
// MATCH 0x821d74 _Z3AbsRKf
// MATCH 0x821d80 _Z4SqrtRKf
// MATCH 0x821d8c _Z3SinRKf
// MATCH 0x821da0 _Z3CosRKf
// MATCH 0x821db4 _Z4CeilRKf
// MATCH 0x821dc0 _Z5FloorRKf
// MATCH 0x821dcc _Z5ClampRKfS0_S0_
// MATCH 0x821dec _Z14RoundToIntegerRKf
// MATCH 0x821e0c _Z3MaxRKfS0_
// MATCH 0x821e20 _Z3AbsRKd
// MATCH 0x821e2c _Z3PowRKdS0_
// MATCH 0x821e44 _Z4SqrtRKd
// MATCH 0x821e50 _Z11InverseSqrtf
// MATCH 0x821e80 _Z5Atan2RKdS0_
// MATCH 0x821e98 _Z5FloorRKd
// MATCH 0x821ea4 _Z5ClampRKdS0_S0_
// MATCH 0x821ec4 _Z14RoundToIntegerRKd
// MATCH 0x821eec _Z9ToRadiansRKf
// MATCH 0x821f10 _Z9ToDegreesRKf
// MATCH 0x821f34 _Z3ModRKfS0_
// MATCH 0x821f4c _Z4LerpRKfS0_S0_
// MATCH 0x821f64 _Z14NextPowerOfTwoj
// MATCH 0x821f90 _Z5ClampRKiS0_S0_
// Small math functions.
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include <math.h>
#include "math_helper.h"

const float kPi = 3.1415927f;

float Abs(const float &v) { return fabsf(v); }
float Sqrt(const float &v) { return sqrtf(v); }
float Sin(const float &radians) { return sinf(radians); }
float Cos(const float &radians) { return cosf(radians); }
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
double Pow(const double &v, const double &to) { return pow(v, to); }
double Sqrt(const double &v) { return sqrt(v); }
// One Newton step.
float InverseSqrt(float v) {
  union {
    float f;
    int i;
  } u;
  float half = 0.5f * v;
  u.f = v;
  u.i = 0x5f3759df - (u.i >> 1);
  return u.f * (1.5f - half * u.f * u.f);
}
double Atan2(const double &y, const double &x) { return atan2(y, x); }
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
