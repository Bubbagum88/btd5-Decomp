// The manager of flying things: a tower manager that puts each new one 15 pixels above its spot.
// CAircraftManager is the binary's name.
// MATCH 0x704228 _ZN16CAircraftManager3AddEP10CBaseTower
// MATCH 0x704268 _ZN16CAircraftManager10AddPassiveEP10CBaseTower
// MATCH 0x7042a8 _ZN16CAircraftManager7AddMadeEv
// MATCH 0x704454 _ZN16CAircraftManager8MakePathEv
#include "game_profile.h"
#include "math_helper.h"
#include "path.h"
#include "status_effect.h"
#include "tower_manager.h"

void CAircraftManager::Add(CBaseTower *t) {
  CTowerManager::Add(t);
  CVec2 at = t->GetPosition();
  at.y -= 15;
  ((CAircraft *)t)->SetHome(at);
}

void CAircraftManager::AddPassive(CBaseTower *t) {
  CTowerManager::AddPassive(t);
  CVec2 at = t->GetPosition();
  at.y -= 15;
  ((CAircraft *)t)->SetHome(at);
}

void CAircraftManager::AddMade() {
  for (CBaseTower *t : passive) Add(t);
}

CPath *CAircraftManager::MakePath() { return new CPath(&graph); }

