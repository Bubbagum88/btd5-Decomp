// BTD5
// MATCH 0x361010 _ZNK23CBasePositionableObject16GetTotalPositionEv
// MATCH 0x3610b8 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x3610f0 _ZN23CBasePositionableObject6MoveToE4Vec3
// MATCH 0x361100 _ZN23CBasePositionableObject6MoveToE4Vec2
// MATCH 0x36110c _ZN23CBasePositionableObject6MoveToEff
// MATCH 0x361118 _ZN23CBasePositionableObject4SetXEf
// MATCH 0x361120 _ZN23CBasePositionableObject4SetYEf
// MATCH 0x361128 _ZN23CBasePositionableObject4SetZEf
// MATCH 0x361130 _ZN23CBasePositionableObject6MoveByE4Vec3
// MATCH 0x361150 _ZN23CBasePositionableObject6MoveByE4Vec2
// MATCH 0x361164 _ZN23CBasePositionableObject7MoveXByEf
// MATCH 0x361174 _ZN23CBasePositionableObject7MoveYByEf
// MATCH 0x361184 _ZN23CBasePositionableObject7MoveZByEf
// MATCH 0x361194 _ZN23CBasePositionableObject8SetScaleEff
// MATCH 0x3611a0 _ZN23CBasePositionableObject8SetScaleE4Vec2
// MATCH 0x3611ac _ZN23CBasePositionableObject9SetScaleXEf
// MATCH 0x3611b4 _ZN23CBasePositionableObject9SetScaleYEf
// MATCH 0x3611bc _ZN23CBasePositionableObject8SetAngleEf
// MATCH 0x361234 _ZNK23CBasePositionableObject12GetPosition3Ev
// MATCH 0x361240 _ZNK23CBasePositionableObject11GetPositionEv
// MATCH 0x361248 _ZNK23CBasePositionableObject4GetXEv
// MATCH 0x361250 _ZNK23CBasePositionableObject4GetYEv
// MATCH 0x361258 _ZNK23CBasePositionableObject4GetZEv
// MATCH 0x361260 _ZNK23CBasePositionableObject13GetScaledSizeEv
// MATCH 0x361274 _ZNK23CBasePositionableObject14GetScaledWidthEv
// MATCH 0x361284 _ZNK23CBasePositionableObject15GetScaledHeightEv
// MATCH 0x361294 _ZN23CBasePositionableObject14UpdateVerticesEv
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// NEAR  0x36cb44 _ZN24CRenderableTextureObject7HitTestE4Vec2f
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
    case 5: offset.x = anchorAt.x; break;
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
    case 5: offset.y = anchorAt.y; break;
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
