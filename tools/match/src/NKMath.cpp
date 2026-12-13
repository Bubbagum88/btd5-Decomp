// Small math helpers (names from manual.csv; argument passing from the disassembly).
// MATCH 0x821dcc _ZN4Math10ClampFloatERKfS1_S1_
// MATCH 0x821dec _Z11RoundHalfUpRKf
// MATCH 0x879dfc _Z14DegreesFromDirff
#include "nk_min.h"
extern "C" float floorf(float);
extern "C" float ceilf(float);
extern "C" float atan2f(float, float);

namespace Math {
float ClampFloat(const float &v, const float &lo, const float &hi) {
  float r = v > lo ? v : lo;
  return r < hi ? r : hi;
}
}

float RoundHalfUp(const float &v) {
  float f = floorf(v);
  return (v - f < 0.5f) ? f : ceilf(v);
}

// Mangled name unknown; the real one may differ (e.g. a CVec2 parameter).
float DegreesFromDir(float x, float y) {
  return atan2f(y, x) * 180.0f / 3.14159265f;
}
