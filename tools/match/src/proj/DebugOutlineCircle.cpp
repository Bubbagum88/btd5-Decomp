// BTD5
// MATCH 0x7784d0 __cxx_global_array_dtor
// MATCH 0x7785f4 _GLOBAL__sub_I_DebugOutlineCircle.cpp
// MATCH 0x7787dc _ZN19CDebugOutlineCircle4MakeEv
// MATCH 0x7788c0 _ZN19CDebugOutlineCircleD2Ev
// MATCH 0x7788f0 _ZN19CDebugOutlineCircleD0Ev
// MATCH 0x778928 _ZN19CDebugOutlineCircle4DrawEb
// MATCH 0x778754 _ZN19CDebugOutlineCircleC2ERK4Vec2RKfRKj
// The outline of a circle.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "debug_shapes.h"
#include <math.h>

CDebugOutlineCircle::CDebugOutlineCircle(const Vec2 &at, const float &r, const unsigned &c) {
  MoveTo(at);
  radius = r;
  count = 20;
  colour = c;
  kind = 3;
  Make();
}

void CDebugOutlineCircle::Make() {
  Release();
  vertices = new Vertex[count];
  for (unsigned i = 0; i < count; ++i) {
    float a = ToRadians((float)i / (count - 1)) * 360;
    vertices[i].x = radius * cosf(a);
    vertices[i].y = radius * sinf(a);
    vertices[i].colour = colour;
  }
}

CDebugOutlineCircle::~CDebugOutlineCircle() { Release(); }

void CDebugOutlineCircle::Draw(bool withChildren) {
  UpdateMatrix(false);
  if (IRenderBatch *batch = CRenderManager::Instance()->Get(this)) batch->Add(vertices, count, this);
  if (withChildren) CBasePositionableObject::DrawChildren();
}
