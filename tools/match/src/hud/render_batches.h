// Collects what is drawn alike, to draw it in one go. Names are ours.
#pragma once
#include "colour.h"
#include "positionable.h"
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

// `data` with room for at least `needed` bytes. The room doubles.
void *GrowBuffer(void *data, size_t needed, size_t &room);  // 0x826154

class CVertexBatch {
public:
  template <class V>
  V *Append(V *const &v, const unsigned &n) {
    size_t room = capacity * sizeof(V);
    unsigned all = n + count;
    data = GrowBuffer(data, all * sizeof(V), room);
    capacity = room / sizeof(V);
    V *first = (V *)data + count;
    count = all;
    memcpy(first, v, n * sizeof(V));
    return first;
  }
  // Without the place of the new ones.
  template <class V>
  void AppendCopy(const V *v, unsigned n) {
    size_t room = capacity * sizeof(V);
    unsigned all = n + count;
    data = GrowBuffer(data, all * sizeof(V), room);
    capacity = room / sizeof(V);
    memcpy((V *)data + count, v, n * sizeof(V));
    count = all;
  }
  template <class V>
  static void Transform(V *first, const unsigned &n, CBasePositionableObject *owner) {
    for (unsigned i = 0; i < n; ++i) {
      owner->GetMatrix().TransformInto((const Vec2 &)first[i], (Vec2 &)first[i]);
    }
  }
  template <class V>
  void Add(V *const &v, const unsigned &n, CBasePositionableObject *owner) {
    Transform(Append(v, n), n, owner);
  }
private:
  char pad0[0x18];
  void *data;                      // +0x18
  char pad20[0xc];
  unsigned count, capacity;        // +0x2c
};

class CRenderBatches {
public:
  static CRenderBatches *Instance();                 // 0x826e4c
  void Flush();                                      // 0x826ef8, draws what it has
  CVertexBatch *Get(CBasePositionableObject *o);     // 0x826f98, by its kind and texture
};
