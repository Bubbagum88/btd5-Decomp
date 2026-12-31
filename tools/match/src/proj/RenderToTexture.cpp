// BTD5
// MATCH 0x36c170 _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x4302a4 _ZNSt6__ndk113__tree_removeIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x82a05c _GLOBAL__sub_I_RenderToTexture.cpp
// NEAR  0x82a2dc _ZN16CRenderToTexture8InstanceEv
// MATCH 0x82a324 _ZN16CRenderToTexture17CreateFrameBufferEP17SFrameBufferSetup
// MATCH 0x82a55c _ZN16CRenderToTexture17DeleteFrameBufferERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x82a664 _ZN16CRenderToTexture20SetActiveFrameBufferERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK4Vec2fR12CMatrixStack
// MATCH 0x82a89c _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SFrameBufferEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x82a9ac _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SFrameBufferEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSK_IJEEEEEENS_4pairINS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEEbEERKT_DpOT0_
// MATCH 0x82aa80 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SFrameBufferEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISK_EERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "render_to_texture.h"
#include "assert_reporter.h"
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

double GetTime();  // 0x77c5a0, in seconds
#define REPORT(...) \
  NKAssertReporter::Instance().Report("Graphics/Render/RenderToTexture.cpp", __PRETTY_FUNCTION__, __LINE__, __VA_ARGS__)

static CRenderToTexture *instance;

CRenderToTexture *CRenderToTexture::Instance() {
  if (!instance) instance = new CRenderToTexture();
  return instance;
}

uint32 CRenderToTexture::CreateFrameBuffer(SFrameBufferSetup *setup) {
  double start = GetTime();
  if (buffers.find(setup->name) != buffers.end()) {
#line 43
    REPORT("Framebuffer with key '%s' already exists.", setup->name.c_str());
    return 0;
  }
  SFrameBuffer buffer;
 buffer.width = setup->texture->width;
  buffer.height = setup->texture->height;
  buffer.texture = setup->texture->id;
  buffer.hasDepth = setup->hasDepth;
  GLint previous = 0;
  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previous);
  glGenFramebuffers(1, &buffer.id);
  if (buffer.hasDepth) {
    glGenRenderbuffers(1, &buffer.depth);
    glBindRenderbuffer(GL_RENDERBUFFER, buffer.depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8_OES, buffer.width, buffer.height);
  }
  glBindFramebuffer(GL_FRAMEBUFFER, buffer.id);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, buffer.texture, 0);
  if (buffer.hasDepth) {
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, buffer.depth);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, buffer.depth);
  }
  glBindFramebuffer(GL_FRAMEBUFFER, buffer.id);
  GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
  glBindFramebuffer(GL_FRAMEBUFFER, previous);
  if (status != GL_FRAMEBUFFER_COMPLETE) {
#line 95
    REPORT("Failed to create framebuffer with '%s' (%d) with texture ID (%d) in %fs. Error status: 0x%X.", setup->name.c_str(), buffer.id, buffer.texture, GetTime() - start, status);
    glDeleteFramebuffers(1, &buffer.id);
    return 0;
  }
  buffers[setup->name] = buffer;
  return buffer.id;
}

void CRenderToTexture::DeleteFrameBuffer(const std::string &name) {
  std::map<std::string, SFrameBuffer>::iterator found = buffers.find(name);
  if (found == buffers.end()) {
#line 119
    REPORT("Could not find a frame buffer with name '%s'.", name.c_str());
    return;
  }
  glDeleteFramebuffers(1, &found->second.id);
  if (found->second.hasDepth) glDeleteRenderbuffers(1, &found->second.depth);
  buffers.erase(found);
}

void CRenderToTexture::SetActiveFrameBuffer(const std::string &name, const CVec2 &offset, float scale, CMatrixStack &matrices) {
  double start = GetTime();
  if (!name.empty()) {
    std::map<std::string, SFrameBuffer>::iterator found = buffers.find(name);
    if (found == buffers.end()) {
#line 144
      REPORT("Could not find a framebuffer with name '%s'.", name.c_str());
      return;
    }
    uint32 id = found->second.id;
    int width = found->second.width, height = found->second.height;
    if (active) {
      matrices.Pop();
    } else {
      glGetFloatv(GL_VIEWPORT, viewport);
      glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previous);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, id);
    glViewport(0, 0, width, height);
    matrices.Push();
    Matrix view(1);
    Matrix place(1);
    view.SetView(0, width * scale, 0, height * scale, 100, -100);
    place.Translate(CVec2(offset.x, offset.y));
    matrices.Get() = place * view;
    active = &found->second;
  } else {
    if (!active) {
#line 195
      REPORT("Deactivating RTT failed, no RTT currently active.");
      return;
    }
    matrices.Pop();
    glBindFramebuffer(GL_FRAMEBUFFER, previous);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    active = 0;
  }
}
