// The harpoon of the MOAB Takedown sub.
// MATCH 0xa3851c _ZN8CHarpoonC2ERK5CVec2P11SSpriteInfo
// MATCH 0xa385cc _ZN8CHarpoonC2ERK5CVec2P18SCompoundSpriteDef
// MATCH 0xa3867c _ZN8CHarpoonC2ERK5CVec2P18SCompoundSpriteDefS2_S2_
// MATCH 0xa38734 _ZN8CHarpoonD2Ev
// MATCH 0xa3877c _ZThn400_N8CHarpoonD1Ev
// MATCH 0xa387c4 _ZThn416_N8CHarpoonD1Ev
// MATCH 0xa3880c _ZN8CHarpoonD0Ev
// MATCH 0xa3885c _ZThn400_N8CHarpoonD0Ev
// MATCH 0xa388ac _ZThn416_N8CHarpoonD0Ev
// MATCH 0xa388fc _ZNK8CHarpoon5CloneEv
// MATCH 0xa38acc _ZN8CHarpoon4DrawEv
// NEAR  0xa38af8 _ZN8CHarpoon4FireEP6CBloon5CVec2S2_
// MATCH 0xa38cd4 _ZN8CHarpoon3HitEP6CBloon
// MATCH 0xa38dac _ZN8CHarpoon6ArriveEv
// MATCH 0xa38f20 _ZN8CHarpoon6UpdateERKf
// MATCH 0xa39088 _ZN8CHarpoon9GetTargetEv
// MATCH 0x4f94d8 _GLOBAL__sub_I_Harpoon.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "constants/easing_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "movement.h"

static inline float Angle(const CVec2 &v) {
  float a = Atan2(v.y, v.x);
  return a < 0 ? a + 6.28318531f : a;
}

CHarpoon::CHarpoon(const CVec2 &at, SSpriteInfo *info)
    : CProjectile(at, info), start(0, 0), caught(0), line(CVec2(0, 0), CColour(0, 0, 0, 255)) {}

CHarpoon::CHarpoon(const CVec2 &at, SCompoundSpriteDef *def)
    : CProjectile(at, def), start(0, 0), caught(0), line(CVec2(0, 0), CColour(0, 0, 0, 255)) {}

CHarpoon::CHarpoon(const CVec2 &at, SCompoundSpriteDef *def, const CVec2 &topLeft, const CVec2 &bottomRight)
    : CProjectile(at, def, topLeft, bottomRight),
      start(0, 0),
      caught(0),
      line(CVec2(0, 0), CColour(0, 0, 0, 255)) {}

CHarpoon::~CHarpoon() {}

CWeaponTask *CHarpoon::Clone() const {
  CHarpoon *h;
  if (sprite->kind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    h = new CHarpoon(GetPosition(), s->def, s->GetTopLeft(), s->GetBottomRight());
  } else {
    h = new CHarpoon(GetPosition(), sprite->GetSprite());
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

void CHarpoon::Fire(CBloon *bloon, CVec2 at, CVec2 dir) {
  CProjectile::Fire(bloon, at, dir);
  start = GetPosition();
  caught = bloon;
  if (sprite) {
    SetAngle(Angle(direction) * 180.0f / 3.14159265f + 135.0f);
    sprite->SetY(2);
  }
  if (!bloon) Finish();
  line.SetTexture(systems->textures->GetSpriteInfoPtr("InGame", "bloonsday_laser_flare_01")->texture);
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
  if (hitMode == kHitsMOABsOnce && bloon->GetTypeFlag() >= 0x1000) {
    hitBloons.push_back(int(bloon->id));
  }
  if (movement) movement->OnHit(bloon);
}

void CHarpoon::Arrive() {
  if (!caught) {
    Finish();
    return;
  }
  CWeaponFactory *factory = systems->weapons;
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

CBloon **CHarpoon::GetTarget() { return &caught; }
