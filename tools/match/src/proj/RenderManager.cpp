// BTD5
// MATCH 0x826f3c _ZN14CRenderManager5ResetEv
// NEAR  0x826f98 _ZN14CRenderManager3GetEP23CBasePositionableObject
// MATCH 0x827190 _ZN14CRenderManager3GetE11eRenderMode16eRenderPrimitivePK14SVertexElementRK12SRenderState
// MATCH 0x8272e4 _ZN14CRenderManager8SetStateERK12SRenderState
// MATCH 0x826e4c _ZN14CRenderManager8InstanceEv
// MATCH 0x826e9c _ZN14CRenderManager6SubmitERK14SRenderCommand
// MATCH 0x826ef8 _ZN14CRenderManager5FlushEv
#include "assert_reporter.h"
#include "render_batches.h"
#include "renderable.h"

// SYM 0xc00284 drawsLines
__attribute__((visibility("hidden"))) extern int drawsLines;                               // 0xc00284, not 0: every object gets its own batch
// SYM 0xc00030 colourShader
__attribute__((visibility("hidden"))) extern size_t colourShader;                          // 0xc00030, hash of the name of the shader without a texture
// SYM 0xc05060 vboVertex
__attribute__((visibility("hidden"))) extern const SVertexElement vboVertex[];             // 0xc05060
// SYM 0xb5e460 textureVertex
extern const SVertexElement textureVertex[];   // 0xc05000
// SYM 0xb5e468 colourVertex
extern const SVertexElement colourVertex[];    // 0xc050c0

static CRenderManager *manager;                      // 0xbfff68

namespace {
typedef int eBaseObjectType;

eRenderMode GetObjectTypeRenderMode(const eBaseObjectType type) {
  switch (type) {
  case 0: return RENDER_SPRITES;
  case 1: return RENDER_MODE_1;
  case 2: return RENDER_MODE_2;
  case 3: return RENDER_MODE_3;
  case 4: return RENDER_MODE_4;
  case 5: return RENDER_MODE_5;
  case 6: return RENDER_MODE_6;
  case 7: return RENDER_MODE_7;
  case 8: return RENDER_VBO;
  default:
    NKAssertReporter::Instance().Report("Graphics/Render/RenderManager.cpp", __PRETTY_FUNCTION__, 38, "Unknown base object type (%d)", type);
    return RENDER_MODES;
  }
}

eRenderPrimitive GetRenderModePrimitive(const eRenderMode mode) {
  switch (mode) {
  case RENDER_SPRITES:
  case RENDER_MODE_1:
  case RENDER_MODE_7:
  case RENDER_VBO: return PRIMITIVE_0;
  case RENDER_MODE_3: return PRIMITIVE_4;
  case RENDER_MODE_2: return PRIMITIVE_3;
  case RENDER_MODE_4: return PRIMITIVE_6;
  case RENDER_MODE_5: return PRIMITIVE_2;
  case RENDER_MODE_6: return PRIMITIVE_1;
  default:
    NKAssertReporter::Instance().Report("Graphics/Render/RenderManager.cpp", __PRETTY_FUNCTION__, 62, "Unknown render mode (%d)", mode);
    return PRIMITIVE_0;
  }
}

template <class T> T &At(CBasePositionableObject &object, size_t offset) { return *(T *)((char *)&object + offset); }
void UpdateUniforms(CBasePositionableObject &object);   // 0x87977c

size_t GetObjectShaderId(const eBaseObjectType type, CBasePositionableObject &object) {
  switch (type) {
  case 0: return At<size_t>(object, 0xf0);
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6: return colourShader;
  case 7: return At<size_t>(object, 0x1e8);
  case 8: return At<size_t>(object, 0x168);
  default:
    NKAssertReporter::Instance().Report("Graphics/Render/RenderManager.cpp", __PRETTY_FUNCTION__, 101, "Unknown base object type (%d)", type);
    return 0;
  }
}

CTexture *GetObjectTexture(const eBaseObjectType type, CBasePositionableObject &object) {
  switch (type) {
  case 0: return At<CTexture *>(object, 0xe8);
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6: return 0;
  case 7: return At<CTexture *>(object, 0xd8);
  case 8: {
    CTexture *texture = At<CTexture *>(object, 0x130);
    if (At<bool>(object, 0x149)) UpdateUniforms(object);
    return texture;
  }
  default:
    NKAssertReporter::Instance().Report("Graphics/Render/RenderManager.cpp", __PRETTY_FUNCTION__, 140, "Unknown base object type (%d)", type);
    return 0;
  }
}

const SVertexElement *GetRenderModeVertexFormat(const eRenderMode mode) {
  switch (mode) {
  case RENDER_SPRITES: return textureVertex;
  case RENDER_MODE_1:
  case RENDER_MODE_2:
  case RENDER_MODE_3:
  case RENDER_MODE_4:
  case RENDER_MODE_5:
  case RENDER_MODE_6: return colourVertex;
  case RENDER_MODE_7:
  case RENDER_VBO: return vboVertex;
  default:
    NKAssertReporter::Instance().Report("Graphics/Render/RenderManager.cpp", __PRETTY_FUNCTION__, 168, "Unknown render mode (%d)", mode);
    return 0;
  }
}

// Shapes that can't go on in the same batch.
int IsSingle(int primitive) {
  switch (primitive) {
  case PRIMITIVE_1:
  case PRIMITIVE_2:
  case PRIMITIVE_4:
  case PRIMITIVE_5: return true;
  default: return false;
  }
}
}  // namespace

CRenderManager *CRenderManager::Instance() {
  if (!manager) manager = new CRenderManager;
  return manager;
}

void CRenderManager::Submit(const SRenderCommand &command) {
  if (current) Flush();
  CRenderQueue::Instance()->Add(command);
}

void CRenderManager::Flush() {
  if (current && current->count) CRenderQueue::Instance()->Add(SRenderCommand(DRAW_BATCH, current));
  current = 0;
}

void CRenderManager::Reset() {
  memset(textures, 0, sizeof textures);
  shader = 0;
  Flush();
}

IRenderBatch *CRenderManager::Get(CBasePositionableObject *o) {
  if (!collects) return current;
  eBaseObjectType type = At<int>(*o, 0xa4);
  eRenderMode mode = GetObjectTypeRenderMode(type);
  eRenderPrimitive primitive = GetRenderModePrimitive(mode);
  size_t shader = GetObjectShaderId(type, *o);
  CTexture *texture = GetObjectTexture(type, *o);
  const SVertexElement *format = GetRenderModeVertexFormat(mode);
  SRenderState state;
  state.shader = shader;
  state.textures[0] = texture;
  state.textureCount = 1;
  return Get(mode, primitive, format, state);
}

IRenderBatch *CRenderManager::Get(eRenderMode mode, eRenderPrimitive primitive, const SVertexElement *format, const SRenderState &state) {
  if (collects) {
    bool ends = !current || mode == RENDER_MODE_7 || mode == RENDER_VBO || drawsLines;
    ends |= IsSingle(primitive);
    if (!ends && current) ends = (current->primitive != primitive) | (current->format != format);
    bool changes = SetState(state);
    if (ends || changes) {
      Flush();
      if (mode == RENDER_VBO) {
        current = CRenderQueue::Instance()->NewVBOBatch(format, primitive);
      } else {
        current = CRenderQueue::Instance()->NewBatch(format, mode, primitive);
      }
    }
  }
  return current;
}

bool CRenderManager::SetState(const SRenderState &state) {
  bool changes = false;
  size_t id = state.shader;
  if (!onlyShader && shader != id) {
    shader = state.shader;
    Submit(SRenderCommand(USE_SHADER, new size_t(shader)));
    changes = true;
  }
  for (size_t i = 0; i < 8 && i < state.textureCount; i++) {
    CTexture *&bound = textures[i];
    CTexture *texture = state.textures[i];
    if (texture) {
      bool differs = bound != texture;
      if (differs) {
        bound = texture;
        Submit(SRenderCommand(BIND_TEXTURE, new STextureSlot(texture, i)));
      }
      changes |= differs;
    }
  }
  return changes;
}
