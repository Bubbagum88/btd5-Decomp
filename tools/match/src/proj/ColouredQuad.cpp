// BTD5
// MATCH 0x762194 _ZN13CColouredQuadC1E4Vec2S0_
// MATCH 0x76202c _ZN13CColouredQuadC2E4Vec2S0_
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
// MATCH 0x36f620 _ZTv0_n56_N25CRenderableColouredObject7HitTestE4Vec2f
// MATCH 0x36f634 _ZTv0_n224_N25CRenderableColouredObject7SetSizeE4Vec2
// MATCH 0x36f66c _ZTv0_n232_N25CRenderableColouredObject8SetWidthEf
// MATCH 0x36f6a8 _ZTv0_n240_N25CRenderableColouredObject9SetHeightEf
// MATCH 0x36f6e4 _ZTv0_n248_N25CRenderableColouredObject9SetAnchorEi
// MATCH 0x36f70c _ZTv0_n256_N25CRenderableColouredObject10SetAnchorYEi
// MATCH 0x36f734 _ZTv0_n264_N25CRenderableColouredObject10SetAnchorsEii
// MATCH 0x36f760 _ZTv0_n360_N13CColouredQuad14UpdateVerticesEv
// MATCH 0x76231c _ZN13CColouredQuad9SetColourERK7CColouri
// MATCH 0x762348 _ZN13CColouredQuad9SetColourEhhhhi
// MATCH 0x762388 _ZN13CColouredQuad9SetColourEffffi
// MATCH 0x7623e8 _ZN13CColouredQuad6SetRGBEhhhi
// MATCH 0x76243c _ZN13CColouredQuad8SetAlphaEfi
// MATCH 0x76247c _ZN13CColouredQuad8SetAlphaEhi
// MATCH 0x7624ac _ZN13CColouredQuad9GetColourEi
// MATCH 0x76259c _ZN13CColouredQuad4DrawEb
// MATCH 0x762734 _ZTv0_n32_N13CColouredQuad4DrawEb
// MATCH 0x761ecc _GLOBAL__sub_I_ColouredQuad.cpp
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "coloured_object.h"

CColouredQuad::CColouredQuad(Vec2 at, Vec2 s) {
  MoveTo(at);
  size = s;
  halfSize = size * 0.5f;
  SetVerts();
  for (int i = 0; i <= ALL; i++) colours[i].colour.value = 0xffffffff;
}

void CColouredQuad::SetColour(const CColour &c, int corner) {
  unsigned value = c.colour.value;
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].colour.value = value;
  } else {
    colours[corner].colour.value = value;
  }
}

void CColouredQuad::SetColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a, int corner) {
  unsigned value = PackColour(r, g, b, a);
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].colour.value = value;
  } else {
    colours[corner].colour.value = value;
  }
}

void CColouredQuad::SetColour(float r, float g, float b, float a, int corner) {
  unsigned value = PackColour(r * 255, g * 255, b * 255, a * 255);
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].colour.value = value;
  } else {
    colours[corner].colour.value = value;
  }
}

void CColouredQuad::SetRGB(unsigned char r, unsigned char g, unsigned char b, int corner) {
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) {
      colours[i].colour.r = r;
      colours[i].colour.g = g;
      colours[i].colour.b = b;
    }
  } else {
    colours[corner].colour.r = r;
    colours[corner].colour.g = g;
    colours[corner].colour.b = b;
  }
}

void CColouredQuad::SetAlpha(float a, int corner) {
  unsigned char value = a * 255;
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].colour.a = value;
  } else {
    colours[corner].colour.a = value;
  }
}

void CColouredQuad::SetAlpha(unsigned char a, int corner) {
  if (corner == ALL) {
    for (int i = 0; i < 4; i++) colours[i].colour.a = a;
  } else {
    colours[corner].colour.a = a;
  }
}

const CColour &CColouredQuad::GetColour(int corner) {
  if (corner < ALL) return colours[corner];
  colours[ALL] = CColour(0u);
  unsigned r = 0, g = 0, b = 0, a = 0;
  for (int i = 0; i < 4; i++) {
    r += colours[i].colour.r;
    g += colours[i].colour.g;
    b += colours[i].colour.b;
    a += colours[i].colour.a;
  }
  colours[ALL] = CColour(r / 4, g / 4, b / 4, a / 4);
  return colours[ALL];
}

void CColouredQuad::Draw(bool withChildren) {
  if (!visible) return;
  if (changed) SetVerts();
  UpdateMatrix(false);
  vertices[0].colour = colours[0].colour.value;
  vertices[1].colour = colours[1].colour.value;
  vertices[2].colour = colours[2].colour.value;
  vertices[3].colour = colours[2].colour.value;
  vertices[4].colour = colours[3].colour.value;
  vertices[5].colour = colours[0].colour.value;
  if (IRenderBatch *batch = CRenderManager::Instance()->Get(this)) batch->Add(vertices, count, this);
  if (withChildren) CBasePositionableObject::DrawChildren();
}
