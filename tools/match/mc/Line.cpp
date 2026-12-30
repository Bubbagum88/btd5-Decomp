// Geometry of lines. Names are ours.
// MATCH 0xb73880 _Z13ClosestOnLineRK4Vec2S1_S1_b
#include "vec2.h"

Vec2 ClosestOnLine(const Vec2 &a, const Vec2 &b, const Vec2 &p, bool clamp) {
  Vec2 from = a;
  Vec2 off = p - from;
  Vec2 d = b - from;
  d.Normalise();
  float length = (b - a).Length();
  float t = off.Dot(d);
  if (clamp) {
    if (t < 0) return a;
    if (t > length) return b;
  }
  return from + d * t;
}
