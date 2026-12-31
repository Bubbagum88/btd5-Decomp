// What one frame draws: commands, batches and textures to load. One frame is written while the other is drawn.
// Class names are in the binary, the rest of the names is ours.
#pragma once
#include <deque>
#include <string>
#include <vector>
#include <boost/scoped_array.hpp>
#include <boost/scoped_ptr.hpp>
#include "allocator.h"
#include "render_batch.h"

enum ERenderCommand {
  DRAW_BATCH, BIND_TEXTURE, PUSH_SCISSOR, POP_SCISSOR, COMMAND_4, COMMAND_5, COMMAND_6, COMMAND_7, COMMAND_8, USE_SHADER, SET_UNIFORM,
  SET_VIEW, SET_PROJECTION, PUSH_PROJECTION, POP_PROJECTION, DRAW_INTO_TEXTURE, NEW_BUFFER, BIND_BUFFER, FILL_BUFFER, NEW_FILLED_BUFFER,
  DRAW_BUFFER
};
struct SRenderCommand {
  SRenderCommand(int type_, void *data_) : type(type_), data(data_) {}
  SRenderCommand(const SRenderCommand &o) : type(o.type), data(o.data) {}
  int type;                                 // ERenderCommand
  void *data;
};

enum ETextureCommand { LOAD_TEXTURE, UNLOAD_TEXTURE };
struct STextureCommand {
  STextureCommand(int type_, void *data_) : type(type_), data(data_) {}
  STextureCommand(const STextureCommand &o) : type(o.type), data(o.data) {}
  int type;                                 // ETextureCommand
  void *data;                               // std::string *
};

class CRenderQueue {
public:
  static CRenderQueue *Instance();                                                     // 0x827a44
  CRenderQueue();                                                                      // 0x827aa0
  virtual ~CRenderQueue();                                                             // 0x827cc8
  void Add(const SRenderCommand &command);                                             // 0x827db4
  void Add(const STextureCommand &command);                                            // 0x827e60
  IRenderBatch *NewBatch(const SVertexElement *format, int mode, int primitive);       // 0x8281f4
  IRenderBatch *NewVBOBatch(const SVertexElement *format, int primitive);              // 0x82836c
  void Swap();                                                                         // 0x82852c

private:
  std::deque<SRenderCommand> commands[2];                                              // +0x8
  std::vector<STextureCommand> textures[2];                                            // +0x68
  char unknown98[0x20];
  std::vector<CVBORenderBatch *> vboBatches[2];                                        // +0xb8
  std::vector<IRenderBatch *> batches[2];                                              // +0xe8
  boost::scoped_array<char> memory[2];                                                 // +0x118
  boost::scoped_ptr<CLinearAllocator> allocators[2];                                   // +0x128
  unsigned written, batchesWritten;                                                    // +0x138, the frame that is filled
  unsigned vboUsed;                                                                    // +0x140
};
