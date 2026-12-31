// Where a weapon sits in a tower.
// MATCH 0x881bd0 _ZN11CWeaponSlotC2EP7CWeaponi
// MATCH 0x881bf0 _ZN11CWeaponSlotD2Ev
// MATCH 0x881d1c _ZN11CWeaponSlotD0Ev
// MATCH 0x881c90 _ZN11CWeaponSlot6RemoveEv
// MATCH 0x881dc4 _ZN11CWeaponSlot3SetEP7CWeapon
// MATCH 0x881dbc _ZNK11CWeaponSlot9GetWeaponEv
// MATCH 0x881e6c _ZN30CTowerRemovedManualWeaponEventD0Ev
#include "status_effect.h"
#include "weapon_task.h"

CWeaponSlot::CWeaponSlot(CWeapon *w, int i) : weapon(w), index(i) {
  if (w) w->slot = i;
}

CWeaponSlot::~CWeaponSlot() { Remove(); }

void CWeaponSlot::Remove() {
  if (weapon) {
    if (weapon->manual) weapon->tower->systems->events->Send(new CTowerRemovedManualWeaponEvent(weapon->tower, weapon));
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
