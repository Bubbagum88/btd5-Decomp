// BTD5
// MATCH 0x826428 _ZN12CRenderLayerC2Ev
// MATCH 0x826490 _ZN12CRenderLayerD2Ev
// MATCH 0x8264b8 _ZN12CRenderLayerD0Ev
// MATCH 0x8264bc _ZN12CRenderLayer9SetShaderERKm
// MATCH 0x82658c _ZN12CRenderLayer11ApplyShaderEv
// MATCH 0x8262c8 _GLOBAL__sub_I_RenderLayer.cpp
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "render_layer.h"
#include "assert_reporter.h"

CRenderLayer::CRenderLayer() : view(1), shaders(0), shader(0), unknown120(0), unknown128(0) {}

CRenderLayer::~CRenderLayer() {}

bool CRenderLayer::SetShader(const size_t &shaderId) {
  size_t id = shaderId;
  if (shader && id == shader->id) {
    PrepareShader(shader);
    shaders->Apply(shader);
    return true;
  }
  CShader *next = shaders->GetShader(id);
  PrepareShader(next);
  if (shaders->UseShader(id)) {
    shader = next;
    return true;
  }
  NKAssertReporter::Instance().Report("Graphics/Render/RenderLayer.cpp", __PRETTY_FUNCTION__, 58, "Could not find shader with id \'%lu\'.", id);
  return false;
}

void CRenderLayer::ApplyShader() {
  if (shader) {
    PrepareShader(shader);
    shaders->Apply(shader);
  }
}
