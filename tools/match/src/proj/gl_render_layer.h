// The renderer on OpenGL ES 2. GLRenderLayer, UseVertexFormat, CheckGlError, the GenericToAPI functions, Draw and the two events
// are in the binary, the other names are ours.
#pragma once
#include <deque>
#include <stack>
#include "events.h"
#include "render_commands.h"
#include "render_layer.h"

struct SRect {
  SRect(const CVec2 &at_, float width, float height) : at(at_), size(width, height) {}
  CVec2 at, size;
};

class CVBODataEvent : public IEvent {
public:
  explicit CVBODataEvent(uint32 id_) : id(id_) {}
  uint32 id;
};

class CVBOCreatedEvent : public IEvent {
public:
  CVBOCreatedEvent(uint32 id_, eBufferTarget target_, uint32 buffer_) : id(id_), target(target_), buffer(buffer_) {}
  uint32 id;
  eBufferTarget target;
  uint32 buffer;
};

void GetGLVersion(int *major, int *minor);                                   // 0x7a2fc8

class GLRenderLayer : public CRenderLayer {
public:
  GLRenderLayer();                                                           // 0x7a140c
  virtual ~GLRenderLayer();                                                  // 0x7a14f4
  virtual void EnableAttributes(uint32 wanted);                              // 0x7a1520
  virtual void PrepareShader(CShader *shader);                               // 0x7a1ae0
  virtual void BeginFrame();                                                 // 0x7a2df4
  virtual void EndFrame();                                                   // 0x7a2f00
  virtual void Draw(tRenderQueue *queue);                                    // 0x7a1bbc
  virtual uint32 GenericToAPI_BufferTarget(eBufferTarget target);            // 0x7a1768
  virtual uint32 GenericToAPI_DataUsage(eDataUsage usage);                   // 0x7a17bc
  virtual uint32 GenericToAPI_CullFaceMode(eCullFaceMode mode);              // 0x7a1824
  virtual uint32 GenericToAPI_PixelDataFormat(ePixelDataFormat format);      // 0x7a1880
  virtual uint32 GenericToAPI_PixelDataType(ePixelDataType type);            // 0x7a18d4
  virtual uint32 GenericToAPI_BlendEquation(eBlendEquation equation);        // 0x7a192c
  virtual uint32 GenericToAPI_BlendFunction(eBlendFunc function);            // 0x7a1984
  virtual void CheckError() { CheckGlError("unknown", 0); }                         // 0x78b8f8
  virtual void RecreateBuffers() = 0;
  virtual void Command5(void *data) {}                                       // 0x78b908
  virtual void SetScissor(const SRect &rect) = 0;
  virtual void Command6(bool on) {}                                          // 0x78b90c
  virtual void ReadLimits() = 0;                                             // 0x7a2dac

  static void CheckGlError(const char *file, int line);                      // 0x7a1b5c
  void UseVertexFormat(const SVertexElement *format, void *vertices);        // 0x7a2c74

protected:
  eCullFaceMode cullFaceMode;                                                // +0x12c
  bool cullFace;                                                             // +0x130
  bool ready;                                                                // +0x131
  std::stack<SRect> scissors;                                                // +0x138
  CVec2 viewOffset;                                                          // +0x168
  float viewScale;                                                           // +0x170
  int activeTexture;                                                         // +0x174
};
