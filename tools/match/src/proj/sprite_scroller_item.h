// An entry of a scrolled list that is one thing with children, or a picture. CSpriteScrollerItem is in the binary, member names are ours.
#pragma once
#include "scroller_item.h"

// The rest of the list is in ../hud/dynamic_scroller.h of the tower thread.
class CDynamicScroller : public CBasePositionableObject {};

class CSpriteScrollerItem : public CBaseScrollerItem {
public:
  CSpriteScrollerItem(CBasePositionableObject *object);  // 0x8392e8
  virtual ~CSpriteScrollerItem();                  // 0x839344
  virtual void Draw(bool withChildren);            // 0x8393b4

private:
  CBasePositionableObject *object;                 // +0xe8, is deleted with this
  bool clips;                                      // +0xf0, at the edges of the list
  float edgeX, edgeY;                              // +0xf4, so much smaller than the list
};
