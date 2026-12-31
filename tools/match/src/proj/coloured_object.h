// Things drawn in plain colours. Class names and SetVerts are in the binary, the rest of the names is ours.
#pragma once
#include "colour.h"
#include "geometry.h"
#include "positionable.h"
#include "render_batches.h"

class CRenderableColouredObject : public virtual CBasePositionableObject {
public:
  CRenderableColouredObject();                      // 0x82ae18
  virtual ~CRenderableColouredObject();             // 0x82ae68
  virtual bool HitTest(Vec2 at, float scale) { return HitTest(at, Vec2(scale, scale)); }
  virtual void SetSize(Vec2 s) {
    CBasePositionableObject::SetSize(s);
    changed = true;
  }
  virtual void SetWidth(float width) {
    CBasePositionableObject::SetWidth(width);
    changed = true;
  }
  virtual void SetHeight(float height) {
    CBasePositionableObject::SetHeight(height);
    changed = true;
  }
  virtual void SetAnchor(int place) {
    CBasePositionableObject::SetAnchor(place);
    changed = true;
  }
  virtual void SetAnchorY(int place) {
    CBasePositionableObject::SetAnchorY(place);
    changed = true;
  }
  virtual void SetAnchors(int x, int y) {
    CBasePositionableObject::SetAnchors(x, y);
    changed = true;
  }
  virtual float GetMinX() const {
    return GetX() + offset.x * scale.x - (scale.x > 0 ? 1.0f : -1.0f) * (scale.x * halfSize.x);
  }
  virtual float GetMinY() const {
    return GetY() + offset.y * scale.y - (scale.y > 0 ? 1.0f : -1.0f) * (scale.y * halfSize.y);
  }
  virtual float GetMaxX() const {
    return GetX() + offset.x * scale.x + (scale.x > 0 ? 1.0f : -1.0f) * (scale.x * halfSize.x);
  }
  virtual float GetMaxY() const {
    return GetY() + offset.y * scale.y + (scale.y > 0 ? 1.0f : -1.0f) * (scale.y * halfSize.y);
  }
  virtual Vec2 GetTopLeft() const {
    const Vec2 &at = GetPosition();
    Vec2 sign(scale.x > 0 ? 1.0f : -1.0f, scale.y > 0 ? 1.0f : -1.0f);
    return offset * scale + at - scale * (halfSize * sign);
  }
  virtual Vec2 GetBottomRight() const {
    const Vec2 &at = GetPosition();
    Vec2 sign(scale.x > 0 ? 1.0f : -1.0f, scale.y > 0 ? 1.0f : -1.0f);
    return offset * scale + at + scale * (halfSize * sign);
  }
  bool HitTest(Vec2 at, Vec2 scale);                // 0x82afb4, the scale is ignored
  void SetVerts();                                  // 0x82b10c

protected:
  bool changed;                                     // +0x8, vertices need work
  unsigned count;                                   // +0xc
  Vec2 offset;                                      // +0x10, of the vertices, by the anchors
  Vertex *vertices;                                 // +0x18, two triangles
};

// A rectangle with a colour for each corner.
class CColouredQuad : public CRenderableColouredObject {
public:
  enum { ALL = 4 };
  CColouredQuad(Vec2 at, Vec2 size);                // 0x762194
  virtual ~CColouredQuad() { ; }
  virtual void UpdateVertices() { SetVerts(); }
  virtual void Draw(bool withChildren);             // 0x76259c
  void SetColour(const CColour &c, int corner);     // 0x76231c
  void SetColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a, int corner);   // 0x762348
  void SetColour(float r, float g, float b, float a, int corner);                                   // 0x762388
  void SetRGB(unsigned char r, unsigned char g, unsigned char b, int corner);                       // 0x7623e8
  void SetAlpha(float a, int corner);               // 0x76243c
  void SetAlpha(unsigned char a, int corner);       // 0x76247c
  const CColour &GetColour(int corner);             // 0x7624ac, ALL is the average

private:
  CColour colours[5];                               // +0x20, ALL is the average
};
