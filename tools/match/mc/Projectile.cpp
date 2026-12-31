// What a weapon shoots.
// MATCH 0xa3bea0 _ZN11CProjectileC2E5CVec2P11SSpriteInfo
// MATCH 0xa3c134 _ZN11CProjectileC2E5CVec2P18SCompoundSpriteDef
// MATCH 0xa3c3f0 _ZN11CProjectileC2E5CVec2P18SCompoundSpriteDefRKS0_S4_
// MATCH 0xa3c6d4 _ZN11CProjectileD2Ev
// MATCH 0xa3c89c _ZThn400_N11CProjectileD1Ev
// MATCH 0xa3c8a4 _ZThn416_N11CProjectileD1Ev
// MATCH 0xa3c8ac _ZN11CProjectileD0Ev
// MATCH 0xa3c8d0 _ZThn400_N11CProjectileD0Ev
// MATCH 0xa3c8f8 _ZThn416_N11CProjectileD0Ev
// MATCH 0xa3c920 _ZNK11CProjectile5CloneEv
// MATCH 0xa3cbb8 _ZN11CProjectile11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa3cbe0 _ZThn416_N11CProjectile11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa3cc0c _ZN11CProjectile11HandleEventEP16CRoundEndedEventRb
// MATCH 0xa3cc80 _ZThn400_N11CProjectile11HandleEventEP16CRoundEndedEventRb
// MATCH 0xa3ccf8 _ZN11CProjectile4FireEP6CBloon5CVec2S2_
// MATCH 0xa3d124 _ZN11CProjectile11GetSubtasksERKNSt6__ndk16vectorIiNS0_9allocatorIiEEEERNS1_IP11CWeaponTaskNS2_IS8_EEEE
// MATCH 0xa3d4dc _ZN11CProjectile9SetSpriteEP11SSpriteInfo
// MATCH 0xa3d5bc _ZN11CProjectile9SetSpriteEP18SCompoundSpriteDef
// MATCH 0xa3d698 _ZN11CProjectile6UpdateERKf
// MATCH 0xa3d8b4 _ZN11CProjectile4DrawEv
// MATCH 0xa3d938 _ZN11CProjectile3HitEP6CBloon
// MATCH 0xa3dc5c _ZN11CProjectile13CheckImmunityEP11CWeaponTaskP6CBloonRbS4_
// MATCH 0xa3dcf8 _ZNK11CProjectile6HasHitEP6CBloon
// MATCH 0xa3dd68 _ZN11CProjectile6ArriveEv
// MATCH 0xa3debc _ZN11CProjectile6FinishEv
// MATCH 0xa3e024 _ZN11CProjectile9GetTargetEv
// MATCH 0xa39018 _ZN11CProjectile12SetDirectionE5CVec2
// MATCH 0xa3907c _ZNK11CProjectile12GetDirectionEv
// MATCH 0xa3be8c _Z9NextHitIdv
// MATCH 0x4ff87c _GLOBAL__sub_I_Projectile.cpp
// MATCH 0x6c3798 _ZNSt6__ndk16__treeINS_12__value_typeIifEENS_19__map_value_compareIiS2_NS_4lessIiEELb1EEENS_9allocatorIS2_EEE14__assign_multiINS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEEEEvT_SH_
// MATCH 0xa3e02c _ZN16CBloonSparkEventD0Ev
#include <boost/system/error_code.hpp>
#include "game_profile.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "constants/easing_names.h"
#include "constants/territory_colours.h"
#include "constants/terrain_names.h"
#include "constants/building_kinds.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "constants/sound_names.h"
#include "logger.h"
#include "movement.h"

void PlaySound(int id);                       // 0x768c0c
float ToAngle(CVec2 v);                        // 0xca64ec, degrees
CVec2 FromAngle(float degrees, float length);  // 0xca6524

unsigned lastHitId;
unsigned NextHitId() { return ++lastHitId; }

#define PROJECTILE_FIELDS \
  timesByPierce(), pierce(0), passes(0), endsUsedUp(true), endsWithRound(false), refills(false), \
      endsWithTower(false), endNeedsUsedUp(false), refill(0), mostPierce(0), spreads(false), spread(0), turn(0), \
      hasLifetime(false), randomAngle(false), lifetime(0), time(0), fixedAngle(false), target(0), fixedPierce(false), \
      onlyTarget(false), hitsAfterArrival(false), arrived(false), loops(true)

CProjectile::CProjectile(CVec2 at, SSpriteInfo *info) : PROJECTILE_FIELDS {
  SetPosition(at.x, at.y);
  sprite = new CSprite(0, 0, info, 0);
  sprite->UseMatrixOf(this);
  hitId = NextHitId();
}

CProjectile::CProjectile(CVec2 at, SCompoundSpriteDef *def) : PROJECTILE_FIELDS {
  SetPosition(at.x, at.y);
  CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), 0, 0);
  sprite = s;
  s->SetSprite(def, true, true);
  s->UseMatrixOf(this);
  hitId = NextHitId();
}

CProjectile::CProjectile(CVec2 at, SCompoundSpriteDef *def, const CVec2 &topLeft, const CVec2 &bottomRight)
    : PROJECTILE_FIELDS {
  SetPosition(at.x, at.y);
  CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), 0, 0);
  sprite = s;
  s->SetSprite(def, false, true);
  s->SetTopLeft(topLeft);
  s->SetBottomRight(bottomRight);
  s->UseMatrixOf(this);
  hitId = NextHitId();
}

CProjectile::~CProjectile() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
  for (size_t i = 0, n = children.size(); i < n; ++i) delete children[i];
}

static void Copy(const CProjectile &from, CProjectile *p) {
  p->kind = from.kind;
  p->pierce = from.pierce;
  p->fixedPierce = from.fixedPierce;
  p->hitMode = from.hitMode;
  p->passes = from.passes;
  p->endsUsedUp = from.endsUsedUp;
  p->endsWithRound = from.endsWithRound;
  p->refills = from.refills;
  p->endsWithTower = from.endsWithTower;
  p->refill = from.refill;
  p->mostPierce = from.mostPierce;
  p->radius = from.radius;
  p->endNeedsUsedUp = from.endNeedsUsedUp;
  p->enabled = from.enabled;
  p->spreads = from.spreads;
  p->spread = from.spread;
  p->last = from.last;
  p->direction = from.direction;
  p->turn = from.turn;
  p->hasLifetime = from.hasLifetime;
  p->randomAngle = from.randomAngle;
  p->lifetime = from.lifetime;
  p->fixedAngle = from.fixedAngle;
  p->subtasks = from.subtasks;
  p->endSubtasks = from.endSubtasks;
  p->systems = from.systems;
  p->path = from.path;
  p->source = from.source;
  p->onlyTarget = from.onlyTarget;
  p->timesByPierce = from.timesByPierce;
  p->layer = from.layer;
  p->hitsAfterArrival = from.hitsAfterArrival;
  p->arrived = from.arrived;
  p->loops = from.loops;
}

CWeaponTask *CProjectile::Clone() const {
  CProjectile *p;
  if (sprite->kind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    p = new CProjectile(GetPosition(), s->def, s->GetTopLeft(), s->GetBottomRight());
  } else {
    p = new CProjectile(GetPosition(), sprite->GetSprite());
  }
  Copy(*this, p);
  if (movement) p->movement = movement->Clone();
  return p;
}

void CProjectile::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  if (endsWithTower && event->tower == tower) Finish();
}

void CProjectile::HandleEvent(CRoundEndedEvent *event, bool &stop) {
  if (refills) {
    pierce += refill;
    if (pierce > mostPierce) pierce = mostPierce;
  }
  if ((pierce <= 0 && endsUsedUp) || endsWithRound) {
    if (systems->mode->kind != 1) Finish();
  }
}

void CProjectile::Fire(CBloon *bloon, CVec2 at, CVec2 dir) {
  target = bloon;
  radius = modifiers.ProjectileRadius(radius);
  if (pierce != -1 && !fixedPierce) {
    float left = weapon ? weapon->left.pierce : 0;
    int slot = weapon ? weapon->slot : 0;
    float p = modifiers.PoppingPower(left + pierce, slot) + systems->rules->extraPierce;
    pierce = p;
    if (weapon) weapon->left.pierce = p - pierce;
    pierce = modifiers.Pierce(pierce);
  }
  if (endsWithRound || refills) CObserver<CRoundEndedEvent>::Observe(systems->events);
  if (endsWithTower) CObserver<CTowerRemovedEvent>::Observe(systems->events);
  MoveTo(at);
  last = at;
  direction = dir;
  if (spreads) {
    CBaseTower *t = tower;
    if (!t) {
      CWeapon *w = weapon;
      if (!w)
        Logger::Get().Log("Game/Objects/Weapons/WeaponTasks/Projectile.cpp",
                          "virtual void CProjectile::FireAt(CBloon *, CVec2, CVec2)", 0x120, "Weapon is NULL");
      else
        Logger::Get().Log("Game/Objects/Weapons/WeaponTasks/Projectile.cpp",
                          "virtual void CProjectile::FireAt(CBloon *, CVec2, CVec2)", 0x123,
                          "BaseTower is NULL, weapon type %d", w->type);
    }
    float angle = ToAngle(direction);
    float most = modifiers.AngleVariation(spread);
    float least = most * -0.5f;
    angle += t->NextRandom() / (RAND_MAX / most) + least;
    direction = FromAngle(angle, 1);
  }
  if (sprite) {
    if (!fixedAngle) SetAngle(ToDegrees(direction.Angle()) + 90);
    if (sprite->kind == 2) {
      CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
      if (s->timeline) {
        if (loops)
          s->timeline->Loop(false);
        else
          s->timeline->GoTo(s->timeline->length - 0.01f);
      }
      s = static_cast<CCompoundSprite *>(sprite);
      for (unsigned i = 0; i < s->parts.size(); ++i) {
        if (s->parts[i]->kind == 2) {
          CSpriteTimeline *t = static_cast<CCompoundSprite *>(s->parts[i])->timeline;
          if (t) t->Loop(false);
        }
      }
    }
  }
  if (subtasks.empty())
    systems->weapons->GetChildren(this, children, 0);
  else
    GetSubtasks(subtasks, children);
  if (movement) movement->Start(this, bloon, at, direction);
  if (randomAngle) {
    float r = tower->NextRandomUnit();
    sprite->SetAngle(r * 360);
  }
}

void CProjectile::GetSubtasks(const std::vector<int> &ids, std::vector<CWeaponTask *> &out) {
  CWeaponFactory *factory = systems->weapons;
  CEnabledSubtaskFilter filter = enabled;
  filter.Require(ids);
  factory->GetChildren(this, out, &filter);
}

void CProjectile::SetSprite(SSpriteInfo *info) {
  if (sprite->kind == 1) {
    sprite->SetSprite(info, true);
    return;
  }
  float a = sprite->angle;
  delete sprite;
  sprite = new CSprite(0, 0, info, 0);
  sprite->UseMatrixOf(this);
  if (!fixedAngle) sprite->SetAngle(a);
}

void CProjectile::SetSprite(SCompoundSpriteDef *def) {
  if (sprite->kind != 2) {
    float a = sprite->angle;
    delete sprite;
    CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), def, 0);
    s->UseMatrixOf(this);
    if (!fixedAngle) s->SetAngle(a);
    sprite = s;
  } else {
    static_cast<CCompoundSprite *>(sprite)->SetSprite(def, true, true);
  }
}

// The entry with the largest key up to `key`; the first one if there is none.
inline std::map<int, float>::const_iterator Below(const std::map<int, float> &m, int key) {
  std::map<int, float>::const_iterator best = m.begin();
  for (std::map<int, float>::const_iterator i = m.begin(); i != m.end(); ++i) {
    int over = key - i->first;
    if (over >= 0 && over < key - best->first) best = i;
  }
  return best;
}

void CProjectile::Update(const float &dt) {
  CBloonManager *bloons = systems->bloons;
  if (target && target->popped) target = 0;
  if (bloons) bloons->Collide(this);
  last = GetPosition();
  if (movement) movement->Update(dt);
  if (sprite) {
    if (!fixedAngle) {
      SetAngle(ToDegrees(direction.Angle()) + 90);
      if (!randomAngle) sprite->SetAngle(sprite->angle + turn * dt);
    }
    if (timesByPierce.empty()) {
      sprite->Update(dt);
    } else if (sprite->kind == 2) {
      static_cast<CCompoundSprite *>(sprite)->SetTime(float(Below(timesByPierce, pierce)->second));
    }
  }
  if (hasLifetime) {
    time += dt;
    float most = modifiers.ProjectileLifetime(lifetime);
    if (time > most) Finish();
  }
}

void CProjectile::Draw() {
  UpdateMatrix(0);
  if (!sprite) return;
  if (sprite->kind == 2) {
    if (static_cast<CCompoundSprite *>(sprite)->def) sprite->Draw(1);
  } else {
    if (sprite->GetSprite()) sprite->Draw(0);
  }
}

void CProjectile::CheckImmunity(CWeaponTask *task, CBloon *bloon, bool &canPop, bool &notFrozen) {
  if (task->kind == kDamageTask) {
    unsigned &types = static_cast<CApplyDamageTask *>(task)->damageTypes;
    if ((bloon->GetTypeFlag() == 0x200 || bloon->GetTypeFlag() == 0x80000) && 
        (bloon->damageImmunity & types) && types != 0x10)
      canPop = false;
    if (bloon->Has(kIce) && (bloon->damageImmunity & types) && types != 0x10) notFrozen = false;
  }
}

void CProjectile::Hit(CBloon *bloon) {
  if (pierce == 0 || (hitsAfterArrival && !arrived)) return;
  bool canPop = true, notFrozen = true;
  for (size_t i = 0, n = children.size(); i < n; ++i) {
    CWeaponTask *t = children[i]->Clone();
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(bloon, GetPosition(), direction);
    CheckImmunity(t, bloon, canPop, notFrozen);
  }
  if (pierce > 0) {
    --pierce;
    if (!canPop || !notFrozen) {
      pierce = 0;
      if (bloon->GetTypeFlag() == 0x200 && !bloon->popped) {
        PlaySound(4);
        systems->bloons->effects->AddSpark(GetPosition(), angle - 270);
      } else if (bloon->GetTypeFlag() == 0x80000) {
        systems->events->Send(new CBloonSparkEvent(bloon, GetPosition(), angle - 270));
      } else {
        PlaySound(2);
      }
    }
    if (pierce <= 0 && endsUsedUp) Finish();
  }
  if (!done && hitMode == kHitsMOABsOnce && bloon->GetTypeFlag() >= 0x1000) {
    int id = bloon->id;
    hitBloons.push_back(id);
  }
  if (movement) movement->OnHit(bloon);
}

bool CProjectile::HasHit(CBloon *bloon) const {
  for (size_t i = 0, n = hitBloons.size(); i < n; ++i) {
    if (hitBloons[i] == bloon->id) return true;
    for (unsigned j = 0; j < bloon->ancestors.used.a; ++j)
      if (hitBloons[i] == bloon->ancestors.ids[j]) return true;
  }
  return false;
}

void CProjectile::Arrive() {
  if (hitMode & kHitsOnArrival) {
    CWeaponFactory *factory = systems->weapons;
    std::vector<CWeaponTask *> tasks;
    factory->GetChildren(this, tasks, 0);
    for (size_t i = 0; i < tasks.size(); ++i) {
      CWeaponTask *t = tasks[i];
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(target, GetPosition(), direction);
    }
  }
  arrived = true;
}

void CProjectile::Finish() {
  if (done) return;
  if (!endSubtasks.empty() && (!endNeedsUsedUp || pierce == 0)) {
    std::vector<CWeaponTask *> tasks;
    GetSubtasks(endSubtasks, tasks);
    for (size_t i = 0; i < tasks.size(); ++i) {
      CWeaponTask *t = tasks[i];
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(target, GetPosition(), direction);
    }
  }
  done = true;
}

CBloon **CProjectile::GetTarget() { return &target; }

void CProjectile::SetDirection(CVec2 d) {
  d.Normalise();
  direction = d;
}
CVec2 CProjectile::GetDirection() const { return direction; }
