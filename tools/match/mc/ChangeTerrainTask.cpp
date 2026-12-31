// Lets towers stand on an area where they couldn't, as long as this tower stands.
// MATCH 0xa32890 _ZN18CChangeTerrainTaskC2Ev
// MATCH 0xa328e8 _ZN18CChangeTerrainTaskD2Ev
// MATCH 0xa3299c _ZThn400_N18CChangeTerrainTaskD1Ev
// MATCH 0xa329a4 _ZThn416_N18CChangeTerrainTaskD1Ev
// MATCH 0xa329ac _ZN18CChangeTerrainTaskD0Ev
// MATCH 0xa329d0 _ZThn400_N18CChangeTerrainTaskD0Ev
// MATCH 0xa329f8 _ZThn416_N18CChangeTerrainTaskD0Ev
// MATCH 0xa32a20 _ZNK18CChangeTerrainTask5CloneEv
// MATCH 0xa32ab4 _ZN18CChangeTerrainTask4DrawEv
// MATCH 0xa32ab8 _ZN18CChangeTerrainTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa32b9c _ZN18CChangeTerrainTask6ChangeERK5CVec2
// MATCH 0xa32c34 _ZN18CChangeTerrainTask11HandleEventEP18CTowerRemovedEventRb
// NEAR  0xa32d38 _ZThn400_N18CChangeTerrainTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa32e3c _ZN18CChangeTerrainTask11HandleEventEP18CTowerSpawnedEventRb
// MATCH 0xa32e80 _ZN18CChangeTerrainTask6FireAtEP10CBaseTower
// MATCH 0xa32fec _ZThn416_N18CChangeTerrainTask11HandleEventEP18CTowerSpawnedEventRb
// MATCH 0xa33034 _ZN18CChangeTerrainTask6UpdateERKf
// MATCH 0xa3306c _ZN18CChangeTerrainTask6FinishEv
// MATCH 0x4e69d4 _GLOBAL__sub_I_ChangeTerrainTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/effect_names.h"
#include "weapon_task.h"
#include <algorithm>

CChangeTerrainTask::CChangeTerrainTask()
    : radius(0), terrain(0), size(0, 0), isArea(false), map(0), modifier(0), unknown1d8(false) {}

CChangeTerrainTask::~CChangeTerrainTask() { delete modifier; }

CWeaponTask *CChangeTerrainTask::Clone() const { return new CChangeTerrainTask(*this); }

void CChangeTerrainTask::Draw() {}

void CChangeTerrainTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  CObserver<CTowerRemovedEvent>::Observe(systems->events);
  CObserver<CTowerSpawnedEvent>::Observe(systems->events);
  unknown1d8 = tower->unknown125 && !tower->unknown126;
  Change(at);
}

void CChangeTerrainTask::Change(const CVec2 &at) {
  map = systems->map;
  if (isArea) modifier = new CAreaMapMaskModifier(at, size, terrain);
  else modifier = new CCircleMapMaskModifier(at, radius, terrain);
  map->AddModifier(modifier);
}

void CChangeTerrainTask::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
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

void CChangeTerrainTask::HandleEvent(CTowerSpawnedEvent *event, bool &stop) {
  if (modifier) {
    std::vector<CBaseTower *>::iterator i = std::find(modifier->towers.begin(), modifier->towers.end(), event->tower);
    if (i != modifier->towers.end()) FireAt(*i);
  }
}

void CChangeTerrainTask::FireAt(CBaseTower *t) {
  if (!t) return;
  CWeaponFactory *factory = systems->weapons;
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
  if (modifier) {
    if (modifier->towers.size() != 0) tower->unknown125 = false;
    else if (unknown1d8) tower->unknown125 = true;
  }
}

void CChangeTerrainTask::Finish() {
  done = true;
  map->RemoveModifier(modifier);
}
