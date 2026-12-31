// Collects what is drawn alike, to draw it in one go. Names are ours, except of the functions and types in error messages.
#pragma once
#include "colour.h"
#include "positionable.h"
#include "render_batch.h"
#include "render_queue.h"
#include <string.h>

// A corner of a shape without a texture.
struct Vertex {
  Vertex() {}
  Vertex(const Vec2 &at, unsigned colour_) : x(at.x), y(at.y), colour(colour_) {}
  float x, y;
  unsigned colour;
};

// A corner of a shape with one.
struct TextureVertex {
  float x, y;
  UColour colour;
  float u, v;
};

class CTexture;

// The data of BIND_TEXTURE.
struct STextureSlot {
  STextureSlot(CTexture *texture_, int slot_) : texture(texture_), slot(slot_) {}
  CTexture *texture;
  int slot;
};

// What a batch is drawn with.
struct SRenderState {
  SRenderState() : textureCount(0) { memset(textures, 0, sizeof textures); }
  size_t shader;                                     // hash of its name
  CTexture *textures[8];
  size_t textureCount;
};

class CRenderManager {
public:
  CRenderManager() : current(0), shader(0), onlyShader(0), collects(true) { memset(textures, 0, sizeof textures); }
  static CRenderManager *Instance();                 // 0x826e4c
  void Submit(const SRenderCommand &command);        // 0x826e9c, after the open batch
  void Flush();                                      // 0x826ef8
  void Reset();                                      // 0x826f3c
  IRenderBatch *Get(CBasePositionableObject *o);     // 0x826f98, the batch for its kind and texture
  IRenderBatch *Get(eRenderMode mode, eRenderPrimitive primitive, const SVertexElement *format, const SRenderState &state);   // 0x827190
  bool SetState(const SRenderState &state);          // 0x8272e4
  bool Collects() const { return collects; }

private:
  IRenderBatch *current;
  size_t shader;
  size_t onlyShader;                                 // +0x10, not 0: shaders of the state are ignored
  CTexture *textures[8];                             // +0x18
  bool collects;                                     // +0x58, false: draw commands go straight to the queue
};
