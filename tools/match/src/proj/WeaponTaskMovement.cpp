// BTD5
// MATCH 0x595134 __cxx_global_array_dtor
// MATCH 0x595258 _GLOBAL__sub_I_WeaponTaskMovement.cpp
// MATCH 0x595394 _ZN19CWeaponTaskMovementC2ERKi
// MATCH 0x5953ac _ZN19CWeaponTaskMovementD2Ev
// MATCH 0x5953b0 _ZN19CWeaponTaskMovementD0Ev
// MATCH 0x5953b4 _ZN19CWeaponTaskMovement5OnHitEP6CBloon
// MATCH 0x5953b8 _ZN19CWeaponTaskMovement10LoseTargetEv
// MATCH 0x5953bc _ZN19CWeaponTaskMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x5953c4 _ZN19CWeaponTaskMovement6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "movement.h"

CWeaponTaskMovement::CWeaponTaskMovement(const int &t) : task(0), type(t) {}
CWeaponTaskMovement::~CWeaponTaskMovement() {}
void CWeaponTaskMovement::OnHit(CBloon *bloon) {}
void CWeaponTaskMovement::LoseTarget() {}
void CWeaponTaskMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &direction) { task = t; }
void CWeaponTaskMovement::Update(const float &dt) {}
