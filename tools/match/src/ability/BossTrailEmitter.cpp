// Leaves particles behind a boss or its shot.
// MATCH 0x45c174 _GLOBAL__sub_I_BossTrailEmitter.cpp
// MATCH 0x45c6b8 _ZN17CBossTrailEmitterC2EP19CGameSystemPointersf4Vec2fff
// MATCH 0x45c74c _ZN17CBossTrailEmitterD2Ev
// MATCH 0x45c8e0 _ZNSt6__ndk16vectorIP18SCompoundSpriteDefNS_9allocatorIS2_EEED2Ev
// MATCH 0x45c8f8 _ZNSt6__ndk16vectorIP11SSpriteInfoNS_9allocatorIS2_EEED2Ev
// MATCH 0x45c910 _ZNSt6__ndk16vectorIP18CBossTrailParticleNS_9allocatorIS2_EEED2Ev
// MATCH 0x45c928 _ZN17CBossTrailEmitterD0Ev
// MATCH 0x45c940 _ZN17CBossTrailEmitter6UpdateERKf
// MATCH 0x45c9a8 _ZN17CBossTrailEmitter15UpdateParticlesERKf
// MATCH 0x45cb24 _ZN17CBossTrailEmitter4DrawEb
// MATCH 0x45cb80 _ZN17CBossTrailEmitter4EmitEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/pixel_formats.h"
#include "boss_effects.h"

CBossTrailEmitter::CBossTrailEmitter(CGameSystemPointers *s, float interval, Vec2 spread, float life, float speed, float size)
    : systems(s), on(true), time(0), interval(interval), spread(spread), life(life), speed(speed), size(size) {}

CBossTrailEmitter::~CBossTrailEmitter() {
  for (size_t i = 0; i < particles.size(); ++i)
    if (particles[i]) {
      delete particles[i];
      particles.at(i) = 0;
    }
  for (size_t i = 0; i < unused.size(); ++i)
    if (unused[i]) {
      delete unused[i];
      unused.at(i) = 0;
    }
  unused.clear();
  particles.clear();
}

void CBossTrailEmitter::Update(const float &dt) {
  if (on) {
    time += dt;
    while (time > interval) {
      time -= interval;
      Emit();
    }
  }
  UpdateParticles(dt);
}
void CBossTrailEmitter::UpdateParticles(const float &dt) {
  for (std::vector<CBossTrailParticle *>::iterator i = particles.begin(); i != particles.end();) {
    if ((*i)->IsDone()) {
      unused.push_back(*i);
      i = particles.erase(i);
    } else {
      (*i)->Update(dt);
      ++i;
    }
  }
}
void CBossTrailEmitter::Draw(bool pass) {
  CBasePositionableObject::Draw(pass);
  for (size_t i = 0; i < particles.size(); ++i) particles[i]->Draw(pass);
}
void CBossTrailEmitter::Emit() {
  if (parent) {
    float angle = parent->angle - 180;
    Vec2 at = spread * RandomSign();
    GetMatrix().Transform(at, at);
    SPAWN(at, angle)
  }
}
