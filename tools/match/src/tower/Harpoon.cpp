// The harpoon of the MOAB Takedown sub.
// MATCH 0x5725f0 _GLOBAL__sub_I_Harpoon.cpp
// MATCH 0x572b34 _ZN8CHarpoonC2ERK4Vec2P11SSpriteInfoP14CWeaponFactory
// MATCH 0x572be4 _ZN8CHarpoonC2ERK4Vec2P18SCompoundSpriteDefP14CWeaponFactory
// MATCH 0x572c94 _ZN8CHarpoonC2ERK4Vec2P18SCompoundSpriteDefS2_S2_P14CWeaponFactory
// MATCH 0x572d4c _ZN8CHarpoonD2Ev
// MATCH 0x572d84 _ZThn416_N8CHarpoonD1Ev
// MATCH 0x572dc0 _ZThn432_N8CHarpoonD1Ev
// MATCH 0x572dfc _ZN8CHarpoonD0Ev
// MATCH 0x572e3c _ZThn416_N8CHarpoonD0Ev
// MATCH 0x572e80 _ZThn432_N8CHarpoonD0Ev
// MATCH 0x572ec4 _ZNK8CHarpoon5CloneEv
// MATCH 0x573074 _ZN8CHarpoon4DrawEv
// MATCH 0x573094 _ZN8CHarpoon4FireEP6CBloon4Vec2S2_
// MATCH 0x57328c _ZN8CHarpoon3HitEP6CBloon
// MATCH 0x573420 _ZN8CHarpoon6ArriveEv
// MATCH 0x573540 _ZN8CHarpoon6UpdateERKf
// MATCH 0x573634 _ZN11CProjectile12SetDirectionE4Vec2
// MATCH 0x573688 _ZNK11CProjectile12GetDirectionEv
// MATCH 0x573694 _ZN11CProjectile9GetTargetEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "movement.h"

static inline float Angle(const Vec2 &v) {
  float a = Atan2(v.y, v.x);
  return a < 0 ? a + 6.28318531f : a;
}

CHarpoon::CHarpoon(const Vec2 &at, SSpriteInfo *info, CWeaponFactory *f)
    : CProjectile(at, info, f), start(0, 0), caught(0), line(Vec2(0, 0), CColour(0, 0, 0, 255)) {}

CHarpoon::CHarpoon(const Vec2 &at, SCompoundSpriteDef *def, CWeaponFactory *f)
    : CProjectile(at, def, f), start(0, 0), caught(0), line(Vec2(0, 0), CColour(0, 0, 0, 255)) {}

CHarpoon::CHarpoon(const Vec2 &at, SCompoundSpriteDef *def, const Vec2 &topLeft, const Vec2 &bottomRight, CWeaponFactory *f)
    : CProjectile(at, def, topLeft, bottomRight, f),
      start(0, 0),
      caught(0),
      line(Vec2(0, 0), CColour(0, 0, 0, 255)) {}

CHarpoon::~CHarpoon() {}

CWeaponTask *CHarpoon::Clone() const {
  CHarpoon *h;
  if (sprite->kind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    h = new CHarpoon(GetPosition(), s->def, s->GetTopLeft(), s->GetBottomRight(), factory);
  } else {
    h = new CHarpoon(GetPosition(), sprite->GetSprite(), factory);
  }
  h->kind = kind;
  h->pierce = pierce;
  h->hitMode = hitMode;
  h->endsUsedUp = endsUsedUp;
  h->endsWithRound = endsWithRound;
  h->radius = radius;
  h->spreads = spreads;
  h->spread = spread;
  h->last = last;
  h->direction = direction;
  h->turn = turn;
  h->hasLifetime = hasLifetime;
  h->lifetime = lifetime;
  h->systems = systems;
  h->path = path;
  h->source = source;
  if (movement) h->movement = movement->Clone();
  h->start = start;
  h->caught = caught;
  return h;
}

void CHarpoon::Draw() {
  line.Draw(1);
  CProjectile::Draw();
}

void CHarpoon::Fire(CBloon *bloon, Vec2 at, Vec2 dir) {
  CProjectile::Fire(bloon, at, dir);
  start = GetPosition();
  caught = bloon;
  if (sprite) {
    SetAngle(Angle(direction) * 180.0f / 3.14159265f + 135.0f);
    sprite->SetY(2);
  }
  if (!bloon) Finish();
  SSpriteInfo *info = systems->textures->GetSpriteInfoPtr("InGame", "bloonsday_laser_flare_01");
  line.SetTexture(info->texture);
}

void CHarpoon::Hit(CBloon *bloon) {
  if (pierce == 0) return;
  if (pierce > 0) {
    --pierce;
    if (pierce <= 0 && endsUsedUp) {
      Finish();
      return;
    }
  }
  if (hitMode == kHitsMOABsOnce && bloon->GetTypeFlag() >= 0x2000) {
    hitBloons.push_back(int(bloon->id));
  }
  if (movement) movement->OnHit(bloon);
}

void CHarpoon::Arrive() {
  if (!caught) {
    Finish();
    return;
  }
  std::vector<CWeaponTask *> tasks;
  factory->GetChildren(this, tasks, 0);
  for (std::vector<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(caught, caught->GetPosition(), direction);
  }
}

void CHarpoon::Update(const float &dt) {
  CProjectile::Update(dt);
  line.Clear();
  line.Add(start, 1);
  line.Add(GetPosition(), 1);
  line.Build();
  SetAngle(ToDegrees(Angle(GetPosition() - start)) + 180);
}

