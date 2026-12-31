// BTD5
// MATCH 0x836264 _ZNSt6__ndk13setIPvNS_4lessIS1_EENS_9allocatorIS1_EEED2Ev
// MATCH 0x836f38 _ZNSt6__ndk16__treeIPvNS_4lessIS1_EENS_9allocatorIS1_EEE7destroyEPNS_11__tree_nodeIS1_S1_EE
// MATCH 0x36a0b4 _ZNK23CBasePositionableObject6IsSeenEv
// MATCH 0x36cb44 _ZN24CRenderableTextureObject7HitTestE4Vec2f
// MATCH 0x36cdb4 _ZN7CSprite9GetSpriteEv
// MATCH 0x8360dc _GLOBAL__sub_I_Sprite.cpp
// MATCH 0x83637c _ZN7CSprite9SetSpriteEP11SSpriteInfob
// MATCH 0x836544 _ZN7CSpriteD2Ev
// MATCH 0x836574 _ZN7CSpriteD0Ev
// MATCH 0x8365ac _ZN7CSprite9SetColourEffffi
// MATCH 0x8365e4 _ZN7CSprite9SetColourEhhhhi
// NEAR  0x836654 _ZN7CSprite9SetColourERK7CColouri
// MATCH 0x836718 _ZN7CSprite13SetAllColoursERK7CColouri
// MATCH 0x8367b0 _ZN7CSprite6SetRGBEfffi
// MATCH 0x8367e0 _ZN7CSprite6SetRGBEhhhi
// MATCH 0x836920 _ZN7CSprite11SetAllTintsERK12SFloatColour
// MATCH 0x8369a8 _ZN7CSprite12SetAllAlphasEfi
// MATCH 0x836a40 _ZN7CSprite8SetAlphaEfi
// MATCH 0x836a60 _ZN7CSprite8SetAlphaEhi
// MATCH 0x836b00 _ZNK7CSprite9GetColourEi
// MATCH 0x836bbc _ZNK7CSprite8GetAlphaEi
// MATCH 0x836c4c _ZN7CSprite4DrawEb
// MATCH 0x836ed4 _ZN7CSprite9HasSpriteEv
// MATCH 0x836efc _ZN7CSprite14UpdateVerticesEv
// A picture from a texture.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "sprite.h"
#include <set>

std::set<void *> unknownSet;  // 0xc01be0, nothing in the binary uses it

CSprite::CSprite(float x, float y, SSpriteInfo *i, bool s) : info(0), spriteKind(1), isStatic(s) {
  MoveTo(x, y);
  SetSprite(i, true);
  if (isStatic) MakeStatic();
}

void CSprite::SetSprite(SSpriteInfo *i, bool force) {
  if (i && (force || info != i)) {
    info = i;
    texture = i->texture;
    size.x = i->width;
    size.y = i->height;
    halfSize = size * 0.5f;
    unsigned n = i->corners.size();
    if (count != n) {
      count = n;
      Release();
      vertices = new TextureVertex[count];
      for (unsigned j = 0; j < count; ++j) vertices[j].colour.value = 0xffffffff;
    }
    UpdateVertices();
    for (unsigned j = 0; j < count; ++j) {
      vertices[j].u = info->inTexture[j].x;
      vertices[j].v = info->inTexture[j].y;
    }
  }
}

void CSprite::MakeStatic() {
  isStatic = true;
  if (changed) UpdateVertices();
  MakeMatrix();
  CVertexBatch::Transform(vertices, count, this);
}

CSprite::~CSprite() { Release(); }

void CSprite::SetColour(float r, float g, float b, float a, int corner) {
  SetColour((unsigned char)(r * 255), (unsigned char)(g * 255), (unsigned char)(b * 255), (unsigned char)(a * 255), corner);
}

void CSprite::SetColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a, int corner) {
  SetColour(CColour(PackColour(r, g, b, a)), ALL_CORNERS);
}

void CSprite::SetColour(const CColour &c, int corner) {
  if (!vertices) return;
  switch (corner) {
    case TOP_LEFT:
      vertices[0].colour.value = c.colour.value;
      vertices[5].colour.value = c.colour.value;
      break;
    case TOP_RIGHT: vertices[1].colour.value = c.colour.value; break;
    case BOTTOM_LEFT: vertices[4].colour.value = c.colour.value; break;
    case BOTTOM_RIGHT:
      vertices[2].colour.value = c.colour.value;
      vertices[3].colour.value = c.colour.value;
      break;
    case ALL_CORNERS:
      if (count) {
        for (int i = 0; i < 6; ++i) vertices[i].colour.value = c.colour.value;
      }
      break;
  }
}

void CSprite::SetAllColours(const CColour &c, int corner) {
  SetColour(c, corner);
  for (Children::iterator i = children.begin(); i != children.end(); ++i) {
    if (CSprite *s = dynamic_cast<CSprite *>(&*i)) s->SetAllColours(c, corner);
  }
}

void CSprite::SetRGB(float r, float g, float b, int corner) {
  SetRGB((unsigned char)(r * 255), (unsigned char)(g * 255), (unsigned char)(b * 255), corner);
}

static inline void SetVertexRGB(TextureVertex *&v, int i, unsigned char r, unsigned char g, unsigned char b) {
  v[i].colour.r = r;
  v[i].colour.g = g;
  v[i].colour.b = b;
}
#define SET_RGB(i) SetVertexRGB(vertices, i, r, g, b);
void CSprite::SetRGB(unsigned char r, unsigned char g, unsigned char b, int corner) {
  switch (corner) {
    case TOP_LEFT:
      SET_RGB(0)
      SET_RGB(5)
      break;
    case TOP_RIGHT: SET_RGB(1) break;
    case BOTTOM_LEFT: SET_RGB(4) break;
    case BOTTOM_RIGHT:
      SET_RGB(2)
      SET_RGB(3)
      break;
    case ALL_CORNERS:
      if (vertices) {
        SET_RGB(0)
        SET_RGB(1)
        SET_RGB(2)
        SET_RGB(3)
        SET_RGB(4)
        SET_RGB(5)
      }
      break;
  }
}

void CSprite::UpdateTint() { product = colour * tint; }

void CSprite::SetAllTints(const SFloatColour &c) {
  SetTint(c);
  for (Children::iterator i = children.begin(); i != children.end(); ++i) {
    if (CSprite *s = dynamic_cast<CSprite *>(&*i)) s->SetAllTints(c);
  }
}

void CSprite::SetAllAlphas(float alpha, int corner) {
  SetAlpha(alpha, corner);
  for (Children::iterator i = children.begin(); i != children.end(); ++i) {
    if (CSprite *s = dynamic_cast<CSprite *>(&*i)) s->SetAllAlphas(alpha, corner);
  }
}

void CSprite::SetAlpha(float alpha, int corner) { SetAlpha((unsigned char)(alpha * 255), corner); }

void CSprite::SetAlpha(unsigned char alpha, int corner) {
  switch (corner) {
    case TOP_LEFT:
      vertices[0].colour.a = alpha;
      vertices[5].colour.a = alpha;
      break;
    case TOP_RIGHT: vertices[1].colour.a = alpha; break;
    case BOTTOM_LEFT: vertices[4].colour.a = alpha; break;
    case BOTTOM_RIGHT:
      vertices[2].colour.a = alpha;
      vertices[3].colour.a = alpha;
      break;
    case ALL_CORNERS:
      if (vertices) {
        vertices[0].colour.a = alpha;
        vertices[1].colour.a = alpha;
        vertices[2].colour.a = alpha;
        vertices[3].colour.a = alpha;
        vertices[4].colour.a = alpha;
        vertices[5].colour.a = alpha;
      }
      break;
  }
}

// The first vertex of each corner.
static inline size_t CornerVertex(int corner) {
  switch (corner) {
    case TOP_LEFT: return 0;
    case TOP_RIGHT: return 1;
    case BOTTOM_LEFT: return 4;
    case BOTTOM_RIGHT: return 2;
  }
}

CColour CSprite::GetColour(int corner) const {
  size_t i;
  switch (corner) {
    case TOP_LEFT: i = 0; break;
    case TOP_RIGHT: i = 1; break;
    case BOTTOM_LEFT: i = 4; break;
    case BOTTOM_RIGHT: i = 2; break;
    default: {
      unsigned r = 0, g = 0, b = 0, a = 0;
      for (int j = 0; j < 4; ++j) {
        const TextureVertex &v = vertices[CornerVertex(j)];
        r += v.colour.r;
        g += v.colour.g;
        b += v.colour.b;
        a += v.colour.a;
      }
      return CColour(r / 4, g / 4, b / 4, a / 4);
    }
  }
  return CColour(vertices[i].colour.value);
}

float CSprite::GetAlpha(int corner) const {
  switch (corner) {
    case TOP_LEFT:
    case TOP_RIGHT:
    case BOTTOM_LEFT:
    case BOTTOM_RIGHT:
      if (vertices) return vertices[CornerVertex(corner)].colour.a / 255.0f;
      break;
    default:
      if (vertices) {
        return ((float)vertices[0].colour.a + (float)vertices[1].colour.a + (float)vertices[4].colour.a + (float)vertices[2].colour.a) * 0.25f /
               255;
      }
  }
  return 1;
}

extern bool g_checkParentsVisible;  // reached through 0xb5dba0

void CSprite::Draw(bool withChildren) {
  if (g_checkParentsVisible ? IsSeen() : visible) {
    if (changed) UpdateVertices();
    if (!isStatic) UpdateMatrix(false);
    CBasePositionableObject *p = parent;
    if (CVertexBatch *batch = CRenderBatches::Instance()->Get(this)) {
      TextureVertex *first = batch->Append(vertices, count);
      if (!product.IsWhite()) {
        for (unsigned i = 0; i < count; ++i) {
          first[i].colour.r = (unsigned char)(product.r * first[i].colour.r);
          first[i].colour.g = (unsigned char)(product.g * first[i].colour.g);
          first[i].colour.b = (unsigned char)(product.b * first[i].colour.b);
          first[i].colour.a = (unsigned char)(product.a * first[i].colour.a);
        }
      }
      if (isStatic) {
        if (p) CVertexBatch::Transform(first, count, p);
      } else {
        CVertexBatch::Transform(first, count, this);
      }
    }
    if (withChildren) CBasePositionableObject::DrawChildren();
  }
}

bool CSprite::HasSprite() {
  SSpriteInfo *i = info;
  if (i) i->texture->Load(false);
  return i != 0;
}

void CSprite::UpdateVertices() {
  for (unsigned i = 0; i < count; ++i) (SPlainVec2 &)vertices[i] = info->corners[i];
  SetVerts();
}
