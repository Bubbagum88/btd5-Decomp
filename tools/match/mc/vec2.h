#pragma once
#include "math_helper.h"

struct Vec2 {
  Vec2() : x(0), y(0) {}
  Vec2(float x_, float y_) : x(x_), y(y_) {}
  Vec2(const Vec2 &o) = default;
  Vec2 &operator=(const Vec2 &o) {
    x = o.x;
    y = o.y;
    return *this;
  }
  Vec2 operator+(const Vec2 &o) const { return Vec2(x + o.x, y + o.y); }
  Vec2 operator-(const Vec2 &o) const { return Vec2(x - o.x, y - o.y); }
  Vec2 operator*(const float &k) const { return Vec2(x * k, y * k); }
  float Dot(const Vec2 &o) const { return x * o.x + y * o.y; }
  float Length() const { return Sqrt(x * x + y * y); }
  void Normalise() {
    float length = Length();
    if (length != 0) {
      x /= length;
      y /= length;
    }
  }
  void SetAngle(const float &radians) {
    float length = Length();
    x = length * Cos(radians);
    y = length * Sin(radians);
  }
  float x, y;
};
