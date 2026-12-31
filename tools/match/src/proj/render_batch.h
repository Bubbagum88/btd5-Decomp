// What a render layer draws in one go. IRenderBatch is in the binary, the rest of the names is ours.
#pragma once
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "matrix.h"
#include "positionable.h"

// `data` with room for at least `needed` bytes. The room doubles.
void *GrowBuffer(void *data, size_t needed, size_t &room);  // 0x826154

enum eRenderMode {
  RENDER_SPRITES, RENDER_MODE_1, RENDER_MODE_2, RENDER_MODE_3, RENDER_MODE_4, RENDER_MODE_5, RENDER_MODE_6, RENDER_MODE_7, RENDER_VBO,
  RENDER_MODES
};
enum eRenderPrimitive { PRIMITIVE_0, PRIMITIVE_1, PRIMITIVE_2, PRIMITIVE_3, PRIMITIVE_4, PRIMITIVE_5, PRIMITIVE_6 };
enum eComponentType { COMPONENT_INT8, COMPONENT_UINT8, COMPONENT_INT16, COMPONENT_UINT16, COMPONENT_INT32, COMPONENT_UINT32, COMPONENT_FLOAT };

// One value of a vertex. The last one of a format has -1 as its attribute.
struct SVertexElement {
  uint32_t attribute;
  uint32_t components;                                             // 1 to 4
  eComponentType type;                                             // +0x8
  bool normalised;                                                 // +0xc
  uint32_t stride, offset;                                         // +0x10
};

class IRenderBatch {
public:
  IRenderBatch(const SVertexElement *format, int mode, int primitive);   // 0x8260a8
  virtual ~IRenderBatch();                                         // 0x8260dc

  template <class V>
  V *Append(V *const &v, const unsigned &n) {
    size_t room = capacity * sizeof(V);
    unsigned all = n + count;
    vertices = GrowBuffer(vertices, all * sizeof(V), room);
    capacity = room / sizeof(V);
    V *first = (V *)vertices + count;
    count = all;
    memcpy(first, v, n * sizeof(V));
    return first;
  }
  template <class V>
  void AppendCopy(const V *v, unsigned n) {
    size_t room = capacity * sizeof(V);
    unsigned all = n + count;
    vertices = GrowBuffer(vertices, all * sizeof(V), room);
    capacity = room / sizeof(V);
    memcpy((V *)vertices + count, v, n * sizeof(V));
    count = all;
  }
  template <class V, class T>
  static void Transform(V *first, const unsigned &n, T *owner) {
    for (unsigned i = 0; i < n; ++i) {
      owner->GetMatrix().TransformInto((const Vec2 &)first[i], (Vec2 &)first[i]);
    }
  }
  template <class V, class T>
  void Add(V *const &v, const unsigned &n, T *owner) {
    Transform(Append(v, n), n, owner);
  }
  void Clear() {
    count = 0;
    indexCount = 0;
  }

  int mode, primitive;                                             // eRenderMode, eRenderPrimitive
  const SVertexElement *format;                                    // +0x10
  void *vertices, *indices;                                        // +0x18
  unsigned unknown28;
  unsigned count, capacity;                                        // +0x2c
  uint16_t indexCount, unknown36;                                  // +0x34
  Matrix matrix;                                                   // +0x38
};

// Vertices that stay in the memory of the graphics card.
class CVBORenderBatch : public IRenderBatch {
public:
  CVBORenderBatch(const SVertexElement *format, int primitive) : IRenderBatch(format, RENDER_VBO, primitive) {
    unknown84 = 0;
    unknown88 = 0;
    unknown90 = 0;
    vertexBuffer = indexBuffer = 0;
    transparent = unknown81 = false;
  }
  uint32_t vertexBuffer, indexBuffer;                              // +0x78, of OpenGL
  bool transparent, unknown81;                                     // +0x80
  int unknown84, unknown88;
  void *unknown90;
};
