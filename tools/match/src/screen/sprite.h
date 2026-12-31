// What stands on the screen. CBasePositionableObject, CSprite and CCompoundSprite are in the binary, member names are ours.
#pragma once
#include "events.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>
#include "colour.h"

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
  virtual void SetY(float y);                    // slot 14
  V(15)
  virtual void DrawParts(int layer);             // slot 16, name is a guess
  V(17) V(18) V(19) V(20) V(21)
  virtual void SetScale(float x, float y);       // slot 22
  virtual void SetDepth(float z);                // slot 23
  V(24)
  virtual void SetAngle(float a);                // slot 25
  virtual void SetSize(Vec2 size);               // slot 26
  V(27) V(28)
  virtual void SetLayer(int layer);              // slot 29, name is a guess
  V(30)
  virtual void SetAnchor(int h, int v);          // slot 31
#undef V
  void SetParent(CBasePositionableObject *o);    // 0x75c390
  void AddChild(CBasePositionableObject *o);     // 0x75c304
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
#define V(n) virtual void sprite##n();
  V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
  V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55) V(56) V(57) V(58)
#undef V
  virtual void SetColour(const CColour &c, int channels);  // slot 59, what the number means isn't traced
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

class CRenderableColouredObject : public virtual CBasePositionableObject {
public:
  virtual ~CRenderableColouredObject();
#define V(n) virtual void coloured##n();
  V(1) V(2) V(3) V(4) V(5) V(6) V(7)
#undef V
  char pad8[0x18];
};
// Rectangle with a colour for each corner, 4 = all of them.
class CColouredQuad : public CRenderableColouredObject {
public:
  CColouredQuad(Vec2 at, Vec2 size);             // 0x762194
  virtual ~CColouredQuad();
#define V(n) virtual void quad##n();
  V(9) V(10) V(11) V(12) V(13) V(14) V(15)
#undef V
  virtual void DrawParts(int layer);             // slot 16
  void SetColour(const CColour &c, int corner);  // 0x76231c
  void SetAlpha(float alpha, int corner);        // 0x76243c
  CColour colours[4];                            // +0x20
  char pad30[8];
};
class CFont;
class CFontManager {
public:
  const boost::shared_ptr<CFont> Get(const std::string &name);  // 0x79daa8
};
class CTextObject : public CBasePositionableObject {
public:
  CTextObject(const Vec2 &at, const boost::shared_ptr<CFont> &font, const std::string &text);  // 0x840e28
  CTextObject(const boost::shared_ptr<CFont> &font, const std::string &text);  // 0x84119c
  virtual ~CTextObject();
#define V(n) virtual void text##n();
  V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
  V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55)
  virtual void SetAlpha(float alpha);            // slot 56
  virtual void SetColour(const CColour &c, int unknown);
  V(58) V(59) V(60) V(61)
  virtual void SetText(const std::string &s);
  virtual void Layout();                         // slot 63, measures it
#undef V
  void SetWrap(float w, bool unknown);           // 0x844c88, name is a guess
  char padc8[0x1a8 - 0xc8];
};
