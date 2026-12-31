// The base of all weapon tasks. Names of methods are ours.
// MATCH 0xa42294 _ZN11CWeaponTaskC2Ev
// MATCH 0xa423f8 _ZN11CWeaponTaskC2ERKS_
// MATCH 0xa42860 _ZN11CWeaponTask9SetWeaponEP7CWeapon
// MATCH 0xa42868 _ZN11CWeaponTask8SetTowerEP10CBaseTower
// MATCH 0xa428ac _ZN11CWeaponTaskD2Ev
// MATCH 0xa42b84 _ZN11CWeaponTaskD0Ev
// MATCH 0xa42ba8 _ZN11CWeaponTask5SetUpEPS_
// MATCH 0xa42c38 _ZNK11CWeaponTask13CanTargetCamoEv
// MATCH 0x51822c _GLOBAL__sub_I_WeaponTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
#include "movement.h"

CWeaponTask::CWeaponTask()
    : weapon(0), tower(0), done(false), kind(0), layer(2), systems(0), movement(0), canTargetCamo(false) {}

CWeaponTask::CWeaponTask(const CWeaponTask &o)
    : weapon(0), tower(0), done(o.done), enabled(o.enabled), kind(o.kind), layer(o.layer),
      source(o.source), unknown138(o.unknown138), 
      systems(o.systems), movement(o.movement), modifiers(o.modifiers),
      canTargetCamo(o.canTargetCamo) {
  SetWeapon(o.weapon);
  SetTower(o.tower);
}

void CWeaponTask::SetWeapon(CWeapon *w) { weapon = w; }

void CWeaponTask::SetTower(CBaseTower *t) {
  if (tower) tower->RemoveUser();
  tower = t;
  if (tower) tower->AddUser();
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
