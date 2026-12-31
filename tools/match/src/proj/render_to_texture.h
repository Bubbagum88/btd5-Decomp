// Drawing into a texture instead of the screen. CRenderToTexture, SFrameBufferSetup and the three functions with error texts
// are in the binary, the other names are ours.
#pragma once
#include "matrix.h"
#include "texture.h"
#include <map>
#include <string>

typedef uint32_t uint32;
typedef Vec2 CVec2;

struct SFrameBufferSetup {
  std::string name;
  CTexture *texture;  // +0x18
  bool hasDepth;      // +0x20
};

struct SFrameBuffer {
  SFrameBuffer() : id(0), texture(0), width(0), height(0), hasDepth(false), depth(0) {}
  uint32 id;
  uint32 texture;     // +0x4
  int width, height;  // +0x8
  bool hasDepth;      // +0x10
  uint32 depth;       // +0x14
};

class CRenderToTexture {
public:
  SFrameBuffer *GetActive() const { return active; }
  static CRenderToTexture *Instance();                                                                          // 0x82a2dc
  uint32 CreateFrameBuffer(SFrameBufferSetup *setup);                                                           // 0x82a324
  void DeleteFrameBuffer(const std::string &name);                                                              // 0x82a55c
  void SetActiveFrameBuffer(const std::string &name, const CVec2 &offset, float scale, CMatrixStack &matrices);  // 0x82a664

private:
  CRenderToTexture() : active(0), previous(-1) {
    for (int i = 0; i < 4; ++i) viewport[i] = 0;
  }
  std::map<std::string, SFrameBuffer> buffers;
  SFrameBuffer *active;  // +0x18
  float viewport[4];     // +0x20, before
  int previous;          // +0x30, the frame buffer before
};
