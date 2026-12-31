// BTD5
// MATCH 0x4d3564 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x8388d0 __cxx_global_array_dtor
// MATCH 0x8389f4 __cxx_global_array_dtor.25
// MATCH 0x838b18 __cxx_global_array_dtor.45
// An entry of a scrolled list.
// MATCH 0x838da4 _GLOBAL__sub_I_SpriteScrollerItem.cpp
// MATCH 0x8392e8 _ZN19CSpriteScrollerItemC2EP23CBasePositionableObject
// MATCH 0x839344 _ZN19CSpriteScrollerItemD2Ev
// MATCH 0x839378 _ZN19CSpriteScrollerItemD0Ev
// MATCH 0x8393b4 _ZN19CSpriteScrollerItem4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "render_system.h"
#include "sprite_scroller_item.h"

CSpriteScrollerItem::CSpriteScrollerItem(CBasePositionableObject *o) : object(o), clips(false), edgeX(0), edgeY(0) {
  if (object) object->SetParent(this);
}

CSpriteScrollerItem::~CSpriteScrollerItem() {
  if (object) delete object;
}

void CSpriteScrollerItem::Draw(bool withChildren) {
  UpdateMatrix(false);
  if (!isShown || !object) return;
  if (clips) {
    Vec3 centre = scroller->GetTotalPosition();
    Vec2 at = Vec2(edgeX, edgeX) + (Vec2(centre.x, centre.y) - scroller->halfSize * scroller->scale);
    float x = at.x, y = at.y;
    float width = scroller->GetScaledWidth() - edgeX * 2.0f;
    float height = scroller->GetScaledHeight() - edgeY * 2.0f;
    PushScissor(x, y, width, height);
  }
  object->Draw(withChildren);
  if (clips) PopScissor();
}
