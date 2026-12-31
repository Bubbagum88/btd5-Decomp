#pragma once
#include "math_helper.h"

struct CVec2 {
  CVec2() : x(0), y(0) {}
  CVec2(float x_, float y_) : x(x_), y(y_) {}
  CVec2(const CVec2 &o) = default;
  CVec2 &operator=(const CVec2 &o) {
    x = o.x;
    y = o.y;
    return *this;
  }
  CVec2 operator+(const CVec2 &o) const { return CVec2(x + o.x, y + o.y); }
  CVec2 operator-(const CVec2 &o) const { return CVec2(x - o.x, y - o.y); }
  CVec2 operator*(const float &k) const { return CVec2(x * k, y * k); }
  CVec2 operator/(float k) const { return CVec2(x / k, y / k); }
  CVec2 &operator+=(const CVec2 &o) {
    x += o.x;
    y += o.y;
    return *this;
  }
  float Dot(const CVec2 &o) const { return x * o.x + y * o.y; }
  float Length() const { return Sqrt(x * x + y * y); }
  void Normalise() {
    float length = Length();
    if (length != 0) {
      x /= length;
      y /= length;
    }
  }
  CVec2 Normalised() const {
    CVec2 v = *this;
    v.Normalise();
    return v;
  }
  float LengthSquared() const { return x * x + y * y; }
  // 0 to 2 pi.
  float Angle() const {
    float a = Atan2(y, x);
    if (a < 0) a += 6.2831855f;
    return a;
  }
  void SetAngle(const float &radians) {
    float length = Length();
    x = length * Cos(radians);
    y = length * Sin(radians);
  }
  float x, y;
};
// To -pi to pi.
inline float WrapAngle(float a) {
  if (a > 3.1415927f) return Mod(a + 3.1415927f, 6.2831855f) - 3.1415927f;
  if (a < -3.1415927f) return Mod(a - 3.1415927f, 6.2831855f) + 3.1415927f;
  return a;
}
inline CVec2 operator*(const float &k, const CVec2 &v) { return CVec2(k * v.x, k * v.y); }

// The point of the line through `a` and `b` closest to `p`, between the two with `clamp`.
CVec2 ClosestOnLine(const CVec2 &a, const CVec2 &b, const CVec2 &p, bool clamp);  // 0xb73880
