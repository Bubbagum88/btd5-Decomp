// CObjectScrollerItem: see object_scroller_item.h.
// MATCH 0x4fe02c _GLOBAL__sub_I_ObjectScrollerItem.cpp
// MATCH 0x4fe570 _ZN19CObjectScrollerItemC2EP23CBasePositionableObject
// MATCH 0x4fe5cc _ZN19CObjectScrollerItemD2Ev
// MATCH 0x4fe604 _ZN19CObjectScrollerItemD0Ev
// MATCH 0x4fe644 _ZN19CObjectScrollerItem6UpdateERKf
// MATCH 0x4fe648 _ZN19CObjectScrollerItem4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/renderable.h"
#include "object_scroller_item.h"

CObjectScrollerItem::CObjectScrollerItem(CBasePositionableObject *o) : object(o), clips(false), margin(0, 0) {
  if (o) AddChild(o);
}

CObjectScrollerItem::~CObjectScrollerItem() {
  if (object) {
    delete object;
    object = 0;
  }
}

void CObjectScrollerItem::Update(const float &dt) {}

void CObjectScrollerItem::Draw(bool withChildren) {
  UpdateMatrix(false);
  if (isShown && object) {
    if (clips) {
      Vec3 at = scroller->GetTotalPosition();
      SetScissor(at.x - scroller->halfSize.x + margin.x, margin.x + (at.y - scroller->halfSize.y),
                 scroller->GetScaledWidth() - margin.x * 2, scroller->GetScaledHeight() - margin.y * 2);
    }
    if (object) object->Draw(withChildren);
    if (clips) ClearScissor();
  }
}
