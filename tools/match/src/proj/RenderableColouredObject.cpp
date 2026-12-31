// BTD5
// MATCH 0x3610b8 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x3610f0 _ZN23CBasePositionableObject6MoveToE4Vec3
// MATCH 0x361100 _ZN23CBasePositionableObject6MoveToE4Vec2
// MATCH 0x36110c _ZN23CBasePositionableObject6MoveToEff
// MATCH 0x361118 _ZN23CBasePositionableObject4SetXEf
// MATCH 0x361120 _ZN23CBasePositionableObject4SetYEf
// MATCH 0x361128 _ZN23CBasePositionableObject4SetZEf
// MATCH 0x361130 _ZN23CBasePositionableObject6MoveByE4Vec3
// MATCH 0x361150 _ZN23CBasePositionableObject6MoveByE4Vec2
// MATCH 0x361164 _ZN23CBasePositionableObject7MoveXByEf
// MATCH 0x361174 _ZN23CBasePositionableObject7MoveYByEf
// MATCH 0x361184 _ZN23CBasePositionableObject7MoveZByEf
// MATCH 0x361194 _ZN23CBasePositionableObject8SetScaleEff
// MATCH 0x3611a0 _ZN23CBasePositionableObject8SetScaleE4Vec2
// MATCH 0x3611ac _ZN23CBasePositionableObject9SetScaleXEf
// MATCH 0x3611b4 _ZN23CBasePositionableObject9SetScaleYEf
// MATCH 0x3611bc _ZN23CBasePositionableObject8SetAngleEf
// MATCH 0x361234 _ZNK23CBasePositionableObject12GetPosition3Ev
// MATCH 0x361240 _ZNK23CBasePositionableObject11GetPositionEv
// MATCH 0x361248 _ZNK23CBasePositionableObject4GetXEv
// MATCH 0x361250 _ZNK23CBasePositionableObject4GetYEv
// MATCH 0x361258 _ZNK23CBasePositionableObject4GetZEv
// MATCH 0x361260 _ZNK23CBasePositionableObject13GetScaledSizeEv
// MATCH 0x361274 _ZNK23CBasePositionableObject14GetScaledWidthEv
// MATCH 0x361284 _ZNK23CBasePositionableObject15GetScaledHeightEv
// MATCH 0x361294 _ZN23CBasePositionableObject14UpdateVerticesEv
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// NEAR  0x36f1ec _ZN25CRenderableColouredObject7HitTestE4Vec2f
// MATCH 0x36f1f4 _ZN25CRenderableColouredObject7SetSizeE4Vec2
// MATCH 0x36f228 _ZN25CRenderableColouredObject8SetWidthEf
// MATCH 0x36f25c _ZN25CRenderableColouredObject9SetHeightEf
// MATCH 0x36f290 _ZN25CRenderableColouredObject9SetAnchorEi
// MATCH 0x36f2ac _ZN25CRenderableColouredObject10SetAnchorYEi
// MATCH 0x36f2c8 _ZN25CRenderableColouredObject10SetAnchorsEii
// MATCH 0x36f2e4 _ZNK25CRenderableColouredObject7GetMinXEv
// MATCH 0x36f344 _ZNK25CRenderableColouredObject7GetMinYEv
// MATCH 0x36f3a4 _ZNK25CRenderableColouredObject7GetMaxXEv
// MATCH 0x36f404 _ZNK25CRenderableColouredObject7GetMaxYEv
// MATCH 0x36f464 _ZNK25CRenderableColouredObject10GetTopLeftEv
// MATCH 0x36f4c8 _ZNK25CRenderableColouredObject14GetBottomRightEv
// NEAR  0x36f620 _ZTv0_n56_N25CRenderableColouredObject7HitTestE4Vec2f
// MATCH 0x36f634 _ZTv0_n224_N25CRenderableColouredObject7SetSizeE4Vec2
// MATCH 0x36f66c _ZTv0_n232_N25CRenderableColouredObject8SetWidthEf
// MATCH 0x36f6a8 _ZTv0_n240_N25CRenderableColouredObject9SetHeightEf
// MATCH 0x36f6e4 _ZTv0_n248_N25CRenderableColouredObject9SetAnchorEi
// MATCH 0x36f70c _ZTv0_n256_N25CRenderableColouredObject10SetAnchorYEi
// MATCH 0x36f734 _ZTv0_n264_N25CRenderableColouredObject10SetAnchorsEii
// MATCH 0x82acb8 _GLOBAL__sub_I_RenderableColouredObject.cpp
// MATCH 0x82ae68 _ZN25CRenderableColouredObjectD2Ev
// MATCH 0x82aed4 _ZTv0_n24_N25CRenderableColouredObjectD1Ev
// MATCH 0x82af20 _ZN25CRenderableColouredObjectD0Ev
// MATCH 0x82af60 _ZTv0_n24_N25CRenderableColouredObjectD0Ev
// MATCH 0x82b10c _ZN25CRenderableColouredObject8SetVertsEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "assert_reporter.h"
#include "coloured_object.h"

CRenderableColouredObject::CRenderableColouredObject() : count(6), vertices(0) {
  vertices = new Vertex[count];
  kind = 1;
}

CRenderableColouredObject::~CRenderableColouredObject() {
  if (vertices) {
    delete[] vertices;
    vertices = 0;
  }
}

bool CRenderableColouredObject::HitTest(Vec2 at, Vec2) {
  float left = 1000, right = -1000, top = 1000, bottom = -1000;
  for (unsigned i = 0; i < count; i++) {
    float x = vertices[i].x, y = vertices[i].y;
    if (x > right) right = x;
    if (x < left) left = x;
    if (y > bottom) bottom = y;
    if (y < top) top = y;
  }
  return IsInRect(at, left + GetX(), right + GetX(), top + GetY(), bottom + GetY());
}

void CRenderableColouredObject::SetVerts() {
  switch (anchor) {
  case 0:
    offset.x = 0;
    vertices[0].x = -halfSize.x;
    vertices[4].x = -halfSize.x;
    vertices[5].x = -halfSize.x;
    break;
  case 1:
    offset.x = halfSize.x;
    vertices[0].x = 0;
    vertices[4].x = 0;
    vertices[5].x = 0;
    break;
  case 2:
    offset.x = -halfSize.x;
    vertices[0].x = -size.x;
    vertices[4].x = -size.x;
    vertices[5].x = -size.x;
    break;
  case 5:
    offset.x = anchorAt.x;
    vertices[0].x = anchorAt.x;
    vertices[4].x = anchorAt.x;
    vertices[5].x = anchorAt.x;
    break;
  default:
    NKAssertReporter::Instance().Report("Graphics/Objects/RenderableColouredObject.cpp", __PRETTY_FUNCTION__, 98,
                                        "Unhandled case in horizontal sprite alignment.");
  }
  vertices[1].x = vertices[0].x + size.x;
  vertices[2].x = vertices[4].x + size.x;
  vertices[3].x = vertices[5].x + size.x;
  switch (anchorY) {
  case 0:
    offset.y = 0;
    vertices[0].y = -halfSize.y;
    vertices[1].y = -halfSize.y;
    vertices[5].y = -halfSize.y;
    break;
  case 3:
    offset.y = halfSize.y;
    vertices[0].y = 0;
    vertices[1].y = 0;
    vertices[5].y = 0;
    break;
  case 4:
    offset.y = -halfSize.y;
    vertices[0].y = -size.y;
    vertices[1].y = -size.y;
    vertices[5].y = -size.y;
    break;
  case 5:
    offset.y = anchorAt.y;
    vertices[0].y = anchorAt.y;
    vertices[1].y = anchorAt.y;
    vertices[5].y = anchorAt.y;
    break;
  default:
    NKAssertReporter::Instance().Report("Graphics/Objects/RenderableColouredObject.cpp", __PRETTY_FUNCTION__, 137,
                                        "Unhandled case in vertical sprite alignment.");
  }
  vertices[2].y = vertices[0].y + size.y;
  vertices[3].y = vertices[1].y + size.y;
  vertices[4].y = vertices[5].y + size.y;
  changed = false;
}
