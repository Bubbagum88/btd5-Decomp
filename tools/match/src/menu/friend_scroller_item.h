// A friend in a list, that can be chosen. The class name is in the binary, member names are ours.
#pragma once
#include "../hud/scroller_item.h"
#include "../hud/sprite.h"
#include "../hud/text_object.h"
#include "social.h"

class CFriendScrollerItem : public CBaseScrollerItem {
public:
  CFriendScrollerItem(CBasePositionableObject *back, CSprite *icon, CSprite *picture, SPlayer player, CSprite *box, CSprite *mark,
                      CTextObject *name);
  virtual ~CFriendScrollerItem();
  virtual void Draw(bool withChildren);
  void OnTap(Vec2 at);

  SPlayer GetPlayer() const { return player; }
  void Toggle() { isChosen = !isChosen; }

  CBasePositionableObject *back;                   // +0xe8
  SPlayer player;                                  // +0xf0
  CSprite *icon, *picture;                         // +0x140, the first until the second is loaded
  CSprite *box, *mark;                             // +0x150
  CTextObject *name;                               // +0x160
  bool isChosen;                                   // +0x168
};
