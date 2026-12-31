// Particle effects. CFadeWithGrav and the emitter's name are in the binary, member names are ours.
#pragma once
#include <vector>
#include "sprite.h"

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
  Vec2 gravity;
};
}

class CParticleEmitter {
public:
  CParticleEmitter(const Vec2 &position, SSpriteInfo *sprite, void *unknown);  // 0x81fc08
  ~CParticleEmitter();                             // 0xc4b3c4
  void Update(const double &dt);                   // 0x81ff28
  void SetInterval(const float &seconds, bool randomStart);  // 0x820708
  void Draw();                                     // 0xc4bd94
  inline void Add(PARTICLES::CParticleModifier *m) { modifiers.push_back(m); }
  void SetPosition(const Vec2 &p) { position = p; }
  // Each value has a spread.
  void SetSpeed(const float &v, const float &s) { speed = v; speedSpread = s; }
  void SetLife(const float &v, const float &s) { life = v; lifeSpread = s; }
  void SetUnknown78(const float &v, const float &s) { unknown78 = v; unknown7c = s; }
  void SetAngle(const float &degrees, const float &s) {
    angle = ToRadians(degrees);
    angleSpread = ToRadians(s);
    unknownd0 = true;
  }

  void Clear();                                    // 0x8207a8, name is a guess
  void SetParent(CBasePositionableObject *p) { parent = p; }
  void SetCount(int n) { count = n; }
  void SetColour(const CColour &c) { colour = c; }
  void SetOn(bool b) {
    isOn = b;
    unknown14 = 0;
  }

  char pad0[0x10];
  bool isOn;                  // +0x10, a guess
  float unknown14;            // +0x14
  char pad18[4];
  Vec2 position;              // +0x1c
  float interval, time;       // +0x24
  int count;                  // +0x2c, at once, a guess
  char pad30[0x10];
  std::vector<PARTICLES::CParticleModifier *> modifiers;  // +0x40
  char pad58[8];
  float speed, speedSpread;   // +0x60
  char pad68[8];
  float life, lifeSpread;     // +0x70
  float unknown78, unknown7c;
  char pad80[0x38];
  float angle, angleSpread;   // +0xb8, radians
  char padc0[0x10];
  bool unknownd0;
  CColour colour;             // +0xd4
  char padd8[0x10];
  CBasePositionableObject *parent;  // +0xe8
  char padf0[8];
};
