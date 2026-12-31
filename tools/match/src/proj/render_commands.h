// The data of the render commands, see ERenderCommand. Names are ours.
#pragma once
#include <string>
#include "render_layer.h"

class CEventManager;

struct SScissor {
  SScissor(Vec2 at_, Vec2 size_) : at(at_), size(size_), scaled(false) {}
  Vec2 at, size;
  bool scaled;  // +0x10, with the texture that is drawn into
};

// The states that a toggle command changes.
enum eToggle {
  TOGGLE_DEPTH_TEST = 1, TOGGLE_DEPTH_FUNCTION, TOGGLE_CULL_FACE, TOGGLE_CULL_FACE_MODE, TOGGLE_BLEND, TOGGLE_BLEND_FUNCTION,
  TOGGLE_BLEND_EQUATION, TOGGLE_COLOUR_MASK, TOGGLE_DEPTH_MASK, TOGGLE_POLYGON_OFFSET, TOGGLE_POLYGON_OFFSET_FACTOR,
  TOGGLE_POLYGON_OFFSET_UNITS, TOGGLE_13, TOGGLE_CLEAR, TOGGLE_STENCIL_TEST, TOGGLE_STENCIL_FUNCTION, TOGGLE_STENCIL_MASK,
  TOGGLE_STENCIL_OPERATION
};
struct SToggle {
  SToggle(int state_, int value_) : state(state_), value(value_) {}
  int state;  // eToggle
  union {
    int value;
    uint32 bits;
    float number;
  };
};

struct SNewShader {
  SNewShader(const std::string &name_, const std::string &vertex_, const std::string &fragment_)
      : name(name_), vertex(vertex_), fragment(fragment_) {}
  std::string name, vertex, fragment;
};

struct SUniform {
  SUniform(size_t shader_, const std::string &name_, void *value_, int size_, int offset_)
      : shader(shader_), name(name_), id(0), value(value_), size(size_), offset(offset_) {}
  size_t shader;
  std::string name;  // +0x8
  size_t id;         // +0x20, hash of the name, or 0 to look it up by name
  void *value;       // +0x28, from malloc
  int size, offset;  // +0x30
};

struct SView {
  float edges[4];  // left, right, bottom, top
  bool pop;  // +0x10, go back to the view before
};

struct SDrawIntoTexture {
  std::string name;
  Vec2 offset;  // +0x18
  float scale;  // +0x20
  bool clear;   // +0x24
};

struct SNewBuffer {
  uint32 *buffer;
  int unknown8;
  bool create;  // +0xc, otherwise it is only deleted
};

struct SBindBuffer {
  eBufferTarget target;
  uint32 buffer;
};

struct SFillBuffer {
  uint32 id;  // of the one who asked
  eBufferTarget target;
  uint32 size;            // +0x8
  void *data;             // +0x10
  eDataUsage usage;       // +0x18
  CEventManager *events;  // +0x20
};

struct SDrawBuffer {
  int primitive;                 // eRenderPrimitive
  const SVertexElement *format;  // +0x8
  uint32 vertices, indices;      // +0x10, buffers
  int count;                     // +0x18
  void *firstIndex;              // +0x20
};
