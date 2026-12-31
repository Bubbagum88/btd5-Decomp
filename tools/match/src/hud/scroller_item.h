// An entry of a list that the player scrolls. CBaseScrollerItem and IKeyboardInput are in the binary, member names are ours.
#pragma once
#include "positionable.h"

struct IKeyboardInput {
  IKeyboardInput() : key(0), hasKey(false) {}
  char key;                                        // that picks it, in either case
  bool hasKey;
};

class CBaseScrollerItem : public CBasePositionableObject, public IKeyboardInput {
public:
  CBaseScrollerItem();                             // 0x75fd04
  virtual ~CBaseScrollerItem();                    // 0x75fd44
  virtual void UpdateTouch(const float &dt, const Vec2 &at);  // 0x75fd60
  const float &GetOffset() const { return offset; }

protected:
  friend class CDynamicScroller;
  float pixels;                                    // +0xcc, from the middle of the list
  float offset;                                    // +0xd0, the same in entries
public:
  float GetOffset() const { return offset; }
  int index;                                       // +0xd4
protected:
  class CDynamicScroller *scroller;                // +0xd8
public:
  bool isShown;                                    // +0xe0, in the part of the list that is seen
  bool isTouched;                                  // +0xe1
  bool shrinks;                                    // +0xe2, while it is touched
  bool isShrunk;                                   // +0xe3
  float shrunkScale;                               // +0xe4
};
