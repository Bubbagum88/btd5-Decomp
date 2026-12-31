// Things drawn with a texture. Class names are in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>
#include "colour.h"
#include "positionable.h"
#include "render_batches.h"
#include "render_system.h"
#include "texture.h"

// FNV-1a hash of a string.
size_t HashString(const char *s, size_t basis, size_t prime);  // 0x83d424

struct SPlainVec2 {
  float x, y;
};
// A picture in a texture.
struct SSpriteInfo {
  struct SPlace {
    float x, y;
  };

  SSpriteInfo()
      : next(0), texture(0), textureWidth(0), textureHeight(0), x(0), y(0), frameWidth(0), frameHeight(0), width(0),
        height(0), partWidth(0), partHeight(0), quad(), triangles(), anchorX(0), anchorY(0), uses(0) {}
  SSpriteInfo(const SSpriteInfo &o);   // 0x838510, without the name, the anchor and the uses
  void Rotate(unsigned quarters);         // 0x8386dc

  SSpriteInfo *next;                   // another one to use in place of this one
  CTexture *texture;
  unsigned textureWidth, textureHeight;  // +0x10
  float x, y;                          // +0x18
  float frameWidth, frameHeight;       // +0x20
  float width, height;                 // +0x28
  float partWidth, partHeight;         // +0x30, of the texture
  SPlace quad[4];                        // +0x38, places in the texture: top left, bottom left, top right, bottom right
  SPlace triangles[6];                   // +0x58, the same as two triangles
  std::vector<Vec2> corners;     // +0x88, places of the vertices
  std::vector<Vec2> inTexture;   // +0xa0
  std::string name;                    // +0xb8
  float anchorX, anchorY;              // +0xd0
  int uses;                            // +0xd8
};

// A part of a texture. `scale` is for all sizes in pixels, a `frame` of 0 is as large as the part.
SSpriteInfo CreateSpriteInfo(float left, float top, float sizeX, float sizeY, Vec2 scale, Vec2 anchor, Vec2 frame, unsigned width,
                             unsigned height);  // 0x837870
SSpriteInfo FlipX(SSpriteInfo info);            // 0x8387b8
SSpriteInfo FlipY(SSpriteInfo info);            // 0x838844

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
