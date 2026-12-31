// The sacrifices of the Sun God temple.
// MATCH 0x580f44 _GLOBAL__sub_I_SacrificeTask.cpp
// MATCH 0x581488 _ZN14CSacrificeTaskC2EP14CWeaponFactory
// MATCH 0x5814b8 _ZN14CSacrificeTaskD2Ev
// MATCH 0x5814f0 _ZN14CSacrificeTaskD0Ev
// MATCH 0x581530 _ZNK14CSacrificeTask5CloneEv
// MATCH 0x5815d8 _ZN14CSacrificeTask4DrawEv
// MATCH 0x581634 _ZN14CSacrificeTask4FireEP6CBloon4Vec2S2_
// MATCH 0x581960 _ZN14CSacrificeTask13RestartSpriteEv
// NEAR  0x581a34 _ZN14CSacrificeTask13EnableWeaponsEv
// MATCH 0x581df8 _ZN14CSacrificeTask6UpdateERKf
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"
#include "tower_manager.h"
#include "events.h"

CSacrificeTask::CSacrificeTask(CWeaponFactory *f) : CWeaponTask(f) {
  sprite = 0;
  for (int i = 0; i < 5; ++i) worth[i] = 0;
}

CSacrificeTask::~CSacrificeTask() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

CWeaponTask *CSacrificeTask::Clone() const {
  CSacrificeTask *t = new CSacrificeTask(*this);
  if (sprite) t->sprite = new CCompoundSprite(Vec2(0, 0), sprite->def, 0);
  return t;
}

void CSacrificeTask::Draw() {
  if (sprite) {
    sprite->MoveTo(GetPosition());
    sprite->Draw(1);
  }
}

void CSacrificeTask::DisableWeapons() {
  CBaseTower *t = tower;
  unsigned n = t->weapons.size();
  for (unsigned i = 0; i < n; ++i) t->weapons[i]->SetEnabled(false);
}

void CSacrificeTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  MoveTo(at);
  CWeapon *w = weapon;
  if (!w || !tower || !tower->unknown148) {
    Finish();
    return;
  }
  DisableWeapons();
  float range = w->GetTargetRange();
  std::vector<CBaseTower *> towers;
  systems->towers->GetInRange(at, range, towers);
  std::vector<CBaseTower *>::iterator i = towers.begin(), end = towers.end();
  int player = tower->player;
  for (; i != end; ++i) {
    CBaseTower *t = *i;
    if (t == tower) continue;
    if (!t->CanGo() || t->player != player) continue;
    unsigned value = t->worth;
    switch (t->type) {
      case 0x1000000000000:
        worth[4] += value;
        break;
      case 0x1000:
        worth[4] += value;
        break;
      case 0x40:
      case 0x8000:
        worth[0] += value;
        break;
      case 0x80:
        worth[1] += value;
        break;
      case 0x100:
        worth[2] += value;
        break;
      default:
        worth[3] += value;
        break;
    }
    std::vector<CWeaponTask *> tasks;
    factory->GetChildren(this, tasks, 0);
    for (std::vector<CWeaponTask *>::iterator j = tasks.begin(); j != tasks.end(); ++j) {
      CWeaponTask *t = *j;
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(0, (*i)->GetPosition(), Vec2(1, 0));
    }
    (*i)->removed = true;
  }
  RestartSprite();
}

void CSacrificeTask::RestartSprite() {
  if (!sprite) return;
  for (std::vector<CSprite *>::iterator end = sprite->parts.end(), i = sprite->parts.begin(); i != end; ++i) {
    if ((*i)->kind == 2) {
      CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
      if (t) {
        t->SetTime(0, false);
        t->GoTo(t->length - 0.005f);
      }
    }
  }
  CSpriteTimeline *t = sprite->timeline;
  if (t) {
    t->SetTime(0, false);
    t->GoTo(t->length - 0.005f);
  }
}

// What the sacrificed towers of a kind must be worth for each of the five weapons.
static const unsigned kTiers[5] = {0, 1500, 4000, 10000, 30000};

static inline CBaseTower *TowerOf(CWeapon *w) { return w ? w->GetTower() : 0; }

void CSacrificeTask::EnableWeapons() {
  CBaseTower *t = tower;
  unsigned tiers = 0;
  for (int i = 0; i < 5; ++i) {
    for (int j = 4; j >= 0; --j)
      if (worth[i] > kTiers[j]) {
        t->weapons[10 + i * 5 + j]->SetEnabled(true);
        tiers += j + 1;
        break;
      }
  }
  t->weapons[7]->SetEnabled(true);
  if (t->weapons[19]->IsEnabled()) t->weapons[18]->SetEnabled(true);
  CWeapon *main = t->weapons[7]->GetWeapon();
  if (main) {
    CTowerStatModifier m;
    m.damage = StatChange(1, tiers);
    main->AddModifier(1, m);
    main->tiers = tiers;
  }
  if (GetModifiers().IsWeaponActive(false, 8, t->weapons[8])) {
    t->weapons[8]->SetEnabled(true);
    CWeapon *ability = t->weapons[8]->GetWeapon();
    CBaseTower *owner = TowerOf(ability);
    systems->events->Send(new CTowerAddedManualWeaponEvent(owner, ability));
  }
  unsigned n = t->weapons.size();
  for (unsigned i = 9; i < n; ++i)
    if (!t->weapons[i]->IsEnabled()) t->weapons[i]->Remove();
}

void CSacrificeTask::Update(const float &dt) {
  if (sprite) {
    sprite->Update(dt);
    if (sprite->timeline && sprite->timeline->state != 0) return;
  }
  EnableWeapons();
  Finish();
}
