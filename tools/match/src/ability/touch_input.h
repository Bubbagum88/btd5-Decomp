// Fingers on the screen. Names are ours.
#pragma once
#include "vec2.h"

class CTouchInput {
public:
  bool IsState(int finger, int state) const;       // 0xbcae20
  void Clear();                                    // 0x7af008, not traced
  Vec2 GetPosition(int finger, int when) const;    // 0xbcae3c
  Vec2 GetPosition(int finger) const { return GetPosition(finger, IsState(finger, 2) ? 1 : 2); }
};
