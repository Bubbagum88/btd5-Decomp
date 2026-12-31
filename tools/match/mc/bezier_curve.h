// A cubic Bezier curve with a table of 300 points.
#pragma once
#include <vector>
#include "vec2.h"

class CBezierCurve {
public:
  struct Point {
    Point() : length(0) {}
    Point(const CVec2 &p, const float &l) : position(p), length(l) {}
    CVec2 position;
    float length;
  };

  CBezierCurve();                                  // 0xb1c618
  CBezierCurve(const CVec2 &start, const CVec2 &control1, const CVec2 &control2, const CVec2 &end);  // 0xb1c634
  CVec2 GetPoint(float t);                          // 0xb1c664, t from 0 to 1
  float GetLength();                               // 0xb1c8e0
  void Rotate(float radians);                      // 0xb1c970
  void Scale(float k);                             // 0xb1cba0
  void Build();                                    // 0xb1c6f4

  CVec2 start, end;            // +0x0
  CVec2 control1, control2;    // +0x10
  std::vector<Point> points;  // +0x20
  bool changed;               // +0x38
};
