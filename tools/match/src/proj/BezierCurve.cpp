// BTD5
// MATCH 0x704f20 _ZN12CBezierCurveC2Ev
// MATCH 0x704f3c _ZN12CBezierCurveC2ERK4Vec2S2_S2_S2_
// MATCH 0x704f6c _ZN12CBezierCurve8GetPointEf
// MATCH 0x704ff0 _ZN12CBezierCurve5BuildEv
// MATCH 0x705234 _ZN12CBezierCurve9GetLengthEv
// MATCH 0x7052b4 _ZN12CBezierCurve6RotateEf
// MATCH 0x7054c8 _ZN12CBezierCurve5ScaleEf
// MATCH 0x7059b0 _GLOBAL__sub_I_BezierCurve.cpp
// Order only: two instructions in GetPoint, three multiplications and the sum of squares in Build.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <math.h>
#include "bezier_curve.h"

const unsigned kPoints = 300;

CBezierCurve::CBezierCurve() : changed(true) {}
CBezierCurve::CBezierCurve(const Vec2 &s, const Vec2 &c1, const Vec2 &c2, const Vec2 &e)
    : start(s), end(e), control1(c1), control2(c2), changed(true) {}

Vec2 CBezierCurve::GetPoint(float t) {
  if (changed) Build();
  t = fminf(t, 1);
  t = fmaxf(t, 0);
  return points.at((size_t)(t * (unsigned)(points.size() - 1))).position;
}

// The length is wrong: it adds up how much the distance from (0, 0) changes. Nothing here uses it.
void CBezierCurve::Build() {
  points.clear();
  float length = 0;
  Vec2 last;
  for (unsigned i = 0; i < kPoints; ++i) {
    float t = i / (float)kPoints;
    float u = 1 - t;
    float u2 = u * u, t2 = t * t;
    float u3 = u * u2, t3 = t * t2;
    Vec2 p(start.x * u3 + control1.x * 3 * t * u2 + control2.x * 3 * t2 * u + end.x * t3,
           start.y * u3 + control1.y * 3 * t * u2 + control2.y * 3 * t2 * u + end.y * t3);
    length += Abs(p.Length() - last.Length());
    points.push_back(Point(p, length));
    last = p;
  }
  changed = false;
}

float CBezierCurve::GetLength() {
  if (changed) Build();
  float last = (unsigned)(points.size() - 1);
  return points.at((size_t)last).length - points.at((size_t)(last * 0)).length;
}

void CBezierCurve::Rotate(float radians) {
  start.SetAngle(start.Angle() + radians);
  control1.SetAngle(control1.Angle() + radians);
  control2.SetAngle(control2.Angle() + radians);
  end.SetAngle(end.Angle() + radians);
}

void CBezierCurve::Scale(float k) {
  start = start * k;
  control1 = control1 * k;
  control2 = control2 * k;
  end = end * k;
}
