#pragma once

struct Vec2 {
  Vec2() {}
  Vec2(float x_, float y_) : x(x_), y(y_) {}
  Vec2 operator+(const Vec2 &o) const { return Vec2(x + o.x, y + o.y); }
  Vec2 operator-(const Vec2 &o) const { return Vec2(x - o.x, y - o.y); }
  Vec2 operator*(float k) const { return Vec2(x * k, y * k); }
  float x, y;
};
