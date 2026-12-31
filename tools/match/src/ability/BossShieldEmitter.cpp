// The ring of particles around the shield of the Dreadbloon.
// MATCH 0x459d8c _GLOBAL__sub_I_BossShieldEmitter.cpp
// MATCH 0x45a1a8 _ZN18CBossShieldEmitterC2EP19CGameSystemPointersfffffib
// MATCH 0x45a204 _ZN18CBossShieldEmitterD2Ev
// MATCH 0x45a208 _ZN18CBossShieldEmitterD0Ev
// MATCH 0x45a220 _ZN18CBossShieldEmitter6UpdateERKf
// MATCH 0x45a2e0 _ZN18CBossShieldEmitter4EmitEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "boss_effects.h"

CBossShieldEmitter::CBossShieldEmitter(CGameSystemPointers *s, float interval, float r, float life, float speed, float size,
                                       int n, bool in)
    : CBossTrailEmitter(s, interval, Vec2(0, 0), life, speed, size), count(n), radius(r), inward(in) {}
CBossShieldEmitter::~CBossShieldEmitter() {}

void CBossShieldEmitter::Update(const float &dt) {
  CBossTrailEmitter::Update(dt);
  if (inward)
    for (int i = 0; i < (int)particles.size(); ++i) {
      particles.at(i)->SetAlpha(1);
      CBossTrailParticle *p = particles.at(i);
      p->SetScale((Vec2(1, 1) - p->scale / p->size) * p->size);
    }
}
void CBossShieldEmitter::Emit() {
  float start = rand() % 360;
  for (int i = 0; i < count; ++i) {
    float angle = 360.0f / count * i;
    angle += start;
    Vec2 at(1, 0);
    at.SetAngle(ToRadians(angle));
    at = at * radius + GetPosition();
    float way = inward ? angle + 180 : angle;
    SPAWN(at, way)
  }
}
