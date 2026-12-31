// The Blastapopoulos' shot.
// MATCH 0x45abf8 _GLOBAL__sub_I_BossStunProjectile.cpp
// MATCH 0x45b13c _ZN19CBossStunProjectileC2EP19CGameSystemPointers4Vec2S2_
// MATCH 0x45b8b4 _ZN17CBossTrailEmitter9AddSpriteEP11SSpriteInfo
// MATCH 0x45b9c4 _ZN19CBossStunProjectileD2Ev
// MATCH 0x45ba3c _ZN19CBossStunProjectileD0Ev
// MATCH 0x45babc _ZN19CBossStunProjectile6UpdateERKf
// MATCH 0x45bc4c _ZN19CBossStunProjectile4DrawEb
// MATCH 0x45bc50 _ZNK19CBossStunProjectile6IsDoneEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "boss_effects.h"

CBossStunProjectile::CBossStunProjectile(CGameSystemPointers *s, Vec2 a, Vec2 b)
    : systems(s), from(a), to(b), time(0), exploded(false) {
  Vec2 way = b - a;
  float length = way.Length();
  Vec2 dir = way.Normalised();
  float angle = dir.Angle();
  Vec2 start = a;
  Vec2 end = b;
  Vec2 c1(length * -0.4f, length * 0.4f);
  Vec2 c2(length * 0.4f, length * 0.2f);
  Matrix m(1);
  m.SetRotation(ToDegrees(angle));
  m.Transform(c1, c1);
  m.Transform(c2, c2);
  c1 = a + c1;
  c2 = a + c2;
  curve = CBezierCurve(start, c1, c2, end);
  fireball = new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "blastapopoulos_fireball.json", true), 0);
  fireball->timeline->Loop(false);
  fireball->SetAngle(-90);
  explosion = new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", "Explosion.json", true), 0);
  explosion->timeline->state = 0;
  explosion->visible = false;
  lava = new CBossTrailEmitter(systems, 0.05f, Vec2(10, 10), 1, 50, 1);
  lava->AddSprite(systems->textures->GetSpriteInfoPtr("blastapopoulos_sheet", "blastapopoulos_lava_particle_01"));
  lava->AddSprite(systems->textures->GetSpriteInfoPtr("blastapopoulos_sheet", "blastapopoulos_lava_particle_02"));
  smoke = new CBossTrailEmitter(systems, 0.01f, Vec2(10, 5), 2, 50, 0.5f);
  smoke->AddSprite(systems->textures->GetSpriteInfoPtr("blastapopoulos_sheet", "blastapopoulos_smoke"));
  smoke->UseMatrixOf(this);
  lava->UseMatrixOf(this);
  fireball->UseMatrixOf(this);
  explosion->UseMatrixOf(this);
}
CBossStunProjectile::~CBossStunProjectile() {
  if (fireball) { delete fireball; fireball = 0; }
  if (explosion) { delete explosion; explosion = 0; }
  if (lava) { delete lava; lava = 0; }
}

void CBossStunProjectile::Update(const float &dt) {
  time += dt;
  if (time <= 1) {
    Vec2 at = curve.GetPoint(time);
    Vec2 step = at - GetPosition();
    MoveTo(at);
    SetAngle(ToDegrees(step.Angle()));
  } else if (!exploded) {
    exploded = true;
    explosion->timeline->Play(true);
    fireball->visible = false;
    lava->on = false;
    smoke->on = false;
  }
  explosion->visible = explosion->timeline->IsPlaying();
  fireball->Update(dt);
  explosion->Update(dt);
  lava->Update(dt);
  smoke->Update(dt);
}
void CBossStunProjectile::Draw(bool pass) { CBasePositionableObject::Draw(pass); }
bool CBossStunProjectile::IsDone() const {
  if (time >= explosion->timeline->length + 1 && lava->particles.empty() && smoke->particles.empty()) return true;
  return false;
}
