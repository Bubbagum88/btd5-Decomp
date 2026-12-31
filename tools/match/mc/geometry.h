// Shapes that touch. The class names are in the binary, the others are ours.
#pragma once
#include "vec2.h"

struct PlaceRect {
  PlaceRect(float x_, float y_, float w, float h) : x(x_), y(y_), width(w), height(h) {}
  float x, y, width, height;
};
class AABoundingBox2D {
public:
  ~AABoundingBox2D() {}
  AABoundingBox2D(const PlaceRect &r);             // 0xb5bc34
  bool Meets(const AABoundingBox2D &o) const;      // 0xb5bebc
private:
  float unknown0[6];
};
class BoundingCircle2D {
public:
  ~BoundingCircle2D() {}
  BoundingCircle2D(const float &x, const float &y, const float &radius);  // 0xb72dd4
private:
  float unknown0[6];
};
bool BoxMeetsCircle(const AABoundingBox2D &box, const BoundingCircle2D &circle);  // 0xb73250
bool CirclesTouch(const Vec2 &a, const float &ra, const Vec2 &b, const float &rb);  // 0xb73640
bool IsInCircle(const Vec2 &p, const float &radius, const Vec2 &centre);  // 0xb736a4
