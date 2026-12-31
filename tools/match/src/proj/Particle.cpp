// BTD5
// MATCH 0x820ccc _ZN9PARTICLES9CParticle7AdvanceERKd
// MATCH 0x820844 __cxx_global_array_dtor
// MATCH 0x36cbbc _ZN24CRenderableTextureObject9SetAnchorEi
// MATCH 0x36cbcc _ZN24CRenderableTextureObject10SetAnchorYEi
// MATCH 0x36cbdc _ZN24CRenderableTextureObject10SetAnchorsEii
// MATCH 0x36cbec _ZNK24CRenderableTextureObject7GetMinXEv
// MATCH 0x36cc34 _ZNK24CRenderableTextureObject7GetMinYEv
// MATCH 0x36cc7c _ZNK24CRenderableTextureObject7GetMaxXEv
// MATCH 0x36ccc4 _ZNK24CRenderableTextureObject7GetMaxYEv
// MATCH 0x36cd0c _ZNK24CRenderableTextureObject10GetTopLeftEv
// MATCH 0x36cd58 _ZNK24CRenderableTextureObject14GetBottomRightEv
// MATCH 0x36cda4 _ZN24CRenderableTextureObject9SetShaderEm
// MATCH 0x820968 _GLOBAL__sub_I_Particle.cpp
// MATCH 0x820ac8 _ZN9PARTICLES9CParticleC2EP11SSpriteInfo
// MATCH 0x820b30 _ZN9PARTICLES9CParticleC2EP15SCompoundSprite
// MATCH 0x820c50 _ZN9PARTICLES9CParticle5StartERK4Vec2S3_RKfPNSt6__ndk16vectorIPNS_17CParticleModifierENS6_9allocatorIS9_EEEE
// MATCH 0x820f34 _ZN9PARTICLES9CParticle4DrawEb
// MATCH 0x820f48 _ZN9PARTICLES9CParticleD0Ev

#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "particles.h"
#include "screen.h"

namespace PARTICLES {
CParticle::CParticle(SSpriteInfo *info)
    : CSprite(0, 0, info, false), modifiers(0), compound(0), life(0), age(0), isDead(true), speed(0, 0), spin(0), drag(1), dragPart(1, 1),
      acceleration(0, 0), wraps(false) {}

CParticle::CParticle(SCompoundSprite *def)
    : CSprite(0, 0, 0, false), modifiers(0), compound(0), life(0), age(0), isDead(true), speed(0, 0), spin(0), drag(1), dragPart(1, 1),
      acceleration(0, 0), wraps(false) {
  compound = new CCompoundSprite(Vec2(0, 0), def, 0);
  compound->LoopFrom(0);
  compound->SetParent(this);
}

void CParticle::SetAnimationSpeed(const float &speed) {
  if (compound) compound->timeline->SetSpeed(speed, false);
}

void CParticle::SetAnimationTime(const float &part) {
  if (compound) compound->timeline->SetTime(compound->timeline->length * part, false);
}

void CParticle::Start(const Vec2 &at, const Vec2 &s, const float &l, std::vector<CParticleModifier *> *m) {
  MoveTo(at);
  speed = s;
  life = l;
  age = 0;
  isDead = false;
  modifiers = m;
  Advance(0.0001f);
}

void CParticle::Advance(const double &dt) {
  if (isDead) return;
  if (life < 0 || age < life) {
    if (compound) compound->Update(GameTime(dt));
    if (modifiers) {
      for (size_t i = 0; i < modifiers->size(); ++i) (*modifiers)[i]->Update(dt, this);
    }
    if (drag != 1) {
      const Vec2 dragged = speed * dragPart;
      speed += dragged * (float)pow(drag, dt) - dragged;
    }
    if (acceleration.LengthSquared() > 0) speed += acceleration.Normalised() * (float)(acceleration.Length() * dt);
    MoveBy(speed * (float)dt);
    angle += (float)(dt * spin);
    MarkMoved();
    if (wraps) {
      const float width = CScreen::Instance()->unknown0;
      GetX();
      MoveBy(Vec2(width, width));
    }
    age += (float)dt;
  } else {
    isDead = true;
  }
}

void CParticle::Draw(bool withChildren) {
  if (!isDead) CSprite::Draw(withChildren);
}

}
