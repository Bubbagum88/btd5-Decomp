// BTD5
// MATCH 0x777640 __cxx_global_array_dtor
// MATCH 0x777764 _GLOBAL__sub_I_DebugCircle.cpp
// MATCH 0x777964 _ZN12CDebugCircleD2Ev
// MATCH 0x777994 _ZN12CDebugCircleD0Ev
// MATCH 0x7779cc _ZN12CDebugCircle4MakeEv
// MATCH 0x777abc _ZN12CDebugCircle4MakeEf
// MATCH 0x777bb8 _ZN12CDebugCircle4DrawEb
// MATCH 0x7778c4 _ZN12CDebugCircleC2ERK4Vec2RKfRKjS4_
// A filled circle, or a slice of one.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "debug_shapes.h"
#include <math.h>

CDebugCircle::CDebugCircle(const Vec2 &at, const float &r, const unsigned &c, const float &d)
    : degrees(d), changed(true) {
  MoveTo(at);
  radius = r;
  colour = c;
  centreColour = c;
  kind = 5;
  count = 72;
  changed = true;
}

CDebugCircle::~CDebugCircle() { Release(); }

void CDebugCircle::Make() {
  Release();
  vertices = new Vertex[count];
  vertices[0].x = 0;
  vertices[0].y = 0;
  vertices[0].colour = centreColour;
  for (unsigned i = 1; i < count; ++i) {
    float a = ToRadians((float)i / (count - 2)) * degrees;
    vertices[i].x = radius * cosf(a);
    vertices[i].y = radius * sinf(a);
    vertices[i].colour = colour;
  }
}

void CDebugCircle::Make(float d) {
  Release();
  vertices = new Vertex[count];
  vertices[0].x = 0;
  vertices[0].y = 0;
  vertices[0].colour = centreColour;
  for (unsigned i = 0; i + 1 < count; ++i) {
    float a = ToRadians((float)i / (count - 2)) * d;
    vertices[i + 1].x = radius * cosf(a);
    vertices[i + 1].y = radius * sinf(a);
    vertices[i + 1].colour = colour;
  }
}

void CDebugCircle::Draw(bool withChildren) {
  if (visible) {
    if (changed) {
      changed = false;
      Make(degrees);
    }
    UpdateMatrix(false);
    if (IRenderBatch *batch = CRenderManager::Instance()->Get(this)) batch->Add(vertices, count, this);
    if (withChildren) CBasePositionableObject::DrawChildren();
  }
}
