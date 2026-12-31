// BTD5
// MATCH 0x8375ec __cxx_global_array_dtor
// MATCH 0x362c14 _ZN11SSpriteInfoD2Ev
// MATCH 0x837710 _GLOBAL__sub_I_SpriteInfo.cpp
// NEAR  0x837870 _Z16CreateSpriteInfoffff4Vec2S_S_jj
// MATCH 0x838510 _ZN11SSpriteInfoC2ERKS_
// NEAR  0x8386dc _ZN11SSpriteInfo6RotateEj
// MATCH 0x8387b8 _Z5FlipX11SSpriteInfo
// MATCH 0x838844 _Z5FlipY11SSpriteInfo
// The rectangle of a picture in its texture.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "renderable.h"
#include <algorithm>

extern bool supportsAnySize;  // whether a texture can have another size than a power of two

SSpriteInfo CreateSpriteInfo(float left, float top, float sizeX, float sizeY, Vec2 scale, Vec2 anchor, Vec2 frame, unsigned width, unsigned height) {
  if (!supportsAnySize) {
    width = NextPowerOfTwo(width);
    height = NextPowerOfTwo(height);
  }
  float x = scale.x * left;
  float y = scale.y * top;
  float w = scale.x * sizeX;
  float h = scale.y * sizeY;
  Vec2 full(w, h);
  if (!(frame.x == 0 && frame.y == 0)) full = Vec2(scale.x * frame.x, scale.y * frame.y);
  float anchorX = scale.x * anchor.x;
  float anchorY = scale.y * anchor.y;
  unsigned textureWidth = scale.x * width;
  unsigned textureHeight = scale.y * height;
  if (textureHeight == 0) textureHeight = textureWidth;
  float fullWidth = textureWidth, fullHeight = textureHeight;
  SSpriteInfo info;
  info.textureWidth = textureWidth;
  info.textureHeight = textureHeight;
info.quad[1].y = (y + h) / fullHeight; info.quad[1].x = (x + 0.f) / fullWidth;
info.quad[3].y = (y + h) / fullHeight; info.quad[3].x = (x + w) / fullWidth;
info.quad[0].y = (y + 0.f) / fullHeight; info.quad[0].x = (x + 0.f) / fullWidth;
info.quad[2].y = (y + 0.f) / fullHeight; info.quad[2].x = (x + w) / fullWidth;
  info.anchorX = anchorX;
  info.anchorY = anchorY;
info.triangles[0] = info.quad[0];
info.triangles[1] = info.quad[1];
info.triangles[2] = info.quad[2];
info.triangles[3].x = info.quad[2].x; info.triangles[3].y = info.quad[2].y;
info.triangles[4].x = info.quad[1].x; info.triangles[4].y = info.quad[1].y;
info.triangles[5].x = info.quad[3].x; info.triangles[5].y = info.quad[3].y;  info.x = Abs(x);
  info.y = Abs(y);
  info.width = Abs(w);
  info.height = Abs(h);
  info.frameWidth = info.width;
  info.frameHeight = info.height;
  info.partWidth = w / fullWidth;
  info.partHeight = h / fullHeight;

  info.corners.clear();
  info.inTexture.clear();
  info.corners.push_back(Vec2(x, y));
  info.corners.push_back(Vec2(x + w, y));
  info.corners.push_back(Vec2(x + w, y + h));
  info.corners.push_back(Vec2(x + w, y + h));
  info.corners.push_back(Vec2(x, y + h));
  info.corners.push_back(Vec2(x, y));
  info.inTexture.push_back(Vec2((x + 0.f) / fullWidth, (y + 0.f) / fullHeight));
  info.inTexture.push_back(Vec2((x + w) / fullWidth, (y + 0.f) / fullHeight));
  info.inTexture.push_back(Vec2((x + w) / fullWidth, (y + h) / fullHeight));
  info.inTexture.push_back(Vec2((x + w) / fullWidth, (y + h) / fullHeight));
  info.inTexture.push_back(Vec2((x + 0.f) / fullWidth, (y + h) / fullHeight));
  info.inTexture.push_back(Vec2((x + 0.f) / fullWidth, (y + 0.f) / fullHeight));

  Vec2 middle = Vec2(x, y) - Vec2(anchorX, anchorY) + full * 0.5f;
  for (int i = 0; i < 6; ++i) info.corners[i] = info.corners[i] - middle;
  info.width = fabsf(full.x);
  info.height = fabsf(full.y);
  info.partWidth = info.width / fullWidth;
  info.partHeight = info.height / fullHeight;
  return info;
}

SSpriteInfo::SSpriteInfo(const SSpriteInfo &o)
    : next(0), texture(o.texture), textureWidth(o.textureWidth), textureHeight(o.textureHeight), x(o.x), y(o.y),
      frameWidth(o.frameWidth), frameHeight(o.frameHeight), width(o.width), height(o.height), partWidth(o.partWidth),
      partHeight(o.partHeight), corners(o.corners), inTexture(o.inTexture), anchorX(0), anchorY(0), uses(0) {
  memcpy(quad, o.quad, sizeof quad);
  memcpy(triangles, o.triangles, sizeof triangles);
}

void SSpriteInfo::Rotate(unsigned quarters) {
  if (quarters) do {
    float x = quad[2].x, y = quad[2].y;
    quad[2].x = quad[3].x;
    quad[2].y = quad[3].y;
    quad[3].x = quad[1].x;
    quad[3].y = quad[1].y;
    quad[1].x = quad[0].x;
    quad[1].y = quad[0].y;
    quad[0].x = x;
    quad[0].y = y;
    std::swap(width, height);
    std::swap(partWidth, partHeight);
  } while (--quarters);
  triangles[0].x = quad[0].x;
  triangles[0].y = quad[0].y;
  triangles[1].x = quad[1].x;
  triangles[1].y = quad[1].y;
  triangles[2].x = quad[2].x;
  triangles[2].y = quad[2].y;
  triangles[3].x = quad[2].x;
  triangles[3].y = quad[2].y;
  triangles[4].x = quad[1].x;
  triangles[4].y = quad[1].y;
  triangles[5].x = quad[3].x;
  triangles[5].y = quad[3].y;
}

SSpriteInfo FlipX(SSpriteInfo info) {
  std::swap(info.quad[0].x, info.quad[2].x);
  std::swap(info.quad[1].x, info.quad[3].x);
  info.triangles[0].x = info.quad[0].x;
  info.triangles[1].x = info.quad[1].x;
  info.triangles[2].x = info.quad[2].x;
  info.triangles[3].x = info.quad[2].x;
  info.triangles[4].x = info.quad[1].x;
  info.triangles[5].x = info.quad[3].x;
  unsigned count = info.corners.size();
  for (unsigned i = 0; i < count; ++i) info.corners[i].x = -info.corners[i].x;
  return info;
}

SSpriteInfo FlipY(SSpriteInfo info) {
  std::swap(info.quad[0].y, info.quad[1].y);
  std::swap(info.quad[2].y, info.quad[3].y);
  info.triangles[0].y = info.quad[0].y;
  info.triangles[1].y = info.quad[1].y;
  info.triangles[2].y = info.quad[2].y;
  info.triangles[3].y = info.quad[2].y;
  info.triangles[4].y = info.quad[1].y;
  info.triangles[5].y = info.quad[3].y;
  unsigned count = info.corners.size();
  for (unsigned i = 0; i < count; ++i) info.corners[i].y = -info.corners[i].y;
  return info;
}
