// CLeaderboardScrollerItem: a row of a leaderboard.
// MATCH 0x4e9b24 _GLOBAL__sub_I_LeaderboardScrollerItem.cpp
// MATCH 0x4e9da4 _ZN24CLeaderboardScrollerItemC2EP23CBasePositionableObjectP11CTextObjectP7CSpriteS5_S3_S3_S5_jb
// MATCH 0x4e9eb0 _ZN24CLeaderboardScrollerItemD2Ev
// MATCH 0x4e9ef0 _ZN24CLeaderboardScrollerItemD0Ev
// MATCH 0x4e9f38 _ZN24CLeaderboardScrollerItem4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "leaderboard_scroller_item.h"
#include "renderable.h"

CLeaderboardScrollerItem::CLeaderboardScrollerItem(CBasePositionableObject *b, CTextObject *r, CSprite *i, CSprite *p, CTextObject *n,
                                                   CTextObject *s, CSprite *m, unsigned rank_, bool isPlayer_)
    : back(b), icon(i), picture(p), medal(m), rankText(r), name(n), score(s), rank(rank_), isPlayer(isPlayer_) {
  if (back) back->SetParent(this);
  if (icon) icon->SetParent(back);
  if (picture) picture->SetParent(back);
  if (medal) medal->SetParent(back);
  if (rankText) rankText->SetParent(back);
  if (name) name->SetParent(back);
  if (score) score->SetParent(back);
}

CLeaderboardScrollerItem::~CLeaderboardScrollerItem() { DeleteChildren(); }

void CLeaderboardScrollerItem::Draw(bool withChildren) {
  UpdateMatrix(false);
  if (!isShown) return;
  Vec3 at = parent->GetTotalPosition();
  Vec2 size = parent->GetScaledSize();
  SetScissor(at.x - size.x * 0.5f, at.y - size.y * 0.5f, size.x, size.y);
  bool loaded = false;
  if (picture && picture->texture) {
    loaded = picture->texture->state == 3;
    picture->visible = loaded;
  }
  icon->visible = !loaded;
  back->Draw(false);
  icon->Draw(true);
  if (picture) picture->Draw(true);
  if (medal) medal->Draw(true);
  if (rankText) rankText->Draw(true);
  if (name) name->Draw(true);
  if (score) score->Draw(true);
  ClearScissor();
}
