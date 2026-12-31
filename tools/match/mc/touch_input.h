// Fingers on the screen. Names are ours.
#pragma once
#include "vec2.h"

class CTouchInput {
public:
  bool IsState(int finger, int state) const;       // 0xbcae20
  void Reset();                                    // 0xbcac30
  bool HasPointer() const;                         // 0xbcb8c0, a guess
  bool IsKey(int key, int state) const;            // 0xbcae90
  CVec2 GetPosition(int finger, int when) const;    // 0xbcae3c
  CVec2 GetPosition(int finger) const { return GetPosition(finger, IsState(finger, 2) ? 1 : 2); }
};
