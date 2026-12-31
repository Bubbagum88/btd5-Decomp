// MATCH 0xb1c618 _ZN12CBezierCurveC2Ev
// MATCH 0xb1c634 _ZN12CBezierCurveC2ERK5CVec2S2_S2_S2_
// Order only: two instructions in GetPoint, three multiplications and the sum of squares in Build.
// NEAR  0xb1c664 _ZN12CBezierCurve8GetPointEf
// NEAR  0xb1c6f4 _ZN12CBezierCurve5BuildEv
// MATCH 0xb1c8e0 _ZN12CBezierCurve9GetLengthEv
// MATCH 0xb1c970 _ZN12CBezierCurve6RotateEf
// MATCH 0xb1cba0 _ZN12CBezierCurve5ScaleEf
#include <math.h>
#include "bezier_curve.h"

const unsigned kPoints = 300;

CBezierCurve::CBezierCurve() : changed(true) {}
CBezierCurve::CBezierCurve(const CVec2 &s, const CVec2 &c1, const CVec2 &c2, const CVec2 &e)
    : start(s), end(e), control1(c1), control2(c2), changed(true) {}

CVec2 CBezierCurve::GetPoint(float t) {
  if (changed) Build();
  t = fminf(t, 1);
  t = fmaxf(t, 0);
  return points.at((unsigned)(t * (unsigned)(points.size() - 1))).position;
}

// The length is wrong: it adds up how much the distance from (0, 0) changes. Nothing here uses it.
void CBezierCurve::Build() {
  points.clear();
  float length = 0;
  CVec2 last;
  for (unsigned i = 0; i < kPoints; ++i) {
    float t = i / (float)(kPoints - 1);
    float u = 1 - t;
    CVec2 b = control1 * 3 * t * (u * u);
    CVec2 a = start * (u * u * u);
    CVec2 c = control2 * 3 * (t * t) * u;
    CVec2 d = end * (t * t * t);
    CVec2 p = a + b + c + d;
    length += Abs(p.Length() - last.Length());
    points.push_back(Point(p, length));
    last = p;
  }
  changed = false;
}

float CBezierCurve::GetLength() {
  if (changed) Build();
  float last = (unsigned)(points.size() - 1);
  return points.at((unsigned)last).length - points.at((unsigned)(last * 0)).length;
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
