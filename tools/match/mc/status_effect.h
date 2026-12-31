// What a tower's shot leaves on a bloon. Class names are in the binary, member names are ours.
// Rules: btd5/docs/mechanics/status-effects.md, which holds for Monkey City unless
// monkey-city/docs/status-effects.md says otherwise.
#pragma once
#include "bezier_curve.h"
#include "bloon.h"

class CBaseTower : public CBasePositionableObject {
public:
  virtual void vf48();
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void AddPops(int pops);     // 0x8795e8
  void AddUser();                     // 0x878760, counts who points to the tower
  void RemoveUser();                  // 0x878770
  unsigned NextRandom();              // 0x87c06c
  float NextRandomUnit() { return NextRandom() / (float)RAND_MAX; }

  char padc8[0x18];
  BattleSystems *systems;             // +0xe0
  char pade8[0x83];
  bool removed;                       // +0x16b
};

class CStatusEffect {
public:
  CStatusEffect(int layers);                       // 0x907624
  virtual ~CStatusEffect();                        // 0x907654
  virtual CStatusEffect *Clone() const = 0;
  virtual unsigned GetFlag() const = 0;
  virtual void OnApply() = 0;
  virtual void OnRemove() = 0;
  virtual void Update(const float &dt) = 0;
  virtual void Draw() = 0;
  virtual float ModifySpeed(float speed) const { return speed; }
  virtual void AddPops(int pops);                  // 0x90770c
  void SetTower(CBaseTower *t);                    // 0x9076c8
  void SetLayers(int n) {
    layers = n;
    layersLeft = n;
  }

  CBloon *bloon;              // +0x8
  bool stopsBloon;            // +0x10
  float duration;             // +0x14
  float left;                 // +0x18
  bool expired;               // +0x1c
  CBaseTower *tower;          // +0x20
  int layers;                 // +0x28, pops the effect goes through, -1 = no limit
  int layersLeft;             // +0x2c
  int unknown30;              // +0x30
};

class CModifySpeedStatusEffect : public CStatusEffect {
public:
  CModifySpeedStatusEffect(unsigned flag, float speed, float duration, int layers);  // 0x903d44
  virtual ~CModifySpeedStatusEffect();             // 0x903d9c
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return flag; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt);
  virtual void Draw() {}
  virtual float ModifySpeed(float s) const { return s * speed; }
  void CopyLayers(CStatusEffect *to) const;        // 0x903e64

  unsigned flag;              // +0x34
  float speed;                // +0x38
  float time;                 // +0x3c
};

// An effect that shows an animation on the bloon has the sprite as second base.
class CBeeTarget : public CStatusEffect {
public:
  CBeeTarget();                                    // 0x900fe0
  virtual ~CBeeTarget();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kBeeTarget; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CBloonChipperSuckStatusEffect : public CStatusEffect {
public:
  CBloonChipperSuckStatusEffect(int layers);       // 0x9010a8
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kBloonChipperSuck; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CCamoStatusEffect : public CStatusEffect {
public:
  CCamoStatusEffect();                             // 0x901178
  virtual ~CCamoStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kCamo; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CFoamStatusEffect : public CStatusEffect {
public:
  CFoamStatusEffect();                             // 0x902c58
  virtual ~CFoamStatusEffect();
  virtual CStatusEffect *Clone() const;
  // The same flag as the signal flare (BTD5: 0x100000), so a bloon has one or the other.
  virtual unsigned GetFlag() const { return kSignalFlare; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CSignalFlareStatusEffect : public CStatusEffect {
public:
  CSignalFlareStatusEffect();                      // 0x907540
  virtual ~CSignalFlareStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kSignalFlare; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CDamageOverTimeStatusEffect : public CStatusEffect {
public:
  CDamageOverTimeStatusEffect(int layers, float interval, float range);  // 0x9024f0
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kDamageOverTime; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt);
  virtual void Draw() {}

  float interval;             // +0x34
  float time;                 // +0x38
  float range;                // +0x3c, ends when the tower is farther away, -1 = no limit
};

class CMultiLayerDamageEffect : public CStatusEffect {
public:
  CMultiLayerDamageEffect(bool f) : CStatusEffect(1000), flag34(f) {}
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kMultiLayerDamage; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}

  bool flag34;
};

class CNapalmStatusEffect : public CStatusEffect, public CCompoundSprite {
public:
  CNapalmStatusEffect(CTextureManager *textures, void *unknown, float duration, float interval);  // 0x905200
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kNapalm; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x1e0
  void *unknown1e8;
  float interval;             // +0x1f0
  float time;                 // +0x1f4
};

class CBeeSting : public CStatusEffect, public CCompoundSprite {
public:
  CBeeSting(CTextureManager *textures, float duration, float interval);
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kBeeSting; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}

  CTextureManager *textures;  // +0x1e0
  char pad1e8[8];
  float interval;             // +0x1f0
  float time;                 // +0x1f4
};

class CStunStatusEffect : public CModifySpeedStatusEffect, public CCompoundSprite {
public:
  CStunStatusEffect(CTextureManager *textures, void *unknown, float duration, int layers);  // 0x907724
  virtual CStatusEffect *Clone() const;
  virtual void OnApply();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x1e8
  void *unknown1f0;
};

class CDazeStatusEffect : public CModifySpeedStatusEffect, public CCompoundSprite {
public:
  CDazeStatusEffect(CTextureManager *textures, void *unknown, float duration, int layers);  // 0x902704
  virtual CStatusEffect *Clone() const;
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x1e8
  void *unknown1f0;
};

// Health of tile bloons in contested territory.
class CContestedTerritoryStatusEffect : public CModifySpeedStatusEffect {
public:
  CContestedTerritoryStatusEffect(float speed, float health);
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kContestedTerritory; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Draw() {}

  float health;               // +0x40
  float speed44;              // +0x44, same as speed
};

class CParticleEmitter;
namespace PARTICLES { class CFadeWithGrav; }

class CCrippleMOABEffect : public CStatusEffect {
public:
  CCrippleMOABEffect(float duration);              // 0x901814
  virtual ~CCrippleMOABEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kCrippleMOAB; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt);
  virtual void Draw();
  virtual float ModifySpeed(float s) const;

  CParticleEmitter *snow;     // +0x38, bosses only
  PARTICLES::CFadeWithGrav *gravity;
};

class CDamageMultiplierStatusEffect : public CStatusEffect {
public:
  CDamageMultiplierStatusEffect(float duration);   // 0x901e20
  virtual ~CDamageMultiplierStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kDamageMultiplier; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  std::vector<CCompoundSprite *> skulls;  // +0x38, the first `playing` are in use
  size_t playing;             // +0x50
  float time;                 // +0x58
  SCompoundSpriteDef *def;    // +0x60
};

class CGlueStatusEffect : public CModifySpeedStatusEffect, public CSprite {
public:
  CGlueStatusEffect(CTextureManager *textures, float duration, float speed, float interval, int layers);
  virtual CStatusEffect *Clone() const;
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();
  void UpdatePicture();                            // 0x902da8

  CTextureManager *textures;  // +0x178
  bool regrow;                // +0x180, which picture shows
  float interval;             // +0x184, 1 damage each, -1 = none
  float time;                 // +0x188
  float speed18c;             // +0x18c, same as speed
};

class CIceStatusEffect : public CStatusEffect, public CSprite {
public:
  CIceStatusEffect(CTextureManager *textures, float duration, int layers);
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kIce; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x170
  bool regrow;                // +0x178
  bool wasImmune;             // +0x179, to sharp hits before the ice
};

// Slows bosses. Clone is not overridden: a copy is a plain CModifySpeedStatusEffect.
class CBossModifySpeedStatusEffect : public CModifySpeedStatusEffect {
public:
  CBossModifySpeedStatusEffect(unsigned flag, float speed, float duration, int layers);  // 0x903eb0
  virtual ~CBossModifySpeedStatusEffect();
  virtual void OnApply();
  virtual void Update(const float &dt);
  virtual void Draw();
  virtual float ModifySpeed(float s) const;

  std::vector<CCompoundSprite *> sprites;  // +0x40, the first `playing` are in use
  std::vector<Vec2> directions;            // +0x58
  size_t playing;             // +0x70
  float spriteTime;           // +0x78
  SCompoundSpriteDef *defs[4];             // +0x80
};

// The Bloonchipper spits the bloon out: it flies from the tower to the track.
class CMoveOnCurveStatusEffect : public CStatusEffect {
public:
  CMoveOnCurveStatusEffect(float duration);        // 0x9047d4
  virtual ~CMoveOnCurveStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kMoveOnCurve; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}

  CBezierCurve curve;         // +0x38
  int moveState;              // +0x78, the bloon's before the effect
  float time;                 // +0x7c
};

// Moves the bloon in a straight line to a point farther back on its track.
class CMoveToPathStatusEffect : public CStatusEffect {
public:
  CMoveToPathStatusEffect(unsigned removes = 0, float from = 0, float to = 1);  // 0x904da4
  virtual ~CMoveToPathStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kMoveToPath; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}
  void ChooseTarget();                             // 0x904eb0

  Vec2 position, target, direction;  // +0x34
  bool hasTarget;             // +0x4c
  int moveState;              // +0x50, the bloon's before the effect
  unsigned removes;           // +0x54, effects that end when it starts
  float from, to;             // +0x58, the new distance as a part of the old one
};
