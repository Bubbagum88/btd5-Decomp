// Things drawn with a texture. Class names are in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>
#include "colour.h"
#include "positionable.h"
#include "render_batches.h"

// FNV-1a hash of a string.
size_t HashString(const char *s, unsigned basis, unsigned prime);  // 0x83d424

struct CTexture {
  void Load(bool now);                 // 0x82993c
  char pad0[0x18];
  std::string name;
  char pad30[0x4c - 0x30];
  int state;                           // +0x4c, 3 = loaded, 0 and 5 = not; the values aren't traced
};
struct SPlainVec2 {
  float x, y;
};
struct SSpriteInfo {
  void *unknown0;
  CTexture *texture;
  char pad10[0x18];
  float width, height;                 // +0x28
  char pad30[0x58];
  std::vector<SPlainVec2> corners;     // +0x88, places of the vertices
  std::vector<SPlainVec2> inTexture;   // +0xa0
};

class CRenderableTextureObject : public CBasePositionableObject {
public:
  CRenderableTextureObject();                      // 0x82b73c
  virtual ~CRenderableTextureObject();             // 0x82b788
  virtual bool HitTest(Vec2 at, float scale) { return HitTest(at, Vec2(scale, scale)); }
  virtual void SetSize(Vec2 s) {
    size = s;
    halfSize = size * 0.5f;
    changed = true;
  }
  virtual void SetWidth(float width) {
    size.x = width;
    halfSize = size * 0.5f;
    changed = true;
  }
  virtual void SetHeight(float height) {
    size.y = height;
    halfSize = size * 0.5f;
    changed = true;
  }
  virtual void SetAnchor(int place) {
    anchor = place;
    changed = true;
  }
  virtual void SetAnchorY(int place) {
    anchorY = place;
    changed = true;
  }
  virtual void SetAnchors(int x, int y) {
    anchor = x;
    anchorY = y;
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
    Vec2 middle = GetPosition() + offset * scale;
    Vec2 half(scale.x > 0 ? halfSize.x : -halfSize.x, scale.y > 0 ? halfSize.y : -halfSize.y);
    return middle - half * scale;
  }
  virtual Vec2 GetBottomRight() const {
    Vec2 middle = GetPosition() + offset * scale;
    Vec2 half(scale.x > 0 ? halfSize.x : -halfSize.x, scale.y > 0 ? halfSize.y : -halfSize.y);
    return middle + half * scale;
  }
  virtual void SetShader(size_t id) { shader = id; }
  virtual void SetTexture(CTexture *t) { texture = t; }

  bool HitTest(Vec2 at, Vec2 scale);               // 0x82b7f0
  void SetVerts();                                 // 0x82b8a0, name in the binary
  Vec2 GetCentre() const;                          // 0x82bb18
  void SetVertices(TextureVertex *v, unsigned n);  // 0x82bbb0

protected:
  void Release() {
    if (vertices) {
      delete[] vertices;
      vertices = 0;
    }
  }

  bool changed;              // +0xc8, vertices need work
  unsigned count;            // +0xcc
  TextureVertex *vertices;   // +0xd0
  Vec2 offset;               // +0xd8, of the vertices, by the anchors
public:
  bool snaps;                // +0xe0, to whole pixels
  CTexture *texture;         // +0xe8
protected:
  size_t shader;             // +0xf0, hash of its name
public:
  static bool snapsByDefault;   // 0xc00928
};

// Only this part of the screen is drawn until it is cleared.
void SetScissor(float x, float y, float width, float height);  // 0x8299ac
void ClearScissor();                                           // 0x829a50
