// Small math functions. They take references, like boost's and std's max. Names are ours.
#pragma once
#include <stdlib.h>

float Abs(const float &v);                                       // 0x821d74
float Sqrt(const float &v);                                      // 0x821d80
float Sin(const float &radians);                                 // 0x821d8c
float Cos(const float &radians);                                 // 0x821da0
float Ceil(const float &v);                                      // 0x821db4
float Floor(const float &v);                                     // 0x821dc0
float Clamp(const float &v, const float &low, const float &high);        // 0x821dcc
float RoundToInteger(const float &v);                                     // 0x821dec
float Max(const float &a, const float &b);                       // 0x821e0c
double Abs(const double &v);                                     // 0x821e20
double Pow(const double &v, const double &to);                   // 0x821e2c
double Sqrt(const double &v);                                    // 0x821e44
float InverseSqrt(float v);                                      // 0x821e50
double Atan2(const double &y, const double &x);                  // 0x821e80
double Floor(const double &v);                                   // 0x821e98
double Clamp(const double &v, const double &low, const double &high);    // 0x821ea4
double RoundToInteger(const double &v);                                   // 0x821ec4
float ToRadians(const float &degrees);                           // 0x821eec
float ToDegrees(const float &radians);                           // 0x821f10
float Mod(const float &v, const float &by);                      // 0x821f34
float Lerp(const float &from, const float &to, const float &t);  // 0x821f4c
// Whether the number is between the two, in either order. The reference matters for the order of the operands.
inline bool IsBetween(const float &v, float a, float b) {
  float low = a < b ? a : b;
  float high = a > b ? a : b;
  return v > low && v <= high;
}
