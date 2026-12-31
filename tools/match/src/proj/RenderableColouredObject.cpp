// BTD5
// MATCH 0x82ab94 __cxx_global_array_dtor
// MATCH 0x82acb8 _GLOBAL__sub_I_RenderableColouredObject.cpp
// MATCH 0x82ae68 _ZN25CRenderableColouredObjectD2Ev
// MATCH 0x82aed4 _ZTv0_n24_N25CRenderableColouredObjectD1Ev
// MATCH 0x82af20 _ZN25CRenderableColouredObjectD0Ev
// MATCH 0x82af60 _ZTv0_n24_N25CRenderableColouredObjectD0Ev
// MATCH 0x82b10c _ZN25CRenderableColouredObject8SetVertsEv
// MATCH 0x82ae18 _ZN25CRenderableColouredObjectC2Ev
// MATCH 0x82afb4 _ZN25CRenderableColouredObject7HitTestE4Vec2S0_
// MATCH 0x82ae9c _ZN25CRenderableColouredObjectD1Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "assert_reporter.h"
#include "coloured_object.h"

CRenderableColouredObject::CRenderableColouredObject() : vertices(0) {
  count = 6;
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
  float top = 1000, right = -1000, bottom = -1000, left = 1000;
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
