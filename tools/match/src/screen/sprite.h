// What stands on the screen. CBasePositionableObject, CSprite and CCompoundSprite are in the binary, member names are ours.
#pragma once
#include "events.h"
#include <string>

struct SSpriteInfo {
  char pad0[0x28];
  float width, height;                           // +0x28
};
struct SCompoundSpriteDef;

class CBasePositionableObject {
public:
  CBasePositionableObject();                     // 0x75bca8
  virtual ~CBasePositionableObject();
#define V(n) virtual void vf##n();
  V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10)
  virtual void SetPosition(Vec2 at);             // slot 11
  virtual void SetPosition(float x, float y);    // slot 12
  virtual void SetX(float x);                    // slot 13
  V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
  virtual void SetScale(float x, float y);       // slot 22
  virtual void SetDepth(float z);                // slot 23
  V(24) V(25) V(26) V(27) V(28) V(29) V(30)
  virtual void SetAnchor(int h, int v);          // slot 31
#undef V
  void SetParent(CBasePositionableObject *o);    // 0x75c390
  char pad8[0x18 - 0x8];
  bool visible;                                  // +0x18
  char pad19[0x44 - 0x19];
  float halfWidth, halfHeight;                   // +0x44
  char pad4c[0xc8 - 0x4c];
};
class CSprite : public CBasePositionableObject {
public:
  CSprite(Vec2 at, SSpriteInfo *info, bool centre);  // 0x83626c
  virtual ~CSprite();
  char padc8[0x138 - 0xc8];
};
class CCompoundSprite : public CSprite {
public:
  CCompoundSprite(const Vec2 &at, SCompoundSpriteDef *def, void *unknown);  // 0x762c0c
  virtual ~CCompoundSprite();
  char pad138[0x1a8 - 0x138];
};
