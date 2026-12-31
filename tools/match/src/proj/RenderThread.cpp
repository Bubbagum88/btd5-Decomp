// BTD5
// MATCH 0x74ea2c _ZN5boost7barrier4waitEv
// MATCH 0x75162c _ZN5boost11unique_lockINS_5mutexEE6unlockEv
// MATCH 0x7516c0 _ZN5boost18condition_variable4waitERNS_11unique_lockINS_5mutexEEE
// MATCH 0x75178c _ZN5boost7pthread25pthread_mutex_scoped_lockD2Ev
// MATCH 0x7517b4 _ZN5boost6detail20interruption_checkerC2EP15pthread_mutex_tP14pthread_cond_t
// MATCH 0x751880 _ZN5boost6detail20interruption_checkerD2Ev
// MATCH 0x7518f0 _ZN5boost16thread_cv_detail12lock_on_exitINS_11unique_lockINS_5mutexEEEED2Ev
// MATCH 0x75190c _ZN5boost15throw_exceptionINS_15condition_errorEEEvRKT_
// MATCH 0x751ab0 _ZN5boost10lock_guardINS_5mutexEEC2ERS1_
// MATCH 0x751b60 _ZN5boost10lock_guardINS_5mutexEED2Ev
// MATCH 0x751b84 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEED1Ev
// MATCH 0x751be8 _ZN5boost16exception_detail19error_info_injectorINS_15condition_errorEED2Ev
// MATCH 0x751d50 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEED0Ev
// MATCH 0x751dbc _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEE5cloneEv
// MATCH 0x751e08 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEE7rethrowEv
// MATCH 0x751e54 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEED1Ev
// MATCH 0x751ebc _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEED0Ev
// MATCH 0x751f2c _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEE5cloneEv
// MATCH 0x751f80 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEE7rethrowEv
// MATCH 0x751fd4 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEED1Ev
// MATCH 0x752040 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_15condition_errorEEEED0Ev
// MATCH 0x7520b4 _ZN5boost16exception_detail19error_info_injectorINS_15condition_errorEED0Ev
// MATCH 0x752120 _ZThn56_N5boost16exception_detail19error_info_injectorINS_15condition_errorEED1Ev
// MATCH 0x752188 _ZThn56_N5boost16exception_detail19error_info_injectorINS_15condition_errorEED0Ev
// MATCH 0x7521f8 _ZN5boost15condition_errorD0Ev
// MATCH 0x82bbe4 __cxx_global_array_dtor
// MATCH 0x82bd08 __cxx_global_array_dtor.25
// MATCH 0x82be2c __cxx_global_array_dtor.45
// MATCH 0x82c0b8 _GLOBAL__sub_I_RenderThread.cpp
// MATCH 0x82c6b0 _ZN13SRenderThread3RunEv
// MATCH 0x82c7fc _ZN13SRenderThread15ProcessTexturesEv
// MATCH 0x82c5fc _Z15RunRenderThreadP14SRenderSystemsP16SGraphicsContext
// The thread that draws: it waits for the game to finish a frame, draws it and does the work on textures that needs OpenGL.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <cstdlib>
#include <GLES2/gl2.h>
#include <boost/thread/barrier.hpp>
#include <boost/thread/mutex.hpp>
#include "render_layer.h"
#include "render_to_texture.h"
#include "system_info.h"
#include "texture_loader.h"
#include "texture_manager.h"

enum THREAD_ID { THREAD_RENDER = 1, THREAD_COUNT = 6 };
class CCore {
public:
  static void SetThreadID(THREAD_ID id);  // 0x76ec9c
  static void ForgetThread();             // 0x76ed34
};

// The part of the app that is needed here.
struct SRenderSystems {
  void *unknown0;
  CTextureManager *textures;  // +0x8
  char pad10[0x168];
  boost::barrier *barrier;    // +0x178, for the game's thread and this one
  boost::mutex *drawing;      // +0x180
};

// New pixels for a part of a texture.
struct STexturePart {
  CTexture *texture;
  int x, y, width, height;  // +0x8
  ePixelDataFormat format;  // +0x18
  ePixelDataType type;
  void *pixels;             // +0x20
  bool ownsPixels;
};

CRenderLayer *CreateRenderLayer();  // 0x787f08

struct SRenderThread {
  void Run();              // 0x82c6b0
  void ProcessTextures();  // 0x82c7fc

  SRenderSystems *systems;
  boost::barrier *barrier;
  boost::mutex *drawing;   // +0x10
  CRenderLayer *layer;     // +0x18
  bool running;            // +0x20
};

void RunRenderThread(SRenderSystems *systems, SGraphicsContext *context) {
  SRenderThread thread;
  thread.systems = systems;
  thread.running = true;
  SetThreadName("Render Thread");
  CCore::SetThreadID(THREAD_RENDER);
  boost::barrier *barrier = systems->barrier;
  thread.barrier = barrier;
  thread.drawing = systems->drawing;
  CRenderLayer *layer = CreateRenderLayer();
  thread.layer = layer;
  layer->Unknown2();
  layer->Create(systems, context);
  barrier->wait();
  thread.Run();
  CCore::ForgetThread();
  layer->Destroy();
  delete layer;
}

void SRenderThread::Run() {
  while (running) {
    barrier->wait();
    boost::mutex::scoped_lock lock(*drawing);
    CRenderQueue *queue = CRenderQueue::Instance();
    if (queue) {
      layer->BeginFrame();
      layer->Draw(queue->GetDrawnCommands());
      layer->EndFrame();
      queue->ClearUnknown();
    }
    barrier->wait();
    if (CRenderQueue *q = CRenderQueue::Instance()) q->Swap();
    if (systems->textures) {
      boost::recursive_mutex::scoped_lock lock(systems->textures->mutex);
      ProcessTextures();
    }
  }
}

void SRenderThread::ProcessTextures() {
  CTextureManager *textures = systems->textures;
  if (!textures) return;
  CRenderQueue *queue = CRenderQueue::Instance();
  if (!queue) return;
  std::vector<STextureCommand> &commands = queue->GetDrawnTextures();
  while (commands.size() > 0) {
    std::vector<STextureCommand>::iterator i = commands.begin();
    switch (i->type) {
      case LOAD_TEXTURE: {
        std::string *name = (std::string *)i->data;
        textures->LoadTexture(*name, LOAD_IN_THREAD);
        delete name;
        break;
      }
      case LOAD_EMPTY_TEXTURE: {
        CTexture *texture = (CTexture *)i->data;
        textures->GetLoader()->LoadEmpty(texture);
        CTextureManager::STextureEntry *entry = textures->FindTexture(texture->name);
        if (entry) entry->isLoaded = true;
        break;
      }
      case TELL_TEXTURE_EVENT_5: {
        CTexture *texture = (CTexture *)i->data;
        textures->GetLoader()->TellEvent5(texture);
        break;
      }
      case UPDATE_TEXTURE_PART: {
        STexturePart *part = (STexturePart *)i->data;
        glBindTexture(GL_TEXTURE_2D, part->texture->id);
        glTexSubImage2D(GL_TEXTURE_2D, 0, part->x, part->y, part->width, part->height, layer->GenericToAPI_PixelDataFormat(part->format),
                        layer->GenericToAPI_PixelDataType(part->type), part->pixels);
        if (part->ownsPixels) free(part->pixels);
        delete part;
        break;
      }
      case UNLOAD_TEXTURE: {
        std::string *name = (std::string *)i->data;
        if (!textures->Unload(*name)) CRenderQueue::Instance()->Add(STextureCommand(UNLOAD_TEXTURE, new std::string(*name)));
        delete name;
        break;
      }
      case CREATE_FRAME_BUFFER: {
        SFrameBufferSetup *setup = (SFrameBufferSetup *)i->data;
        CRenderToTexture::Instance()->CreateFrameBuffer(setup);
        delete setup;
        break;
      }
      case DELETE_FRAME_BUFFER: {
        std::string *name = (std::string *)i->data;
        CRenderToTexture::Instance()->DeleteFrameBuffer(*name);
        delete name;
        break;
      }
    }
    commands.erase(commands.begin());
  }
  textures->Process(0);
}
