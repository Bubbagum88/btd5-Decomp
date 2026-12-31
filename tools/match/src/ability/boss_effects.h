// Particles of the bosses and the shot that stuns towers. Class names are in the binary, member names are ours.
#pragma once
#include <stdlib.h>
#include <vector>
#include "bezier_curve.h"
#include "bloon.h"
#include "positionable.h"
#include "sprite.h"

struct Matrix {
  Matrix(int identity);                            // 0x7d9768
  void Transform(const Vec2 &v, Vec2 &out) const;  // 0x7d9eac
  void SetRotation(const float &degrees);          // 0x7d9f18
  float m[16];
};

class CBossTrailParticle : public CBasePositionableObject {
public:
  CBossTrailParticle(CGameSystemPointers *s, Vec2 at, float angle, float life, float speed, float size, SSpriteInfo *info);
  CBossTrailParticle(CGameSystemPointers *s, Vec2 at, float angle, float life, float speed, float size,
                     SCompoundSpriteDef *def);
  virtual ~CBossTrailParticle();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  void Reset(Vec2 at, float angle, float life, float speed);  // 0x45dc60
  void SetAlpha(float alpha);                                 // 0x45dca0
  bool IsDone() const { return left <= 0; }

  CGameSystemPointers *systems;                    // +0xc8
  int pad;
  float life, left;                                // +0xd4, seconds
  float direction;                                 // +0xdc, degrees
  float speed, size;                               // +0xe0
  int drawnFrame;                                  // +0xe8
  CSprite *sprite;                                 // +0xf0
};

// One more particle, a used one if there is any. The three emitters have their own copy of this, so it is a macro here.
#define SPAWN(at, angle)                                                                                                \
  CBossTrailParticle *p = 0;                                                                                            \
  if (unused.empty()) {                                                                                                 \
    if (!sprites.empty()) {                                                                                             \
      int n = rand() % sprites.size();                                                                                  \
      p = new CBossTrailParticle(systems, at, angle, life, speed, size, sprites.at(n));                                 \
    } else if (!compounds.empty()) {                                                                                    \
      int n = rand() % compounds.size();                                                                                \
      p = new CBossTrailParticle(systems, at, angle, life, speed, size, compounds.at(n));                               \
    }                                                                                                                   \
    if (p) particles.push_back(p);                                                                                      \
  } else {                                                                                                              \
    unused[0]->Reset(at, angle, life, speed);                                                                           \
    particles.push_back(unused.at(0));                                                                                  \
    unused.erase(unused.begin());                                                                                       \
  }
inline float RandomSign() { return float(rand() / (RAND_MAX + 1.0)) * 2.0f - 1.0f; }  // from -1 to 1

class CBossTrailEmitter : public CBasePositionableObject {
public:
  CBossTrailEmitter(CGameSystemPointers *s, float interval, Vec2 spread, float life, float speed, float size);
  virtual ~CBossTrailEmitter();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  virtual void Emit();
  void UpdateParticles(const float &dt);           // 0x45c9a8
  void AddSprite(SSpriteInfo *info) { sprites.push_back(info); }

  CGameSystemPointers *systems;                    // +0xc8
  bool on;                                         // +0xd0
  float time, interval;                            // +0xd4
  Vec2 spread;                                     // +0xdc
  float life, speed, size;                         // +0xe4, of the particles
  std::vector<CBossTrailParticle *> particles;     // +0xf0
  std::vector<CBossTrailParticle *> unused;        // +0x108, used again
  std::vector<SSpriteInfo *> sprites;              // +0x120, one of them by chance
  std::vector<SCompoundSpriteDef *> compounds;     // +0x138, if there are no sprites
};

// A ring of particles that fly away, all at once.
class CBossIntroEmitter : public CBossTrailEmitter {
public:
  CBossIntroEmitter(CGameSystemPointers *s, float interval, Vec2 spread, float life, float speed, float size, int count);
  virtual ~CBossIntroEmitter();
  virtual void Update(const float &dt);
  virtual void Emit();
  int count;                                       // +0x150
};
class CBossShieldEmitter : public CBossTrailEmitter {
public:
  CBossShieldEmitter(CGameSystemPointers *s, float interval, float radius, float life, float speed, float size, int count,
                     bool inward);
  virtual ~CBossShieldEmitter();
  virtual void Update(const float &dt);
  virtual void Emit();
  int count;                                       // +0x150
  float radius;                                    // +0x154
  bool inward;                                     // +0x158, the particles fly to the boss and grow
};

// Flies along a curve to a tower in one second, then explodes.
class CBossStunProjectile : public CBasePositionableObject {
public:
  CBossStunProjectile(CGameSystemPointers *s, Vec2 from, Vec2 to);
  virtual ~CBossStunProjectile();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  bool IsDone() const;                             // 0x45bc50

  CGameSystemPointers *systems;                    // +0xc8
  Vec2 from, to;                                   // +0xd0
  CBezierCurve curve;                              // +0xe0
  CCompoundSprite *fireball;                       // +0x120
  CCompoundSprite *explosion;                      // +0x128
  CBossTrailEmitter *lava, *smoke;                 // +0x130
  float time;                                      // +0x140
  bool exploded;                                   // +0x144
};
