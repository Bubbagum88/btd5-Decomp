// MATCH 0xa4acd0 _ZN19CWeaponTaskMovementC2ERKi
// MATCH 0xa4acec _ZN19CWeaponTaskMovementD2Ev
// MATCH 0xa4acf0 _ZN19CWeaponTaskMovementD0Ev
// MATCH 0xa4acf4 _ZN19CWeaponTaskMovement5OnHitEP6CBloon
// MATCH 0xa4acf8 _ZN19CWeaponTaskMovement10LoseTargetEv
// MATCH 0xa4acfc _ZN19CWeaponTaskMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa4ad04 _ZN19CWeaponTaskMovement6UpdateERKf
#include "movement.h"

CWeaponTaskMovement::CWeaponTaskMovement(const int &t) : task(0), type(t) {}
CWeaponTaskMovement::~CWeaponTaskMovement() {}
void CWeaponTaskMovement::OnHit(CBloon *bloon) {}
void CWeaponTaskMovement::LoseTarget() {}
void CWeaponTaskMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &direction) { task = t; }
void CWeaponTaskMovement::Update(const float &dt) {}
