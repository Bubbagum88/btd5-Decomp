// Sprites. Class names are in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>
#include "positionable.h"

struct CTexture {
  char pad0[0x18];
  std::string name;                    // +0x18
};
struct SSpriteInfo {
  void *unknown0;
  CTexture *texture;
  char pad10[0x18];
  float width, height;                 // +0x28
  char pad30[0x88];
  std::string name;                    // +0xb8
};
struct SCompoundSpriteDef {
  char pad0[0x28];
  std::string path;                    // +0x28, with the file
  std::string sheet;                   // +0x40
};

class CTextureManager {
public:
  SSpriteInfo *GetSpriteInfoPtr(const std::string &texture, const std::string &sprite);
  // Loads a sprite made of parts from a JSON file.
  SCompoundSpriteDef *GetCompoundSprite(const std::string &folder, const std::string &file, bool keep);  // 0xc8accc
};

struct CSpriteTrack {
  std::string name;
  char pad18[8];
  struct Point { Vec2 at; } *points;               // +0x20
};
// Clock of an animated sprite.
struct CSpriteTimeline {
  void SetTime(const float &time, bool children);  // 0xb60598
  void Play(bool children);                        // 0x74c854
  void GoTo(float time);                           // 0xb6109c
  void Loop(bool children);                        // 0x74c940
  CSpriteTrack *Find(const std::string &name);     // 0xb61344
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
  const Frame *GetFirstFrame() const;              // 0xb61444, the one that ends first
  bool IsPlaying() const { return state >= 1 && state <= 5; }
  int state;                 // +0x70, 0 = finished
};

class CSprite : public CBasePositionableObject {
public:
  CSprite(float x, float y, SSpriteInfo *info, bool centre);
  CSprite(Vec2 at, SSpriteInfo *info, bool centre);  // the same function, its parameters aren't known
  virtual ~CSprite();
  virtual void Draw(int pass);
  virtual void sprite48();
  virtual void sprite49();
  virtual void sprite50();
  virtual void sprite51();
  virtual Vec2 GetTopLeft();
  virtual Vec2 GetBottomRight();
  virtual void SetShader(struct CShader *shader);
  virtual void sprite55();
  virtual void sprite56();
  virtual void sprite57();
  virtual void sprite58();
  virtual void sprite59();
  virtual void sprite60();
  virtual void SetColour(unsigned char r, unsigned char g, unsigned char b, int channels);
  virtual void sprite62();
  virtual void SetAlpha(float alpha, int channel);
  virtual void sprite64();
  virtual void sprite65();
  virtual void sprite66();
  virtual SSpriteInfo *GetSprite();
  virtual void sprite68();
  virtual void sprite69();
  virtual void sprite70();

  void SetSprite(SSpriteInfo *info, bool force);   // 0xc7686c

  SSpriteInfo *info;         // +0xc8
  char padd0[0x18];
  CTexture *texture;         // +0xe8
  char padf0[0x10];
  int kind;                  // +0x100, 2 = compound
  int unknown104;
  void *unknown108, *unknown110, *unknown118, *unknown120, *unknown128;
  int unknown130;
  bool flipped;              // +0x134
};

class CCompoundSprite : public CSprite {
public:
  CCompoundSprite(const Vec2 &at, SCompoundSpriteDef *def, void *unknown);
  virtual ~CCompoundSprite();
  virtual void Draw(int pass);
  virtual void Update(const float &dt);
  void SetTime(const float &time);                                              // 0xb75e24
  CSprite *GetPart(const int &id) const;                                        // 0xb75e38
  void SetSprite(SCompoundSpriteDef *def, const bool &play, const bool &loop);  // 0xb748e0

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
