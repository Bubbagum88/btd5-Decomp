// A friend in a list, that can be chosen. The class name is in the binary, the other names are ours.
// MATCH 0x4e8854 _GLOBAL__sub_I_FriendScrollerItem.cpp
// MATCH 0x4e8ad4 _ZN19CFriendScrollerItemC2EP23CBasePositionableObjectP7CSpriteS3_7SPlayerS3_S3_P11CTextObject
// MATCH 0x4e8c5c _ZN7SPlayerD2Ev
// MATCH 0x4e8cb0 _ZN19CFriendScrollerItemD2Ev
// MATCH 0x4e8d48 _ZN19CFriendScrollerItemD0Ev
// MATCH 0x4e8d60 _ZN19CFriendScrollerItem4DrawEb
// MATCH 0x4e8e48 _ZN19CFriendScrollerItem5OnTapE4Vec2
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../hud/geometry.h"
#include "../hud/systems.h"
#include "friend_scroller_item.h"

namespace Collision {
bool PointInAABB(const Vec2 &p, const FloatRect &r);  // 0x7612f0
}

CFriendScrollerItem::CFriendScrollerItem(CBasePositionableObject *b, CSprite *i, CSprite *p, SPlayer pl, CSprite *bx, CSprite *m,
                                         CTextObject *n)
    : back(b), player(pl), icon(i), picture(p), box(bx), mark(m), name(n), isChosen(false) {
  if (back) back->SetParent(this);
  box->SetParent(back);
  mark->SetParent(box);
  icon->SetParent(back);
  if (picture) picture->SetParent(back);
  name->SetParent(back);
}

CFriendScrollerItem::~CFriendScrollerItem() { DeleteChildren(); }

void CFriendScrollerItem::Draw(bool withChildren) {
  UpdateMatrix(false);
  back->Draw(false);
  if (picture && picture->texture) {
    bool loaded = picture->texture->state == 3;
    picture->visible = loaded;
    icon->visible = !loaded;
    icon->Draw(true);
    picture->Draw(true);
  } else {
    icon->visible = true;
    icon->Draw(false);
  }
  name->Draw(false);
  box->Draw(false);
  if (isChosen) mark->Draw(false);
}

void CFriendScrollerItem::OnTap(Vec2 at) {
  Vec2 from = box->GetScreenPosition() - box->halfSize;
  Vec2 to = from + box->GetScaledSize();
  if (Collision::PointInAABB(at, FloatRect(from.x, to.x, from.y, to.y))) Toggle();
}
