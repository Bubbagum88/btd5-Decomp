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
// MATCH 0x36cb44 _ZN24CRenderableTextureObject7HitTestE4Vec2f
// MATCH 0x36cb4c _ZN24CRenderableTextureObject7SetSizeE4Vec2
// MATCH 0x36cb74 _ZN24CRenderableTextureObject8SetWidthEf
// MATCH 0x36cb98 _ZN24CRenderableTextureObject9SetHeightEf
// MATCH 0x36cbbc _ZN24CRenderableTextureObject9SetAnchorEi
// MATCH 0x36cbcc _ZN24CRenderableTextureObject10SetAnchorYEi
// MATCH 0x36cbdc _ZN24CRenderableTextureObject10SetAnchorsEii
// MATCH 0x36cbec _ZNK24CRenderableTextureObject7GetMinXEv
// MATCH 0x36cc34 _ZNK24CRenderableTextureObject7GetMinYEv
// MATCH 0x36cc7c _ZNK24CRenderableTextureObject7GetMaxXEv
// MATCH 0x36ccc4 _ZNK24CRenderableTextureObject7GetMaxYEv
// MATCH 0x36cd0c _ZNK24CRenderableTextureObject10GetTopLeftEv
// MATCH 0x36cd58 _ZNK24CRenderableTextureObject14GetBottomRightEv
// MATCH 0x36cda4 _ZN24CRenderableTextureObject9SetShaderEm
// MATCH 0x36cdac _ZN24CRenderableTextureObject10SetTextureEP8CTexture
// MATCH 0x859844 _GLOBAL__sub_I_ThickLines.cpp
// MATCH 0x8599a4 _ZN11CThickLinesC2ERK4Vec2RKj
// MATCH 0x859a40 _ZN11CThickLines4MakeEv
// MATCH 0x859b78 _ZN11CThickLinesD2Ev
// MATCH 0x859bb8 _ZN11CThickLinesD0Ev
// MATCH 0x859c00 _ZN11CThickLines8AddPointERK4Vec2RKf
// MATCH 0x859d28 _ZN11CThickLines5ClearEv
// MATCH 0x859d34 _ZN11CThickLines9SetColourERKj
// NEAR  0x859d68 _ZN11CThickLines8AddJointEffRjRKNS_6SPointES3_
// NEAR  0x85a340 _ZN11CThickLines8AddPieceEfRjRKNS_6SPointES3_
// A thick line through points: a rectangle for each piece and one that fills each bend.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "thick_lines.h"
#include "math_helper.h"

CThickLines::CThickLines(const Vec2 &at, const unsigned &c) : endLeft(0, 0), endRight(0, 0), info(0) {
  MoveTo(at);
  count = points.size();
  colour = c;
  Make();
  kind = 0;
}

void CThickLines::Make() {
  Release();
  unsigned n = points.size();
  count = n;
  if (n) {
    count = (points.size() - 1) * 6 + (points.size() - 2) * 6;
    vertices = new TextureVertex[count];
    unsigned made = 0;
    for (unsigned i = 0; i < n - 1; ++i) {
      if (i == 0) {
        AddPiece(ToAngle(points[1].at - points[0].at), made, points[0], points[1]);
      } else {
        float after = ToAngle(points[i + 1].at - points[i].at);
        float before = ToAngle(points[i].at - points[i - 1].at);
        AddJoint(before, after, made, points[i], points[i]);
        AddPiece(after, made, points[i], points[i + 1]);
      }
    }
  }
}

CThickLines::~CThickLines() { Release(); }

void CThickLines::AddPoint(const Vec2 &at, const float &halfWidth) {
  points.push_back(SPoint(at, colour, halfWidth));
}

void CThickLines::Clear() {
  points.clear();
  Make();
}

void CThickLines::SetColour(const unsigned &c) {
  for (unsigned i = 0; i < count; ++i) vertices[i].colour.value = c;
}

void CThickLines::AddJoint(float before, float after, unsigned &n, const SPoint &from, const SPoint &to) {
  Vec2 fromLeft = from.at + FromAngle(before + 90, from.halfWidth);
  Vec2 fromRight = from.at + FromAngle(before - 90, from.halfWidth);
  Vec2 toLeft = to.at + FromAngle(after + 90, to.halfWidth);
  Vec2 toRight = to.at + FromAngle(after - 90, to.halfWidth);
  if (after < 0) {
    toRight += FromAngle(angle, Sin(after * 3.1415927f / 180) / (to.halfWidth * 2));
  } else if (after > 0) {
    toLeft += FromAngle(angle, Sin(after * 3.1415927f / 180) / (to.halfWidth * 2));
  }
  AddVertex(fromLeft, from.colour, n);
  AddVertex(fromRight, from.colour, n);
  AddVertex(toRight, to.colour, n);
  AddVertex(toRight, to.colour, n);
  AddVertex(toLeft, to.colour, n);
  AddVertex(fromLeft, from.colour, n);
}

void CThickLines::AddPiece(float turn, unsigned &n, const SPoint &from, const SPoint &to) {
  float along = ToAngle(to.at - from.at);
  Vec2 fromLeft = from.at + FromAngle(along + 90, from.halfWidth);
  Vec2 fromRight = from.at + FromAngle(along - 90, from.halfWidth);
  Vec2 toLeft = to.at + FromAngle(along + 90, to.halfWidth);
  Vec2 toRight = to.at + FromAngle(along - 90, to.halfWidth);
  if (turn < 0) {
    toRight += FromAngle(along, Sin(turn * 3.1415927f / 180) / (to.halfWidth * 2));
  } else if (turn > 0) {
    toLeft += FromAngle(along, Sin(turn * 3.1415927f / 180) / (to.halfWidth * 2));
  }
  endLeft = toLeft;
  endRight = toRight;
  AddVertex(fromLeft, from.colour, n);
  AddVertex(fromRight, from.colour, n);
  AddVertex(toRight, to.colour, n);
  AddVertex(toRight, to.colour, n);
  AddVertex(toLeft, to.colour, n);
  AddVertex(fromLeft, from.colour, n);
}
