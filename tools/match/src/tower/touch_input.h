// Fingers on the screen. Names are ours.
#pragma once
#include "vec2.h"

class CTouchInput {
public:
  bool HasMouse() const;                           // 0x7afd58
  bool IsState(int finger, int state) const;       // 0xbcae20
  Vec2 GetPosition(int finger, int when) const;    // 0xbcae3c
  Vec2 GetPosition(int finger) const { return GetPosition(finger, IsState(finger, 2) ? 1 : 2); }
};
