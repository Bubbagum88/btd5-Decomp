// BTD5
// MATCH 0x87986c __cxx_global_array_dtor
// MATCH 0x879990 _GLOBAL__sub_I_Colour.cpp
// MATCH 0x879acc _ZN4Vec49TransformERK6Matrix
// MATCH 0x879af4 _ZN7CColourC2Ev
// MATCH 0x879afc _ZN7CColourC2Ehhhh
// MATCH 0x879b1c _ZN7CColourC2Ej
// MATCH 0x879b24 _ZN7CColourC2ERKS_
// MATCH 0x879b30 _ZN7CColourC2ERK12SFloatColour
// MATCH 0x879b7c _ZN7CColourD2Ev
// MATCH 0x879b80 _Z4LerpRK4Vec2S1_f
// Colours and a few leftovers of the vector file.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "colour.h"
#include "matrix.h"

void Vec4::Transform(const Matrix &by) {
  const float *m = by.m;
  float a = x * m[0] + y * m[4] + z * m[8] + m[12];
  float b = x * m[1] + y * m[5] + z * m[9] + m[13];
  float c = x * m[2] + y * m[6] + z * m[10] + m[14];
  float d = x * m[3] + y * m[7] + z * m[11] + m[15];
  x = a;
  y = b;
  z = c;
  w = d;
}

CColour::CColour() { Value() = 0; }

CColour::CColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
  Value() = PackColour(r, g, b, a);
}

CColour::CColour(unsigned c) { Value() = c; }

CColour::CColour(const CColour &o) { Value() = o.Value(); }

CColour::CColour(const SFloatColour &c) {
  r = (unsigned char)(c.r * 255);
  g = (unsigned char)(c.g * 255);
  b = (unsigned char)(c.b * 255);
  a = (unsigned char)(c.a * 255);
}

CColour::~CColour() {}

Vec2 Lerp(const Vec2 &from, const Vec2 &to, float part) { return from + (to - from) * part; }
