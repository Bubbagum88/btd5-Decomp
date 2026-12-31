// Sprites. Class names are in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>
#include "animation_system.h"
#include "positionable.h"
#include "renderable.h"

struct SCompoundSprite;

class CTextureManager {
public:
  SSpriteInfo *GetSpriteInfoPtr(const std::string &texture, const std::string &sprite);
  // Loads a sprite made of parts from a JSON file.
  SCompoundSprite *GetCompoundSprite(const std::string &folder, const std::string &file, bool keep);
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
  void SetOwnColour(const SFloatColour &c) {
    colour = c;
    UpdateTint();
  }

  SSpriteInfo *info;         // +0xf8
  int spriteKind;            // +0x100, 2 = compound
private:
  SFloatColour colour, tint, product;  // +0x104
  bool isStatic;             // +0x134
};

class CEventManager;

// Something placed in a JSON file. CStageObject, CSpriteObject and CCompoundObject are in the binary, member names are ours.
class CStageObject {
public:
  CStageObject() : position(0, 0), anchorAt(0, 0), scale(0, 0) {}
  virtual ~CStageObject() {}
  virtual bool HasSource() const = 0;    // our name
  int kind;                       // +0x8, 1 = sprite, 2 = compound sprite
  int id;
  Vec2 position;                  // +0x10
  Vec2 anchorAt;                  // +0x18, for anchors of kind 5
  Vec2 scale;                     // +0x20
  int anchorX, anchorY;           // +0x28
  float angle;                    // +0x30
  CColour colour;                 // +0x34
  bool visible;                   // +0x38
};
class CSpriteObject : public CStageObject {
public:
  CSpriteObject() : info(0) { kind = 1; }
  virtual ~CSpriteObject() {}
  virtual bool HasSource() const { return info != 0; }     // 0x858a74
  SSpriteInfo *info;              // +0x40
};
class CCompoundObject : public CStageObject {
public:
  CCompoundObject() : def(0) { kind = 2; }
  virtual ~CCompoundObject() {}
  virtual bool HasSource() const { return def != 0; }      // 0x858aac
  SCompoundSprite *def;        // +0x40
};
// A sprite made of parts, as loaded.
struct SCompoundSprite {
  std::vector<CStageObject *> parts;
  CAnimationSystem *timeline;     // +0x18
  CTexture *texture;
  std::string name;               // +0x28
  char pad40[0x18];
  Vec2 anchorAt;                  // +0x58
  int anchorX, anchorY;           // +0x60
};

class CCompoundSprite : public CSprite {
public:
  CCompoundSprite(const Vec2 &at, SCompoundSprite *def, CEventManager *events);  // 0x762c0c
  virtual ~CCompoundSprite();                                    // 0x762d38
  virtual void Draw(bool withChildren);                          // 0x763ae8
  virtual void Update(const float &dt);                          // 0x76393c
  virtual void UpdateAll(const float &dt);                       // 0x763990
  virtual void AddChildFirst(CBasePositionableObject *child);    // 0x763b68, after all, behind the parts
  virtual void UpdateMatrix(bool parents);                       // 0x763b70
  virtual void SetAlwaysMoves(bool b);                           // 0x763c4c
  virtual void OnDeleteChildren();                               // 0x762e64
  virtual void SetShader(size_t id);                             // 0x763cd0, of the parts
  virtual void SetColour(const CColour &c, int corner);          // 0x763f18
  virtual void SetRGB(unsigned char r, unsigned char g, unsigned char b, int corner);  // 0x763fb8
  virtual void SetAllAlphas(float alpha, int corner);            // 0x764348
  virtual void SetAlpha(float alpha, int corner);                // 0x7640d4
  virtual void SetAlpha(unsigned char alpha, int corner);        // 0x764268
  virtual CColour GetColour(int corner) const;                   // 0x764528
  virtual float GetAlpha(int corner) const;                      // 0x764534
  virtual bool HasSprite();                                      // 0x763d18
  virtual void SetAllTints(const SFloatColour &c);               // 0x764444
  virtual std::string *GetTextureName();                         // 0x763dc0, a new string or 0

  void SetSprite(SCompoundSprite *def, const bool &measure, const bool &canBeStatic);  // 0x762d28
  void Load(SCompoundSprite *def, const bool &measure, const bool &canBeStatic);       // 0x762f10
  void Clear() {
    if (timeline) {
      delete timeline;
      timeline = 0;
    }
    for (size_t i = 0, n = parts.size(); i < n; i++) {
      if (parts[i]) {
        delete parts[i];
        parts[i] = 0;
      }
    }
    parts.clear();
    compounds.clear();
  }
  void RecalculateExtents(bool onlyVisible);                     // 0x763460
  void OnTimedEvent(const STimedEvent &event);                   // 0x763648
  void OnEnded();                                                // 0x7637e4
  void OnLooped();                                               // 0x76382c
  void LoopFrom(float time);                                     // 0x763874, with the compound parts
  void LoopPartsFrom(float time);                                // 0x7638e0
  void PlaceByAnchors();                                         // 0x7639e8
  void SetTime(const float &time);                               // 0x763ea0
  CSprite *Find(const int &id) const;                            // 0x763eb4
  CSprite *GetPart(unsigned index) const;                        // 0x763ef4

  void SetTopLeft(Vec2 v) { topLeft = v; }
  void SetBottomRight(Vec2 v) { bottomRight = v; }

  static int matricesMade;        // 0xbda5d8

  CBasePositionableObject *root;  // +0x138, holds the parts
  CEventManager *events;
  std::vector<CSprite *> parts;   // +0x148
  std::vector<CCompoundSprite *> compounds;  // +0x160, the parts that are compound sprites
  CAnimationSystem *timeline;     // +0x178
  SCompoundSprite *def;        // +0x180
  int count;
  Vec2 topLeft, bottomRight;      // +0x18c
  unsigned ownColour;             // +0x19c
  bool mustPlace;                 // +0x1a0
};
