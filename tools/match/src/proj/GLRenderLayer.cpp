// BTD5
// MATCH 0x39c7f8 _ZN6IEventD2Ev
// MATCH 0x39c800 _ZN6IEvent7CanWaitEv
// MATCH 0x6f5728 _ZNSt6__ndk16vectorIjNS_9allocatorIjEEE8__appendEm
// NEAR  0x78b8f8 _ZN13GLRenderLayer10CheckErrorEv
// MATCH 0x78b908 _ZN13GLRenderLayer8Command5EPv
// MATCH 0x78b90c _ZN13GLRenderLayer8Command6Eb
// MATCH 0x7a095c __cxx_global_array_dtor
// MATCH 0x7a0ba4 _GLOBAL__sub_I_GLRenderLayer.cpp
// MATCH 0x7a140c _ZN13GLRenderLayerC2Ev
// MATCH 0x7a14f4 _ZN13GLRenderLayerD2Ev
// MATCH 0x7a151c _ZN13GLRenderLayerD0Ev
// MATCH 0x7a1520 _ZN13GLRenderLayer16EnableAttributesEj
// MATCH 0x7a1768 _ZN13GLRenderLayer25GenericToAPI_BufferTargetE13eBufferTarget
// MATCH 0x7a17bc _ZN13GLRenderLayer22GenericToAPI_DataUsageE10eDataUsage
// MATCH 0x7a1824 _ZN13GLRenderLayer25GenericToAPI_CullFaceModeE13eCullFaceMode
// MATCH 0x7a1880 _ZN13GLRenderLayer28GenericToAPI_PixelDataFormatE16ePixelDataFormat
// MATCH 0x7a18d4 _ZN13GLRenderLayer26GenericToAPI_PixelDataTypeE14ePixelDataType
// MATCH 0x7a192c _ZN13GLRenderLayer26GenericToAPI_BlendEquationE14eBlendEquation
// MATCH 0x7a1984 _ZN13GLRenderLayer26GenericToAPI_BlendFunctionE10eBlendFunc
// MATCH 0x7a1ae0 _ZN13GLRenderLayer13PrepareShaderEP7CShader
// MATCH 0x7a1b5c _ZN13GLRenderLayer12CheckGlErrorEPKci
// NEAR  0x7a1bbc _ZN13GLRenderLayer4DrawEPNSt6__ndk15dequeI14SRenderCommandNS0_9allocatorIS2_EEEE
// MATCH 0x7a2c74 _ZN13GLRenderLayer15UseVertexFormatEPK14SVertexElementPv
// MATCH 0x7a2dac _ZN13GLRenderLayer10ReadLimitsEv
// MATCH 0x7a2df4 _ZN13GLRenderLayer10BeginFrameEv
// MATCH 0x7a2f00 _ZN13GLRenderLayer8EndFrameEv
// MATCH 0x7a2fc8 _Z12GetGLVersionPiS_
// MATCH 0x7a305c _ZNSt6__ndk112__deque_baseI5SRectNS_9allocatorIS1_EEED2Ev
// MATCH 0x7a3118 _ZN13CVBODataEventD0Ev
// MATCH 0x7a311c _ZN16CVBOCreatedEventD0Ev
// MATCH 0x7a3120 _ZNSt6__ndk15dequeI5SRectNS_9allocatorIS1_EEE19__add_back_capacityEv
// MATCH 0x7a3714 _ZNSt6__ndk114__split_bufferIP5SRectNS_9allocatorIS2_EEE9push_backEOS2_
// MATCH 0x7a38c0 _ZNSt6__ndk114__split_bufferIP5SRectNS_9allocatorIS2_EEE10push_frontEOS2_
// MATCH 0x7a3a74 _ZNSt6__ndk15dequeI5SRectNS_9allocatorIS1_EEE13shrink_to_fitEv
// MATCH 0x7a3b38 _ZNSt6__ndk114__split_bufferIP5SRectNS_9allocatorIS2_EEE13shrink_to_fitEv

#include <algorithm>
#include <vector>
#include <cstdlib>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/shaders.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "assert_reporter.h"
#include "gl_render_layer.h"
#include "render_batches.h"
#include "render_to_texture.h"
#include "screen.h"

struct SProjection { Matrix matrix; };
#define REPORT(line, ...) \
  NKAssertReporter::Instance().Report("Platform/OpenGL/GLRenderLayer.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

static std::vector<GLenum> comparisons;  // 0xbe7880

const GLenum ComponentTypeToGLType(const eComponentType type) {
  switch (type) {
    case COMPONENT_INT8: return GL_BYTE;
    case COMPONENT_UINT8: return GL_UNSIGNED_BYTE;
    case COMPONENT_INT16: return GL_SHORT;
    case COMPONENT_UINT16: return GL_UNSIGNED_SHORT;
    case COMPONENT_INT32: return 0x1404;
    case COMPONENT_UINT32: return GL_UNSIGNED_INT;
    case COMPONENT_FLOAT: return GL_FLOAT;
  }
  REPORT(0x27, "Unknown component type %lu", type);
  return 0;
}

static inline GLenum PrimitiveToGL(int primitive) {
  switch (primitive) {
    case PRIMITIVE_0: return GL_TRIANGLES;
    case PRIMITIVE_1: return GL_TRIANGLE_STRIP;
    case PRIMITIVE_2: return GL_TRIANGLE_FAN;
    case PRIMITIVE_3: return GL_LINES;
    case PRIMITIVE_4: return GL_LINE_STRIP;
    case PRIMITIVE_5: return GL_LINE_LOOP;
    case PRIMITIVE_6: return GL_POINTS;
  }
  return 0;
}

GLRenderLayer::GLRenderLayer() : cullFaceMode(CULL_BACK), cullFace(false), ready(false), viewScale(1), activeTexture(0) {
  comparisons.resize(8);
  comparisons[0] = GL_NEVER;
  comparisons[1] = GL_LESS;
  comparisons[2] = GL_EQUAL;
  comparisons[3] = GL_LEQUAL;
  comparisons[4] = GL_GREATER;
  comparisons[5] = GL_NOTEQUAL;
  comparisons[6] = GL_GEQUAL;
  comparisons[7] = GL_ALWAYS;
}

GLRenderLayer::~GLRenderLayer() {}

void GLRenderLayer::EnableAttributes(uint32 wanted) {
  uint32 old = attributes;
  uint32 changed = old ^ wanted;
  for (uint32 i = 0; i < 13; ++i) {
    uint32 bit = 1 << i;
    if (changed & bit & old) {
      glDisableVertexAttribArray(i);
    } else if (changed & bit & wanted) {
      glEnableVertexAttribArray(i);
    }
  }
  attributes = wanted;
}

uint32 GLRenderLayer::GenericToAPI_BufferTarget(eBufferTarget target) {
  switch (target) {
    case BUFFER_VERTICES: return GL_ARRAY_BUFFER;
    case BUFFER_INDICES: return GL_ELEMENT_ARRAY_BUFFER;
  }
  REPORT(0x7f, "Unhandled buffer target: %d.", target);
  return GL_ARRAY_BUFFER;
}

uint32 GLRenderLayer::GenericToAPI_DataUsage(eDataUsage usage) {
  switch (usage) {
    case USAGE_STREAM: return GL_STREAM_DRAW;
    case USAGE_STATIC: return GL_STATIC_DRAW;
    case USAGE_DYNAMIC: return GL_DYNAMIC_DRAW;
  }
  REPORT(0x96, "Unhandled data usage: %d.", usage);
  return GL_DYNAMIC_DRAW;
}

uint32 GLRenderLayer::GenericToAPI_CullFaceMode(eCullFaceMode mode) {
  switch (mode) {
    case CULL_FRONT: return GL_FRONT;
    case CULL_BACK: return GL_BACK;
    case CULL_BOTH: return GL_FRONT_AND_BACK;
  }
  REPORT(0xa7, "Unhandled cull-face-mode: %d.", mode);
  return GL_BACK;
}

uint32 GLRenderLayer::GenericToAPI_PixelDataFormat(ePixelDataFormat format) {
  switch (format) {
    case PIXELS_ALPHA: return GL_ALPHA;
    case PIXELS_RGB: return GL_RGB;
    case PIXELS_RGBA: return GL_RGBA;
    case PIXELS_LUMINANCE: return GL_LUMINANCE;
    case PIXELS_LUMINANCE_ALPHA: return GL_LUMINANCE_ALPHA;
  }
  REPORT(0xba, "Unhandled pixel data format: %d.", format);
  return GL_RGBA;
}

uint32 GLRenderLayer::GenericToAPI_PixelDataType(ePixelDataType type) {
  switch (type) {
    case PIXELS_8888: return GL_UNSIGNED_BYTE;
    case PIXELS_565: return GL_UNSIGNED_SHORT_5_6_5;
    case PIXELS_4444: return GL_UNSIGNED_SHORT_4_4_4_4;
    case PIXELS_5551: return GL_UNSIGNED_SHORT_5_5_5_1;
  }
  REPORT(0xcc, "Unhandled pixel data type: %d.", type);
  return GL_UNSIGNED_SHORT_4_4_4_4;
}

uint32 GLRenderLayer::GenericToAPI_BlendEquation(eBlendEquation equation) {
  switch (equation) {
    case BLEND_ADD: return GL_FUNC_ADD;
    case BLEND_SUBTRACT: return GL_FUNC_SUBTRACT;
    case BLEND_REVERSE_SUBTRACT: return GL_FUNC_REVERSE_SUBTRACT;
  }
  REPORT(0xdd, "Unhandled blend equation: %d.", equation);
  return 0;
}

uint32 GLRenderLayer::GenericToAPI_BlendFunction(eBlendFunc function) {
  switch (function) {
    case BLEND_ZERO: return GL_ZERO;
    case BLEND_ONE: return GL_ONE;
    case BLEND_SRC_COLOUR: return GL_SRC_COLOR;
    case BLEND_ONE_MINUS_SRC_COLOUR: return GL_ONE_MINUS_SRC_COLOR;
    case BLEND_DST_COLOUR: return GL_DST_COLOR;
    case BLEND_ONE_MINUS_DST_COLOUR: return GL_ONE_MINUS_DST_COLOR;
    case BLEND_SRC_ALPHA: return GL_SRC_ALPHA;
    case BLEND_ONE_MINUS_SRC_ALPHA: return GL_ONE_MINUS_SRC_ALPHA;
    case BLEND_DST_ALPHA: return GL_DST_ALPHA;
    case BLEND_ONE_MINUS_DST_ALPHA: return GL_ONE_MINUS_DST_ALPHA;
    case BLEND_SRC_ALPHA_SATURATE: return GL_SRC_ALPHA_SATURATE;
    case BLEND_CONSTANT_COLOUR: return GL_CONSTANT_COLOR;
    case BLEND_ONE_MINUS_CONSTANT_COLOUR: return GL_ONE_MINUS_CONSTANT_COLOR;
    case BLEND_CONSTANT_ALPHA: return GL_CONSTANT_ALPHA;
    case BLEND_ONE_MINUS_CONSTANT_ALPHA: return GL_ONE_MINUS_CONSTANT_ALPHA;
  }
  REPORT(0xfa, "Unhandled blend func: %d.", function);
  return GL_ONE;
}

void GLRenderLayer::PrepareShader(CShader *shader) {
  view = projection.Get() * model.Get();
  if (shader) {
    SShaderParameter *parameter = shader->Get(PARAMETER_MODEL_VIEW_PROJECTION);
    if (parameter) parameter->SetValue(&view, sizeof(Matrix), 0);
  }
}

void GLRenderLayer::CheckGlError(const char *file, int line) {
  GLenum error = glGetError();
  if (error != GL_NO_ERROR) REPORT(0x12a, "GL error (%s:%d): %x\n", file, line, error);
}

static SRect GetScreenRect() {
  return SRect((CVec2(CScreen::Instance()->width, CScreen::Instance()->height) -
                CVec2(CScreen::Instance()->unknown0, CScreen::Instance()->unknown4)) * -0.5f,
               CScreen::Instance()->width, CScreen::Instance()->height);
}

static const GLenum kStencilOperations[] = {GL_KEEP, GL_ZERO, GL_REPLACE, GL_INCR, GL_INCR_WRAP, GL_DECR, GL_DECR_WRAP, GL_INVERT};

void GLRenderLayer::Draw(tRenderQueue *queue) {
  lastDrawCalls = drawCalls;
  drawCalls = 0;
  while (!queue->empty()) {
    const SRenderCommand &command = queue->front();
    void *data = command.data;
    switch (command.type) {
      case DRAW_BATCH: {
        CVBORenderBatch *batch = (CVBORenderBatch *)data;
        if (ready) {
          switch (batch->mode) {
            case RENDER_SPRITES:
            case RENDER_MODE_1:
            case RENDER_MODE_2:
            case RENDER_MODE_3:
            case RENDER_MODE_4:
            case RENDER_MODE_5:
            case RENDER_MODE_6:
            case RENDER_MODE_7: {
              if (batch->mode == RENDER_MODE_7) {
                model.Push();
                model.Get() = batch->matrix;
              }
              ApplyShader();
              UseVertexFormat(batch->format, batch->vertices);
              GLenum primitive = PrimitiveToGL(batch->primitive);
              if (batch->indexCount) {
                glDrawElements(primitive, batch->indexCount, GL_UNSIGNED_SHORT, batch->indices);
              } else {
                glDrawArrays(primitive, 0, batch->count);
              }
              vertexCount += batch->count;
              ++drawCalls;
              if (batch->mode == RENDER_MODE_7) model.Pop();
              break;
            }
            case RENDER_VBO: {
              if (batch->transparent) {
                glDepthMask(GL_FALSE);
                glEnable(GL_BLEND);
              } else {
                glDepthMask(GL_TRUE);
                glDisable(GL_BLEND);
              }
              ApplyShader();
              glBindBuffer(GL_ARRAY_BUFFER, batch->vertexBuffer);
              glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, batch->indexBuffer);
              UseVertexFormat(batch->format, 0);
              GLenum primitive = PrimitiveToGL(batch->primitive);
              if (batch->indexCount) {
                glDrawElements(primitive, batch->indexCount, GL_UNSIGNED_SHORT, batch->indices);
              } else {
                glDrawArrays(primitive, 0, batch->count);
              }
              glBindBuffer(GL_ARRAY_BUFFER, 0);
              glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
              if (batch->transparent) {
                glDepthMask(GL_TRUE);
              } else {
                glEnable(GL_BLEND);
              }
              ++drawCalls;
              break;
            }
            default: REPORT(0x1cb, "Unhandled render mode: %d.", batch->mode); break;
          }
        }
        break;
      }
      case BIND_TEXTURE: {
        STextureSlot *slot = (STextureSlot *)data;
        if (ready) {
          uint32 texture = slot->texture->id;
          if (texture) {
            const int unit = slot->slot;
            if (unit != activeTexture) {
              glActiveTexture(GL_TEXTURE0 + unit);
              activeTexture = unit;
            }
            glBindTexture(GL_TEXTURE_2D, texture);
            if (activeTexture != 0) {
              glActiveTexture(GL_TEXTURE0);
              activeTexture = 0;
            }
          }
        }
        delete slot;
        break;
      }
      case PUSH_SCISSOR: {
        SScissor *scissor = (SScissor *)data;
        if (ready) {
          float x = scissor->at.x, y = scissor->at.y, width = scissor->size.x, height = scissor->size.y;
          const SFrameBuffer *target = CRenderToTexture::Instance()->GetActive();
          if (target && scissor->scaled) {
            float scale = (float)target->height / CScreen::Instance()->height;
            float border = CScreen::Instance()->scale * -((CScreen::Instance()->width - CScreen::Instance()->unknown0) / 2);
            x = (x + border) * scale;
            y *= scale;
            width *= scale;
            height *= scale;
          }
          x -= viewOffset.x;
          y -= viewOffset.y;
          // The original tests `target` again here, this compiles into two copies of the lines above. With a call before the test
          // every other instruction of the function is the same.
          if (target) y = CScreen::Instance()->unknown4 - y - height;
          width *= viewScale;
          y *= viewScale;
          x *= viewScale;
          height *= viewScale;
          float left = x, top = y, right = x + width, bottom = y + height;
          if (!scissors.empty()) {
            const SRect &last = scissors.top();
            left = std::max(left, last.at.x);
            top = std::max(top, last.at.y);
            right = std::max(left, std::min(right, last.at.x + last.size.x));
            bottom = std::max(top, std::min(bottom, last.at.y + last.size.y));
          }
          const CVec2 corner(left, top);
          scissors.push(SRect(corner, right - left, bottom - top));
          SetScissor(scissors.top());
        }
        delete scissor;
        break;
      }
      case POP_SCISSOR:
        if (ready && !scissors.empty()) {
          scissors.pop();
          if (!scissors.empty()) {
            SetScissor(scissors.top());
          } else {
            glDisable(GL_SCISSOR_TEST);
          }
        }
        break;
      case COMMAND_4: RecreateBuffers(); break;
      case COMMAND_5: {
        Command5(data);
        delete (int *)data;
        break;
      }
      case COMMAND_6: {
        bool *on = (bool *)data;
        Command6(*on);
        delete on;
        break;
      }
      case COMMAND_7: {
        SToggle *toggle = (SToggle *)data;
        switch (toggle->state) {
          case TOGGLE_DEPTH_TEST:
            if (toggle->value) {
              glEnable(GL_DEPTH_TEST);
            } else {
              glDisable(GL_DEPTH_TEST);
            }
            break;
          case TOGGLE_DEPTH_FUNCTION: glDepthFunc(comparisons[toggle->bits]); break;
          case TOGGLE_CULL_FACE: {
            bool on = toggle->value != 0;
            if (cullFace != on) {
              cullFace = on;
              if (on) {
                glEnable(GL_CULL_FACE);
              } else {
                glDisable(GL_CULL_FACE);
              }
            }
            break;
          }
          case TOGGLE_CULL_FACE_MODE:
            if (toggle->value != cullFaceMode) {
              cullFaceMode = (eCullFaceMode)toggle->value;
              glCullFace(GenericToAPI_CullFaceMode(cullFaceMode));
            }
            break;
          case TOGGLE_BLEND:
            if (toggle->value) {
              glEnable(GL_BLEND);
            } else {
              glDisable(GL_BLEND);
            }
            break;
          case TOGGLE_BLEND_FUNCTION: {
            const eBlendFunc source = (eBlendFunc)(toggle->bits >> 16), destination = (eBlendFunc)(toggle->bits & 0xff);
            const GLenum from = GenericToAPI_BlendFunction(source);
            const GLenum to = GenericToAPI_BlendFunction(destination);
            glBlendFunc(from, to);
            break;
          }
          case TOGGLE_BLEND_EQUATION: glBlendEquation(GenericToAPI_BlendEquation((eBlendEquation)toggle->value)); break;
          case TOGGLE_COLOUR_MASK: {
            uint32 value = toggle->bits;
            glColorMask((value & 0xff000000) != 0, (value & 0xff0000) != 0, (value & 0xff00) != 0, (value & 0xff) != 0);
            break;
          }
          case TOGGLE_DEPTH_MASK: glDepthMask(toggle->value != 0); break;
          case TOGGLE_POLYGON_OFFSET:
            if (toggle->value) {
              glEnable(GL_POLYGON_OFFSET_FILL);
            } else {
              glDisable(GL_POLYGON_OFFSET_FILL);
            }
            break;
          case TOGGLE_POLYGON_OFFSET_FACTOR: {
            float units = 0;
            glGetFloatv(GL_POLYGON_OFFSET_UNITS, &units);
            glPolygonOffset(toggle->number, units);
            break;
          }
          case TOGGLE_POLYGON_OFFSET_UNITS: {
            float factor = 0;
            glGetFloatv(GL_POLYGON_OFFSET_FACTOR, &factor);
            const float number = toggle->number;
            glPolygonOffset(factor, number);
            break;
          }
          case TOGGLE_CLEAR: {
            GLbitfield mask = 0;
            if (toggle->bits & 4) mask |= GL_COLOR_BUFFER_BIT;
            if (toggle->bits & 1) mask |= GL_DEPTH_BUFFER_BIT;
            if (toggle->bits & 2) mask |= GL_STENCIL_BUFFER_BIT;
            glClear(mask);
            break;
          }
          case TOGGLE_STENCIL_TEST:
            if (toggle->value) {
              glEnable(GL_STENCIL_TEST);
            } else {
              glDisable(GL_STENCIL_TEST);
            }
            break;
          case TOGGLE_STENCIL_FUNCTION: glStencilFunc(comparisons[toggle->bits >> 16], toggle->bits & 0xff, 0xffff); break;
          case TOGGLE_STENCIL_MASK: glStencilMask(toggle->bits); break;
          case TOGGLE_STENCIL_OPERATION: glStencilOp(GL_KEEP, GL_KEEP, kStencilOperations[toggle->bits]); break;
          default: REPORT(0x304, "Unhandled toggle state: %d.", toggle->state); break;
        }
        delete toggle;
        break;
      }
      case COMMAND_8: {
        SNewShader *shader = (SNewShader *)data;
        if (shader->vertex == "" || shader->fragment == "") {
          shaders->AddShader(shader->name);
        } else {
          shaders->AddShader(shader->name, shader->vertex, shader->fragment);
        }
        delete shader;
        break;
      }
      case USE_SHADER: {
        size_t *id = (size_t *)data;
        SetShader(*id);
        delete id;
        break;
      }
      case SET_UNIFORM: {
        SUniform *uniform = (SUniform *)data;
        CShader *shader = shaders->GetShader(uniform->shader);
        if (shader) {
          SShaderParameter *parameter = uniform->id ? shader->Find(uniform->id) : shader->Find(uniform->name);
          if (parameter) {
            parameter->SetValue(uniform->value, uniform->size, uniform->offset);
          } else {
            REPORT(0x358, "Attempting to set shader '%s' parameter for an unknown parameter '%s'/FNV( %d ) (has the parameter been optimised out?)", shader->name.c_str(), uniform->name.c_str(), uniform->id);
          }
        } else {
          REPORT(0x35d, "Attempting to set shader parameter for an unknown shader id: '%lu'", uniform->shader);
        }
        free(uniform->value);
        delete uniform;
        break;
      }
      case SET_VIEW: {
        SView *v = (SView *)data;
        if (v->pop) {
          viewOffset = CVec2(0, 0);
          viewScale = 1;
          projection.Pop();
        } else {
          Matrix matrix(1);
          const bool flipped = CRenderToTexture::Instance()->GetActive() != 0;
          if (flipped) matrix.SetView(v->edges[0], v->edges[1], v->edges[2], v->edges[3], 10, -10);
          else matrix.SetView(v->edges[0], v->edges[1], v->edges[3], v->edges[2], 10, -10);
          projection.Push();
          projection.Get() = matrix;
          viewScale = CScreen::Instance()->width / (v->edges[1] - v->edges[0]);
          viewOffset = CVec2(v->edges[0], v->edges[2]) + (CVec2(CScreen::Instance()->width, CScreen::Instance()->height) -
                                                    CVec2(CScreen::Instance()->unknown0, CScreen::Instance()->unknown4)) * 0.5f / viewScale;
        }
        delete v;
        PrepareShader(shader);
        break;
      }
      case SET_PROJECTION: {
       SProjection *p = (SProjection *)data;
        projection.Get() = p->matrix;
        delete p;
        break;
      }
      case PUSH_PROJECTION: projection.Push(); break;
      case POP_PROJECTION: projection.Pop(); break;
      case DRAW_INTO_TEXTURE: {
        SDrawIntoTexture *setup = (SDrawIntoTexture *)data;
        CRenderToTexture *targets = CRenderToTexture::Instance();
        targets->SetActiveFrameBuffer(setup->name, setup->offset, setup->scale, projection);
        PrepareShader(shader);
        shaders->Apply(shader);
        if (setup->clear) {
          GLbitfield mask = GL_COLOR_BUFFER_BIT;
          if (targets->GetActive() && targets->GetActive()->hasDepth) mask |= GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT;
          glClear(mask);
        }
        if (CRenderToTexture::Instance()->GetActive()) {
          scissors = std::stack<SRect>();
          glDisable(GL_SCISSOR_TEST);
        } else {
          glEnable(GL_SCISSOR_TEST);
          scissors = std::stack<SRect>();
          scissors.push(GetScreenRect());
          SetScissor(scissors.top());
        }
        delete setup;
        break;
      }
      case NEW_BUFFER: {
        SNewBuffer *b = (SNewBuffer *)data;
        if (*b->buffer) {
          glDeleteBuffers(1, b->buffer);
          *b->buffer = 0;
        }
        if (b->create) glGenBuffers(1, b->buffer);
        delete b;
        break;
      }
      case BIND_BUFFER: {
        SBindBuffer *b = (SBindBuffer *)data;
        glBindBuffer(GenericToAPI_BufferTarget(b->target), b->buffer);
        delete b;
        break;
      }
      case FILL_BUFFER: {
        SFillBuffer *b = (SFillBuffer *)data;
        glBufferData(GenericToAPI_BufferTarget(b->target), b->size, b->data, GenericToAPI_DataUsage(b->usage));
        if (b->events) b->events->Send(new CVBODataEvent(b->id));
        delete b;
        break;
      }
      case NEW_FILLED_BUFFER: {
        SFillBuffer *b = (SFillBuffer *)data;
        GLuint buffer;
        glGenBuffers(1, &buffer);
        glBindBuffer(GenericToAPI_BufferTarget(b->target), buffer);
        glBufferData(GenericToAPI_BufferTarget(b->target), b->size, b->data, GenericToAPI_DataUsage(b->usage));
        if (b->events) {
          b->events->Send(new CVBOCreatedEvent(b->id, b->target, buffer));
          b->events->Send(new CVBODataEvent(b->id));
        }
        delete b;
        break;
      }
      case DRAW_BUFFER: {
        SDrawBuffer *b = (SDrawBuffer *)data;
        glBindBuffer(GL_ARRAY_BUFFER, b->vertices);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, b->indices);
        UseVertexFormat(b->format, 0);
        glDrawElements(PrimitiveToGL(b->primitive), b->count, GL_UNSIGNED_SHORT, b->firstIndex);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        ++drawCalls;
        delete b;
        break;
      }
    }
    queue->pop_front();
  }
}

void GLRenderLayer::UseVertexFormat(const SVertexElement *format, void *vertices) {
  if (!format) {
    REPORT(0x435, "No Vertex Format Supplied");
    return;
  }
  uint32 wanted = 0;
  for (; format->attribute != (uint32)-1; ++format) {
    wanted |= 1 << format->attribute;
    glVertexAttribPointer(format->attribute, format->components, ComponentTypeToGLType(format->type), format->normalised, format->stride,
                          (char *)vertices + format->offset);
  }
  EnableAttributes(wanted);
}

void GLRenderLayer::ReadLimits() {
  GLint size;
  glGetIntegerv(GL_MAX_TEXTURE_SIZE, &size);
  CScreen *screen = CScreen::Instance();
  screen->largestTexture = size;
  GLint texture = 0;
  glGetIntegerv(GL_ACTIVE_TEXTURE, &texture);
  activeTexture = texture;
}

void GLRenderLayer::BeginFrame() {
  glEnable(GL_SCISSOR_TEST);
  scissors.push(GetScreenRect());
  SetScissor(scissors.top());
}

void GLRenderLayer::EndFrame() {
  if (!scissors.empty()) {
    scissors = std::stack<SRect>();
    glDisable(GL_SCISSOR_TEST);
  }
}

void GetGLVersion(int *major, int *minor) {
  const char *text = (const char *)glGetString(GL_VERSION);
  *major = 1;
  *minor = 0;
  if (text) {
    while (*text < '0' || *text > '9') ++text;
    *major = atoi(text);
    if (strlen(text) > 1 && text[1] == '.') {
      *minor = atoi(text + 2);
    } else {
      *minor = 0;
    }
  }
}
