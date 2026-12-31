// Puts an aircraft (or another tower that this tower makes) on the map.
// MATCH 0xa39090 _ZN19CLaunchAircraftTaskC2Ev
// MATCH 0xa390fc _ZN19CLaunchAircraftTaskD2Ev
// MATCH 0xa3916c _ZN19CLaunchAircraftTaskD0Ev
// MATCH 0xa391e4 _ZNK19CLaunchAircraftTask5CloneEv
// MATCH 0xa3922c _ZN19CLaunchAircraftTaskC2ERKS_
// MATCH 0xa3940c _ZN19CLaunchAircraftTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa39610 _ZN19CLaunchAircraftTask6LaunchEP9CAircraft
// MATCH 0xa399f0 _ZN19CLaunchAircraftTask12FireChildrenEP6CBloon5CVec2S2_
// MATCH 0xa39b48 _ZN19CLaunchAircraftTask8MakePathER10FlightPath
// MATCH 0x4f9e40 _GLOBAL__sub_I_LaunchAircraftTask.cpp
// MATCH 0x92bbb4 _ZNSt6__ndk16vectorIfNS_9allocatorIfEEE7reserveEm
// MATCH 0xa39c64 _ZNSt6__ndk16__sortIRNS_6__lessIffEEPfEEvT0_S5_T_
// MATCH 0xa3a1c0 _ZNSt6__ndk17__sort5IRNS_6__lessIffEEPfEEjT0_S5_S5_S5_S5_T_
// MATCH 0xa3a348 _ZNSt6__ndk127__insertion_sort_incompleteIRNS_6__lessIffEEPfEEbT0_S5_T_
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "tower_manager.h"
#include <algorithm>

CLaunchAircraftTask::CLaunchAircraftTask()
    : duration(-1), place(0, 0), atPlace(false), path(0), spreads(false), reloads(false), ownPath(false), most(-1),
      homing(false) {}

CWeaponTask *CLaunchAircraftTask::Clone() const { return new CLaunchAircraftTask(*this); }

inline void CLaunchAircraftTask::End() {
  if (reloads) weapon->StartReload();
  Finish();
}

void CLaunchAircraftTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (atPlace) MoveTo(place);
  else MoveTo(at);
  if (most == -1 || (int)tower->made.size() < most) {
    systems->towerTypes->side = tower->side;
    CAircraft *a = static_cast<CAircraft *>(systems->towerTypes->Make(type));
    if (tower && tower->modifiers.CanTargetCamo(tower->canTargetCamo)) a->canTargetCamo = true;
    Launch(a);
    FireChildren(bloon, at, direction);
  }
  End();
}

void CLaunchAircraftTask::Launch(CAircraft *a) {
  if (!a || !tower) return;
  tower->AddMade(a);
  a->SetBase(tower);
  a->SetSystems(systems);
  a->side = tower->side;
  unsigned seed = tower->NextRandom();
  a->random.seed(seed);
  a->seed = seed;
  systems->aircraft->Add(a);
  if (duration >= 0) a->duration = modifiers.TowerDuration(duration);
  if (ownPath) {
    FlightPath p;
    MakePath(p);
    a->FlyAlong(p);
  } else if (homing) {
    a->homing = true;
  } else {
    a->FlyAround(GetPosition());
  }
  a->TakeOff();
  if (!ownPath && !homing) a->SetPath(path, true);
  if (most > 0 && spreads && tower->made.size() > 1) {
    float step = a->GetPathLength() / most;
    size_t others = tower->made.size() - 1;
    std::vector<float> places;
    places.reserve(others);
    for (size_t i = 0; i < others; ++i) places.push_back(static_cast<CAircraft *>(tower->made[i])->GetAlong());
    std::sort(places.begin(), places.end());
    unsigned i = 0;
    for (;;) {
      if (i >= places.size() - 1) {
        a->along = step + places.back();
        break;
      }
      if (places[i + 1] - places[i] > step * 1.2f) {
        a->along = step + places[i];
        break;
      }
      ++i;
    }
  }
}

void CLaunchAircraftTask::FireChildren(CBloon *bloon, CVec2 at, CVec2 direction) {
  CWeaponFactory *factory = systems->weapons;
  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  for (std::vector<CWeaponTask *>::iterator i = children.begin(), end = children.end(); i != end; ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(bloon, at, direction);
  }
}

void CLaunchAircraftTask::MakePath(FlightPath &p) {
  CBaseTower *t = tower;
  for (unsigned i = 0; i < points.size(); ++i) {
    CVec2 v;
    v.x = Lerp(points[i].x.x, points[i].x.y, t->NextRandomUnit());
    v.y = Lerp(points[i].y.x, points[i].y.y, t->NextRandomUnit());
    p.points.push_back(v);
  }
}
