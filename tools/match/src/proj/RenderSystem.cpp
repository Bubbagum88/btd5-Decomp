// BTD5
// MATCH 0x8295e4 _ZN22render_system_commands14load_texture_fERK11CommandArgs
// MATCH 0x829728 _Z11LoadTextureRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x82978c _ZN22render_system_commands16unload_texture_fERK11CommandArgs
// MATCH 0x8298d4 _Z13UnloadTextureRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x82993c _Z11BindTextureP8CTexturei
// MATCH 0x8299ac _Z11PushScissor4Vec2S_
// MATCH 0x829a50 _Z10PopScissorv
// MATCH 0x829aac _Z14RenderCommand4v
// MATCH 0x829b08 _Z14RenderCommand7ii
// MATCH 0x829ba0 _Z14RenderCommand8RKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_S7_
// MATCH 0x829d18 _Z10SetUniformmRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPvii
#include "assert_reporter.h"
#include "render_batches.h"
#include "render_queue.h"
#include "render_system.h"

struct CommandArgs {
  int count;
  const char *name;
  const char *arguments[1];
};

// The data of the commands.
struct SScissor {
  SScissor(Vec2 at_, Vec2 size_) : at(at_), size(size_), unknown10(false) {}
  Vec2 at, size;
  bool unknown10;
};
struct SCommand7 {
  SCommand7(int a_, int b_) : a(a_), b(b_) {}
  int a, b;
};
struct SCommand8 {
  SCommand8(const std::string &a_, const std::string &b_, const std::string &c_) : a(a_), b(b_), c(c_) {}
  std::string a, b, c;
};
struct SUniform {
  SUniform(size_t shader_, const std::string &name_, void *value_, int size_, int kind_)
      : shader(shader_), name(name_), id(0), value(value_), size(size_), kind(kind_) {}
  size_t shader;
  std::string name;
  size_t id;
  void *value;
  int size, kind;
};

namespace render_system_commands {
void load_texture_f(const CommandArgs &args) {
  if (args.count != 2) {
    NKAssertReporter::Instance().Report("Graphics/Render/RenderSystem.cpp", __PRETTY_FUNCTION__, 21, "load_texture takes 1 argument");
    return;
  }
  LoadTexture(args.arguments[0]);
}

void unload_texture_f(const CommandArgs &args) {
  if (args.count != 2) {
    NKAssertReporter::Instance().Report("Graphics/Render/RenderSystem.cpp", __PRETTY_FUNCTION__, 29, "unload_texture takes 1 argument");
    return;
  }
  UnloadTexture(args.arguments[0]);
}
}  // namespace render_system_commands

void LoadTexture(const std::string &name) { CRenderQueue::Instance()->Add(STextureCommand(LOAD_TEXTURE, new std::string(name))); }

void UnloadTexture(const std::string &name) { CRenderQueue::Instance()->Add(STextureCommand(UNLOAD_TEXTURE, new std::string(name))); }

void BindTexture(CTexture *texture, int slot) {
  if (CRenderManager::Instance()->Collects()) return;
  CRenderQueue::Instance()->Add(SRenderCommand(BIND_TEXTURE, new STextureSlot(texture, slot)));
}

void PushScissor(Vec2 at, Vec2 size) {
  SScissor *scissor = new SScissor(at, size);
  if (CRenderManager::Instance()->Collects()) {
    CRenderManager::Instance()->Submit(SRenderCommand(PUSH_SCISSOR, scissor));
  } else {
    CRenderQueue::Instance()->Add(SRenderCommand(PUSH_SCISSOR, scissor));
  }
}

void PopScissor() {
  if (CRenderManager::Instance()->Collects()) {
    CRenderManager::Instance()->Submit(SRenderCommand(POP_SCISSOR, 0));
  } else {
    CRenderQueue::Instance()->Add(SRenderCommand(POP_SCISSOR, 0));
  }
}

void RenderCommand4() {
  if (CRenderManager::Instance()->Collects()) {
    CRenderManager::Instance()->Submit(SRenderCommand(COMMAND_4, 0));
  } else {
    CRenderQueue::Instance()->Add(SRenderCommand(COMMAND_4, 0));
  }
}

void RenderCommand7(int a, int b) {
  if (CRenderManager::Instance()->Collects()) {
    CRenderManager::Instance()->Submit(SRenderCommand(COMMAND_7, new SCommand7(a, b)));
  } else {
    CRenderQueue::Instance()->Add(SRenderCommand(COMMAND_7, new SCommand7(a, b)));
  }
}

void RenderCommand8(const std::string &a, const std::string &b, const std::string &c) {
  if (CRenderManager::Instance()->Collects()) {
    CRenderManager::Instance()->Submit(SRenderCommand(COMMAND_8, new SCommand8(a, b, c)));
  } else {
    CRenderQueue::Instance()->Add(SRenderCommand(COMMAND_8, new SCommand8(a, b, c)));
  }
}

void SetUniform(size_t shader, const std::string &name, void *value, int size, int kind) {
  if (CRenderManager::Instance()->Collects()) {
    CRenderManager::Instance()->Submit(SRenderCommand(SET_UNIFORM, new SUniform(shader, name, value, size, kind)));
  } else {
    CRenderQueue::Instance()->Add(SRenderCommand(SET_UNIFORM, new SUniform(shader, name, value, size, kind)));
  }
}
