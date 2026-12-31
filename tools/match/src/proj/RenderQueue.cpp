// BTD5
// MATCH 0x8277c0 __cxx_global_array_dtor
// MATCH 0x8278e4 _GLOBAL__sub_I_RenderQueue.cpp
// MATCH 0x827a44 _ZN12CRenderQueue8InstanceEv
// MATCH 0x827aa0 _ZN12CRenderQueueC2Ev
// MATCH 0x827cc8 _ZN12CRenderQueueD2Ev
// MATCH 0x827d9c _ZN12CRenderQueueD0Ev
// MATCH 0x827db4 _ZN12CRenderQueue3AddERK14SRenderCommand
// MATCH 0x827e60 _ZN12CRenderQueue3AddERK15STextureCommand
// MATCH 0x8281f4 _ZN12CRenderQueue8NewBatchEPK14SVertexElementii
// MATCH 0x82836c _ZN12CRenderQueue11NewVBOBatchEPK14SVertexElementi
// MATCH 0x82852c _ZN12CRenderQueue4SwapEv
// MATCH 0x82860c _ZNSt6__ndk112__deque_baseI14SRenderCommandNS_9allocatorIS1_EEED2Ev
// MATCH 0x8286c8 _ZN15CVBORenderBatchD0Ev
// MATCH 0x8286e0 _ZNSt6__ndk15dequeI14SRenderCommandNS_9allocatorIS1_EEE19__add_back_capacityEv
// MATCH 0x828cd4 _ZNSt6__ndk114__split_bufferIP14SRenderCommandNS_9allocatorIS2_EEE9push_backEOS2_
// MATCH 0x828e80 _ZNSt6__ndk114__split_bufferIP14SRenderCommandNS_9allocatorIS2_EEE10push_frontEOS2_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "render_queue.h"

static CRenderQueue *queue;                 // 0xc00350
enum { FRAME_MEMORY = 2 * 1024 * 1024 };

CRenderQueue *CRenderQueue::Instance() {
  if (!queue) queue = new CRenderQueue;
  return queue;
}

CRenderQueue::CRenderQueue() : written(0), batchesWritten(1) {
  memory[0].reset(new char[FRAME_MEMORY]);
  memory[1].reset(new char[FRAME_MEMORY]);
  allocators[0].reset(new CLinearAllocator(memory[0].get(), FRAME_MEMORY));
  allocators[1].reset(new CLinearAllocator(memory[1].get(), FRAME_MEMORY));
}

CRenderQueue::~CRenderQueue() {}

void CRenderQueue::Add(const SRenderCommand &command) { commands[written].push_back(command); }

// An order for a texture replaces the opposite one. The same order twice is kept once.
void CRenderQueue::Add(const STextureCommand &command) {
  if (command.type == LOAD_TEXTURE || command.type == UNLOAD_TEXTURE) {
    std::vector<STextureCommand> &all = textures[written];
    std::string name = *(std::string *)command.data;
    for (unsigned i = 0; i < all.size(); i++) {
      if ((all[i].type == LOAD_TEXTURE || all[i].type == UNLOAD_TEXTURE) && name == *(std::string *)all[i].data) {
        if (command.type != all[i].type) {
          all.erase(all.begin() + i);
          break;
        } else {
          delete (std::string *)command.data;
          return;
        }
      }
    }
  }
  textures[written].push_back(command);
}

IRenderBatch *CRenderQueue::NewBatch(const SVertexElement *format, int mode, int primitive) {
  batches[batchesWritten].push_back(new IRenderBatch(format, mode, primitive));
  return batches[batchesWritten].back();
}

IRenderBatch *CRenderQueue::NewVBOBatch(const SVertexElement *format, int primitive) {
  if (++vboUsed >= vboBatches[batchesWritten].size()) vboBatches[batchesWritten].push_back(new CVBORenderBatch(format, primitive));
  return vboBatches[batchesWritten][vboUsed - 1];
}

void CRenderQueue::Swap() {
  written = 1 - written;
  batchesWritten = 1 - batchesWritten;
  vboUsed = 0;
  for (unsigned i = 0; i < vboBatches[batchesWritten].size(); i++) vboBatches[batchesWritten][i]->Clear();
  for (std::vector<IRenderBatch *>::iterator i = batches[batchesWritten].begin(), end = batches[batchesWritten].end(); i != end; ++i) delete *i;
  batches[batchesWritten].clear();
  allocators[written]->Reset();
}
