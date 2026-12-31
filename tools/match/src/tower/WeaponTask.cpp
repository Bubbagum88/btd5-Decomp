// The base of all weapon tasks. Names of methods are ours.
// MATCH 0x585fe4 _GLOBAL__sub_I_WeaponTask.cpp
// MATCH 0x586528 _ZN11CWeaponTaskC2EP14CWeaponFactory
// MATCH 0x5865e8 _ZN11SubtaskPathD2Ev
// MATCH 0x586600 _ZN11CWeaponTaskC2ERKS_
// MATCH 0x5867d0 _ZN11CWeaponTask9SetWeaponEP7CWeapon
// MATCH 0x5867d8 _ZN11CWeaponTask8SetTowerEP10CBaseTower
// MATCH 0x586828 _ZN11CWeaponTaskD2Ev
// MATCH 0x586930 _ZN11CWeaponTaskD0Ev
// MATCH 0x586934 _ZN11CWeaponTask5SetUpEPS_
// MATCH 0x5869c8 _ZNK11CWeaponTask13CanTargetCamoEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "movement.h"

CWeaponTask::CWeaponTask(CWeaponFactory *f)
    : weapon(0), tower(0), done(false), kind(0), layer(2), systems(0), factory(f), movement(0), canTargetCamo(false) {}

CWeaponTask::CWeaponTask(const CWeaponTask &o)
    : weapon(0), tower(0), done(o.done), enabled(o.enabled), kind(o.kind), layer(o.layer),
      source(o.source), path(o.path), systems(o.systems), factory(o.factory), movement(o.movement),
      modifiers(o.modifiers), canTargetCamo(o.canTargetCamo) {
  SetWeapon(o.weapon);
  SetTower(o.tower);
}

void CWeaponTask::SetWeapon(CWeapon *w) { weapon = w; }

void CWeaponTask::SetTower(CBaseTower *t) {
  if (tower) tower->RemoveUser();
  tower = t;
  if (tower) {
    tower->AddUser();
    factory = systems->weapons[tower->player];
  }
}

CWeaponTask::~CWeaponTask() {
  if (tower) tower->RemoveUser();
  if (movement) {
    delete movement;
    movement = 0;
  }
}

void CWeaponTask::SetUp(CWeaponTask *child) {
  child->modifiers = modifiers;
  child->canTargetCamo = child->modifiers.CanTargetCamo(canTargetCamo);
  child->SetWeapon(weapon);
  child->SetTower(tower);
}

bool CWeaponTask::CanTargetCamo() const { return canTargetCamo; }
