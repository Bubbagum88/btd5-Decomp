// CBaseScrollerItem: an entry of a list that the player scrolls. It gets a bit smaller while it is touched.
// MATCH 0x75f7c0 _GLOBAL__sub_I_BaseScrollerItem.cpp
// MATCH 0x75fd04 _ZN17CBaseScrollerItemC2Ev
// MATCH 0x75fd44 _ZN17CBaseScrollerItemD2Ev
// MATCH 0x75fd48 _ZN17CBaseScrollerItemD0Ev
// MATCH 0x75fd60 _ZN17CBaseScrollerItem11UpdateTouchEPvRK4Vec2
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "scroller_item.h"

CBaseScrollerItem::CBaseScrollerItem()
    : unknowncc(0), unknownd0(0), unknownd4(-1), unknownd8(0), unknowne0(true), isTouched(false), shrinks(false),
      isShrunk(false), shrunkScale(0.95f) {}

CBaseScrollerItem::~CBaseScrollerItem() {}

void CBaseScrollerItem::UpdateTouch(void *unknown, const Vec2 &at) {
  Vec2 middle = GetMatrix() * Vec2(0, 0);
  float width = halfSize.x * scale.x;
  float height = halfSize.y * scale.y;
  if (isShrunk) {
    width /= shrunkScale;
    height /= shrunkScale;
  }
  Vec2 size(width, height);
  Vec2 bottomRight = middle + size;
  Vec2 topLeft = middle - size;
  if (IsBetween(at.x, topLeft.x, bottomRight.x) && IsBetween(at.y, topLeft.y, bottomRight.y)) {
    isTouched = true;
    if (shrinks && !isShrunk) {
      isShrunk = true;
      SetScale(scale * shrunkScale);
    }
  } else {
    isTouched = false;
    if (shrinks && isShrunk) {
      isShrunk = false;
      SetScale(scale / shrunkScale);
    }
  }
}
