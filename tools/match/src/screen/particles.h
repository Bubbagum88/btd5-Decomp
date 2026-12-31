// Particle effects. CFadeWithGrav and the emitter's name are in the binary, member names are ours.
#pragma once
#include <vector>
#include "sprite.h"
#include "colour.h"

float Lerp(const float &from, const float &to, const float &t);  // 0x821f4c
float ToRadians(const float &degrees);           // 0x821eec

namespace PARTICLES {
class CParticleModifier {
public:
  virtual ~CParticleModifier();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
};

// Particles fade out and fall.
class CFadeWithGrav : public CParticleModifier {
public:
  virtual ~CFadeWithGrav();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  void SetGravity(const Vec2 &g) { gravity = g; }
  Vec2 gravity;
};

// How snow falls. The members aren't traced.
class CSnowModifier : public CParticleModifier {
public:
  CSnowModifier()
      : unknown8(250), unknownc(500), unknown10(100), unknown14(-250), unknown18(15), unknown1c(15), wind(0, 0) {}
  CSnowModifier(float a, int b, float c, int d) {
    unknown18 = unknown1c = 15;
    wind.x = wind.y = 0;
    unknown8 = a;
    unknownc = b;
    unknown10 = c;
    unknown14 = d;
  }
  virtual ~CSnowModifier();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  float unknown8;
  int unknownc;
  float unknown10;
  int unknown14;
  void SetWind(const Vec2 &w) { wind = w; }            // name is a guess
  float unknown18, unknown1c;
  Vec2 wind;                                           // +0x20
};
}

class CParticleEmitter {
public:
  CParticleEmitter(const Vec2 &position, SSpriteInfo *sprite, void *unknown);  // 0x81fc08
  ~CParticleEmitter();                             // 0x81fda4
  void Draw();                                     // 0x82074c
  void Reload();                                   // 0x8207a8, name is a guess
  void SetOwner(CBasePositionableObject *s) { owner = s; }
  void Update(const double &dt);                   // 0x81ff28
  void SetInterval(const float &seconds, bool randomStart);  // 0x820708
  bool Has(PARTICLES::CParticleModifier *m) const;  // 0x81fee8
  inline void Add(PARTICLES::CParticleModifier *m) { modifiers.push_back(m); }
  void SetPosition(const Vec2 &p) { position = p; }
  // Each value has a spread.
  void SetSpeed(const float &v, const float &s) { speed = v; speedSpread = s; }
  void SetLife(const float &v, const float &s) { life = v; lifeSpread = s; }
  void SetUnknown78(const float &v, const float &s) { unknown78 = v; unknown7c = s; }
  void SetSize(const float &v, const float &s) { size = v; sizeSpread = s; }
  void SetSpin(const float &v, const float &s) { spin = v; spinSpread = s; }
  void SetColour(const CColour &c) { colour = c; }
  void SetCount(int n) { count = n; }              // not traced
  void SetAngle(const float &degrees, const float &s) {
    angle = ToRadians(degrees);
    angleSpread = ToRadians(s);
    unknownd0 = true;
  }

  void SetEnds(bool on, float seconds) {
    ends = on;
    duration = seconds;
  }
  void SetDuration(const float &seconds) {
    ends = true;
    duration = seconds;
  }

  char pad0[0x10];
  bool ends;                  // +0x10
  float duration;             // +0x14, not traced
  char pad18[4];
  Vec2 position;              // +0x1c
  float interval, time;       // +0x24
  int count;                  // +0x2c
  char pad30[0x10];
  std::vector<PARTICLES::CParticleModifier *> modifiers;  // +0x40
  char pad58[8];
  float speed, speedSpread;   // +0x60
  float size, sizeSpread;     // +0x68
  float life, lifeSpread;     // +0x70
  float unknown78, unknown7c;
  char pad80[0x28];
  float spin, spinSpread;     // +0xa8, not traced
  char padb0[8];
  float angle, angleSpread;   // +0xb8, radians
  char padc0[0x10];
  bool unknownd0;
  char padd1[3];
  CColour colour;             // +0xd4
  bool unknownd8;
  char padd9[7];
  struct Particles {
    char pad0[0x10];
    size_t count;
  } *particles;               // +0xe0
  CBasePositionableObject *owner;  // +0xe8, not traced
  char padf0[8];
};

class CGameSystemPointers;
// What bosses leave behind them. Class names are in the binary, the arguments' are not known.
class CBossEmitter : public CBasePositionableObject {
public:
  virtual ~CBossEmitter();
  void AddSprite(SSpriteInfo *s);                  // 0x45b8b4
  char padc8[0xd0 - 0xc8];
  bool on;                                         // +0xd0
  char padd1[0x150 - 0xd1];
};
class CBossTrailEmitter : public CBossEmitter {
public:
  CBossTrailEmitter(CGameSystemPointers *systems, float interval, float b, float c, float d, float e, float f);  // 0x45c6b8
};
class CBossIntroEmitter : public CBossEmitter {
public:
  CBossIntroEmitter(CGameSystemPointers *systems, float interval, float b, float c, float d, float e, float f, int count);  // 0x459530
  char pad150[8];
};
