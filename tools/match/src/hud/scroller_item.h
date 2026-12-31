// An entry of a list that the player scrolls. CBaseScrollerItem and IKeyboardInput are in the binary, member names are ours.
#pragma once
#include "positionable.h"

struct IKeyboardInput {
  IKeyboardInput() : unknown0(false), unknown1(false) {}
  bool unknown0, unknown1;
};

class CBaseScrollerItem : public CBasePositionableObject, public IKeyboardInput {
public:
  CBaseScrollerItem();                             // 0x75fd04
  virtual ~CBaseScrollerItem();                    // 0x75fd44
  virtual void UpdateTouch(void *unknown, const Vec2 &at);  // 0x75fd60

protected:
  int unknowncc, unknownd0, unknownd4;             // +0xcc
  void *unknownd8;
public:
  bool unknowne0;
  bool isTouched;                                  // +0xe1
  bool shrinks;                                    // +0xe2, while it is touched
  bool isShrunk;                                   // +0xe3
  float shrunkScale;                               // +0xe4
};
