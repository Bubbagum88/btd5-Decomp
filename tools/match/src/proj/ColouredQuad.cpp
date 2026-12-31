// BTD5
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
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// NEAR  0x36f10c _ZN13CColouredQuadD1Ev
// NEAR  0x36f178 _ZN13CColouredQuadD0Ev
// MATCH 0x36f1ec _ZN25CRenderableColouredObject7HitTestE4Vec2f
// MATCH 0x36f1f4 _ZN25CRenderableColouredObject7SetSizeE4Vec2
// MATCH 0x36f228 _ZN25CRenderableColouredObject8SetWidthEf
// MATCH 0x36f25c _ZN25CRenderableColouredObject9SetHeightEf
// MATCH 0x36f290 _ZN25CRenderableColouredObject9SetAnchorEi
// MATCH 0x36f2ac _ZN25CRenderableColouredObject10SetAnchorYEi
// MATCH 0x36f2c8 _ZN25CRenderableColouredObject10SetAnchorsEii
// MATCH 0x36f2e4 _ZNK25CRenderableColouredObject7GetMinXEv
// MATCH 0x36f344 _ZNK25CRenderableColouredObject7GetMinYEv
// MATCH 0x36f3a4 _ZNK25CRenderableColouredObject7GetMaxXEv
// MATCH 0x36f404 _ZNK25CRenderableColouredObject7GetMaxYEv
// MATCH 0x36f464 _ZNK25CRenderableColouredObject10GetTopLeftEv
// MATCH 0x36f4c8 _ZNK25CRenderableColouredObject14GetBottomRightEv
// MATCH 0x36f52c _ZN13CColouredQuad14UpdateVerticesEv
// NEAR  0x36f530 _ZTv0_n24_N13CColouredQuadD1Ev
// NEAR  0x36f5a4 _ZTv0_n24_N13CColouredQuadD0Ev
// MATCH 0x36f620 _ZTv0_n56_N25CRenderableColouredObject7HitTestE4Vec2f
// MATCH 0x36f634 _ZTv0_n224_N25CRenderableColouredObject7SetSizeE4Vec2
// MATCH 0x36f66c _ZTv0_n232_N25CRenderableColouredObject8SetWidthEf
// MATCH 0x36f6a8 _ZTv0_n240_N25CRenderableColouredObject9SetHeightEf
// MATCH 0x36f6e4 _ZTv0_n248_N25CRenderableColouredObject9SetAnchorEi
// MATCH 0x36f70c _ZTv0_n256_N25CRenderableColouredObject10SetAnchorYEi
// MATCH 0x36f734 _ZTv0_n264_N25CRenderableColouredObject10SetAnchorsEii
// MATCH 0x36f760 _ZTv0_n360_N13CColouredQuad14UpdateVerticesEv
// MATCH 0x761ecc _GLOBAL__sub_I_ColouredQuad.cpp
// MATCH 0x76202c _ZN13CColouredQuadC2E4Vec2S0_
// MATCH 0x762194 _ZN13CColouredQuadC1E4Vec2S0_
// MATCH 0x76231c _ZN13CColouredQuad9SetColourERK7CColouri
// MATCH 0x762348 _ZN13CColouredQuad9SetColourEhhhhi
// MATCH 0x762388 _ZN13CColouredQuad9SetColourEffffi
// MATCH 0x7623e8 _ZN13CColouredQuad6SetRGBEhhhi
// MATCH 0x76243c _ZN13CColouredQuad8SetAlphaEfi
// MATCH 0x76247c _ZN13CColouredQuad8SetAlphaEhi
// MATCH 0x7624ac _ZN13CColouredQuad9GetColourEi
// MATCH 0x76259c _ZN13CColouredQuad4DrawEb
// MATCH 0x762734 _ZTv0_n32_N13CColouredQuad4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "coloured_object.h"

CColouredQuad::CColouredQuad(Vec2 at, Vec2 s) {
  MoveTo(at);
  size = s;
  halfSize = size * 0.5f;
  SetVerts();
  for (int i = 0; i <= ALL; i++) colours[i].Value() = 0xffffffff;
}

void CColouredQuad::SetColour(const CColour &c, int corner) {
  unsigned value = c.Value();
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].Value() = value;
  } else {
    colours[corner].Value() = value;
  }
}

void CColouredQuad::SetColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a, int corner) {
  unsigned value = PackColour(r, g, b, a);
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].Value() = value;
  } else {
    colours[corner].Value() = value;
  }
}

void CColouredQuad::SetColour(float r, float g, float b, float a, int corner) {
  unsigned value = PackColour(r * 255, g * 255, b * 255, a * 255);
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].Value() = value;
  } else {
    colours[corner].Value() = value;
  }
}

void CColouredQuad::SetRGB(unsigned char r, unsigned char g, unsigned char b, int corner) {
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) {
      colours[i].r = r;
      colours[i].g = g;
      colours[i].b = b;
    }
  } else {
    colours[corner].r = r;
    colours[corner].g = g;
    colours[corner].b = b;
  }
}

void CColouredQuad::SetAlpha(float a, int corner) {
  unsigned char value = a * 255;
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].a = value;
  } else {
    colours[corner].a = value;
  }
}

void CColouredQuad::SetAlpha(unsigned char a, int corner) {
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].a = a;
  } else {
    colours[corner].a = a;
  }
}

const CColour &CColouredQuad::GetColour(int corner) {
  if (corner < ALL) return colours[corner];
  colours[ALL] = CColour(0u);
  unsigned r = 0, g = 0, b = 0, a = 0;
  for (int i = 0; i < 4; i++) {
    r += colours[i].r;
    g += colours[i].g;
    b += colours[i].b;
    a += colours[i].a;
  }
  colours[ALL] = CColour(r / 4, g / 4, b / 4, a / 4);
  return colours[ALL];
}

void CColouredQuad::Draw(bool withChildren) {
  if (!visible) return;
  if (changed) SetVerts();
  UpdateMatrix(false);
  vertices[0].colour = colours[0].Value();
  vertices[1].colour = colours[1].Value();
  vertices[2].colour = colours[2].Value();
  vertices[3].colour = colours[2].Value();
  vertices[4].colour = colours[3].Value();
  vertices[5].colour = colours[0].Value();
  if (IRenderBatch *batch = CRenderManager::Instance()->Get(this)) batch->Add(vertices, count, this);
  if (withChildren) CBasePositionableObject::DrawChildren();
}
