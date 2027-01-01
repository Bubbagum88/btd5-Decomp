// The renderer on Android. DroidRenderLayer, InitDisplay, RecreateBuffers and EndFrame are in the binary, the other names are ours.
#pragma once
#include <EGL/egl.h>
#include <android/native_window.h>
#include <boost/thread/mutex.hpp>
#include "gl_render_layer.h"

// The window and what EGL made for it, shared with the thread of the activity.
struct SGraphicsContext {
  SGraphicsContext() {
    width = 0;
    height = 0;
    viewWidth = 0;
    viewHeight = 0;
    viewX = 0;
    viewY = 0;
    originX = 0;
    originY = 0;
  }
  bool CanDraw() const { return surface != EGL_NO_SURFACE && context != EGL_NO_CONTEXT; }

  int width, height;               // of the window
  float scale;                     // +0x8, pixels of the window per pixel of the screen
  EGLContext context;              // +0x10
  EGLDisplay display;              // +0x18
  EGLSurface surface;              // +0x20
  EGLConfig config;                // +0x28
  EGLint format;                   // +0x30
  ANativeWindow *window;           // +0x38
  void *unknown40;
  boost::mutex mutex;              // +0x48, held while a frame is drawn
  int viewWidth, viewHeight;       // +0x70, the part that the game is drawn on
  int viewX, viewY;                // +0x78
  int originX, originY;            // +0x80
};

// What a renderer is made from. The first part isn't known.
struct SUnknownSystems {
  void *unknown0;
};
struct SRenderSystems : public SUnknownSystems, public SShaderSystems {};

extern bool usesWholeWindow;       // 0xbe87b0, draws under a cut-out of the screen too
extern bool supportsAnySize;         // 0xc00470

class DroidRenderLayer : public GLRenderLayer {
public:
  DroidRenderLayer() : pixelScale(0, 0), windowSize(0, 0) {}
  virtual ~DroidRenderLayer();                                                // 0x787f54
  virtual void Unknown2();                                                    // 0x787f70
  virtual void Destroy();                                                     // 0x788000
  virtual void Create(SRenderSystems *systems, SGraphicsContext *context);    // 0x788054
  virtual void BeginFrame();                                                  // 0x78a898
  virtual void EndFrame();                                                    // 0x78ad00
  virtual CVec2 GetSize();                                                    // 0x78af84
  virtual void RecreateBuffers();                                             // 0x78b07c
  virtual void SetScissor(const SRect &rect);                                 // 0x78b6c8
  virtual void ReadLimits();                                                  // 0x78afd8

private:
  void InitDisplay();                                                         // 0x78846c
  void FitView(SGraphicsContext *c);                                          // 0x78a75c

  static SGraphicsContext *context;                                           // 0xbe5fa8
  static int failures;                                                        // 0xbe5fb0, frames in a row without a surface

  CVec2 pixelScale;                                                           // +0x178, pixels of the window per pixel of the screen
  CVec2 windowSize;                                                           // +0x180
};
