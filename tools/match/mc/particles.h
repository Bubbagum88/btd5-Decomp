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

float ToRadians(const float &degrees);                           // 0xc4c49c
float Lerp(const float &from, const float &to, const float &t);  // 0xc4c4e8
inline float RandomUnit() { return rand() / (float)RAND_MAX; }

class CParticleEmitter {
public:
  CParticleEmitter(const Vec2 &position, SSpriteInfo *sprite, void *unknown);  // 0xc4b1f4
  ~CParticleEmitter();                             // 0xc4b3c4
  void Update(const double &dt);                   // 0xc4b538
  void SetInterval(const float &seconds, bool randomStart);  // 0xc4bd44
  void Draw();                                     // 0xc4bd94
  void Add(PARTICLES::CParticleModifier *m) { modifiers.push_back(m); }
  void SetPosition(const Vec2 &p) { position.x = p.x; position.y = p.y; }
  // Each value has a spread.
  void SetSpeed(const float &v, const float &s) { speed = v; speedSpread = s; }
  void SetLife(const float &v, const float &s) { life = v; lifeSpread = s; }
  void SetUnknown78(const float &v, const float &s) { unknown78 = v; unknown7c = s; }
  void SetAngle(const float &degrees, const float &s) {
    angle = ToRadians(degrees);
    angleSpread = ToRadians(s);
    unknownd0 = true;
  }

  char pad0[0x1c];
  Vec2 position;              // +0x1c
  float interval, time;       // +0x24
  char pad2c[0x14];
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
  char padd1[0x27];
};
