// What stands on the screen. CBasePositionableObject, CSprite and CCompoundSprite are in the binary, member names are ours.
#pragma once
#include "events.h"
#include <string>
#include <vector>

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
  virtual void Draw(int layer);                  // slot 2
  virtual void Update(const float &dt);          // slot 3
  V(4) V(5) V(6) V(7) V(8) V(9) V(10)
  virtual void SetPosition(Vec2 at);             // slot 11
  virtual void SetPosition(float x, float y);    // slot 12
  virtual void SetX(float x);                    // slot 13
  V(14) V(15)
  virtual void DrawParts(int layer);             // slot 16, name is a guess
  V(17) V(18) V(19) V(20) V(21)
  virtual void SetScale(float x, float y);       // slot 22
  virtual void SetDepth(float z);                // slot 23
  V(24)
  virtual void SetAngle(float a);                // slot 25
  V(26) V(27) V(28) V(29) V(30)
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
  char padc8[0xd0 - 0xc8];
  bool isMoving;                                 // +0xd0, name is a guess
  char padd1[0x138 - 0xd1];
};
// Clock of an animated sprite.
struct CSpriteTimeline {
  void SetTime(const float &time, bool children);  // 0x74bcf4
  void Play(bool children);                        // 0x74c854
  void Loop(bool children);                        // 0x74c940
  void LoopChildren(bool children);                // 0x74c8dc, name is a guess
  void SetStart(float time);                       // 0x74c83c, name is a guess
  void Rewind() { SetTime(0, false); }
  bool IsPlaying() const { return state >= 1 && state <= 5; }
  float length, time;
  char pad8[0x70 - 0x8];
  int state;                                       // +0x70, 0 = finished
};
class CCompoundSprite : public CSprite {
public:
  CCompoundSprite(const Vec2 &at, SCompoundSpriteDef *def, void *unknown);  // 0x762c0c
  virtual ~CCompoundSprite();
  void SetDefinition(SCompoundSpriteDef *def, const bool &a, const bool &b);  // 0x762d28
  char pad138[0x178 - 0x138];
  CSpriteTimeline *timeline;                     // +0x178
  char pad180[0x1a8 - 0x180];
};
