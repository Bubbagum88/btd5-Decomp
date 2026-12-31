// Sprites. Class names are in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>
#include "positionable.h"

#include "renderable.h"

struct SCompoundSpriteDef;

class CTextureManager {
public:
  SSpriteInfo *GetSpriteInfoPtr(const std::string &texture, const std::string &sprite);
  // Loads a sprite made of parts from a JSON file.
  SCompoundSpriteDef *GetCompoundSprite(const std::string &folder, const std::string &file, bool keep);
};

struct CSpriteTrack {
  std::string name;
  char pad18[8];
  struct Point { Vec2 at; } *points;               // +0x20
};
// Clock of an animated sprite.
struct CSpriteTimeline {
  void SetTime(const float &time, bool children);
  void Play(bool children);
  void GoTo(float time);                           // 0x74c83c
  void Loop(bool children);                        // 0x74c940
  CSpriteTrack *Find(const std::string &name);
  float length, time;
  char pad8[0x68];
  void GoToEnd() {
    SetTime(0, false);
    GoTo(length - 0.005f);
  }
  void Rewind() { SetTime(0, false); }
  void Stop() {
    SetTime(0, false);
    state = 0;
  }
  struct Frame {
    char pad0[8];
    float end;
  };
  const Frame *GetFirstFrame() const;  // the one that ends first
  bool IsPlaying() const { return state >= 1 && state <= 5; }
  int state;                 // +0x70, 0 = finished
};

// Corners of a sprite, for its colours.
enum ECorner { TOP_LEFT, TOP_RIGHT, BOTTOM_LEFT, BOTTOM_RIGHT, ALL_CORNERS };  // which is which is a guess

class CSprite : public CRenderableTextureObject {
public:
  CSprite(float x, float y, SSpriteInfo *info, bool isStatic);  // 0x83626c
  CSprite(Vec2 at, SSpriteInfo *info, bool isStatic);  // the same function, its parameters aren't known
  virtual ~CSprite();                                          // 0x836544
  virtual void Draw(bool withChildren);                        // 0x836c4c
  virtual void UpdateVertices();                               // 0x836efc
  virtual void SetColour(const CColour &c, int corner);        // 0x836654
  virtual void SetColour(float r, float g, float b, float a, int corner);  // 0x8365ac
  virtual void SetColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a, int corner);  // 0x8365e4
  virtual void SetAllColours(const CColour &c, int corner);    // 0x836718, with the children
  virtual void SetRGB(float r, float g, float b, int corner);  // 0x8367b0
  virtual void SetRGB(unsigned char r, unsigned char g, unsigned char b, int corner);  // 0x8367e0
  virtual void SetAllAlphas(float alpha, int corner);          // 0x8369a8, with the children
  virtual void SetAlpha(float alpha, int corner);              // 0x836a40
  virtual void SetAlpha(unsigned char alpha, int corner);                // 0x836a60
  virtual CColour GetColour(int corner) const;                 // 0x836b00
  virtual float GetAlpha(int corner) const;                    // 0x836bbc
  virtual SSpriteInfo *GetSprite() { return info; }
  virtual bool HasSprite();                                    // 0x836ed4
  virtual void SetTint(const SFloatColour &c) {
    tint.r = c.r;
    tint.g = c.g;
    tint.b = c.b;
    tint.a = c.a;
    UpdateTint();
  }
  virtual void SetAllTints(const SFloatColour &c);             // 0x836920, with the children

  void SetSprite(SSpriteInfo *info, bool force);   // 0x83637c
  // Moves the vertices to the parent's space for good.
  void MakeStatic();                               // 0x8364c0
  void UpdateTint();                               // 0x83690c

  SSpriteInfo *info;         // +0xf8
  int spriteKind;            // +0x100, 2 = compound
private:
  SFloatColour colour, tint, product;  // +0x104
  bool isStatic;             // +0x134
};

class CCompoundSprite : public CSprite {
public:
  CCompoundSprite(const Vec2 &at, SCompoundSpriteDef *def, void *unknown);  // 0x762c0c
  virtual ~CCompoundSprite();
  virtual void Draw(bool withChildren);
  virtual void Update(const float &dt);
  void SetTime(const float &time);                                              // 0x763ea0
  CSprite *GetPart(const int &id) const;
  void SetSprite(SCompoundSpriteDef *def, const bool &play, const bool &loop);  // 0x762d28

  void SetTopLeft(Vec2 v) { topLeft = v; }
  void SetBottomRight(Vec2 v) { bottomRight = v; }

  char pad138[0x10];
  std::vector<CSprite *> parts;   // +0x148
  char pad160[0x18];
  CSpriteTimeline *timeline;      // +0x178
  // Pointers or something else of 8 bytes: seen in how the thunks of CBeeSting address their fields.
  SCompoundSpriteDef *def;        // +0x180
  int unknown188;
  Vec2 topLeft, bottomRight;      // +0x18c
  int unknown19c;
  void *unknown1a0;
};
