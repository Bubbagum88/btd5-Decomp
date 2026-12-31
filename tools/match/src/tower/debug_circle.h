// The circle that shows a range.
#pragma once
#include "tower.h"

class CDebugCircle : public CBasePositionableObject {
public:
  CDebugCircle(const Vec2 &at, const float &radius, const CColour &colour, const float &degrees);  // 0x6778c4
  void SetColour(const CColour &c) {
    colour = c;
    edge = c;
    changed = true;
  }
  void SetRadius(float r) {
    radius = r;
    changed = true;
    Build();
  }
  void Build();                       // 0x7779cc
  char padc8[0xc];
  float radius;                       // +0xd4
  unsigned colour, edge;              // +0xd8
  float degrees;                      // +0xe0
  bool changed;                       // +0xe4
};
