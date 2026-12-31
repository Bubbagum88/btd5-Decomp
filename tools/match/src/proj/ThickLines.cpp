// BTD5
// MATCH 0x859720 __cxx_global_array_dtor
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
