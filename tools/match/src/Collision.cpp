// Collision helpers. Arguments by reference, from the disassembly.
// MATCH 0x70c380 _ZN9Collision12CircleCircleERK5CVec2RKfS2_S4_
#include "nk_min.h"

namespace Collision {
bool CircleCircle(const CVec2 &p1, const float &r1, const CVec2 &p2, const float &r2) {
  float dx = p1.x - p2.x;
  float dy = p1.y - p2.y;
  float rs = r1 + r2;
  return dx * dx + dy * dy <= rs * rs;
}
}
