// BTD5
// MATCH 0x777ce4 __cxx_global_array_dtor
// MATCH 0x777e08 _GLOBAL__sub_I_DebugLines.cpp
// MATCH 0x777f68 _ZN11CDebugLinesC2ERK4Vec2RKj
// MATCH 0x778018 _ZN11CDebugLinesD2Ev
// MATCH 0x778058 _ZN11CDebugLinesD0Ev
// MATCH 0x7780a0 _ZN11CDebugLines8AddPointERK4Vec2
// MATCH 0x7781c8 _ZN11CDebugLines8AddPointERK4Vec2RKj
// MATCH 0x7782f0 _ZN11CDebugLines5ClearEv
// MATCH 0x778304 _ZN11CDebugLines4DrawEb
// Lines between points.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "debug_shapes.h"

CDebugLines::CDebugLines(const Vec2 &at, const unsigned &c) : unknownd4(2), changed(true) {
  MoveTo(at);
  count = points.size();
  colour = c;
}

CDebugLines::~CDebugLines() { Release(); }

void CDebugLines::AddPoint(const Vec2 &at) {
  points.push_back(Vertex(at, colour));
  changed = true;
}

void CDebugLines::AddPoint(const Vec2 &at, const unsigned &c) {
  points.push_back(Vertex(at, c));
  changed = true;
}

void CDebugLines::Clear() {
  points.clear();
  changed = true;
}

void CDebugLines::Draw(bool withChildren) {
  if (visible) {
    if (changed) {
      Release();
      count = points.size();
      if (count) {
        vertices = new Vertex[count];
        for (size_t i = 0; i < count; ++i) {
          vertices[i].x = points[i].x;
          vertices[i].y = points[i].y;
          vertices[i].colour = points[i].colour;
        }
        changed = false;
      }
    }
    if (vertices) {
      UpdateMatrix(false);
      if (IRenderBatch *batch = CRenderManager::Instance()->Get(this)) batch->Add(vertices, count, this);
      if (withChildren) CBasePositionableObject::DrawChildren();
    }
  }
}
