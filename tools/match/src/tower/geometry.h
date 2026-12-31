// Shapes that touch. The class names are in the binary, the others are ours.
#pragma once
#include <vector>
#include "vec2.h"

struct FloatRect;
typedef Vec2 CVec2;

struct PlaceRect {
  PlaceRect(float x_, float y_, float w, float h) : x(x_), y(y_), width(w), height(h) {}
  float x, y, width, height;
};
struct SRay {
  Vec2 from, direction;
};
// The shapes of sprites that others can hit.
class CBoundingGeometryBase {
public:
  virtual ~CBoundingGeometryBase() {}
  // Where along the ray it is hit first, and the direction the side faces there.
  virtual bool MeetsRay(const SRay &ray, float &along, Vec2 &normal) const = 0;
  virtual bool Contains(const Vec2 &p) const = 0;
  virtual int GetKind() const = 0;  // 0 = box, 2 = circle
  virtual CBoundingGeometryBase *GetScaled(CVec2 scale, CBoundingGeometryBase *into) = 0;
  virtual int GetOutline(std::vector<Vec2> &points) const = 0;
};
class AABoundingBox2D : public CBoundingGeometryBase {
public:
  AABoundingBox2D() {}
  AABoundingBox2D(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}
  AABoundingBox2D(const PlaceRect &r);             // 0xb5bc34
  virtual ~AABoundingBox2D() {}
  virtual bool MeetsRay(const SRay &ray, float &along, Vec2 &normal) const;                 // 0xb5bdac
  virtual bool Contains(const Vec2 &p) const;                                               // 0xb5bd58
  virtual int GetKind() const;                                                              // 0xb5c09c
  virtual CBoundingGeometryBase *GetScaled(CVec2 scale, CBoundingGeometryBase *into);  // 0xb5bc84
  virtual int GetOutline(std::vector<Vec2> &points) const;                                  // 0xb5bf0c
  bool Meets(const AABoundingBox2D &o) const;      // 0xb5bebc
  void Set(float l, float r, float t, float b) { left = l; right = r; top = t; bottom = b; }
  const float &GetLeft() const { return left; }
  const float &GetRight() const { return right; }
  const float &GetTop() const { return top; }
  const float &GetBottom() const { return bottom; }

  float left, right, top, bottom;                  // +0x8
};
class BoundingCircle2D : public CBoundingGeometryBase {
public:
  BoundingCircle2D() {}
  // Not the same as the one below, which reads each number just before it stores it.
  BoundingCircle2D(int, float x_, float y_, float r) : x(x_), y(y_), radius(r) {}
  BoundingCircle2D(const float &x, const float &y, const float &radius);  // 0xb72dd4
  virtual ~BoundingCircle2D() {}
  virtual bool MeetsRay(const SRay &ray, float &along, Vec2 &normal) const;                 // 0xb72f08
  virtual bool Contains(const Vec2 &p) const;                                               // 0xb72ee0
  virtual int GetKind() const;                                                              // 0xb73248
  virtual CBoundingGeometryBase *GetScaled(CVec2 scale, CBoundingGeometryBase *into);  // 0xb72e00
  virtual int GetOutline(std::vector<Vec2> &points) const;                                  // 0xb73024
  void Set(float x_, float y_, float r) { x = x_; y = y_; radius = r; }
  // The pair is copied as one, but the constructor doesn't clear it first as it would a Vec2.
  const Vec2 &GetPosition() const { return *(const Vec2 *)&x; }

  float x, y;                                      // +0x8
  float radius;                                    // +0x10
};
bool BoxMeetsCircle(const AABoundingBox2D &box, const BoundingCircle2D &circle);  // 0xb73250
bool CirclesTouch(const Vec2 &a, const float &ra, const Vec2 &b, const float &rb);  // 0xb73640
bool CirclesOverlap(const Vec2 &a, const float &ra, const Vec2 &b, const float &rb);  // 0x76122c, false if they only touch
bool IsInCircle(const Vec2 &p, const float &radius, const Vec2 &centre);  // 0xb736a4
bool IsInRect(const float &x, const float &y, const FloatRect &rect);  // 0xb736cc
bool IsInRect(const Vec2 &p, const FloatRect &rect);                   // 0xb73720
bool IsInRect(const Vec2 &p, const float &left, const float &right, const float &top, const float &bottom);  // 0xb73774
bool IsInRect(const Vec2 &p, const Vec2 &topLeft, const Vec2 &bottomRight);              // 0xb737c0
bool IsInRect(const Vec2 &p, const Vec2 &centre, const Vec2 &size, const float &scale);  // 0xb73814
// Where a line, or with `segment` the part between its ends, crosses a circle.
bool LineMeetsCircle(const Vec2 &a, const Vec2 &b, bool segment, const Vec2 &centre, const float &radius,
                     std::vector<Vec2> &points);                       // 0xb73470
