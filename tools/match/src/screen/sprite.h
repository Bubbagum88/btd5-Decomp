// What stands on the screen. CBasePositionableObject, CSprite and CCompoundSprite are in the binary, member names are ours.
#pragma once
#include "events.h"
#include <boost/intrusive/list.hpp>
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>
#include "colour.h"

struct STextureSheet;
struct SSpriteInfo {
  char pad0[8];
  STextureSheet *texture;                        // +0x8
  char pad10[0x28 - 0x10];
  float width, height;                           // +0x28
  char pad30[0xe0 - 0x30];
};
// For a picture that isn't in a sheet.
SSpriteInfo MakeSpriteInfo(unsigned width, unsigned height, Vec2 at, Vec2 size, Vec2 scale, Vec2 offset, Vec2 unknown);  // 0x837870
struct SCompoundSpriteDef;
// A texture that is loaded while something uses it. Names are ours.
struct STextureSheet {
  static void Load(const std::string &name);     // 0x829728
  static void Unload(const std::string &name);   // 0x8298d4
  void AddUser() { users = users == 0x7fffffff ? 1 : users + 1; }
  void Release() {
    users = users == 0x7fffffff ? users : users > 0 ? users - 1 : 0;
  }
  char pad0[8];
  int users;                                     // +0x8
  char padc[0x18 - 0xc];
  std::string name;                              // +0x18
  char pad30[0x4c - 0x30];
  int state;                                     // +0x4c, 3 = loaded
};
struct SFloatColour { float r, g, b, a; };

class CBasePositionableObject : public boost::intrusive::list_base_hook<> {  // hook at +0x8, one of its parent's children
public:
  typedef boost::intrusive::list<CBasePositionableObject, boost::intrusive::base_hook<boost::intrusive::list_base_hook<> >,
                                 boost::intrusive::constant_time_size<false> > Children;
  CBasePositionableObject();                     // 0x75bca8
  virtual ~CBasePositionableObject();
#define V(n) virtual void vf##n();
  virtual void Draw(int layer);                  // slot 2
  virtual void Update(const float &dt);          // slot 3
  virtual void UpdateAll(const float &dt);       // slot 4, with what stands on it
  V(5) V(6) V(7) V(8)
  virtual void DeleteChildren();                 // slot 9
  V(10)
  virtual void SetPosition(Vec2 at);             // slot 11
  virtual void SetPosition(float x, float y);    // slot 12
  virtual void SetX(float x);                    // slot 13
  virtual void SetY(float y);                    // slot 14
  V(15)
  virtual void DrawParts(int layer);             // slot 16, name is a guess
  V(17) V(18) V(19) V(20)
  virtual void SetScale(Vec2 by);                // slot 21
  virtual void SetScale(float x, float y);       // slot 22
  void ScaleTo(const float &k) { SetScale(k, k); }  // inline in the game, name is a guess
  virtual void SetScaleX(float x);               // slot 23
  V(24)
  virtual void SetAngle(float a);                // slot 25
  virtual void SetSize(Vec2 size);               // slot 26
  virtual void SetWidth(float width);            // slot 27
  V(28)
  virtual void SetLayer(int layer);              // slot 29, name is a guess
  V(30)
  virtual void SetAnchor(int h, int v);          // slot 31
  V(32)
  virtual const Vec2 &GetPosition() const;       // slot 33
  virtual Vec2 &GetOwnPosition();                // slot 34, the same; name is a guess
  virtual float &GetOwnY();                      // slot 35, name is a guess
  V(36)
  virtual Vec2 GetScaledSize() const;            // slot 37
  virtual float GetScaledWidth() const;          // slot 38
  virtual float GetScaledHeight() const;         // slot 39
  V(40)
  virtual void vf41(int unknown);                // slot 41
  V(42) V(43) V(44) V(45) V(46) V(47)
#undef V
  float GetFullHeight() const { return size.y * scale.y; }  // inline in the game, name is a guess
  float GetHalfScaledWidth() const { return half.x * scale.x; }
  void SetParent(CBasePositionableObject *o);    // 0x75c390
  struct Vec3 GetTotalPosition() const;          // 0x361010, with the positions of its parents
  Vec2 GetScreenPosition() const;                // 0x4c96b0, the same without the depth; name is a guess
  void AddChild(CBasePositionableObject *o);     // 0x75c304
  void RemoveChild(CBasePositionableObject *o);  // 0x75be90, name is a guess
  void SetVisible(bool on) { visible = on; }
  bool visible;                                  // +0x18
  void SetUnknown19(bool on) { unknown19 = on; }
  bool unknown19;                                // +0x19
  short pad1a[(0x20 - 0x1a) / 2];  // not char: the game has no stack protector around these
  CBasePositionableObject *parent;               // +0x20
  Children children;                             // +0x28
  int pad38;
  Vec2 size;                   // +0x3c
  Vec2 half;                   // +0x44
  int pad4c[(0xb4 - 0x4c) / 4];
  float positionX, positionY, positionZ;         // +0xb4
  void MarkMoved();                              // 0x75bfd4
  void MoveZ(float by) {
    positionZ += by;
    MarkMoved();
  }
  Vec2 scale;                                    // +0xc0
};
class CSprite : public CBasePositionableObject {
public:
  CSprite(Vec2 at, SSpriteInfo *info, bool centre);  // 0x83626c
  virtual ~CSprite();
#define V(n) virtual void sprite##n();
  V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55)
  virtual void SetAllColours(const CColour &c, int channels);  // slot 56, name is a guess
  V(57)
  virtual void SetRGBA(int r, int g, int b, int a, int channels);  // slot 58, name is a guess
#undef V
  virtual void SetColour(const CColour &c, int channels);  // slot 59, what the number means isn't traced
#define V(n) virtual void sprite##n();
  V(60)
  virtual void SetRGB(int r, int g, int b, int channels);  // slot 61, name is a guess
  V(62)
  virtual void SetAlpha(float alpha, int channels);  // slot 63
  virtual void SetAlpha(unsigned char alpha, int channels);  // slot 64
  V(65) V(66)
  virtual SSpriteInfo *GetSpriteInfo();          // slot 67, name is a guess
  V(68) V(69)
  virtual void SetTint(const SFloatColour &c);   // slot 70, name is a guess
#undef V
  void SetSprite(SSpriteInfo *info, bool force);  // 0x83637c
  void UpdateTint();                             // 0x83690c
  void SetOwnColour(const SFloatColour &c) {
    ownColour = c;
    UpdateTint();
  }
  int padc8[2];
  bool isMoving;                                 // +0xd0, name is a guess
  bool unknownd1;
  short padd2[(0xe8 - 0xd2) / 2];
  STextureSheet *sheet;                          // +0xe8
  int padf0[4];
  int kind;                                      // +0x100, 2 = CCompoundSprite
  SFloatColour ownColour;                        // +0x104
  int pad114[(0x138 - 0x114) / 4];
};
// Clock of an animated sprite.
struct CSpriteTimeline {
  void SetTime(const float &time, bool children);  // 0x74bcf4
  void Play(bool children);                        // 0x74c854
  void StopAll();                                  // 0x74c9ac
  void PlayToStart(float speed, bool children);    // 0x74ca0c
  void Loop(bool children);                        // 0x74c940
  void LoopChildren(bool children);                // 0x74c8dc, name is a guess
  void SetStart(float time);                       // 0x74c83c, name is a guess
  void Restart(bool children);                     // 0x74c800, name is a guess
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
  void SetTime(const float &time);               // 0x763ea0, name is a guess
  void LoopFrom(float time);                     // 0x763874, name is a guess
  void SetDefinition(SCompoundSpriteDef *def, const bool &a, const bool &b);  // 0x762d28
  void RecalculateExtents(bool unknown);         // 0x763460
  void *pad138[2];
  std::vector<CSprite *> sprites;                // +0x148
  void *pad160[3];
  CSpriteTimeline *timeline;                     // +0x178
  int pad180[(0x1a8 - 0x180) / 4];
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
  void SetColour(float r, float g, float b, float a, int corner);  // 0x762388
  CColour colours[4];                            // +0x20
  char pad30[8];
};
struct SGlobalData { char pad0[0x18]; std::string name; };
struct SFontPages { std::vector<SGlobalData *> textures; };
class CFont {
public:
  boost::shared_ptr<SFontPages> GetPages() const;  // 0x79cd98, name is a guess
  float GetLineHeight() const;                     // 0x79ce08, name is a guess
};
class CFontManager {
public:
  const boost::shared_ptr<CFont> Get(const std::string &name);  // 0x79daa8
};
class CTextObject : public CBasePositionableObject {
public:
  CTextObject(const Vec2 &at, const boost::shared_ptr<CFont> &font, const std::string &text);  // 0x840e28
  CTextObject(const boost::shared_ptr<CFont> &font, const std::string &text);  // 0x84119c
  void SetFont(const boost::shared_ptr<CFont> &font);  // 0x8410a8, in the binary
  virtual ~CTextObject();
#define V(n) virtual void text##n();
  V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55)
  virtual void SetAlpha(float alpha);            // slot 56
  virtual void SetColour(const CColour &c, int unknown);
  V(58) V(59) V(60) V(61)
  virtual void SetText(const std::string &s);
  virtual void Layout();                         // slot 63, measures it
  virtual int CountLines();                      // slot 64, name is a guess
#undef V
  void SetWrap(float w, bool unknown);           // 0x844c88, name is a guess
  void FitWidth(float width, float smallest);    // 0x844d14, makes it smaller, then wraps it
  char padc8[0x110 - 0xc8];
  boost::shared_ptr<CFont> font;                 // +0x110
  char pad120[0x1a8 - 0x120];
};
