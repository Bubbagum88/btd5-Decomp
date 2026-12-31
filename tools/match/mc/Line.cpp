// Geometry of lines. Names are ours.
// MATCH 0xb73880 _Z13ClosestOnLineRK5CVec2S1_S1_b
#include "vec2.h"

CVec2 ClosestOnLine(const CVec2 &a, const CVec2 &b, const CVec2 &p, bool clamp) {
  CVec2 from = a;
  CVec2 off = p - from;
  CVec2 d = b - from;
  d.Normalise();
  float length = (b - a).Length();
  float t = off.Dot(d);
  if (clamp) {
    if (t < 0) return a;
    if (t > length) return b;
  }
  return from + d * t;
}
