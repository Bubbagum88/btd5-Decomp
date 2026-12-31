#pragma once
#include "math_helper.h"

struct Vec2 {
  Vec2() : x(0), y(0) {}
  Vec2(const float &x_, const float &y_) : x(x_), y(y_) {}
  Vec2(const Vec2 &o) = default;
  Vec2 &operator=(const Vec2 &o) {
    x = o.x;
    y = o.y;
    return *this;
  }
  Vec2 operator+(const Vec2 &o) const { return Vec2(x + o.x, y + o.y); }
  Vec2 operator-(const Vec2 &o) const { return Vec2(x - o.x, y - o.y); }
  Vec2 operator*(const float &k) const { return Vec2(x * k, y * k); }
  Vec2 operator*(const Vec2 &o) const { return Vec2(x * o.x, y * o.y); }
  Vec2 operator/(float k) const { return Vec2(x / k, y / k); }
  Vec2 &operator+=(const Vec2 &o) {
    x += o.x;
    y += o.y;
    return *this;
  }
  float Dot(const Vec2 &o) const { return x * o.x + y * o.y; }
  float Length() const { return Sqrt(x * x + y * y); }
  void Normalise() {
    float length = Length();
    if (length != 0) {
      x /= length;
      y /= length;
    }
  }
  Vec2 Normalised() const {
    Vec2 v = *this;
    v.Normalise();
    return v;
  }
  bool operator!=(const Vec2 &o) const { return x != o.x || y != o.y; }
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
inline Vec2 operator*(const float &k, const Vec2 &v) { return Vec2(k * v.x, k * v.y); }

// The point of the line through `a` and `b` closest to `p`, between the two with `clamp`.
Vec2 ClosestOnLine(const Vec2 &a, const Vec2 &b, const Vec2 &p, bool clamp);
float ToAngle(Vec2 v);                        // 0x879dfc, degrees
Vec2 FromAngle(float degrees, float length);  // 0x879e34
float AngleBetween(Vec2 a, Vec2 b);           // 0x879e88, degrees
Vec2 Lerp(const Vec2 &from, const Vec2 &to, float part);  // 0x879b80
