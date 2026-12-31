// One particle: flies straight on, gets smaller and fades.
// MATCH 0x45d3cc _GLOBAL__sub_I_BossTrailParticle.cpp
// MATCH 0x45d910 _ZN18CBossTrailParticleC2EP19CGameSystemPointers4Vec2ffffP11SSpriteInfo
// MATCH 0x45d9f0 _ZN18CBossTrailParticleC2EP19CGameSystemPointers4Vec2ffffP18SCompoundSpriteDef
// MATCH 0x45dae4 _ZN18CBossTrailParticleD2Ev
// MATCH 0x45db24 _ZN18CBossTrailParticleD0Ev
// MATCH 0x45db6c _ZN18CBossTrailParticle6UpdateERKf
// MATCH 0x45dc60 _ZN18CBossTrailParticle5ResetE4Vec2fff
// MATCH 0x45dca0 _ZN18CBossTrailParticle8SetAlphaEf
// MATCH 0x45dcbc _ZN18CBossTrailParticle4DrawEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/pixel_formats.h"
#include "boss_effects.h"

CBossTrailParticle::CBossTrailParticle(CGameSystemPointers *s, Vec2 at, float angle, float life, float speed, float size,
                                       SSpriteInfo *info)
    : systems(s), life(life), left(life), direction(angle), speed(speed), size(size), drawnFrame(0) {
  SetPosition(at.x, at.y);
  sprite = new CSprite(0, 0, info, false);
  sprite->UseMatrixOf(this);
}
CBossTrailParticle::CBossTrailParticle(CGameSystemPointers *s, Vec2 at, float angle, float life, float speed, float size,
                                       SCompoundSpriteDef *def)
    : systems(s), life(life), left(life), direction(angle), speed(speed), size(size), drawnFrame(0) {
  SetPosition(at.x, at.y);
  sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
  ((CCompoundSprite *)sprite)->timeline->Loop(true);
  sprite->UseMatrixOf(this);
}
CBossTrailParticle::~CBossTrailParticle() { DeleteChildren(); }

void CBossTrailParticle::Update(const float &dt) {
  Vec2 step(speed * dt, 0);
  step.SetAngle(ToRadians(direction));
  MoveTo(step + GetPosition());
  sprite->Update(dt);
  left -= dt;
  float part = left / life;
  float s = part * size;
  SetScale(Vec2(s, s));
  sprite->SetAlpha(part, 4);
}

void CBossTrailParticle::Reset(Vec2 at, float angle, float l, float s) {
  MoveTo(at);
  life = l;
  left = l;
  direction = angle;
  speed = s;
}
void CBossTrailParticle::SetAlpha(float alpha) {
  if (sprite) sprite->SetAlpha(alpha, 4);
}
// Once a frame, though several objects may ask for it.
void CBossTrailParticle::Draw(bool pass) {
  if (drawnFrame != systems->display->frame) {
    CBasePositionableObject::Draw(pass);
    drawnFrame = systems->display->frame;
  }
}
