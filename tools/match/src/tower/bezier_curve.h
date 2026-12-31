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

  CBezierCurve();
  CBezierCurve(const Vec2 &start, const Vec2 &control1, const Vec2 &control2, const Vec2 &end);
  Vec2 GetPoint(float t);                          // 0x704f6c, t from 0 to 1
  float GetLength();                               // 0x705234
  void Rotate(float radians);                      // 0x7052b4
  void Scale(float k);                             // 0x7054c8
  void Build();                                    // 0x704ff0

  Vec2 start, end;            // +0x0
  Vec2 control1, control2;    // +0x10
  std::vector<Point> points;  // +0x20
  bool changed;               // +0x38
};
