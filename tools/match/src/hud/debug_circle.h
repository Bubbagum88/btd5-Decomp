// The circle that shows a range. CDebugCircle is in the binary, member names are ours.
#pragma once
#include "colour.h"
#include "positionable.h"

class CDebugCircle : public CBasePositionableObject {
public:
  CDebugCircle(const Vec2 &at, const float &radius, const CColour &colour, const float &degrees);  // 0x7778c4
  void SetColour(const CColour &c) {
    colour = c.colour.value;
    edge = c.colour.value;
    changed = true;
  }
  void SetEdge(unsigned c) { edge = c; }
  void SetDegrees(float d) {
    degrees = d;
    Build();
  }
  void SetRadius(float r) {
    radius = r;
    changed = true;
    Build();
  }
  void Build();                                    // 0x7779cc

  char padc8[0xc];
  float radius;                                    // +0xd4
  unsigned colour, edge;                           // +0xd8
  float degrees;                                   // +0xe0
  bool changed;                                    // +0xe4
};
