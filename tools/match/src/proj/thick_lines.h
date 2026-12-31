// A thick line through points, plain or with a texture. Class name is in the binary, member names are ours.
#pragma once
#include "renderable.h"

class CThickLines : public CRenderableTextureObject {
public:
  CThickLines(const Vec2 &at, const unsigned &colour);        // 0x8599a4
  virtual ~CThickLines();                                     // 0x859b78
  void Make();                                                // 0x859a40
  void AddPoint(const Vec2 &at, const float &halfWidth);      // 0x859c00
  void Clear();                                               // 0x859d28
  void SetColour(const unsigned &c);                          // 0x859d34
private:
  struct SPoint {
    SPoint(const Vec2 &a, unsigned c, float w) : at(a.x, a.y), colour(c), halfWidth(w) {}
    Vec2 at;
    unsigned colour;
    float halfWidth;
  };
  void AddJoint(float before, float after, unsigned &n, const SPoint &from, const SPoint &to);  // 0x859d68
  void AddPiece(float turn, unsigned &n, const SPoint &from, const SPoint &to);                 // 0x85a340
  void AddVertex(const Vec2 &at, const unsigned &c, unsigned &n) {
    vertices[n].x = at.x;
    vertices[n].y = at.y;
    vertices[n].colour.value = c;
    if (info) {
      (SPlainVec2 &)vertices[n].u = (const SPlainVec2 &)info->inTexture[(n + 1) % 6];
    } else {
      vertices[n].u = 0;
      vertices[n].v = 0;
    }
    ++n;
  }

  char padf8[0x10];
  unsigned colour;                  // +0x108
  std::vector<SPoint> points;       // +0x110
  Vec2 endLeft, endRight;           // +0x128
  SSpriteInfo *info;                // +0x138
};
