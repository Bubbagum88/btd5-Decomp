// BTD5
// MATCH 0x81f43c __cxx_global_array_dtor
// MATCH 0x81f560 __cxx_global_array_dtor.35
// MATCH 0x81f7ec _GLOBAL__sub_I_ParticleEmitter.cpp
// MATCH 0x81fc08 _ZN16CParticleEmitterC2ERK4Vec2P11SSpriteInfoP15SCompoundSprite
// MATCH 0x81fda4 _ZN16CParticleEmitterD2Ev
// MATCH 0x81fee8 _ZNK16CParticleEmitter3HasEPN9PARTICLES17CParticleModifierE
// MATCH 0x81ff28 _ZN16CParticleEmitter6UpdateERKd
// MATCH 0x82013c _ZN16CParticleEmitter4EmitEPN9PARTICLES9CParticleE
// MATCH 0x8206cc _ZNK16CParticleEmitter6IsBusyEv
// MATCH 0x820708 _ZN16CParticleEmitter11SetIntervalERKfb
// MATCH 0x82074c _ZN16CParticleEmitter4DrawEv
// MATCH 0x8207a8 _ZN16CParticleEmitter5ClearEv

#include <stdlib.h>
#include <string.h>
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "particles.h"
#include "transition_helper.h"

using namespace PARTICLES;

static inline float Random() { return rand() / (float)RAND_MAX; }
static inline float RandomAround(float v, float spread) { return v - spread + spread * 2 * Random(); }
static inline Vec2 RandomAround(const Vec2 &v, const Vec2 &spread) {
  return Vec2(RandomAround(v.x, spread.x), RandomAround(v.y, spread.y));
}

CParticleEmitter::CParticleEmitter(const Vec2 &at, SSpriteInfo *info, SCompoundSprite *def)
    : transitions(0), helper(0), isOn(true), duration(0), delay(0), at(at), interval(0), left(0), count(1), info(info), def(def),
      shape(0), atSpread(0, 0), scale(1), scaleSpread(0), life(0), lifeSpread(0), speed(0), speedSpread(0), drag(1), dragSpread(0),
      dragPart(1, 1), dragPartSpread(0, 0), acceleration(0, 0), accelerationSpread(0, 0), angle(0), angleSpread(0), spin(0),
      spinSpread(0), direction(0), directionSpread(0), animationSpeed(1), animationSpeedSpread(0), animationTime(0),
      animationTimeSpread(0), hasDirection(false), colour(255, 255, 255, 255), catchesUp(false), particles(0), parent(0), wraps(false) {
  transitions = new CTransitions;
  helper = new CTransitionHelper(transitions, "CParticleEmitter", 0);
  particles = new std::list<CParticle *>;
}

CParticleEmitter::~CParticleEmitter() {
  Clear();
  if (particles) {
    delete particles;
    particles = 0;
  }
  if (helper) {
    delete helper;
    helper = 0;
  }
  if (transitions) {
    delete transitions;
    transitions = 0;
  }
}

bool CParticleEmitter::Has(CParticleModifier *m) const {
  for (unsigned i = 0; i < modifiers.size(); ++i)
    if (modifiers[i] == m) return true;
  return false;
}

void CParticleEmitter::Update(const double &dt) {
  transitions->Update(dt);
  helper->Process(GameTime(dt));
  for (std::list<CParticle *>::iterator i = particles->begin(); i != particles->end(); ++i) (*i)->Advance(dt);
  if (delay > 0 && dt > 0) delay -= (float)dt;
  if (isOn && delay <= 0) {
    left -= (float)dt;
    if (left <= 0) {
      do {
        std::vector<CParticle *> dead(count);
        for (unsigned i = 0; i < count; ++i) dead[i] = 0;
        unsigned found = 0;
        for (std::list<CParticle *>::iterator i = particles->begin(); i != particles->end() && found < count; ++i) {
          if ((*i)->isDead) {
            dead[found] = *i;
            ++found;
          }
        }
        for (unsigned i = 0; i < count; ++i) Emit(dead[i]);
        left += interval;
      } while (catchesUp && left <= 0 && interval > 0);
      if (left < 0) left = interval;
    }
    if (duration > 0) {
      duration = duration - dt;
      if (duration <= 0) {
        duration = 0;
        isOn = false;
      }
    }
  }
}

void CParticleEmitter::Emit(CParticle *particle) {
  if (!particle) {
    if (def)
      particle = new CParticle(def);
    else
      particle = new CParticle(info);
    particles->push_back(particle);
    for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnCreate(particle);
  } else {
    for (size_t i = 0; i < modifiers.size(); ++i) modifiers[i]->OnReuse(particle);
  }
  Vec2 offset(0, 0);
  if (shape) offset = shape->GetPoint(rand() * (double)(1.0f / RAND_MAX));
  offset += RandomAround(Vec2(0, 0), atSpread);
  const float newSpeed = RandomAround(speed, speedSpread);
  const float newDrag = RandomAround(drag, dragSpread);
  const Vec2 newDragPart = RandomAround(dragPart, dragPartSpread);
  const Vec2 newAcceleration = RandomAround(acceleration, accelerationSpread);
  const float newLife = RandomAround(life, lifeSpread);
  const float newAngle = RandomAround(angle, angleSpread);
  const float newSpin = RandomAround(spin, spinSpread);
  const float newScale = RandomAround(scale, scaleSpread);
  const float newAnimationSpeed = RandomAround(animationSpeed, animationSpeedSpread);
  const float newAnimationTime = RandomAround(animationTime, animationTimeSpread);
  Vec2 newDirection(1, 0);
  if (hasDirection) {
    newDirection.SetAngle(RandomAround(direction, directionSpread));
  } else {
    newDirection = offset.Normalised();
    newDirection.SetAngle(RandomAround(newDirection.Angle(), directionSpread));
  }
  if (parent) particle->SetParent(parent);
  particle->Start(at + offset, newDirection * newSpeed, newLife, &modifiers);
  particle->drag = newDrag;
  particle->dragPart = newDragPart;
  particle->SetAngle(newAngle);
  particle->SetColour(colour, ALL_CORNERS);
  particle->SetScale(Vec2(newScale, newScale));
  particle->wraps = wraps;
  particle->SetAnimationSpeed(newAnimationSpeed);
  particle->SetAnimationTime(newAnimationTime);
  particle->spin = newSpin;
  particle->acceleration = newAcceleration;
}

bool CParticleEmitter::IsBusy() const {
  for (std::list<CParticle *>::const_iterator i = particles->begin(); i != particles->end(); ++i)
    if (!(*i)->isDead) return true;
  return false;
}

void CParticleEmitter::SetInterval(const float &seconds, bool randomStart) {
  interval = seconds;
  if (randomStart) left = rand() * (double)(1.0f / RAND_MAX) * interval;
}

void CParticleEmitter::Draw() {
  for (std::list<CParticle *>::iterator i = particles->begin(); i != particles->end(); ++i)
    if (!(*i)->isDead) (*i)->Draw(true);
}

void CParticleEmitter::Clear() {
  for (std::list<CParticle *>::iterator i = particles->begin(); i != particles->end(); ++i) {
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  particles->clear();
}
