// Where a weapon sits in a tower.
// MATCH 0x4be964 _GLOBAL__sub_I_WeaponSlot.cpp
// MATCH 0x4beea8 _ZN11CWeaponSlotC2Ei
// MATCH 0x4beec4 _ZN11CWeaponSlotC2EP7CWeaponi
// MATCH 0x4beee8 _ZN11CWeaponSlotD2Ev
// MATCH 0x4bef08 _ZN11CWeaponSlot6RemoveEv
// MATCH 0x4bef9c _ZN11CWeaponSlotD0Ev
// MATCH 0x4befc4 _ZNK11CWeaponSlot9GetWeaponEv
// MATCH 0x4befcc _ZN11CWeaponSlot3SetEP7CWeapon
// MATCH 0x4bf008 _ZN30CTowerRemovedManualWeaponEventD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "status_effect.h"
#include "weapon_task.h"

CWeaponSlot::CWeaponSlot(int i) : weapon(0), enabled(true), index(i) {}

CWeaponSlot::CWeaponSlot(CWeapon *w, int i) : weapon(w), enabled(true), index(i) {
  if (w) w->slot = i;
}

CWeaponSlot::~CWeaponSlot() { Remove(); }

void CWeaponSlot::Remove() {
  if (weapon) {
    if (weapon->manual)
      weapon->GetTower()->systems->events->Send(new CTowerRemovedManualWeaponEvent(weapon->GetTower(), weapon));
    if (weapon) {
      delete weapon;
      weapon = 0;
    }
  }
}

CWeapon *CWeaponSlot::GetWeapon() const { return weapon; }

void CWeaponSlot::Set(CWeapon *w) {
  if (weapon == w) return;
  Remove();
  weapon = w;
  if (w) w->slot = index;
}
