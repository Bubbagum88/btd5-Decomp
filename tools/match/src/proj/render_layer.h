// The part of the renderer that isn't of a graphics library. CRenderLayer and CShaderManager are in the binary, the rest of the names is ours.
#pragma once
#include "matrix.h"
#include "render_queue.h"
#include "shader_manager.h"

typedef Vec2 CVec2;
typedef std::deque<SRenderCommand> tRenderQueue;
struct SGraphicsContext;
struct SRenderSystems;

// What the layer is asked for, as opposed to what OpenGL calls it. The names of the types are in the binary.
enum eBufferTarget { BUFFER_VERTICES, BUFFER_INDICES };
enum eDataUsage { USAGE_STREAM = 0, USAGE_STATIC = 3, USAGE_DYNAMIC = 6 };
enum eCullFaceMode { CULL_FRONT = 1, CULL_BACK = 2, CULL_BOTH = 3 };
enum ePixelDataFormat { PIXELS_ALPHA, PIXELS_RGB, PIXELS_RGBA, PIXELS_LUMINANCE, PIXELS_LUMINANCE_ALPHA };
enum ePixelDataType { PIXELS_8888, PIXELS_565, PIXELS_4444, PIXELS_5551 };
enum eBlendEquation { BLEND_ADD, BLEND_SUBTRACT, BLEND_REVERSE_SUBTRACT };
enum eBlendFunc {
  BLEND_ZERO = 0x1, BLEND_ONE = 0x2, BLEND_SRC_COLOUR = 0x4, BLEND_ONE_MINUS_SRC_COLOUR = 0x8, BLEND_DST_COLOUR = 0x10,
  BLEND_ONE_MINUS_DST_COLOUR = 0x20, BLEND_SRC_ALPHA = 0x40, BLEND_ONE_MINUS_SRC_ALPHA = 0x80, BLEND_DST_ALPHA = 0x100,
  BLEND_ONE_MINUS_DST_ALPHA = 0x200, BLEND_SRC_ALPHA_SATURATE = 0x400, BLEND_CONSTANT_COLOUR = 0x800,
  BLEND_ONE_MINUS_CONSTANT_COLOUR = 0x1000, BLEND_CONSTANT_ALPHA = 0x2000, BLEND_ONE_MINUS_CONSTANT_ALPHA = 0x4000
};

class CRenderLayer {
public:
  static int drawCalls, lastDrawCalls;             // 0xbffe7c and 0xbffe78, of this frame and the one before

  CRenderLayer();                                  // 0x826428
  virtual ~CRenderLayer();                         // 0x826490
  virtual void Unknown2() = 0;
  virtual void Destroy() = 0;
  virtual void Create(SRenderSystems *systems, SGraphicsContext *context) = 0;
  virtual bool SetShader(const size_t &id);        // 0x8264bc
  virtual void EnableAttributes(uint32 wanted) = 0;
  virtual void PrepareShader(CShader *shader) = 0;
  virtual void BeginFrame() = 0;
  virtual void EndFrame() = 0;
  virtual void Draw(tRenderQueue *queue) = 0;
  virtual CVec2 GetSize() = 0;
  virtual uint32 GenericToAPI_BufferTarget(eBufferTarget target) = 0;
  virtual uint32 GenericToAPI_DataUsage(eDataUsage usage) = 0;
  virtual uint32 GenericToAPI_CullFaceMode(eCullFaceMode mode) = 0;
  virtual uint32 GenericToAPI_PixelDataFormat(ePixelDataFormat format) = 0;
  virtual uint32 GenericToAPI_PixelDataType(ePixelDataType type) = 0;
  virtual uint32 GenericToAPI_BlendEquation(eBlendEquation equation) = 0;
  virtual uint32 GenericToAPI_BlendFunction(eBlendFunc function) = 0;
  virtual void CheckError() = 0;
  void ApplyShader();                              // 0x82658c

protected:
  CBaseFileIO *files;
  Matrix view;                                     // +0x10
  CMatrixStack projection, model;                  // +0x50, +0xb0
  CShaderManager *shaders;                         // +0x110
  CShader *shader;
  uint32 attributes;                               // +0x120, one bit for each vertex attribute that is on
  int lastVertexCount;                             // +0x124, drawn in the frame before
  int vertexCount;                                 // +0x128, drawn in this frame
};
