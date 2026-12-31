// A cubic Bezier curve with a table of 300 points.
#pragma once
#include <vector>
#include "vec2.h"

class CBezierCurve {
public:
  struct Point {
    Point() : length(0) {}
    Point(const Vec2 &p, const float &l) : position(p), length(l) {}
    Vec2 position;
    float length;
  };

  CBezierCurve();                                  // 0xb1c618
  CBezierCurve(const Vec2 &start, const Vec2 &control1, const Vec2 &control2, const Vec2 &end);  // 0xb1c634
  Vec2 GetPoint(float t);                          // 0xb1c664, t from 0 to 1
  float GetLength();                               // 0xb1c8e0
  void Rotate(float radians);                      // 0xb1c970
  void Scale(float k);                             // 0xb1cba0
  void Build();                                    // 0xb1c6f4

  Vec2 start, end;            // +0x0
  Vec2 control1, control2;    // +0x10
  std::vector<Point> points;  // +0x20
  bool changed;               // +0x38
};
