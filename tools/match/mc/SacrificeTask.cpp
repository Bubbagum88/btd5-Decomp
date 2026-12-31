// The sacrifices of the Sun God temple.
// MATCH 0xa402b0 _ZN14CSacrificeTaskC2Ev
// MATCH 0xa402fc _ZN14CSacrificeTaskD2Ev
// MATCH 0xa40344 _ZN14CSacrificeTaskD0Ev
// MATCH 0xa40394 _ZNK14CSacrificeTask5CloneEv
// MATCH 0xa40450 _ZN14CSacrificeTask4DrawEv
// MATCH 0xa404c0 _ZN14CSacrificeTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa40844 _ZN14CSacrificeTask14DisableWeaponsEv
// MATCH 0xa40934 _ZN14CSacrificeTask13RestartSpriteEv
// NEAR  0xa40a04 _ZN14CSacrificeTask13EnableWeaponsEv
// MATCH 0xa40db4 _ZN14CSacrificeTask6UpdateERKf
// MATCH 0x5121a4 _GLOBAL__sub_I_SacrificeTask.cpp
// MATCH 0x8ebf70 _ZN28CTowerAddedManualWeaponEventD0Ev
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"
#include "tower_manager.h"
#include "events.h"

CSacrificeTask::CSacrificeTask() {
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
  if (sprite) t->sprite = new CCompoundSprite(CVec2(0, 0), sprite->def, 0);
  return t;
}

void CSacrificeTask::Draw() {
  if (sprite) {
    sprite->MoveTo(GetPosition());
    sprite->Draw(1);
  }
}

void CSacrificeTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  MoveTo(at);
  CWeapon *w = weapon;
  if (!w || !tower || !tower->unknown138) {
    Finish();
    return;
  }
  DisableWeapons();
  float range = w->GetTargetRange();
  CTowerManager *manager = systems->towers;
  CWeaponFactory *factory = systems->weapons;
  std::vector<CBaseTower *> towers;
  manager->GetInRange(at, range, towers);
  std::vector<CBaseTower *>::iterator i = towers.begin(), end = towers.end();
  int side = tower->side;
  float scale = modifiers.SacrificeScale(1);
  for (; i != end; ++i) {
    if (*i == tower || !(*i)->unknown125 || (*i)->unknown126 || (*i)->side != side) continue;
    unsigned value = scale * (*i)->worth.Get();
    switch ((*i)->type) {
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
      case 0x1000:
        worth[4] += value;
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
      t->Fire(0, (*i)->GetPosition(), CVec2(1, 0));
    }
    (*i)->removed = true;
  }
  RestartSprite();
}

void CSacrificeTask::DisableWeapons() {
  CBaseTower *t = tower;
  for (unsigned i = 0; i < t->weapons.size(); ++i) {
    t->weapons[i]->SetEnabled(false);
    if (t->weapons[i]->GetWeapon() && t->weapons[i]->GetWeapon()->manual)
      systems->events->Send(new CTowerAddedManualWeaponEvent(tower, t->weapons[i]->GetWeapon()));
  }
}

void CSacrificeTask::RestartSprite() {
  if (!sprite) return;
  for (std::vector<CSprite *>::iterator i = sprite->parts.begin(), end = sprite->parts.end(); i != end; ++i) {
    if ((*i)->kind == 2) {
      CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
      if (t) t->GoToEnd();
    }
  }
  CSpriteTimeline *t = sprite->timeline;
  if (t) t->GoToEnd();
}

static inline bool GetTier(unsigned worth, unsigned &tier) {
  if (worth > 30000) tier = 4;
  else if (worth > 10000) tier = 3;
  else if (worth > 4000) tier = 2;
  else if (worth > 1500) tier = 1;
  else if (worth > 0) tier = 0;
  else return false;
  return true;
}

void CSacrificeTask::EnableWeapons() {
  CBaseTower *t = tower;
  unsigned tiers = 0;
  for (int i = 0; i < 5; ++i) {
    unsigned tier;
    if (GetTier(worth[i], tier)) {
      t->weapons[10 + i * 5 + tier]->SetEnabled(true);
      tiers += tier + 1;
    }
  }
  t->weapons[7]->SetEnabled(true);
  if (t->weapons[19]->IsEnabled()) t->weapons[18]->SetEnabled(true);
  CWeapon *main = t->weapons[7]->GetWeapon();
  if (main) {
    TowerModifier m;
    m.damage = StatChange(1, tiers);
    main->AddModifier(1, m);
    main->tiers = tiers;
  }
  CWeaponSlot *slot = t->weapons[8];
  slot->SetEnabled(modifiers.SlotEnabled(false, 8, slot));
  CWeapon *ability = t->weapons[8]->GetWeapon();
  CBaseTower *owner = ability ? ability->tower : 0;
  systems->events->Send(new CTowerAddedManualWeaponEvent(owner, ability));
  for (unsigned i = 9; i < t->weapons.size(); ++i)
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
