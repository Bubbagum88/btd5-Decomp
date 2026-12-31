// BTD5
// MATCH 0x820f60 __cxx_global_array_dtor
// MATCH 0x821084 _GLOBAL__sub_I_ParticleModifiers.cpp
// MATCH 0x8211e4 _ZN9PARTICLES13CFadeWithGrav6UpdateERKdPNS_9CParticleE
// MATCH 0x82124c _ZN9PARTICLES13CSnowModifier6UpdateERKdPNS_9CParticleE
// MATCH 0x821398 _ZN9PARTICLES13CFadeWithGravD0Ev
// MATCH 0x82139c _ZN9PARTICLES17CParticleModifier8OnCreateEPNS_9CParticleE
// MATCH 0x8213a0 _ZN9PARTICLES17CParticleModifier7OnReuseEPNS_9CParticleE
// MATCH 0x8213a4 _ZN9PARTICLES17CParticleModifier8Unknown5Ev
// MATCH 0x8213a8 _ZN9PARTICLES17CParticleModifierD2Ev
// MATCH 0x8213ac _ZN9PARTICLES13CSnowModifierD0Ev

#include <stdlib.h>
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "particles.h"
#include "screen.h"

namespace PARTICLES {
static inline float Random() { return rand() / (float)RAND_MAX; }

void CFadeWithGrav::Update(const double &dt, CParticle *particle) {
  particle->SetAlpha(1 - particle->age / particle->life, ALL_CORNERS);
  Vec2 speed = particle->speed;
  speed += gravity * (float)dt;
  particle->speed = speed;
}

void CSnowModifier::Update(const double &dt, CParticle *particle) {
  const float newFall = rand() % fallSpread + fall;
  const float newDrift = rand() % driftSpread + drift;
  const float newTurn = turn + Lerp(0, turnSpread, Random());
  particle->speed = Vec2(newDrift * (float)dt, newFall * (float)dt);
  particle->SetAngle(particle->angle + newTurn * (float)dt);
  particle->MoveTo(particle->GetPosition() + wind);
  if (particle->GetY() > CScreen::Instance()->unknown4 + 20) particle->isDead = true;
}
}
