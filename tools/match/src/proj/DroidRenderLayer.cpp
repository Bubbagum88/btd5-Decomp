// BTD5
// MATCH 0x3a3cac _ZNK5boost6system12system_error4whatEv
// MATCH 0x3a73c0 _ZN5boost6system12system_errorD0Ev
// MATCH 0x3a8244 _ZN5boost6system12system_errorD2Ev
// MATCH 0x3a8278 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a82dc _ZN5boost16exception_detail19error_info_injectorINS_10lock_errorEED2Ev
// MATCH 0x3a8444 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a84b0 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE5cloneEv
// MATCH 0x3a84fc _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE7rethrowEv
// MATCH 0x3a8548 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a85b0 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a8620 _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE5cloneEv
// MATCH 0x3a8674 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE7rethrowEv
// MATCH 0x3a86c8 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a8734 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a87a8 _ZN5boost16exception_detail19error_info_injectorINS_10lock_errorEED0Ev
// MATCH 0x3a8814 _ZThn56_N5boost16exception_detail19error_info_injectorINS_10lock_errorEED1Ev
// MATCH 0x3a887c _ZThn56_N5boost16exception_detail19error_info_injectorINS_10lock_errorEED0Ev
// MATCH 0x3a88ec _ZN5boost10lock_errorD0Ev
// MATCH 0x408c9c _ZN12StringHelper6FormatIiiEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_T0_
// MATCH 0x786f30 __cxx_global_array_dtor
// MATCH 0x787054 __cxx_global_array_dtor.54
// MATCH 0x787178 __cxx_global_array_dtor.76
// MATCH 0x787404 _GLOBAL__sub_I_DroidRenderLayer.cpp
// MATCH 0x787f08 _Z17CreateRenderLayerv
// MATCH 0x787f58 _ZN16DroidRenderLayerD0Ev
// MATCH 0x787f70 _ZN16DroidRenderLayer8Unknown2Ev
// MATCH 0x787f74 _Z12TestEGLErrorPKc
// MATCH 0x788000 _ZN16DroidRenderLayer7DestroyEv
// MATCH 0x788054 _ZN16DroidRenderLayer6CreateEP14SRenderSystemsP16SGraphicsContext
// MATCH 0x78846c _ZN16DroidRenderLayer11InitDisplayEv
// MATCH 0x78a75c _ZN16DroidRenderLayer7FitViewEP16SGraphicsContext
// MATCH 0x78a898 _ZN16DroidRenderLayer10BeginFrameEv
// MATCH 0x78ad00 _ZN16DroidRenderLayer8EndFrameEv
// MATCH 0x78af84 _ZN16DroidRenderLayer7GetSizeEv
// MATCH 0x78afd8 _ZN16DroidRenderLayer10ReadLimitsEv
// MATCH 0x78b000 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS5_IS8_EEED2Ev
// MATCH 0x78b07c _ZN16DroidRenderLayer15RecreateBuffersEv
// MATCH 0x78b6c8 _ZN16DroidRenderLayer10SetScissorERK5SRect
// MATCH 0x78b8f8 _ZN13GLRenderLayer10CheckErrorEv
// MATCH 0x78b908 _ZN13GLRenderLayer8Command5EPv
// MATCH 0x78b90c _ZN13GLRenderLayer8Command6Eb
// MATCH 0x78b910 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEiEENS5_IS8_EEE21__push_back_slow_pathIS8_EEvOT_

#include <utility>
#include <vector>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/shaders.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "assert_reporter.h"
#include "droid_render_layer.h"
#include "render_system.h"
#include "render_to_texture.h"
#include "screen.h"
#include "string_helper.h"

#define REPORT(line, ...) \
  NKAssertReporter::Instance().Report("Platform/Droid/DroidRenderLayer.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

size_t HashString(const char *s, size_t basis, size_t prime);  // 0x83d424

SGraphicsContext *DroidRenderLayer::context;
int DroidRenderLayer::failures;

CRenderLayer *CreateRenderLayer() { return new DroidRenderLayer; }

void DroidRenderLayer::Unknown2() {}

bool TestEGLError(const char *const name) {
  EGLint error = eglGetError();
  if (error != EGL_SUCCESS) {
    const char *text;
    switch (error) {
      case EGL_NOT_INITIALIZED: text = "EGL_NOT_INITIALIZED"; break;
      case EGL_BAD_ACCESS: text = "EGL_BAD_ACCESS"; break;
      case EGL_BAD_ALLOC: text = "EGL_BAD_ALLOC"; break;
      case EGL_BAD_ATTRIBUTE: text = "EGL_BAD_ATTRIBUTE"; break;
      case EGL_BAD_CONFIG: text = "EGL_BAD_CONFIG"; break;
      case EGL_BAD_CONTEXT: text = "EGL_BAD_CONTEXT"; break;
      case EGL_BAD_CURRENT_SURFACE: text = "EGL_BAD_CURRENT_SURFACE"; break;
      case EGL_BAD_DISPLAY: text = "EGL_BAD_DISPLAY"; break;
      case EGL_BAD_MATCH: text = "EGL_BAD_MATCH"; break;
      case EGL_BAD_NATIVE_PIXMAP: text = "EGL_BAD_NATIVE_PIXMAP"; break;
      case EGL_BAD_NATIVE_WINDOW: text = "EGL_BAD_NATIVE_WINDOW"; break;
      case EGL_BAD_PARAMETER: text = "EGL_BAD_PARAMETER"; break;
      case EGL_BAD_SURFACE: text = "EGL_BAD_SURFACE"; break;
      case EGL_CONTEXT_LOST: text = "EGL_CONTEXT_LOST"; break;
      default: text = "Unkown Error"; break;
    }
    REPORT(0x48, "[%s] An error occurred in EGL(%d): %s", name, error, text);
    return false;
  }
  return true;
}

void DroidRenderLayer::Destroy() {
  lastVertexCount = vertexCount;
  vertexCount = 0;
  eglMakeCurrent(EGL_NO_DISPLAY, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
  eglDestroyContext(context->display, context->context);
  eglDestroySurface(context->display, context->surface);
  context->display = EGL_NO_DISPLAY;
  context->surface = EGL_NO_SURFACE;
  context->context = EGL_NO_CONTEXT;
}

void DroidRenderLayer::Create(SRenderSystems *systems, SGraphicsContext *c) {
  context = c;
  context->format = 0;
  InitDisplay();
  ReadLimits();
  int major = 0, minor = 0;
  GetGLVersion(&major, &minor);
  shaders = new CShaderManager(systems, StringHelper::Format("%d.%d", major, minor));
  files = systems->files;
  shaders->AddShader("default", kDefaultVertexShader, kDefaultFragmentShader);
  shaders->AddShader("default_premultiplyalpha", kPremultiplyAlphaVertexShader, kPremultiplyAlphaFragmentShader);
  shaders->AddShader("coloured", kColouredVertexShader, kColouredFragmentShader);
  shaders->AddShader("overdraw", kOverdrawVertexShader, kOverdrawFragmentShader);
  SetShader(HashString("default", 0x811c9dc5, 0x1000193));
  glClearColor(0, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_BLEND);
  glDisable(GL_DEPTH_TEST);
  FitView(context);
  glViewport(context->viewX, context->viewY, context->viewWidth, context->viewHeight);
  windowSize = CVec2(context->width, context->height);
  const CVec2 size = GetSize();
  CScreen *screen = CScreen::Instance();
  screen->width = context->viewWidth / context->scale;
  screen = CScreen::Instance();
  screen->height = context->viewHeight / context->scale;
  screen = CScreen::Instance();
  screen->unknown0 = context->viewWidth / context->scale;
  screen = CScreen::Instance();
  screen->unknown4 = context->viewHeight / context->scale;
  pixelScale = CVec2(windowSize.x / size.x, windowSize.y / size.y);
  screen = CScreen::Instance();
  const float left = screen->safeLeft, top = screen->safeTop;
  if (usesWholeWindow) {
    context->originX = context->viewX;
    context->originY = context->viewY;
  } else {
    context->originX = left * context->scale + context->viewX;
    context->originY = top * context->scale + context->viewY;
  }
  projection.Get().SetIdentity();
  model.Get().SetIdentity();
}

void DroidRenderLayer::InitDisplay() {
  context->display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
  TestEGLError("eglGetDisplay()");
  eglInitialize(context->display, 0, 0);
  TestEGLError("eglInitialize()");

  const EGLint best[] = {EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT, EGL_CONFORMANT, EGL_OPENGL_ES2_BIT,
                         EGL_DEPTH_SIZE, 24, EGL_STENCIL_SIZE, 8, EGL_ALPHA_SIZE, 0, EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8,
                         EGL_BLUE_SIZE, 8, EGL_TRANSPARENT_TYPE, EGL_NONE, EGL_NONE};
  const EGLint other[] = {EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT, EGL_CONFORMANT, EGL_OPENGL_ES2_BIT,
                          EGL_DEPTH_SIZE, 16, EGL_STENCIL_SIZE, 8, EGL_ALPHA_SIZE, 0, EGL_RED_SIZE, 5, EGL_GREEN_SIZE, 6,
                          EGL_BLUE_SIZE, 5, EGL_TRANSPARENT_TYPE, EGL_NONE, EGL_NONE};
  std::vector<const EGLint *> wanted;
  wanted.push_back(best);
  wanted.push_back(other);

  for (uint32 i = 0; i < wanted.size(); ++i) {
    EGLint count = 0;
    eglChooseConfig(context->display, wanted[i], 0, 0, &count);
    TestEGLError("eglChooseConfig()");
    REPORT(0x14e, "DroidRenderLayer::InitDisplay(): Found %d configs for attribs %d of %d.", count, i + 1, wanted.size());
    if (count > 0) {
      EGLConfig *configs = new EGLConfig[(uint32)count];
      eglChooseConfig(context->display, wanted[i], configs, count, &count);
      TestEGLError("eglChooseConfig()");
      bool found = false;
      for (uint32 j = 0; j < (uint32)count; ++j) {
        EGLint alpha;
        eglGetConfigAttrib(context->display, configs[j], EGL_ALPHA_SIZE, &alpha);
        if (alpha == 0) {
          REPORT(0x164, "\tFound config with the alpha we want (%d/%d)", j + 1, count);
          context->config = configs[j];
          found = true;
          break;
        }
      }
      if (!found) {
        REPORT(0x170, "\tDidn't find config with the alpha we want.");
        REPORT(0x172, "DroidRenderLayer::InitDisplay(): Using first found config in list.");
        eglChooseConfig(context->display, wanted[i], &context->config, 1, &count);
        TestEGLError("eglChooseConfig()");
      }
      delete[] configs;
      break;
    }
  }

  eglGetConfigAttrib(context->display, context->config, EGL_NATIVE_VISUAL_ID, &context->format);
  TestEGLError("eglGetConfigAttrib()");
  EGLint red, green, blue, alpha, depth;
  eglGetConfigAttrib(context->display, context->config, EGL_RED_SIZE, &red);
  eglGetConfigAttrib(context->display, context->config, EGL_GREEN_SIZE, &green);
  eglGetConfigAttrib(context->display, context->config, EGL_BLUE_SIZE, &blue);
  eglGetConfigAttrib(context->display, context->config, EGL_ALPHA_SIZE, &alpha);
  eglGetConfigAttrib(context->display, context->config, EGL_DEPTH_SIZE, &depth);
  TestEGLError("eglGetConfigAttrib()");

  std::vector<std::pair<std::string, EGLint> > attributes;
  attributes.push_back(std::pair<std::string, EGLint>("EGL_BUFFER_SIZE", EGL_BUFFER_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_ALPHA_SIZE", EGL_ALPHA_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_BLUE_SIZE", EGL_BLUE_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_GREEN_SIZE", EGL_GREEN_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_RED_SIZE", EGL_RED_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_DEPTH_SIZE", EGL_DEPTH_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_STENCIL_SIZE", EGL_STENCIL_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_CONFIG_CAVEAT", EGL_CONFIG_CAVEAT));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_CONFIG_ID", EGL_CONFIG_ID));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_LEVEL", EGL_LEVEL));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_MAX_PBUFFER_HEIGHT", EGL_MAX_PBUFFER_HEIGHT));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_MAX_PBUFFER_PIXELS", EGL_MAX_PBUFFER_PIXELS));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_MAX_PBUFFER_WIDTH", EGL_MAX_PBUFFER_WIDTH));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_NATIVE_RENDERABLE", EGL_NATIVE_RENDERABLE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_NATIVE_VISUAL_ID", EGL_NATIVE_VISUAL_ID));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_NATIVE_VISUAL_TYPE", EGL_NATIVE_VISUAL_TYPE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_SAMPLES", EGL_SAMPLES));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_SAMPLE_BUFFERS", EGL_SAMPLE_BUFFERS));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_SURFACE_TYPE", EGL_SURFACE_TYPE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_TRANSPARENT_TYPE", EGL_TRANSPARENT_TYPE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_TRANSPARENT_BLUE_VALUE", EGL_TRANSPARENT_BLUE_VALUE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_TRANSPARENT_GREEN_VALUE", EGL_TRANSPARENT_GREEN_VALUE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_TRANSPARENT_RED_VALUE", EGL_TRANSPARENT_RED_VALUE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_BIND_TO_TEXTURE_RGB", EGL_BIND_TO_TEXTURE_RGB));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_BIND_TO_TEXTURE_RGBA", EGL_BIND_TO_TEXTURE_RGBA));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_MIN_SWAP_INTERVAL", EGL_MIN_SWAP_INTERVAL));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_MAX_SWAP_INTERVAL", EGL_MAX_SWAP_INTERVAL));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_LUMINANCE_SIZE", EGL_LUMINANCE_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_ALPHA_MASK_SIZE", EGL_ALPHA_MASK_SIZE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_COLOR_BUFFER_TYPE", EGL_COLOR_BUFFER_TYPE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_RENDERABLE_TYPE", EGL_RENDERABLE_TYPE));
  attributes.push_back(std::pair<std::string, EGLint>("EGL_CONFORMANT", EGL_CONFORMANT));
  REPORT(0x1e9, "All render config attribute values:");
  for (uint32 i = 0; i < attributes.size(); ++i) {
    EGLint value;
    eglGetConfigAttrib(context->display, context->config, attributes[i].second, &value);
    REPORT(0x1ee, "\tAttrib '%s', Value: %d", attributes[i].first.c_str(), value);
  }

  ANativeWindow_setBuffersGeometry(context->window, 0, 0, context->format);
  context->surface = eglCreateWindowSurface(context->display, context->config, context->window, 0);
  TestEGLError("eglCreateWindowSurface()");
  const EGLint version[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
  context->context = eglCreateContext(context->display, context->config, 0, version);
  TestEGLError("eglCreateContext()");
  eglMakeCurrent(context->display, context->surface, context->surface, context->context);
  TestEGLError("eglMakeCurrent()");
  eglQuerySurface(context->display, context->surface, EGL_WIDTH, &context->width);
  TestEGLError("eglQuerySurface()");
  eglQuerySurface(context->display, context->surface, EGL_HEIGHT, &context->height);
  TestEGLError("eglQuerySurface()");
}

// Fits the game into the window, with bars at the sides or above and below when the window is too wide or too high for it.
void DroidRenderLayer::FitView(SGraphicsContext *c) {
  if (c->width > c->height) {
    float ratio = (float)c->width / c->height;
    if (CScreen::Instance()->unknown14 < ratio) ratio = CScreen::Instance()->unknown14;
    c->viewWidth = c->height * ratio;
    c->viewHeight = c->height;
    c->viewX = (c->width - c->viewWidth) / 2;
    c->viewY = 0;
    c->viewHeight -= CScreen::Instance()->unknown28 * 2;
    c->viewY += CScreen::Instance()->unknown28;
  } else {
    float ratio = (float)c->height / c->width;
    if (CScreen::Instance()->unknown14 < ratio) ratio = CScreen::Instance()->unknown14;
    c->viewHeight = c->width * ratio;
    c->viewWidth = c->width;
    c->viewX = 0;
    c->viewY = (c->height - c->viewHeight) / 2;
  }
  if (usesWholeWindow) {
    const float x = c->viewX, y = c->viewY;
    CScreen *screen = CScreen::Instance();
    screen->safeLeft = x;
    screen->safeRight = x;
    screen->safeTop = y;
    screen->safeBottom = y;
  }
}

void DroidRenderLayer::BeginFrame() {
  context->mutex.lock();
  const CVec2 size = GetSize();
  CScreen *screen = CScreen::Instance();
  const float left = screen->safeLeft, right = screen->safeRight, top = screen->safeTop;
  if (usesWholeWindow) {
    const float bottom = screen->safeBottom;
    screen = CScreen::Instance();
    screen->unknown0 = RoundToInteger((double)(context->viewWidth / context->scale));
    screen = CScreen::Instance();
    screen->unknown4 = RoundToInteger((double)(context->viewHeight / context->scale));
    screen = CScreen::Instance();
    screen->width = RoundToInteger((double)(context->width / context->scale));
    screen = CScreen::Instance();
    screen->height = RoundToInteger((double)(context->height / context->scale));
    screen = CScreen::Instance();
    screen->hasSafeArea = left + right + top + bottom > 0;
    context->originX = context->viewX;
    context->originY = context->viewY;
  } else {
    screen = CScreen::Instance();
    screen->unknown0 = RoundToInteger((double)(context->viewWidth / context->scale)) - (left + right);
    screen = CScreen::Instance();
    screen->unknown4 = RoundToInteger((double)(context->viewHeight / context->scale));
    screen = CScreen::Instance();
    screen->width = RoundToInteger((double)(context->viewWidth / context->scale));
    screen = CScreen::Instance();
    screen->height = RoundToInteger((double)(context->viewHeight / context->scale));
    screen = CScreen::Instance();
    screen->hasSafeArea = left + right > 0;
    context->originX = left * context->scale + context->viewX;
    context->originY = top * context->scale + context->viewY;
  }
  pixelScale = CVec2(windowSize.x / size.x, windowSize.y / size.y);
  if (context->CanDraw()) {
    ready = true;
    if (usesWholeWindow) {
      glViewport(0, 0, context->width, context->height);
    } else {
      glViewport(context->viewX, context->viewY, context->viewWidth, context->viewHeight);
    }
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    model.Get().SetIdentity();
    projection.Get().SetIdentity();
    Matrix matrix(1);
    const float left = (CScreen::Instance()->unknown0 - CScreen::Instance()->width) * 0.5f;
    const float top = (CScreen::Instance()->unknown4 - CScreen::Instance()->height) * 0.5f;
    if (usesWholeWindow) {
      matrix.SetView(left, left + CScreen::Instance()->width, top + CScreen::Instance()->height, top, 10, -10);
    } else {
      matrix.SetView(left, left + CScreen::Instance()->width, CScreen::Instance()->height, top, 10, -10);
    }
    projection.Get() = matrix;
    view = projection.Get() * model.Get();
  }
  GLRenderLayer::BeginFrame();
}

void DroidRenderLayer::EndFrame() {
  GLRenderLayer::EndFrame();
  if (ready) {
    eglSwapBuffers(context->display, context->surface);
    TestEGLError("eglSwapBuffers");
  }
  ready = false;
  GLenum error = glGetError();
  if (error != GL_NO_ERROR) {
    switch (error) {
      case GL_INVALID_ENUM: REPORT(0xec, "OpenGL error %x, 'GL_INVALID_ENUM'.", error); break;
      case GL_INVALID_VALUE: REPORT(0xef, "OpenGL error %x, 'GL_INVALID_VALUE'.", error); break;
      case GL_INVALID_OPERATION: REPORT(0xf2, "OpenGL error %x, 'GL_INVALID_OPERATION'.", error); break;
      case GL_OUT_OF_MEMORY: REPORT(0xf5, "OpenGL error %x, 'GL_OUT_OF_MEMORY'.", error); break;
      case GL_INVALID_FRAMEBUFFER_OPERATION: REPORT(0xf8, "OpenGL error %x, 'GL_INVALID_FRAMEBUFFER_OPERATION'.", error); break;
      default: REPORT(0xfb, "OpenGL unknown error 0x%x", error); break;
    }
  }
  context->mutex.unlock();
}

CVec2 DroidRenderLayer::GetSize() {
  CVec2 size = CVec2(context->width, context->height) / context->scale;
  return CVec2(RoundToInteger(size.x), RoundToInteger(size.y));
}

void DroidRenderLayer::ReadLimits() {
  GLRenderLayer::ReadLimits();
  glGetString(GL_EXTENSIONS);
  supportsAnySize = true;
}

void DroidRenderLayer::RecreateBuffers() {
  ANativeWindow_setBuffersGeometry(context->window, 0, 0, context->format);
  context->surface = eglCreateWindowSurface(context->display, context->config, context->window, 0);
  TestEGLError("eglCreateWindowSurface()");
  if (context->surface == EGL_NO_SURFACE) {
    if (failures < 5) {
      REPORT(0x212, "Error recreating buffers, delaying to next frame");
      ++failures;
      RenderCommand4();
      return;
    }
  } else {
    failures = 0;
  }
  TestEGLError("eglCreateContext()");
  eglMakeCurrent(context->display, context->surface, context->surface, context->context);
  TestEGLError("eglMakeCurrent()");
  eglQuerySurface(context->display, context->surface, EGL_WIDTH, &context->width);
  TestEGLError("eglQuerySurface()");
  eglQuerySurface(context->display, context->surface, EGL_HEIGHT, &context->height);
  TestEGLError("eglQuerySurface()");
  ready = false;
  glViewport(context->viewX, context->viewY, context->viewWidth, context->viewHeight);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void DroidRenderLayer::SetScissor(const SRect &rect) {
  if (!ready) return;
  glEnable(GL_SCISSOR_TEST);
  const int height = (int)(((float)context->height - context->viewY) / context->scale);
  const int border = (CScreen::Instance()->width - CScreen::Instance()->unknown0) / 2;
  const float x = (int)(pixelScale.x * (rect.at.x + ((float)context->viewX / context->scale + border)));
  const float y = (int)((height - rect.at.y - rect.size.y) * pixelScale.y);
  int left = x, bottom = y;
  int right = x + rect.size.x * pixelScale.x, top = y + rect.size.y * pixelScale.y;
  left = Clamp((double)left, 0.0, (double)context->width);
  right = Clamp((double)right, 0.0, (double)context->width);
  bottom = Clamp((double)bottom, 0.0, (double)context->height);
  top = Clamp((double)top, 0.0, (double)context->height);
  if (const SFrameBuffer *buffer = CRenderToTexture::Instance()->GetActive()) {
    const float scale = buffer->width / (CScreen::Instance()->width * pixelScale.x);
    right = scale * right;
    top = scale * top;
    left = scale * left;
    bottom = scale * bottom;
  }
  glScissor(left, bottom, right - left, top - bottom);
}
