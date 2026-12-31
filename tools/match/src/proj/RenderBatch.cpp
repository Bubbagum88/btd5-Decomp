// BTD5
// MATCH 0x8260a8 _ZN12IRenderBatchC2EPK14SVertexElementii
// MATCH 0x8260dc _ZN12IRenderBatchD2Ev
// MATCH 0x826118 _ZN12IRenderBatchD0Ev
// MATCH 0x826154 _Z10GrowBufferPvmRm
// MATCH 0x825f48 _GLOBAL__sub_I_RenderBatch.cpp
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "render_batch.h"

IRenderBatch::IRenderBatch(const SVertexElement *format_, int mode_, int primitive_)
    : mode(mode_), primitive(primitive_), format(format_), vertices(0), indices(0), unknown28(0), count(0), capacity(0), unknown34(false),
      unknown35(false), unknown36(false), unknown37(false), matrix(1) {}

IRenderBatch::~IRenderBatch() {
  if (vertices) {
    free(vertices);
    vertices = 0;
  }
  if (indices) {
    free(indices);
    indices = 0;
  }
}

void *GrowBuffer(void *data, size_t needed, size_t &room) {
  if (needed > room) {
    if (room == 0) room = 1500;
    while (room < needed) room *= 2;
    data = realloc(data, room);
  }
  return data;
}
