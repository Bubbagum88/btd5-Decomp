// Lets towers stand on an area where they couldn't, as long as this tower stands.
// MATCH 0x568c14 _GLOBAL__sub_I_ChangeTerrainTask.cpp
// MATCH 0x5691e0 _ZN18CChangeTerrainTaskC2EP14CWeaponFactory
// MATCH 0x569220 _ZN18CChangeTerrainTaskD2Ev
// MATCH 0x5692bc _ZThn416_N18CChangeTerrainTaskD1Ev
// MATCH 0x5692c4 _ZThn432_N18CChangeTerrainTaskD1Ev
// MATCH 0x5692cc _ZN18CChangeTerrainTaskD0Ev
// MATCH 0x5692e4 _ZThn416_N18CChangeTerrainTaskD0Ev
// MATCH 0x569300 _ZThn432_N18CChangeTerrainTaskD0Ev
// MATCH 0x56931c _ZNK18CChangeTerrainTask5CloneEv
// MATCH 0x56939c _ZN18CChangeTerrainTask4DrawEv
// MATCH 0x5693a0 _ZN18CChangeTerrainTask4FireEP6CBloon4Vec2S2_
// MATCH 0x5694e4 _ZN18CChangeTerrainTask2OnEP18CTowerRemovedEventPb
// NEAR  0x5695bc _ZThn416_N18CChangeTerrainTask2OnEP18CTowerRemovedEventPb
// MATCH 0x569694 _ZN18CChangeTerrainTask2OnEP18CTowerSpawnedEventPb
// MATCH 0x5696dc _ZN18CChangeTerrainTask6FireAtEP10CBaseTower
// MATCH 0x5697f8 _ZThn432_N18CChangeTerrainTask2OnEP18CTowerSpawnedEventPb
// MATCH 0x569844 _ZN18CChangeTerrainTask6UpdateERKf
// MATCH 0x569864 _ZN18CChangeTerrainTask6FinishEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "weapon_task.h"
#include <algorithm>

CChangeTerrainTask::CChangeTerrainTask(CWeaponFactory *f) : CWeaponTask(f), radius(0), terrain(0), size(0, 0), isArea(false), map(0), modifier(0), unknown1d8(false) {}

CChangeTerrainTask::~CChangeTerrainTask() { delete modifier; }

CWeaponTask *CChangeTerrainTask::Clone() const { return new CChangeTerrainTask(*this); }

void CChangeTerrainTask::Draw() {}

void CChangeTerrainTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CObserver<CTowerRemovedEvent>::Observe(systems->events);
  CObserver<CTowerSpawnedEvent>::Observe(systems->events);
  unknown1d8 = tower->CanGo();
  Change(at);
}

void CChangeTerrainTask::Change(const Vec2 &at) {
  map = systems->map;
  if (isArea) modifier = new CAreaMapMaskModifier(at, size, terrain);
  else modifier = new CCircleMapMaskModifier(at, radius, terrain);
  map->AddModifier(modifier);
}

void CChangeTerrainTask::On(CTowerRemovedEvent *event, bool *stop) {
  if (tower == event->tower) {
    Finish();
    if (modifier) {
      for (unsigned i = 0; i < modifier->towers.size(); ++i) modifier->towers[i]->removed = true;
    }
  } else if (modifier) {
    std::vector<CBaseTower *> &towers = modifier->towers;
    std::vector<CBaseTower *>::iterator i = std::find(towers.begin(), towers.end(), event->tower);
    if (i != towers.end()) towers.erase(i);
  }
}

void CChangeTerrainTask::On(CTowerSpawnedEvent *event, bool *stop) {
  if (modifier) {
    std::vector<CBaseTower *>::iterator i = std::find(modifier->towers.begin(), modifier->towers.end(), event->tower);
    if (i != modifier->towers.end()) FireAt(*i);
  }
}

void CChangeTerrainTask::FireAt(CBaseTower *t) {
  if (!t) return;
  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    CWeaponTask *child = *i;
    SetUp(child);
    systems->tasks->Add(child);
    child->Fire(0, t->GetPosition(), GetDirection());
  }
}

void CChangeTerrainTask::Update(const float &dt) {
  if (modifier) tower->unknown136 = modifier->towers.size() > 0;
}

void CChangeTerrainTask::Finish() {
  done = true;
  map->RemoveModifier(modifier);
}
