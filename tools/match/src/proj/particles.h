// Particle effects. CParticle, CFadeWithGrav, CSnowModifier, the namespace, GameTime and the emitter's name are in the binary, member
// names are ours.
#pragma once
#include <time.h>
#include <list>
#include <string>
#include <vector>
#include "sprite.h"

class CTransitions;
class CTransitionHelper;

// What every Update gets. Most of them only read the first member.
struct GameTime {
  GameTime(float dt) : seconds(dt), unknown8(0), unknown10(false), now(time(0)), unknown20(0), unknown28(0) {}
  operator const float &() const { return seconds; }
  float seconds;
  double unknown8;
  bool unknown10;
  time_t now;                                      // +0x18
  long unknown20, unknown28;
};

namespace PARTICLES {
class CParticle;

// Changes particles while they live.
class CParticleModifier {
public:
  virtual ~CParticleModifier() {}
  virtual void Update(const double &dt, CParticle *particle) {}
  virtual void OnCreate(CParticle *particle) {}
  virtual void OnReuse(CParticle *particle) {}
  virtual void Unknown5() {}
};

class CParticle : public CSprite {
public:
  CParticle(SSpriteInfo *info);                    // 0x820ac8
  CParticle(SCompoundSprite *def);                 // 0x820b30
  virtual void Draw(bool withChildren);            // 0x820f34

  void SetAnimationSpeed(const float &speed);      // 0x820c08
  void SetAnimationTime(const float &part);        // 0x820c24
  void Start(const Vec2 &at, const Vec2 &speed, const float &life, std::vector<CParticleModifier *> *modifiers);  // 0x820c50
  void Advance(const double &dt);                  // 0x820ccc

  std::vector<CParticleModifier *> *modifiers;     // +0x138
  CCompoundSprite *compound;                       // +0x140, drawn as a child
  float life, age;                                 // +0x148, seconds, a life below 0 has no end
  bool isDead;                                     // +0x150
  Vec2 speed;                                      // +0x154
  float spin;                                      // +0x15c, degrees a second
  float drag;                                      // +0x160, the part of the speed left after a second
  Vec2 dragPart;                                   // +0x164, how much of the speed that is for
  Vec2 acceleration;                               // +0x16c
  bool wraps;                                      // +0x174
};

// Particles fade out and fall.
class CFadeWithGrav : public CParticleModifier {
public:
  virtual void Update(const double &dt, CParticle *particle);  // 0x8211e4
  Vec2 gravity;                                    // +0x8
};

class CSnowModifier : public CParticleModifier {
public:
  virtual void Update(const double &dt, CParticle *particle);  // 0x82124c
  float fall;                                      // +0x8
  int fallSpread;
  float drift;                                     // +0x10
  int driftSpread;
  float turn, turnSpread;                          // +0x18
  Vec2 wind;                                       // +0x20
};
}

// A line or an area that particles start from.
class IEmitterShape {
public:
  virtual ~IEmitterShape();
  virtual Vec2 GetPoint(float part) = 0;
};

class CParticleEmitter {
public:
  CParticleEmitter(const Vec2 &at, SSpriteInfo *info, SCompoundSprite *def);  // 0x81fc08
  ~CParticleEmitter();                             // 0x81fda4
  bool Has(PARTICLES::CParticleModifier *m) const;  // 0x81fee8
  void Update(const double &dt);                   // 0x81ff28
  void Emit(PARTICLES::CParticle *particle);       // 0x82013c, 0: makes one
  bool IsBusy() const;                             // 0x8206cc
  void SetInterval(const float &seconds, bool randomStart);  // 0x820708
  void Draw();                                     // 0x82074c
  void Clear();                                    // 0x8207a8

private:
  CTransitions *transitions;
  CTransitionHelper *helper;                       // +0x8
  bool isOn;                                       // +0x10
  float duration;                                  // +0x14, 0: no end
  float delay;                                     // +0x18
  Vec2 at;                                         // +0x1c
  float interval, left;                            // +0x24
  unsigned count;                                  // +0x2c, particles at a time
  SSpriteInfo *info;                               // +0x30
  SCompoundSprite *def;                            // +0x38, used instead of `info` if there is one
  std::vector<PARTICLES::CParticleModifier *> modifiers;  // +0x40
  IEmitterShape *shape;                            // +0x58
  // Each value has a spread to both sides.
  Vec2 atSpread;                                   // +0x60
  float scale, scaleSpread;                        // +0x68
  float life, lifeSpread;                          // +0x70
  float speed, speedSpread;                        // +0x78
  float drag, dragSpread;                          // +0x80
  Vec2 dragPart, dragPartSpread;                   // +0x88
  Vec2 acceleration, accelerationSpread;           // +0x98
  float angle, angleSpread;                        // +0xa8
  float spin, spinSpread;                          // +0xb0
  float direction, directionSpread;                // +0xb8, radians
  float animationSpeed, animationSpeedSpread;      // +0xc0
  float animationTime, animationTimeSpread;        // +0xc8
  bool hasDirection;                               // +0xd0, or it is away from `at`
  CColour colour;                                  // +0xd4
  bool catchesUp;                                  // +0xd8, more than once in a frame
  std::list<PARTICLES::CParticle *> *particles;    // +0xe0
  CBasePositionableObject *parent;                 // +0xe8
  bool wraps;                                      // +0xf0
};
