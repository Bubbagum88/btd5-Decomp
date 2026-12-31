// CObjectScrollerItem: an entry of a scrolled list that shows one object. The class name is in the binary, member names are ours.
#pragma once
#include "../hud/scroller_item.h"

class CObjectScrollerItem : public CBaseScrollerItem {
public:
  CObjectScrollerItem(CBasePositionableObject *object);  // 0x4fe570
  virtual ~CObjectScrollerItem();                  // 0x4fe5cc
  virtual void Draw(bool withChildren);            // 0x4fe648
  virtual void Update(const float &dt);            // 0x4fe644

  CBasePositionableObject *object;                 // +0xe8, deleted with the entry
  bool clips;                                      // +0xf0, draws only what is inside the list
  Vec2 margin;                                     // +0xf4, taken off the list's edges then
};
