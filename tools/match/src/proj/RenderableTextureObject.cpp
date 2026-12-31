// BTD5
// MATCH 0x361010 _ZNK23CBasePositionableObject16GetTotalPositionEv
// MATCH 0x36cb4c _ZN24CRenderableTextureObject7SetSizeE4Vec2
// MATCH 0x36cb74 _ZN24CRenderableTextureObject8SetWidthEf
// MATCH 0x36cb98 _ZN24CRenderableTextureObject9SetHeightEf
// MATCH 0x36cbbc _ZN24CRenderableTextureObject9SetAnchorEi
// MATCH 0x36cbcc _ZN24CRenderableTextureObject10SetAnchorYEi
// MATCH 0x36cbdc _ZN24CRenderableTextureObject10SetAnchorsEii
// MATCH 0x36cbec _ZNK24CRenderableTextureObject7GetMinXEv
// MATCH 0x36cc34 _ZNK24CRenderableTextureObject7GetMinYEv
// MATCH 0x36cc7c _ZNK24CRenderableTextureObject7GetMaxXEv
// MATCH 0x36ccc4 _ZNK24CRenderableTextureObject7GetMaxYEv
// MATCH 0x36cd0c _ZNK24CRenderableTextureObject10GetTopLeftEv
// MATCH 0x36cd58 _ZNK24CRenderableTextureObject14GetBottomRightEv
// MATCH 0x36cda4 _ZN24CRenderableTextureObject9SetShaderEm
// MATCH 0x36cdac _ZN24CRenderableTextureObject10SetTextureEP8CTexture
// MATCH 0x82b5dc _GLOBAL__sub_I_RenderableTextureObject.cpp
// MATCH 0x82b73c _ZN24CRenderableTextureObjectC2Ev
// MATCH 0x82b788 _ZN24CRenderableTextureObjectD2Ev
// MATCH 0x82b7b8 _ZN24CRenderableTextureObjectD0Ev
// MATCH 0x82b7f0 _ZN24CRenderableTextureObject7HitTestE4Vec2S0_
// MATCH 0x82b8a0 _ZN24CRenderableTextureObject8SetVertsEv
// MATCH 0x82bb18 _ZNK24CRenderableTextureObject9GetCentreEv
// MATCH 0x82bbb0 _ZN24CRenderableTextureObject11SetVerticesEP13TextureVertexj
// Base of everything drawn with a texture.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "math_helper.h"
#include "renderable.h"
#include "screen.h"
#include "geometry.h"

bool CRenderableTextureObject::snapsByDefault = false;
static const size_t defaultShader = HashString("default", 0x811c9dc5, 0x01000193);

CRenderableTextureObject::CRenderableTextureObject()
    : changed(false), count(0), vertices(0), offset(0, 0), snaps(snapsByDefault), texture(0), shader(defaultShader) {
  kind = 0;
}

CRenderableTextureObject::~CRenderableTextureObject() { Release(); }

bool CRenderableTextureObject::HitTest(Vec2 at, Vec2 s) {
  Vec3 total = GetTotalPosition();
  Vec2 half = s * halfSize;
  Vec2 centre = Vec2(total.x, total.y) - GetPosition() + s * GetPosition();
  return IsInRect(at, centre - half, centre + half);
}

// Where the vertices are from the position, by the anchors.
void CRenderableTextureObject::SetVerts() {
#define HALF_WIDTH (halfSize.x * CScreen::Instance()->scale)
#define HALF_HEIGHT (halfSize.y * CScreen::Instance()->scale)
  switch (anchor) {
    case 0:
      if (snaps) {
        offset.x = HALF_WIDTH == RoundToInteger(HALF_WIDTH) ? 0 : 0.5f / CScreen::Instance()->scale;
      } else {
        offset.x = 0;
      }
      break;
    case 1: offset.x = halfSize.x; break;
    case 2: offset.x = -halfSize.x; break;
    case 5: offset.x = unknown4c.x; break;
    default:
      NKAssertReporter::Instance().Report("Graphics/Objects/RenderableTextureObject.cpp",
                                          "void CRenderableTextureObject::SetVerts()", 108,
                                          "Unhandled case in horizontal sprite alignment.");
  }
  switch (anchorY) {
    case 0:
      if (snaps) {
        offset.y = HALF_HEIGHT == RoundToInteger(HALF_HEIGHT) ? 0 : 0.5f / CScreen::Instance()->scale;
      } else {
        offset.y = 0;
      }
      break;
    case 3: offset.y = halfSize.y; break;
    case 4: offset.y = -halfSize.y; break;
    case 5: offset.y = unknown4c.y; break;
    default:
      NKAssertReporter::Instance().Report("Graphics/Objects/RenderableTextureObject.cpp",
                                          "void CRenderableTextureObject::SetVerts()", 134,
                                          "Unhandled case in vertical sprite alignment.");
  }
  for (unsigned i = 0; i < count; ++i) {
    vertices[i].x += offset.x;
    vertices[i].y += offset.y;
  }
  changed = false;
}

Vec2 CRenderableTextureObject::GetCentre() const {
  float radians = angle / 180 * 3.1415927f;
  float c = Cos(radians), s = Sin(radians);
  Vec2 at = offset * scale;
  return Vec2(c * at.x + at.y * -s, s * at.x + at.y * c) + GetPosition();
}

void CRenderableTextureObject::SetVertices(TextureVertex *v, unsigned n) {
  Release();
  vertices = v;
  count = n;
}
