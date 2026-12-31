// A row of a leaderboard: a rank, a picture, a name and a score. The class name is in the binary, member names are ours.
#pragma once
#include "scroller_item.h"
#include "sprite.h"
#include "text_object.h"

class CLeaderboardScrollerItem : public CBaseScrollerItem {
public:
  CLeaderboardScrollerItem(CBasePositionableObject *back, CTextObject *rankText, CSprite *icon, CSprite *picture, CTextObject *name,
                           CTextObject *score, CSprite *medal, unsigned rank, bool isPlayer);  // 0x4e9da4
  virtual ~CLeaderboardScrollerItem();             // 0x4e9eb0
  virtual void Draw(bool withChildren);            // 0x4e9f38

  CBasePositionableObject *back;                   // +0xe8
  CSprite *icon, *picture;                         // +0xf0, the first until the second is loaded
  CSprite *medal;                                  // +0x100, of the first three
  CTextObject *rankText;                           // +0x108
  CTextObject *name, *score;                       // +0x110
  unsigned rank;                                   // +0x120
  bool isPlayer;                                   // +0x124
};
