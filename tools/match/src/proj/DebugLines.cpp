// BTD5
// MATCH 0x3610b8 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x3610bc _ZN23CBasePositionableObject7HitTestE4Vec2f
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
// MATCH 0x3611c4 _ZN23CBasePositionableObject7SetSizeE4Vec2
// MATCH 0x3611e4 _ZN23CBasePositionableObject8SetWidthEf
// MATCH 0x361200 _ZN23CBasePositionableObject9SetHeightEf
// MATCH 0x36121c _ZN23CBasePositionableObject9SetAnchorEi
// MATCH 0x361224 _ZN23CBasePositionableObject10SetAnchorYEi
// MATCH 0x36122c _ZN23CBasePositionableObject10SetAnchorsEii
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
