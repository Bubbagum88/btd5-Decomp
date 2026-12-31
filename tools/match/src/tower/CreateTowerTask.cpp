// Sentries and other towers that towers make.
// MATCH 0x56cabc _GLOBAL__sub_I_CreateTowerTask.cpp
// MATCH 0x56d000 _ZN16CCreateTowerTaskC2EP14CWeaponFactory
// MATCH 0x56d078 _ZN16CCreateTowerTaskD2Ev
// NEAR  0x56d0d4 _ZThn416_N16CCreateTowerTaskD1Ev
// MATCH 0x56d13c _ZN16CCreateTowerTaskD0Ev
// NEAR  0x56d1a0 _ZThn416_N16CCreateTowerTaskD0Ev
// MATCH 0x56d210 _ZN16CCreateTowerTask4DrawEv
// MATCH 0x56d214 _ZN16CCreateTowerTask4FireEP6CBloon4Vec2S2_
// MATCH 0x56d690 _ZN16CCreateTowerTask2OnEP18CTowerRemovedEventPb
// MATCH 0x56d6b0 _ZThn416_N16CCreateTowerTask2OnEP18CTowerRemovedEventPb
// MATCH 0x56d6d4 _ZN16CCreateTowerTask6UpdateERKf
// MATCH 0x56d750 _ZN16CCreateTowerTask6FireAtERK4Vec2
// MATCH 0x56d838 _ZNK16CCreateTowerTask5CloneEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"
#include "tower_manager.h"
#include "game_screen.h"

CCreateTowerTask::CCreateTowerTask(CWeaponFactory *f) : CWeaponTask(f), towerType(0), made(0), hasDuration(false), duration(0), hasSource(false), copiesUpgrades(false),  colour(255, 255, 255, 255) {}

CCreateTowerTask::~CCreateTowerTask() {}

void CCreateTowerTask::Draw() {}

void CCreateTowerTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (hasSource && weapon->GetTower()->removed) {
    Finish();
    return;
  }
  at.x += direction.x;
  at.y += direction.y;
  CTowerFactory *towerTypes = systems->towerTypes;
  CTowerManager *towers = systems->towers;
  made = towerTypes->Make(towerTypes->Name(0, towerType) + ".tower", tower->player);
  made->SetColour(colour);
  made->MoveTo(at);
  made->SetRangeColour(CColour(0, 0, 0, 64));
  if (hasSource) made->SetSource(tower);
  if (copiesUpgrades) {
    CBaseTower *t = tower;
    if (t) {
      for (int i = 0; i < t->GetUpgrades(0); ++i) systems->towers->Upgrade(made, 0, false);
      for (int i = 0; i < t->GetUpgrades(1); ++i) systems->towers->Upgrade(made, 1, false);
    }
  }
  made->unknown137 = false;
  made->isPreview = true;
  made->changed = true;
  if (systems->screen->unknown6e4) made->unknown135 = false;
  if (hasDuration) {
    made->hasDuration = true;
    made->SetDuration(duration);
  }
  Observe(systems->events);
  towers->AddLater(made);
  towers->changed = true;
  std::vector<CWeaponTask *> tasks;
  factory->GetChildren(this, tasks, 0);
  std::vector<CWeaponTask *>::iterator i = tasks.begin(), end = tasks.end();
  for (; i != end; ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(bloon, at, direction);
  }
  if (!hasDuration) Finish();
}

void CCreateTowerTask::On(CTowerRemovedEvent *event, bool *stop) {
  if (event->tower == made) Finish();
}

void CCreateTowerTask::Update(const float &dt) {
  if (!hasDuration) return;
  if (systems->rounds->playing) {
    duration -= dt;
    if (duration <= 0) {
      made->removed = true;
      FireAt(made->GetPosition());
      Finish();
    }
  }
}

void CCreateTowerTask::FireAt(const Vec2 &at) {
  std::vector<CWeaponTask *> tasks;
  factory->GetChildren(this, tasks, 0);
  for (std::vector<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(0, at, Vec2(1, 0));
  }
}

CWeaponTask *CCreateTowerTask::Clone() const { return new CCreateTowerTask(*this); }
