// BTD5
// MATCH 0x3fbc7c __cxx_global_array_dtor
// MATCH 0x3fbec4 __cxx_global_array_dtor.45
// MATCH 0x3fbda0 __cxx_global_array_dtor.25
// MATCH 0x3fc150 __cxx_global_array_dtor.50
// MATCH 0x361084 _ZN10SGraphNodeD2Ev
// MATCH 0x392af4 _ZN13ObjectManagerIP10CBaseTowerED2Ev
// MATCH 0x392b74 _ZN13ObjectManagerIP10CBaseTowerED0Ev
// MATCH 0x392bf4 _ZN13ObjectManagerIP10CBaseTowerE3AddES1_
// MATCH 0x392d04 _ZN13ObjectManagerIP10CBaseTowerE6RemoveES1_
// MATCH 0x392d74 _ZN13ObjectManagerIP10CBaseTowerE5ClearEv
// MATCH 0x392ddc _ZN13ObjectManagerIP10CBaseTowerE6UpdateERKf
// MATCH 0x392e24 _ZN13ObjectManagerIP10CBaseTowerE4DrawEv
// MATCH 0x392e5c _ZN13ObjectManagerIP10CBaseTowerE10SetSystemsEP13BattleSystems
// MATCH 0x3fc1c0 _GLOBAL__sub_I_AircraftManager.cpp
// MATCH 0x3fc78c _ZN16CAircraftManagerC2Ev
// MATCH 0x3fc7f0 _ZN16CAircraftManager9AddShapesEv
// MATCH 0x3fcef8 _ZN13CTowerManagerD2Ev
// MATCH 0x3fcff4 _ZN16CAircraftManager3AddEP10CBaseTower
// MATCH 0x3fd02c _ZN16CAircraftManager10AddPassiveEP10CBaseTower
// MATCH 0x3fd064 _ZN16CAircraftManager13AddAllPassiveEv
// MATCH 0x3fd0a4 _ZN16CAircraftManager7OnTouchEPvRK10TouchEvent
// MATCH 0x3fd208 _ZN16CAircraftManager8MakePathEv
// MATCH 0x3fd24c _ZN16CAircraftManagerD2Ev
// MATCH 0x3fd270 _ZN16CAircraftManagerD0Ev
// The aircraft of a battle and the paths that they can fly.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "tower_manager.h"
#include <math.h>

CAircraftManager::CAircraftManager() {
  showsTimers = false;
  AddShapes();
}

CAircraftManager::~CAircraftManager() {}

// Sizes are for a scale of 1. All circles have 201 points, the last on the first.
void CAircraftManager::AddShapes() {
  SGraphNode upper, side, circle;
  float angle = 90;
  for (int i = 0; i <= 200; ++i) {
    double a = angle / 180 * M_PI;
    float x = cos(a) * 0.5, y = sin(a) * 0.5;
    Vec2 p(x, y - 0.5f);
    upper.points.push_back(p);
    angle += -1.8f;
  }
  angle = 270;
  for (int i = 0; i <= 200; ++i) {
    double a = angle / 180 * M_PI;
    float x = cos(a) * 0.5, y = sin(a) * 0.5;
    Vec2 p(x, y + 0.5f);
    upper.points.push_back(p);
    angle += 1.8f;
  }
  angle = 180;
  for (int i = 0; i <= 200; ++i) {
    double a = angle / 180 * M_PI;
    float x = cos(a) * 0.5, y = sin(a) * 0.5;
    Vec2 p(x + 0.5f, y);
    side.points.push_back(p);
    angle += -1.8f;
  }
  angle = 0;
  for (int i = 0; i <= 200; ++i) {
    double a = angle / 180 * M_PI;
    float x = cos(a) * 0.5, y = sin(a) * 0.5;
    Vec2 p(x - 0.5f, y);
    side.points.push_back(p);
    angle += 1.8f;
  }
  angle = 0;
  for (int i = 0; i <= 200; ++i) {
    double a = angle / 180 * M_PI;
    float x = cos(a) * 0.75, y = sin(a) * 0.75;
    Vec2 p(x, y);
    circle.points.push_back(p);
    angle += 1.8f;
  }
  shapes.AddNode(upper);
  shapes.AddNode(side);
  shapes.AddLink(0, 0, 0, 1);
  shapes.AddNode(circle);
}

void CAircraftManager::Add(CBaseTower *t) {
  CTowerManager::Add(t);
  static_cast<CAircraft *>(t)->SetHome(t->GetPosition() - Vec2(0, 15));
}

void CAircraftManager::AddPassive(CBaseTower *t) {
  CTowerManager::AddPassive(t);
  static_cast<CAircraft *>(t)->SetHome(t->GetPosition() - Vec2(0, 15));
}

void CAircraftManager::AddAllPassive() {
  for (std::vector<CBaseTower *>::iterator i = passive.begin(), end = passive.end(); i != end; ++i) Add(*i);
}

// Sends the helicopters that stay in one place to where the player taps.
void CAircraftManager::OnTouch(void *unknown, const TouchEvent &event) {
  Vec2 at = systems->input->GetPoint(0, 1);
  if (systems->input->Has(0, 4)) at = systems->input->GetPoint(0, 2);
  if (systems->map->IsOutside(at, 1)) return;
  for (std::vector<CBaseTower *>::iterator i = objects.begin(), end = objects.end(); i != end; ++i) {
    CAircraft *a = static_cast<CAircraft *>(*i);
    if (a->mode != CAircraft::kStays) continue;
    CBaseTower *base = a->base;
    bool mine = base && base->side == systems->mode->side;
    if (systems->input->unknown7afd58() ? mine : mine && !base->unknown134) {
      PlaceRect place = base->GetPlace();
      if (!place.Contains(at)) a->SetHome(at);
    }
  }
}

CPath *CAircraftManager::MakePath() { return new CPath(&shapes); }
