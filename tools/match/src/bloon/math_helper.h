// Small math functions. They take references, like boost's and std's max.
#pragma once
#include <stdlib.h>

float Abs(const float &v);                                       // 0xc4c340
float Sqrt(const float &v);                                      // 0xc4c34c
float Sin(const float &radians);                                 // 0xc4c368
float Cos(const float &radians);                                 // 0xc4c370
float Atan(const float &v);                                      // 0xc4c378
float Ceil(const float &v);                                      // 0xc4c380
float Floor(const float &v);                                     // 0xc4c38c
float Clamp(const float &v, const float &low, const float &high);        // 0xc4c398
float RoundToInteger(const float &v);                                     // 0xc4c3b8
float Max(const float &a, const float &b);                       // 0xc4c3d8
double Abs(const double &v);                                     // 0xc4c3ec
float InverseSqrt(float v);                                      // 0xc4c3f8
double Pow(const double &v, const double &power);                // 0x821e2c
double Atan2(const double &y, const double &x);                  // 0xc4c42c
double Ceil(const double &v);                                    // 0xc4c438
double Floor(const double &v);                                   // 0xc4c444
double Clamp(const double &v, const double &low, const double &high);    // 0xc4c450
double RoundToInteger(const double &v);                                   // 0xc4c470
float ToRadians(const float &degrees);                           // 0xc4c49c
float ToDegrees(const float &radians);                           // 0xc4c4bc
float Mod(const float &v, const float &by);                      // 0xc4c4dc
float Lerp(const float &from, const float &to, const float &t);  // 0xc4c4e8
unsigned NextPowerOfTwo(unsigned v);                             // 0xc4c504
int Clamp(const int &v, const int &low, const int &high);        // 0xc4c530

// 0 to 1.
inline float RandomUnit() { return rand() / (float)RAND_MAX; }
