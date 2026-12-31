// The ring of particles when a boss comes.
// MATCH 0x459114 _GLOBAL__sub_I_BossIntroEmitter.cpp
// MATCH 0x459530 _ZN17CBossIntroEmitterC2EP19CGameSystemPointersf4Vec2fffi
// MATCH 0x459560 _ZN17CBossIntroEmitterD2Ev
// MATCH 0x459564 _ZN17CBossIntroEmitterD0Ev
// MATCH 0x45957c _ZN17CBossIntroEmitter6UpdateERKf
// MATCH 0x4595ec _ZN17CBossIntroEmitter4EmitEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "boss_effects.h"

CBossIntroEmitter::CBossIntroEmitter(CGameSystemPointers *s, float interval, Vec2 spread, float life, float speed, float size,
                                     int n)
    : CBossTrailEmitter(s, interval, spread, life, speed, size), count(n) {}
CBossIntroEmitter::~CBossIntroEmitter() {}

void CBossIntroEmitter::Update(const float &dt) {
  CBossTrailEmitter::Update(dt);
  for (int i = 0; i < (int)particles.size(); ++i) particles.at(i)->SetAlpha(1);
}
void CBossIntroEmitter::Emit() {
  float start = rand() % 360;
  for (int i = 0; i < count; ++i) {
    float angle = 360.0f / count * i;
    Vec2 at = spread * RandomSign();
    GetMatrix().Transform(at, at);
    SPAWN(at, angle + start)
  }
}
