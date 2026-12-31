// The manager of flying things: a tower manager that puts each new one 15 pixels above its spot.
// CAircraftManager is the binary's name.
// MATCH 0x704228 _ZN16CAircraftManager3AddEP10CBaseTower
// MATCH 0x704268 _ZN16CAircraftManager10AddPassiveEP10CBaseTower
// MATCH 0x7042a8 _ZN16CAircraftManager7AddMadeEv
// NEAR  0x7042f4 _ZN16CAircraftManager5SteerEv
// MATCH 0x704454 _ZN16CAircraftManager8MakePathEv
#include "game_profile.h"
#include "map.h"
#include "math_helper.h"
#include "path.h"
#include "status_effect.h"
#include "touch_input.h"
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


void CAircraftManager::Steer() {
  CVec2 at = systems->touch->GetPosition(0, 1);
  if (systems->touch->IsState(0, 4)) at = systems->touch->GetPosition(0, 2);
  if (systems->map->IsOutside(at, 1)) return;
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) {
    CAircraft *a = static_cast<CAircraft *>(*i);
    if (a->mode != 4) continue;
    CBaseTower *base = a->base;
    bool own = base && base->side == systems->mode->side;
    if (systems->touch->HasPointer()) {
      if (!own) continue;
    } else {
      if (!own || base->showsRange) continue;
    }
    PlaceRect r = base->GetPlace();
    if (!(at.x > r.x && at.x < r.x + r.width && at.y > r.y && at.y < r.y + r.height)) a->SetHome(at);
  }
}
