// Which of the player's towers have an ability, by weapon type.
// MATCH 0x52eee8 _GLOBAL__sub_I_ManualWeaponManager.cpp
// MATCH 0x52f42c _ZN20CManualWeaponManagerC2Ev
// MATCH 0x52f45c _ZN20CManualWeaponManagerD2Ev
// MATCH 0x52f550 _ZThn16_N20CManualWeaponManagerD1Ev
// MATCH 0x52f558 _ZThn32_N20CManualWeaponManagerD1Ev
// MATCH 0x52f560 _ZN20CManualWeaponManagerD0Ev
// MATCH 0x52f578 _ZThn16_N20CManualWeaponManagerD0Ev
// MATCH 0x52f594 _ZThn32_N20CManualWeaponManagerD0Ev
// MATCH 0x52f5b0 _ZN20CManualWeaponManager5ClearEv
// MATCH 0x52f5d4 _ZN20CManualWeaponManager2OnEP28CTowerAddedManualWeaponEventPb
// MATCH 0x52f7bc _ZN20CManualWeaponManager2OnEP30CTowerRemovedManualWeaponEventPb
// MATCH 0x52f8f8 _ZThn32_N20CManualWeaponManager2OnEP30CTowerRemovedManualWeaponEventPb
// MATCH 0x52f900 _ZN20CManualWeaponManager2OnEP18CTowerRemovedEventPb
// MATCH 0x52fabc _ZThn16_N20CManualWeaponManager2OnEP18CTowerRemovedEventPb
// MATCH 0x52ff38 _ZN9CObserverI28CTowerAddedManualWeaponEventE7ReceiveEP6IEventPb
// MATCH 0x52ff78 _ZN9CObserverI28CTowerAddedManualWeaponEventE11ManagerGoneEv
// MATCH 0x52ff80 _ZN9CObserverI28CTowerAddedManualWeaponEventE2OnEPS0_
// MATCH 0x52ff84 _ZN9CObserverI30CTowerRemovedManualWeaponEventE7ReceiveEP6IEventPb
// MATCH 0x52ffc4 _ZN9CObserverI30CTowerRemovedManualWeaponEventE11ManagerGoneEv
// MATCH 0x52ffcc _ZN9CObserverI30CTowerRemovedManualWeaponEventE2OnEPS0_
// MATCH 0x52ffd0 _ZN9CObserverI28CTowerAddedManualWeaponEventED2Ev
// MATCH 0x53000c _ZN9CObserverI28CTowerAddedManualWeaponEventED0Ev
// MATCH 0x530048 _ZN9CObserverI28CTowerAddedManualWeaponEventE2OnEPS0_Pb
// MATCH 0x530054 _ZN9CObserverI30CTowerRemovedManualWeaponEventED2Ev
// MATCH 0x530090 _ZN9CObserverI30CTowerRemovedManualWeaponEventED0Ev
// MATCH 0x5300cc _ZN9CObserverI30CTowerRemovedManualWeaponEventE2OnEPS0_Pb
// MATCH 0x5300d8 _ZNSt6__ndk16__treeINS_12__value_typeIjNS_3setIP7CWeaponNS_4lessIS4_EENS_9allocatorIS4_EEEEEENS_19__map_value_compareIjSA_NS5_IjEELb1EEENS7_ISA_EEE7destroyEPNS_11__tree_nodeISA_PvEE
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"
#include "manual_weapon_manager.h"

CManualWeaponManager::CManualWeaponManager() : systems(0) {}

CManualWeaponManager::~CManualWeaponManager() { Clear(); }

void CManualWeaponManager::Clear() { weapons.clear(); }

void CManualWeaponManager::On(CTowerAddedManualWeaponEvent *event, bool *stop) {
  CWeapon *w = event->weapon;
  if (systems->mode && w->GetTower()->player != systems->mode->side) return;
  unsigned type = w->type;
  weapons[type].insert(w);
}

void CManualWeaponManager::On(CTowerRemovedManualWeaponEvent *event, bool *stop) {
  for (Groups::iterator i = weapons.begin(); i != weapons.end(); ++i) {
    CWeapon *w = event->weapon;
    i->second.erase(w);
  }
}

void CManualWeaponManager::On(CTowerRemovedEvent *event, bool *stop) {
  for (Groups::iterator i = weapons.begin(); i != weapons.end(); ++i) {
    for (std::set<CWeapon *>::iterator j = i->second.begin(); j != i->second.end();) {
      if ((*j)->GetTower() == event->tower) i->second.erase(j++);
      else ++j;
    }
  }
}
